/**
 * @file Ifx_Cfg.h
 * @brief Integrator-supplied iLLD project configuration.
 *
 * Required by every iLLD module (`_Impl/IfxCan_cfg.h`, `_Impl/IfxScu_cfg.h`,
 * `_Impl/IfxPort_cfg.h`, ...). The iLLD drop does NOT provide a default —
 * each project supplies its own with device + package + XTAL + PLL choices.
 *
 * Target: HITEX KIT_A2G_TC377_5V_TRB_S TriBoard
 *   Device:       TC377 (TC37xED Emulator Device variant — what the TriBoard carries)
 *   Pin package:  LFBGA292 (the 516-ball device is not on the TriBoard)
 *   XTAL:         20 MHz
 *   fPLL:         300 MHz (matches Mcu_iLLD_Adapter.c clock plan)
 *
 * License: adapted from Infineon iLLD BaseFramework_TC37AED
 *          (examples/BaseFramework_TC37AED/0_Src/AppSw/CpuGeneric/Config/Ifx_Cfg.h)
 *          under BSL-1.0. See docs/THIRD_PARTY_LICENSES.md.
 */

#ifndef IFX_CFG_H
#define IFX_CFG_H 1

/* -------------------------------------------------------------------------
 * Configuration consumed by IfxScu_cfg.h
 * -------------------------------------------------------------------------
 * These three frequencies select the iLLD SCU default clock plan in
 * _Impl/IfxScu_cfg_TC37xED.h. For the TriBoard they must be
 *   XTAL = 20 MHz, PLL = 300 MHz, PLL1 = 320 MHz, PLL2 = 200 MHz,
 * which expands to the CCUCON register plan
 *   fCPU0 = 300 MHz, fSPB = 75 MHz, fCAN = 80 MHz
 * (derivation in _Impl/IfxScu_cfg_TC37xED.h lines ~880-960).
 *
 * Mcu_iLLD_Adapter.c's Mcu_InitClock validates that the ARXML-declared
 * clock plan matches MCU_ILLD_{PLL,SPB,CAN}_FREQ_HZ and fails closed on
 * mismatch — changing any frequency here without updating the adapter
 * constants AND re-running CAN_TS_001 bit-timing verification is
 * incorrect. Non-default plans land with Phase 7 custom-CCUCON work. */
#define IFX_CFG_SCU_XTAL_FREQUENCY      (20000000)   /* 20 MHz XT1 oscillator */
#define IFX_CFG_SCU_PLL_FREQUENCY       (300000000)  /* fPLL   */
#define IFX_CFG_SCU_PLL1_FREQUENCY      (320000000)  /* fPLL1  */
#define IFX_CFG_SCU_PLL2_FREQUENCY      (200000000)  /* fPLL2  */

/* -------------------------------------------------------------------------
 * Trap / startup hooks left at iLLD defaults
 * ------------------------------------------------------------------------- */
/* #define IFX_USE_SW_MANAGED_INT            -- we use the default routing */
/* #define IFX_CFG_EXTEND_TRAP_HOOKS         -- project trap hook TBD       */
/* #define IFX_CFG_SSW_RETURN_FROM_MAIN      -- main() does not return      */

/* -------------------------------------------------------------------------
 * Device + pin package
 * -------------------------------------------------------------------------
 * TC37xED (Emulator Device) is the variant sold on the HITEX TriBoard.
 * Supported packages (per iLLD):
 *   IFX_PIN_PACKAGE_516, IFX_PIN_PACKAGE_LFBGA292, IFX_PIN_PACKAGE_LFBGA292_GETH,
 *   IFX_PIN_PACKAGE_LQFP144, IFX_PIN_PACKAGE_LQFP176, IFX_PIN_PACKAGE_TQFP144
 * The TriBoard carries a LFBGA292 device — verify against your board revision
 * before trusting pin-mapping for ball-out reasons. */
#define DEVICE_TC37XED              1
#define IFX_PIN_PACKAGE_LFBGA292    1

#endif /* IFX_CFG_H */
