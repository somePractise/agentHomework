/**
 * @file Can_Cfg.h
 * @brief CAN Driver - Configuration Header
 * @details Generated from ARXML
 */

#ifndef CAN_CFG_H
#define CAN_CFG_H

#include "Std_Types.h"
/* R24-11: Can_ConfigType comes from the MCAL seam (Can_Arch.h), not the
 * pre-R24-11 Can.h. The generated Can_Cfg.c initializer uses the nested
 * Nominal/Data bit-timing layout from Can_Arch.h. */
#include "Can_Arch.h"

#define CAN_VENDOR_ID           0x01u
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
