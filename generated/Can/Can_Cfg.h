/**
 * @file Can_Cfg.h
 * @brief CAN Driver - Configuration Header
 * @details Generated from ARXML. R24-11: uses Can_Arch.h types (nested
 *          Can_BitTimingType for Nominal + Data) rather than the pre-R24-11
 *          flat Can_ControllerConfigType from the legacy mcal/TC3xx/Can/Can.h.
 */

#ifndef CAN_CFG_H
#define CAN_CFG_H

#include "Std_Types.h"
/* R24-11: Can_ConfigType + Can_ControllerConfigType come from the MCAL seam.
 * Do NOT switch this back to "Can.h": that header defines a flat
 * Can_ControllerConfigType that is bit-incompatible with Can_Arch.h, and
 * pulling both into the same TU triggers a hard redefinition error. */
#include "Can_Arch.h"

/* CAN_VENDOR_ID is defined in Can_Arch.h (R24-11 MCAL seam). Redefining it
 * here would produce a duplicate-macro warning on strict build settings. */
#define CAN_MAX_CONTROLLERS     1u
#define CAN_MAX_MO_PER_CONTROLLER 32u
#define CAN_MAX_HW_HANDLES      64u

#define CAN_DEFAULT_BAUDRATE     500000u
#define CAN_DEFAULT_SAMPLE_POINT 875u
#define CAN_DEFAULT_DATA_BAUDRATE 2000000u
#define CAN_DEFAULT_DATA_SAMPLE_POINT 800u

#define CAN_CONTROLLER_0_ID      0u
#define CAN_CONTROLLER_0_BAUDRATE CAN_DEFAULT_BAUDRATE

extern const Can_ConfigType Can_Config;

#endif /* CAN_CFG_H */
