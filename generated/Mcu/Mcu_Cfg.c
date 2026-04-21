#include "Mcu_Cfg.h"
#include "Mcu.h"

static const Mcu_ClockConfigType Mcu_ClockConfigs[] = {
    { MCU_CLOCK_FOSC, 20000000u },
    { MCU_CLOCK_FPLL, 200000000u },
    { MCU_CLOCK_FBACK, 100000000u },
};

const Mcu_ConfigType Mcu_Config = {
    Mcu_ClockConfigs,
    (uint8)(sizeof(Mcu_ClockConfigs) / sizeof(Mcu_ClockConfigs[0]))
};
