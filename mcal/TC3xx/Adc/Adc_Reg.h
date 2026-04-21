/**
 * @file Adc_Reg.h
 * @brief ADC Register Definitions (placeholder)
 */

#ifndef ADC_REG_H
#define ADC_REG_H

#include "Std_Types.h"

#define VADC_BASE_ADDRESS 0xF0020000UL

typedef struct {
    uint32 SR0;
    uint32 SR1;
    uint32 RESERVED[14];
} Vadc_ResultType;

typedef struct {
    uint32 QMR0;
    uint32 QINR0;
    uint32 QCTRL0;
    uint32 RESERVED0;
    uint32 VFR;
    uint32 RESERVED1[3];
    Vadc_ResultType RES[16];
} Vadc_GroupType;

typedef struct {
    uint32 CLC;
    uint32 RESERVED0[63];
    Vadc_GroupType G0;
} Vadc_Type;

#ifdef MCAL_HOST_TEST
extern volatile Vadc_Type Vadc_Hal;
#undef VADC_BASE_ADDRESS
#define VADC_BASE_ADDRESS ((uintptr_t)&Vadc_Hal)
#endif

#define VADC ((volatile Vadc_Type*)VADC_BASE_ADDRESS)

#endif /* ADC_REG_H */
