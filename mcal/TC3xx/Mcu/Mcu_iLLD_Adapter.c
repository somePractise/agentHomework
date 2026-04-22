/**
 * @file Mcu_iLLD_Adapter.c
 * @brief Mcu MCAL iLLD adapter for TC377 — SCU CCU (clock control).
 *
 * Implements the Mcu_Arch.h API using iLLD IfxScuCcu_*.
 * All IfxScu_* types are static to this file.
 *
 * Target: HITEX KIT_A2G_TC377_5V_TRB_S
 *   Crystal:    20 MHz (XT1)
 *   fPLL:       300 MHz (N=30, P=2, K2=1)
 *   fCPU0:      300 MHz (K1=1)
 *   fSPB:        75 MHz (SPBDIV=4)
 *   fCAN:        80 MHz (CCUCON1.CANDIV=0 → fPLL direct, then node prescaler)
 *
 * Note: CAN bit-timing is computed by the CAN adapter from the clock value
 * returned by Mcu_GetCanClockFrequency().
 */

/* ---- Target clock plan (HITEX KIT_A2G_TC377_5V_TRB_S) -------------------
 * These constants mirror the divider settings computed by iLLD IfxScuCcu_init.
 * If the PLL plan changes, update both Mcu_Cfg.c (IfxScuCcu_Config) AND here. */
#define MCU_ILLD_CRYSTAL_HZ         20000000UL   /* XT1 oscillator            */
#define MCU_ILLD_PLL_FREQ_HZ       300000000UL   /* fPLL  (N=30, P=2, K2=1)  */
#define MCU_ILLD_CPU0_FREQ_HZ      300000000UL   /* fCPU0 (K1=1)             */
#define MCU_ILLD_SPB_FREQ_HZ        75000000UL   /* fSPB  (SPBDIV=4)         */
#define MCU_ILLD_CAN_FREQ_HZ        80000000UL   /* fCAN  (CCUCON1.CANDIV=0) */

/* ---- iLLD headers -------------------------------------------------------- */
#include "IfxScuCcu.h"           /* Clock Control Unit init    */
#include "IfxScu_reg.h"          /* SCU register direct access */

/* ---- AUTOSAR / project headers ------------------------------------------- */
#include <string.h>              /* memset — defensive zeroing of CcuCfg  */
#include "Mcu_Arch.h"
#include "Det.h"
#include "Dem.h"                 /* Dem_ReportErrorStatus on PLL lock events */

/* =========================================================================
 * Internal state
 *
 * Mcu_iLLD_CcuCfg is populated by Mcu_InitClock (pure configuration — no HW
 * touched) and consumed by Mcu_DistributePllClock (applies configuration to
 * hardware: starts PLL, waits lock, switches CPU clock from backup to PLL).
 * The IfxScuCcu_Config struct stays static-private: it does not cross the
 * Mcu_Arch.h seam (ADR-001 invariant).
 * ========================================================================= */
static boolean                  Mcu_Initialized     = FALSE; /* clock live (Mcu_DistributePllClock succeeded) */
static boolean                  Mcu_ClockConfigured = FALSE; /* Mcu_InitClock succeeded — CcuCfg populated   */
static const Mcu_ConfigType    *Mcu_ConfigPtr       = NULL_PTR;
static Mcu_ClockType            Mcu_ActiveClock     = 0u;
static uint32                   Mcu_CanClockHz      = 0u;
static IfxScuCcu_Config         Mcu_iLLD_CcuCfg;

/* =========================================================================
 * Mcu_Init
 * Stores the config pointer; actual PLL start deferred to Mcu_InitClock()
 * per AUTOSAR Mcu SWS (Mcu_Init does NOT enable PLL).
 * ========================================================================= */
void Mcu_Init(const Mcu_ConfigType *ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        Det_ReportError(MCU_MODULE_ID, 0u, MCU_INIT_API_ID, MCU_E_PARAM_POINTER);
        return;
    }
    Mcu_ConfigPtr       = ConfigPtr;
    Mcu_Initialized     = FALSE;    /* PLL not yet locked                  */
    Mcu_ClockConfigured = FALSE;    /* no clock setting prepared yet       */
    Mcu_CanClockHz      = 0u;
    Mcu_ActiveClock     = 0u;
    /* Defensive: wipe the cached CCU config so a subsequent Mcu_InitClock
     * cannot accidentally inherit stale fields from a previous run. iLLD's
     * IfxScuCcu_initConfig overwrites defaults regardless, but clearing here
     * makes the two-phase state transition auditable for ISO 26262. */
    (void)memset(&Mcu_iLLD_CcuCfg, 0, sizeof Mcu_iLLD_CcuCfg);
}

/* =========================================================================
 * Mcu_InitClock  (SWS_Mcu_00250 / R24-11 SWS_Mcu_00129)
 *
 * Prepares the SCU PLL configuration for the selected clock setting.
 * Does NOT switch the system clock — that is the exclusive responsibility
 * of Mcu_DistributePllClock. This matches the AUTOSAR two-step sequence:
 *   1. Mcu_InitClock          — prepare (registers may be written, PLL may
 *                               be started, but backup clock still drives CPU)
 *   2. Mcu_DistributePllClock — wait for PLL lock and switch CPU to PLL
 *
 * Rationale: callers (EcuM) must be able to run at backup clock for a
 * bounded time window before the PLL is authoritative. Doing both in one
 * call hides PLL-lock failures behind the API.
 * ========================================================================= */
Std_ReturnType Mcu_InitClock(Mcu_ClockType ClockSetting)
{
    if (Mcu_ConfigPtr == NULL_PTR) {
        Det_ReportError(MCU_MODULE_ID, 0u, MCU_INIT_CLOCK_API_ID, MCU_E_UNINIT);
        return E_NOT_OK;
    }
    if (ClockSetting >= Mcu_ConfigPtr->ClockSettingCount) {
        Det_ReportError(MCU_MODULE_ID, 0u, MCU_INIT_CLOCK_API_ID, MCU_E_PARAM_CLOCK);
        return E_NOT_OK;
    }

    const Mcu_ClockSettingConfigType *cs =
        &Mcu_ConfigPtr->ClockSettingConfig[ClockSetting];

    /* ---- Safety-gate: validate the ARXML-declared clock plan matches what
     * the iLLD default will actually deliver on this hardware.
     *
     * iLLD V1.21.0 removed the pre-V1.21.0 "friendly" fields
     * (.sysPll.{xtalFrequency, pllInputClkSrc, nDivider, pDivider, k2Divider},
     * .cpuFrequency[], .spbFrequency) and now exposes CCUCON0..CCUCON8 as
     * raw register-word configuration. Building that raw word for an
     * arbitrary integrator-chosen plan is non-trivial and safety-relevant
     * (CAN bit timing derives from fCAN — CAN_TS_001).
     *
     * For the TC37xED with a 20 MHz XTAL, iLLD's default IfxScuCcu_Config
     * (via IFXSCU_CFG_PLL_FREQUENCY=300M default + PLL1=320M + PLL2=200M)
     * already programs:
     *   fCPU0 = 300 MHz   (CCUCON6.CPU0DIV = 0)
     *   fSRI  = 300 MHz   (CCUCON0.SRIDIV = 1)
     *   fSPB  =  75 MHz   (CCUCON0.SPBDIV = 3 → divide-by-4)
     *   fCAN  =  80 MHz   (CCUCON1.MCANDIV + CLKSELMCAN selecting fPLL1/4)
     * That IS the TC377 clock plan this project targets, so we consume
     * the iLLD default — see iLLD/TC3xx/Tricore/_Impl/IfxScu_cfg_TC37xED.h
     * for the full divider derivation.
     *
     * To stay safe against a mismatched Mcu.arxml (e.g. an integrator
     * asking for fPLL=200 MHz which the default would NOT deliver) we
     * fail closed here instead of silently running at iLLD defaults.
     * Custom clock plans (low-power modes, non-20 MHz boards) are Phase
     * 7 work that will add real CCUCON programming; this gate catches
     * the wrong-plan-silently-running case until then. */
    if ((cs->PllFreqHz     != MCU_ILLD_PLL_FREQ_HZ)  ||
        (cs->PeriphClockHz != MCU_ILLD_SPB_FREQ_HZ)  ||
        (cs->CanClockHz    != MCU_ILLD_CAN_FREQ_HZ))
    {
        Det_ReportError(MCU_MODULE_ID, 0u, MCU_INIT_CLOCK_API_ID,
                        MCU_E_PARAM_CLOCK);
        return E_NOT_OK;
    }

    /* ---- Populate iLLD CCU configuration (no hardware touched) ---------
     * IfxScuCcu_initConfig is a pure helper — fills the struct with the
     * TC37xED default plan documented above, performs zero SCU register
     * writes. Hardware is only touched by IfxScuCcu_init, called from
     * Mcu_DistributePllClock. */
    IfxScuCcu_initConfig(&Mcu_iLLD_CcuCfg);

    /* CAN clock snapshot for Mcu_GetCanClockFrequency. The CAN adapter
     * uses this value to derive NBTP/DBTP for the target baudrate, so
     * the snapshot MUST match what the SCU actually delivers after
     * Mcu_DistributePllClock succeeds. The safety-gate above guarantees
     * cs->CanClockHz == MCU_ILLD_CAN_FREQ_HZ (80 MHz). */
    Mcu_CanClockHz      = cs->CanClockHz;
    Mcu_ActiveClock     = ClockSetting;
    Mcu_ClockConfigured = TRUE;

    return E_OK;
}

/* =========================================================================
 * Mcu_DistributePllClock  (SWS_Mcu_00206 / R24-11 SWS_Mcu_00255)
 *
 * Applies the configuration prepared by Mcu_InitClock: starts the PLL,
 * waits for lock, then switches the CPU and peripheral clocks from the
 * backup (fback) domain to the PLL output. On failure the backup clock
 * remains authoritative — caller may retry or degrade gracefully.
 * ========================================================================= */
Std_ReturnType Mcu_DistributePllClock(void)
{
    if (Mcu_ClockConfigured == FALSE) {
        Det_ReportError(MCU_MODULE_ID, 0u,
                        MCU_DISTRIBUTE_PLL_CLOCK_API_ID, MCU_E_UNINIT);
        return E_NOT_OK;
    }

    /* iLLD IfxScuCcu_init performs the full CCU startup sequence:
     *   1. ENDINIT clear
     *   2. Configure SCU PLLCON0/1/2 + CCUCON0 dividers
     *   3. Start PLL, wait for PLLLOCK
     *   4. Switch CCUCON0.CLKSEL from backup to PLL
     *   5. ENDINIT set
     * After this call the CPU runs on fPLL (not fback). */
    IfxScuCcu_init(&Mcu_iLLD_CcuCfg);

    if (Mcu_GetPllStatus() != MCU_PLL_LOCKED) {
        Det_ReportError(MCU_MODULE_ID, 0u,
                        MCU_DISTRIBUTE_PLL_CLOCK_API_ID, MCU_E_PLL_NOT_LOCKED);
        /* SWS_Mcu_00255: production error path — raise a Dem event so an
         * integrator-configured DTC can latch. Det is the development
         * channel; Dem is the production one. */
        Dem_ReportErrorStatus(DEM_EVENT_MCU_PLL_NOT_LOCKED, DEM_EVENT_STATUS_FAILED);
        return E_NOT_OK;
    }

    /* PLL locked successfully — clear any previously-latched failure. */
    Dem_ReportErrorStatus(DEM_EVENT_MCU_PLL_NOT_LOCKED, DEM_EVENT_STATUS_PASSED);
    Mcu_Initialized = TRUE;
    return E_OK;
}

/* =========================================================================
 * Mcu_GetActiveClock
 * Returns the ClockSetting index prepared by the most recent Mcu_InitClock.
 * ========================================================================= */
Mcu_ClockType Mcu_GetActiveClock(void)
{
    return Mcu_ActiveClock;
}

/* =========================================================================
 * Mcu_GetPllStatus
 * Reads SCU_SYSPLLSTAT.LOCK directly (iLLD does not wrap this flag).
 * ========================================================================= */
Mcu_PllStatusType Mcu_GetPllStatus(void)
{
    if (SCU_SYSPLLSTAT.B.LOCK != 0u) {
        return MCU_PLL_LOCKED;
    }
    return MCU_PLL_UNLOCKED;
}

/* =========================================================================
 * Mcu_GetResetReason
 * ========================================================================= */
Mcu_ResetType Mcu_GetResetReason(void)
{
    uint32 rstStat = SCU_RSTSTAT.U;

    if ((rstStat & (1u << 0u)) != 0u) {    /* PORST — power-on reset */
        return MCU_RESET_POWER_ON;
    }
    if ((rstStat & (1u << 2u)) != 0u) {    /* SW reset */
        return MCU_RESET_SOFTWARE;
    }
    if ((rstStat & (1u << 3u)) != 0u) {    /* WDT reset */
        return MCU_RESET_WATCHDOG;
    }
    if ((rstStat & (1u << 1u)) != 0u) {    /* ESR0 external reset */
        return MCU_RESET_EXTERNAL;
    }
    return MCU_RESET_POWER_ON;
}

/* =========================================================================
 * Mcu_SetMode
 * ========================================================================= */
void Mcu_SetMode(Mcu_ModeType McuMode)
{
    if (Mcu_ConfigPtr == NULL_PTR) {
        Det_ReportError(MCU_MODULE_ID, 0u, MCU_SET_MODE_API_ID, MCU_E_UNINIT);
        return;
    }
    switch (McuMode) {
        case MCU_MODE_NORMAL:
            break;

        case MCU_MODE_SLEEP:
            /* SCU_PMCSR0: set REQSLP = 01 (sleep) with ENDINIT protection */
            IfxScuWdt_clearCpuEndinit(IfxScuWdt_getCpuWatchdogPassword());
            SCU_PMCSR0.B.REQSLP = 1u;
            IfxScuWdt_setCpuEndinit(IfxScuWdt_getCpuWatchdogPassword());
            break;

        case MCU_MODE_STANDBY:
            IfxScuWdt_clearCpuEndinit(IfxScuWdt_getCpuWatchdogPassword());
            SCU_PMCSR0.B.REQSLP = 2u;
            IfxScuWdt_setCpuEndinit(IfxScuWdt_getCpuWatchdogPassword());
            break;

        default:
            Det_ReportError(MCU_MODULE_ID, 0u, MCU_SET_MODE_API_ID, MCU_E_PARAM_MODE);
            break;
    }
}

/* =========================================================================
 * Mcu_PerformReset
 * ========================================================================= */
void Mcu_PerformReset(void)
{
    /* SW reset via SCU_SWRSTCON.SWRSTREQ under ENDINIT protection */
    IfxScuWdt_clearCpuEndinit(IfxScuWdt_getCpuWatchdogPassword());
    SCU_SWRSTCON.B.SWRSTREQ = 1u;
    /* Execution will not return here */
    while (TRUE) { /* wait for reset */ }
}

/* =========================================================================
 * Mcu_GetCanClockFrequency
 * Returns the fCAN value configured in Mcu_InitClock() for this controller.
 * ========================================================================= */
uint32 Mcu_GetCanClockFrequency(uint8 ControllerId)
{
    (void)ControllerId;   /* single clock domain for all CAN nodes on TC377 */
    return Mcu_CanClockHz;
}

/* =========================================================================
 * Mcu_GetVersionInfo
 * ========================================================================= */
void Mcu_GetVersionInfo(Std_VersionInfoType *versioninfo)
{
    if (versioninfo != NULL_PTR) {
        versioninfo->vendorID         = MCU_VENDOR_ID;
        versioninfo->moduleID         = MCU_MODULE_ID;
        versioninfo->sw_major_version = MCU_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = MCU_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = MCU_SW_PATCH_VERSION;
    }
}
