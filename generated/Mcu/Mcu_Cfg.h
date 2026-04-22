/**
 * @file Mcu_Cfg.h
 * @brief Microcontroller Driver - Configuration Header
 * @details Generated from ARXML. R24-11: uses Mcu_Arch.h's nested
 *          Mcu_ClockSettingConfigType (PllFreqHz, CanClockHz, PeriphClockHz),
 *          not the pre-R24-11 flat Mcu_ClockConfigType (ClockSource, Freq).
 */

#ifndef MCU_CFG_H
#define MCU_CFG_H

#include "Std_Types.h"
/* R24-11: Mcu_ConfigType + Mcu_ClockSettingConfigType come from the MCAL seam.
 * Do NOT switch this back to "Mcu.h": that header defines a flat
 * Mcu_ClockConfigType which is bit-incompatible with the Arch.h layout. */
#include "Mcu_Arch.h"

/* MCU_VENDOR_ID is defined in Mcu_Arch.h (R24-11 MCAL seam). Redefining
 * it here would produce a duplicate-macro warning. */
#define MCU_MAX_CLOCK_SETTINGS     1u

extern const Mcu_ConfigType Mcu_Config;

#endif /* MCU_CFG_H */
