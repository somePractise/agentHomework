/**
 * @file Port_Reg.h
 * @brief Port Driver - Register Definitions
 * @details TC3xx Port register definitions
 * @target TC3xx (TC397, TC387, etc.)
 */

#ifndef PORT_REG_H
#define PORT_REG_H

#include "Std_Types.h"

/* Port Base Addresses (TC397 example) */
#define PORT0_BASE_ADDRESS      0xF003A000UL
#define PORT1_BASE_ADDRESS      0xF003A100UL
#define PORT2_BASE_ADDRESS      0xF003A200UL
#define PORT_PORT_SIZE          0x100UL
#define PORT_MAX_PORTS          40u

/* Register Type Definitions (must be defined before structs) */

/* IOCR (Input/Output Control Register) */
typedef union {
    uint32 U;
    struct {
        uint32 PC:3;        /* Port Control */
        uint32 reserved:29;
    } B;
} Port_IOCRType;

/* OMR (Output Modification Register) */
typedef union {
    uint32 U;
    struct {
        uint32 PS:16;       /* Port Set */
        uint32 PR:16;       /* Port Reset */
    } B;
} Port_OMRType;

/* Port Register Structure */
typedef struct {
    uint32 reserved0[2];
    Port_IOCRType IOCR[16];    /* Input/Output Control Register */
    uint32 reserved1[1];
    uint32 IN;          /* Port Input Register */
    uint32 reserved2[1];
    Port_OMRType OMR;         /* Output Modification Register */
    uint32 reserved3[1];
    Port_IOCRType IOCR0;       /* Input/Output Control Register 0 */
    Port_IOCRType IOCR4;       /* Input/Output Control Register 4 */
    Port_IOCRType IOCR8;       /* Input/Output Control Register 8 */
    Port_IOCRType IOCR12;      /* Input/Output Control Register 12 */
} Port_Type;

#ifdef MCAL_HOST_TEST
extern volatile Port_Type Port_HalPorts[PORT_MAX_PORTS];
#undef PORT0_BASE_ADDRESS
#undef PORT_PORT_SIZE
#define PORT0_BASE_ADDRESS ((uintptr_t)&Port_HalPorts[0])
#define PORT_PORT_SIZE ((uintptr_t)sizeof(Port_Type))
#endif

#endif /* PORT_REG_H */

