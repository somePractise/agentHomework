/**
 * @file Mcu_Cfg.h
 * @brief Microcontroller Driver - Configuration Header
 * @details Generated from ARXML
 */

#ifndef MCU_CFG_H
#define MCU_CFG_H

#include "Std_Types.h"
/* R24-11: Mcu_ConfigType / Mcu_ClockSettingConfigType come from the MCAL seam
 * (Mcu_Arch.h), not the pre-R24-11 src/Mcu/Mcu.h. The generated Mcu_Cfg.c
 * initializer uses the nested {PllFreqHz, CanClockHz, PeriphClockHz} layout. */
#include "Mcu_Arch.h"

#define MCU_VENDOR_ID              0x01u
#define MCU_MAX_CLOCK_SETTINGS     1u

extern const Mcu_ConfigType Mcu_Config;

#endif /* MCU_CFG_H */
