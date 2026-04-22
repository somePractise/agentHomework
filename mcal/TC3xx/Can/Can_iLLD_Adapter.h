/**
 * @file Can_iLLD_Adapter.h
 * @brief CAN MCAL iLLD adapter — public interface.
 *
 * Consumers include Can_Arch.h, not this file.
 * This header is included only by Can_iLLD_Adapter.c and the CMake target that
 * selects this backend.
 *
 * iLLD types (IfxCan_*) are not visible here. They are confined to the .c.
 */

#ifndef CAN_ILLD_ADAPTER_H
#define CAN_ILLD_ADAPTER_H

#include "Can_Arch.h"

/* Maximum controllers supported by this adapter (one MCMCAN module, 4 nodes) */
#define CAN_ILLD_MAX_CONTROLLERS    1u

/* Dedicated Tx buffers allocated per controller in the message RAM */
#define CAN_ILLD_TX_BUFFERS         4u

/* Rx FIFO 0 depth (elements) */
#define CAN_ILLD_RXF0_ELEMENTS      8u

/* Message RAM element sizes — 64-byte (CAN FD max) for all elements */
#define CAN_ILLD_RXESC_64B          0x07u   /* RXF0S: 64 data bytes */
#define CAN_ILLD_TXESC_64B          0x07u   /* TXESC: 64 data bytes */

#endif /* CAN_ILLD_ADAPTER_H */
