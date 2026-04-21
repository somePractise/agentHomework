/**
 * @file Pwm_Reg.h
 * @brief PWM Register Definitions (placeholder)
 */

#ifndef PWM_REG_H
#define PWM_REG_H

#include "Std_Types.h"

#define GTM_BASE_ADDRESS 0xF0100000UL

typedef struct {
    uint32 SR0;
    uint32 SR1;
    uint32 RESERVED[14];
} Gtm_TomChannelType;

typedef struct {
    uint32 TGC0_GLB_CTRL;
    uint32 RESERVED0[3];
    Gtm_TomChannelType CH[16];
} Gtm_TomType;

typedef struct {
    uint32 CLC;
    uint32 RESERVED0[63];
    Gtm_TomType TOM0;
} Gtm_Type;

#ifdef MCAL_HOST_TEST
extern volatile Gtm_Type Gtm_Hal;
#undef GTM_BASE_ADDRESS
#define GTM_BASE_ADDRESS ((uintptr_t)&Gtm_Hal)
#endif

#define GTM ((volatile Gtm_Type*)GTM_BASE_ADDRESS)

#endif /* PWM_REG_H */
