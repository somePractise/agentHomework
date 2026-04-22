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
 * ------------------------------------------------------------------------- */
#define IFX_CFG_SCU_XTAL_FREQUENCY      (20000000)  /* 20 MHz XT1 */

/* Leave IFX_CFG_SCU_PLL_FREQUENCY undefined so iLLD picks its default
 * (300 MHz). That default lines up with Mcu_iLLD_Adapter.c
 * (MCU_ILLD_PLL_FREQ_HZ = 300 MHz). If the clock plan ever diverges,
 * define the override here AND update Mcu_iLLD_Adapter.c in lockstep. */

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
