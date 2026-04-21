/**
 * @file Pwm.h
 * @brief PWM Driver - Header File
 */

#ifndef PWM_H
#define PWM_H

#include "Std_Types.h"

#define PWM_SW_MAJOR_VERSION   1u
#define PWM_SW_MINOR_VERSION   0u
#define PWM_SW_PATCH_VERSION   0u

#define PWM_MODULE_ID          124u

typedef uint8 Pwm_ChannelType;
typedef uint32 Pwm_PeriodType;
typedef uint16 Pwm_DutyCycleType;

typedef uint8 Pwm_OutputStateType;
#define PWM_LOW  0u
#define PWM_HIGH 1u

typedef struct {
    Pwm_ChannelType ChannelId;
    uint8 Port;
    uint8 Pin;
    Pwm_PeriodType Period;
    Pwm_DutyCycleType Duty;
} Pwm_ChannelConfigType;

typedef struct {
    Pwm_ChannelConfigType* Channels;
    uint8 ChannelCount;
} Pwm_ConfigType;

void Pwm_Init(const Pwm_ConfigType* ConfigPtr);
void Pwm_SetDutyCycle(Pwm_ChannelType Channel, Pwm_DutyCycleType DutyCycle);
void Pwm_SetPeriodAndDuty(Pwm_ChannelType Channel, Pwm_PeriodType Period, Pwm_DutyCycleType DutyCycle);
Pwm_OutputStateType Pwm_GetOutputState(Pwm_ChannelType Channel);
void Pwm_MainFunction(void);

#endif /* PWM_H */
