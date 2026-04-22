#include "Mcu_Cfg.h"
#include "Mcu_Arch.h"

/* Phase 3 migration: R24-11 Mcu_ClockSettingConfigType (nested) replaces the
 * legacy flat Mcu_ClockConfigType { ClockSource, ClockFrequency }. The iLLD
 * adapter consumes this nested layout via Mcu_InitClock / Mcu_DistributePllClock.
 *
 * Clock plan for HITEX KIT_A2G_TC377_5V_TRB_S (matches Mcu_iLLD_Adapter.c):
 *   fPLL   = 300 MHz   (N=30, P=2, K2=1 from 20 MHz XT1)
 *   fCAN   =  80 MHz   (CCUCON1.CANDIV → SPB clock tree)
 *   fSPB   =  75 MHz   (CCUCON0.SPBDIV=4)
 * Changing any of these requires re-verification of CAN bit timing (CAN_TS_001)
 * and any peripheral that derives from fSPB. */
static const Mcu_ClockSettingConfigType Mcu_ClockSettings[] = {
    {
        .PllFreqHz     = 300000000u,   /* fPLL  = 300 MHz */
        .CanClockHz    =  80000000u,   /* fCAN  =  80 MHz */
        .PeriphClockHz =  75000000u,   /* fSPB  =  75 MHz */
    },
};

const Mcu_ConfigType Mcu_Config = {
    .ClockSettingConfig  = Mcu_ClockSettings,
    .ClockSettingCount   = (uint8)(sizeof(Mcu_ClockSettings) / sizeof(Mcu_ClockSettings[0])),
    .DefaultClockSetting = 0u,
};
