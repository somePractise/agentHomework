/**
 * @file Can_Reg.h
 * @brief CAN Driver - Register Definitions
 * @details TC3xx CAN controller register definitions
 * @target TC3xx (TC397, TC387, etc.)
 */

#ifndef CAN_REG_H
#define CAN_REG_H

#include "Std_Types.h"
#include <stdint.h>
#include <stddef.h>

/* CAN Base Addresses (TC397 example) */
#define CAN0_BASE_ADDRESS       0xF0000000UL
#define CAN1_BASE_ADDRESS       0xF0001000UL

/* Register Type Definitions (must be defined before structs) */

/* NCR (Node Control Register) */
typedef union {
    uint32 U;
    struct {
        uint32 INIT:1;      /* Initialization */
        uint32 CCE:1;       /* Configuration Change Enable */
        uint32 CALM:1;       /* Calibration Mode */
        uint32 SUSEN:1;      /* Suspend Enable */
        uint32 reserved:28;
    } B;
} Can_NCRType;

/* NSR (Node Status Register) */
typedef union {
    uint32 U;
    struct {
        uint32 LEC:3;       /* Last Error Code */
        uint32 TXOK:1;      /* Transmit OK */
        uint32 RXOK:1;      /* Receive OK */
        uint32 ALERT:1;     /* Alert */
        uint32 EWRN:1;      /* Error Warning */
        uint32 BOFF:1;      /* Bus-Off */
        uint32 INIT:1;      /* Initialization */
        uint32 WUPD:1;      /* Wake-up Pending */
        uint32 reserved:21;
    } B;
} Can_NSRType;

/* NBTR (Node Bit Timing Register) */
typedef union {
    uint32 U;
    struct {
        uint32 BRP:10;      /* Baud Rate Prescaler */
        uint32 reserved1:6;
        uint32 SJW:2;       /* Synchronization Jump Width */
        uint32 reserved2:2;
        uint32 TSEG1:4;     /* Time Segment 1 */
        uint32 TSEG2:3;     /* Time Segment 2 */
        uint32 reserved3:5;
    } B;
} Can_NBTRType;

/* NFCR (Node Fast Bit Timing Register) - simplified mapping */
typedef union {
    uint32 U;
    struct {
        uint32 FBRP:10;     /* Fast Baud Rate Prescaler */
        uint32 reserved1:6;
        uint32 FSJW:2;      /* Fast Synchronization Jump Width */
        uint32 reserved2:2;
        uint32 FTSEG1:4;    /* Fast Time Segment 1 */
        uint32 FTSEG2:3;    /* Fast Time Segment 2 */
        uint32 reserved3:5;
    } B;
} Can_NFCRType;

/* NIER (Node Interrupt Enable Register) */
typedef union {
    uint32 U;
    struct {
        uint32 RXI:1;       /* Receive Interrupt */
        uint32 TXI:1;       /* Transmit Interrupt */
        uint32 ALI:1;       /* Alert Interrupt */
        uint32 reserved:29;
    } B;
} Can_NIERType;

/* MOAR (Message Object Arbitration Register) */
typedef union {
    uint32 U;
    struct {
        uint32 ID:29;       /* Identifier */
        uint32 IDE:1;       /* Identifier Extension */
        uint32 MIDE:1;      /* Message ID Extension */
        uint32 reserved:1;
    } B;
} Can_MOARType;

/* MOSTAT (Message Object Status Register) */
typedef union {
    uint32 U;
    struct {
        uint32 NEWDAT:1;    /* New Data */
        uint32 MSGLST:1;    /* Message Lost */
        uint32 RXUPD:1;     /* Receive Update */
        uint32 TXRQ:1;      /* Transmit Request */
        uint32 TXEN0:1;     /* Transmit Enable 0 */
        uint32 TXEN1:1;     /* Transmit Enable 1 */
        uint32 RXPND:1;     /* Receive Pending */
        uint32 TXPND:1;     /* Transmit Pending */
        uint32 reserved:24;
    } B;
} Can_MOSTATType;

/* MOFCR (Message Object Function Control Register) */
typedef union {
    uint32 U;
    struct {
        uint32 DLC:4;       /* Data Length Code */
        uint32 reserved1:1;
        uint32 EDL:1;       /* FD format enable (simplified) */
        uint32 BRS:1;       /* Bit rate switch (simplified) */
        uint32 reserved:25;
    } B;
} Can_MOFCRType;

/* MODATAH (Message Object Data High Register) */
typedef union {
    uint32 U;
    uint8 B[4];
} Can_MODATAHType;

/* MODATAL (Message Object Data Low Register) */
typedef union {
    uint32 U;
    uint8 B[4];
} Can_MODATALType;

/* CAN Node Register Structure */
typedef struct {
    Can_NCRType NCR;      /* Node Control Register */
    Can_NSRType NSR;      /* Node Status Register */
    uint32 NPR;      /* Node Port Register */
    Can_NBTRType NBTR;    /* Node Bit Timing Register */
    uint32 ECR;     /* Error Counter Register */
    uint32 ESR;     /* Error Status Register */
    uint32 BTR;     /* Bit Timing Register */
    Can_NFCRType NFCR;     /* Fast Bit Timing Register */
    uint32 reserved[8];
    Can_NIERType NIER;    /* Node Interrupt Enable Register */
    uint32 NIPR;    /* Node Interrupt Pending Register */
} Can_NodeType;

/* CAN Message Object Structure */
typedef struct {
    Can_MOARType MOAR;    /* Message Object Arbitration Register */
    uint32 MOAMR;    /* Message Object Acceptance Mask Register */
    uint32 MOCTR;    /* Message Object Control Register */
    Can_MOSTATType MOSTAT;   /* Message Object Status Register */
    Can_MOFCRType MOFCR;    /* Message Object Function Control Register */
    Can_MODATAHType MODATAH;  /* Message Object Data High Register */
    Can_MODATALType MODATAL;  /* Message Object Data Low Register */
    uint32 MOIPND;   /* Message Object Interrupt Pending Register */
} Can_MoType;

/* Message Object Control bits (simplified) */
#define CAN_MOCTR_SET_TXRQ      (1u << 0)
#define CAN_MOCTR_SET_RXEN      (1u << 2)
#define CAN_MOCTR_SET_TXEN0     (1u << 3)
#define CAN_MOCTR_SET_TXEN1     (1u << 4)
#define CAN_MOCTR_CLR_NEWDAT    (1u << 17)

/* Interrupt Masks */
#define CAN_NSR_RXOK_MASK      0x00000010UL
#define CAN_NSR_TXOK_MASK      0x00000008UL
#define CAN_NSR_ALERT_MASK     0x00000020UL

/* Helper Macros */
#define Can_GetNodeBase(ControllerId) \
    ((volatile Can_NodeType*)((uintptr_t)(CAN0_BASE_ADDRESS + (ControllerId * 0x1000UL))))

#define Can_GetMoBase(ControllerId, MoIndex) \
    ((volatile Can_MoType*)((uintptr_t)(CAN0_BASE_ADDRESS + (ControllerId * 0x1000UL) + 0x100UL + (MoIndex * 0x20UL))))

#ifdef MCAL_HOST_TEST
#include "Can_Cfg.h"
extern volatile Can_NodeType Can_HalNodes[CAN_MAX_CONTROLLERS];
extern volatile Can_MoType Can_HalMos[CAN_MAX_CONTROLLERS][CAN_MAX_MO_PER_CONTROLLER];
#undef Can_GetNodeBase
#undef Can_GetMoBase
#define Can_GetNodeBase(ControllerId) \
    (((ControllerId) < CAN_MAX_CONTROLLERS) ? &Can_HalNodes[(ControllerId)] : NULL_PTR)
#define Can_GetMoBase(ControllerId, MoIndex) \
    ((((ControllerId) < CAN_MAX_CONTROLLERS) && ((MoIndex) < CAN_MAX_MO_PER_CONTROLLER)) ? \
        &Can_HalMos[(ControllerId)][(MoIndex)] : NULL_PTR)
#endif

/* NOTE: Can_BitTimingType, Can_HwHandleType, and the legacy Can_Get*FromHth
 * helpers used to live here. They were removed when the legacy Can.c
 * skeleton was deleted (Phase 4a). The R24-11 canonical definitions are in
 * mcal/include/Can_Arch.h; this header is only responsible for TC3xx CAN
 * register layouts consumed by the host-test HAL (tests/unit/hal/mcal_hal.c). */

#endif /* CAN_REG_H */
