#include "Mcu_Cfg.h"
#include "Mcu_Arch.h"

/* R24-11 Mcu_ClockSettingConfigType. The ARXML feeds individual clock
 * frequencies by SOURCE tag (FPLL/FCAN/FSPB); those are grouped here into
 * one ClockSetting consumed by Mcu_InitClock + Mcu_DistributePllClock.
 * Values match the iLLD adapter clock plan for TC377. */
static const Mcu_ClockSettingConfigType Mcu_ClockSettings[] = {
    {
        .PllFreqHz     = 300000000u,
        .CanClockHz    = 80000000u,
        .PeriphClockHz = 75000000u,
    },
};

const Mcu_ConfigType Mcu_Config = {
    .ClockSettingConfig  = Mcu_ClockSettings,
    .ClockSettingCount   = (uint8)(sizeof(Mcu_ClockSettings) / sizeof(Mcu_ClockSettings[0])),
    .DefaultClockSetting = 0u,
};
