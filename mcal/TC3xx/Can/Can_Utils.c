/**
 * @file Can_Utils.c
 * @brief CAN Driver - Utility Functions
 * @details Helper functions for CAN driver
 */

#include "Can_Utils.h"

/**
 * @brief Get controller ID from hardware transmit handle
 * @param Hth Hardware transmit handle
 * @return Controller identifier
 */
uint8 Can_GetControllerFromHth(Can_HwHandleType Hth)
{
    /* HTH encoding: [Controller:4][MO:4] */
    return (Hth >> 4u) & 0x0Fu;
}

/**
 * @brief Get message object index from hardware transmit handle
 * @param Hth Hardware transmit handle
 * @return Message object index
 */
uint8 Can_GetMoIndexFromHth(Can_HwHandleType Hth)
{
    /* HTH encoding: [Controller:4][MO:4] */
    return Hth & 0x0Fu;
}

