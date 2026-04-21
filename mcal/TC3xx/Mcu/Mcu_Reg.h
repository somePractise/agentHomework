/**
 * @file Mcu_Reg.h
 * @brief Microcontroller Driver - Register Definitions
 * @details TC3xx SCU (System Control Unit) register definitions
 * @target TC3xx (TC397, TC387, etc.)
 */

#ifndef MCU_REG_H
#define MCU_REG_H

#include "Std_Types.h"

/* SCU Base Address (TC397 example) */
#define SCU_BASE_ADDRESS        0xF0036000UL

/* Register Type Definitions (must be defined before structs) */

/* RSTSTAT (Reset Status Register) */
typedef union {
    uint32 U;
    struct {
        uint32 PORST:1;      /* Power-On Reset */
        uint32 ESR0:1;       /* External Reset 0 */
        uint32 SWRST:1;      /* Software Reset */
        uint32 reserved:29;
    } B;
} Scu_RSTSTATType;

/* SWRSTCON (Software Reset Control Register) */
typedef union {
    uint32 U;
    struct {
        uint32 SWRSTREQ:1;   /* Software Reset Request */
        uint32 reserved:31;
    } B;
} Scu_SWRSTCONType;

/* OSCCON (Oscillator Control Register) */
typedef union {
    uint32 U;
    struct {
        uint32 OSCVAL:8;     /* Oscillator Value */
        uint32 reserved:24;
    } B;
} Scu_OSCCONType;

/* PLLCON0 (PLL Configuration Register 0) */
typedef union {
    uint32 U;
    struct {
        uint32 VCOBYP:1;     /* VCO Bypass */
        uint32 MODEN:1;      /* Modulation Enable */
        uint32 reserved:30;
    } B;
} Scu_PLLCON0Type;

/* PLLCON1 (PLL Configuration Register 1) */
typedef union {
    uint32 U;
    struct {
        uint32 DIV:6;        /* Divider */
        uint32 NDIV:7;       /* N Divider */
        uint32 reserved:19;
    } B;
} Scu_PLLCON1Type;

/* PMCSR (Power Management Control and Status Register) */
typedef union {
    uint32 U;
    struct {
        uint32 SLEEP:1;      /* Sleep Mode */
        uint32 STOP:1;       /* Stop Mode */
        uint32 reserved:30;
    } B;
} Scu_PMCSRType;

/* SCU Register Structure */
typedef struct {
    uint32 reserved0[1];
    Scu_RSTSTATType RSTSTAT;     /* Reset Status Register */
    uint32 reserved1[1];
    Scu_SWRSTCONType SWRSTCON;    /* Software Reset Control Register */
    uint32 reserved2[2];
    Scu_OSCCONType OSCCON;      /* Oscillator Control Register */
    uint32 reserved3[3];
    Scu_PLLCON0Type PLLCON0;     /* PLL Configuration Register 0 */
    Scu_PLLCON1Type PLLCON1;     /* PLL Configuration Register 1 */
    Scu_PMCSRType PMCSR;       /* Power Management Control and Status Register */
} Scu_Type;

#ifdef MCAL_HOST_TEST
extern volatile Scu_Type Scu_Hal;
#undef SCU_BASE_ADDRESS
#define SCU_BASE_ADDRESS ((uintptr_t)&Scu_Hal)
#endif

/* Reset Status Masks */
#define SCU_RSTSTAT_PORST_MASK      0x00000001UL
#define SCU_RSTSTAT_ESR0_MASK       0x00000002UL
#define SCU_RSTSTAT_SWRST_MASK      0x00000004UL

#endif /* MCU_REG_H */
