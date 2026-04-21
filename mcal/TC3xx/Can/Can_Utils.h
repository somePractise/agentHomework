/**
 * @file Can_Utils.h
 * @brief CAN Driver - Utility Functions Header
 */

#ifndef CAN_UTILS_H
#define CAN_UTILS_H

#include "Can_Reg.h"
#include "Can_Cfg.h"

/* Forward declarations */
typedef uint8 Can_HwHandleType;

/**
 * @brief Get controller ID from hardware transmit handle
 * @param Hth Hardware transmit handle
 * @return Controller identifier
 */
uint8 Can_GetControllerFromHth(Can_HwHandleType Hth);

/**
 * @brief Get message object index from hardware transmit handle
 * @param Hth Hardware transmit handle
 * @return Message object index
 */
uint8 Can_GetMoIndexFromHth(Can_HwHandleType Hth);

#endif /* CAN_UTILS_H */

