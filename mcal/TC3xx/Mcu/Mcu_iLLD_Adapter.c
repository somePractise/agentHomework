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
#include "Mcu_Arch.h"
#include "Det.h"

/* =========================================================================
 * Internal state
 * ========================================================================= */
static boolean                  Mcu_Initialized   = FALSE;
static const Mcu_ConfigType    *Mcu_ConfigPtr      = NULL_PTR;
static Mcu_ClockType            Mcu_ActiveClock    = 0u;
static uint32                   Mcu_CanClockHz     = 0u;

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
    Mcu_ConfigPtr    = ConfigPtr;
    Mcu_Initialized  = FALSE;   /* PLL not yet locked */
    Mcu_CanClockHz   = 0u;
}

/* =========================================================================
 * Mcu_InitClock
 * Configures SCU PLL for the selected clock setting using iLLD IfxScuCcu.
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

    /* ---- Build iLLD CCU configuration ----------------------------------- */
    IfxScuCcu_Config ccuCfg;
    IfxScuCcu_initConfig(&ccuCfg);

    /* System PLL — target 300 MHz from 20 MHz crystal
     *   fVCO = fXT * N / P = 20 MHz * 30 / 2 = 300 MHz
     *   fPLL = fVCO / K2   = 300 MHz / 1 = 300 MHz
     *
     * iLLD uses (N-1), (P-1), (K-1) encoding internally.
     * We set the target in Hz and let iLLD compute, or override if needed.
     */
    ccuCfg.sysPll.xtalFrequency  = 20000000u;         /* 20 MHz XT         */
    ccuCfg.sysPll.pllInputClkSrc = IfxScuCcu_PllInputClockSelection_XT;
    ccuCfg.sysPll.nDivider        = 30u - 1u;          /* N = 30            */
    ccuCfg.sysPll.pDivider        = 2u - 1u;           /* P = 2             */
    ccuCfg.sysPll.k2Divider       = 1u - 1u;           /* K2 = 1 → fPLL=300*/

    /* CPU clock: fCPU = fPLL / K1 = 300 / 1 = 300 MHz */
    ccuCfg.cpuFrequency[IfxCpu_ResourceCpu_0] = cs->PllFreqHz;

    /* SPB (peripheral bus): CCUCON0.SPBDIV = 4 → fSPB = 300/4 = 75 MHz */
    ccuCfg.spbFrequency = cs->PeriphClockHz;

    /* CAN clock: CCUCON1.CANDIV = 0 (use SPB clock tree)
     * For 80 MHz CAN the integrator tunes CCUCON1 via the generated config.
     * Record the configured value for Mcu_GetCanClockFrequency(). */
    Mcu_CanClockHz  = cs->CanClockHz;
    Mcu_ActiveClock = ClockSetting;

    /* ---- Initialise the clock tree -------------------------------------- */
    IfxScuCcu_init(&ccuCfg);

    return E_OK;
}

/* =========================================================================
 * Mcu_DistributePllClock
 * Switches system from backup clock to PLL output after PLL locks.
 * In iLLD the switch is part of IfxScuCcu_init(); this is provided for
 * AUTOSAR compliance but is a no-op when called after Mcu_InitClock.
 * ========================================================================= */
Std_ReturnType Mcu_DistributePllClock(void)
{
    if (Mcu_GetPllStatus() != MCU_PLL_LOCKED) {
        return E_NOT_OK;
    }
    Mcu_Initialized = TRUE;
    return E_OK;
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
