/**
 * @file Pwm.c
 * @brief PWM Driver - Implementation
 */

#include "Pwm.h"
#include "Pwm_Cfg.h"
#include "Pwm_Reg.h"
#include "Dio.h"
#include "Port.h"
#include "Board.h"

static boolean Pwm_Initialized = FALSE;
static const Pwm_ConfigType* Pwm_ConfigPtr = NULL_PTR;
static Pwm_DutyCycleType Pwm_DutyCache[1];
static Pwm_OutputStateType Pwm_OutputState[1];
static uint16 Pwm_Tick = 0u;

void Pwm_Init(const Pwm_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        return;
    }

    Pwm_ConfigPtr = ConfigPtr;
    if (ConfigPtr->ChannelCount > 0u) {
        Pwm_DutyCache[0] = ConfigPtr->Channels[0].Duty;
        Pwm_OutputState[0] = (Pwm_DutyCache[0] > 0u) ? PWM_HIGH : PWM_LOW;
    }
#if PWM_HW_ENABLE
    GTM->CLC = 0u;
    Port_SetPinMode((Port_PinType)((ConfigPtr->Channels[0].Port << 4u) | ConfigPtr->Channels[0].Pin), PORT_PIN_MODE_PWM);
#endif
    Pwm_Initialized = TRUE;
}

void Pwm_SetDutyCycle(Pwm_ChannelType Channel, Pwm_DutyCycleType DutyCycle)
{
    if (Pwm_Initialized == FALSE || Channel >= Pwm_ConfigPtr->ChannelCount) {
        return;
    }

    if (DutyCycle > 10000u) {
        DutyCycle = 10000u;
    }
    Pwm_DutyCache[Channel] = DutyCycle;
    Pwm_OutputState[Channel] = (DutyCycle > 0u) ? PWM_HIGH : PWM_LOW;
}

void Pwm_SetPeriodAndDuty(Pwm_ChannelType Channel, Pwm_PeriodType Period, Pwm_DutyCycleType DutyCycle)
{
    if (Pwm_Initialized == FALSE || Channel >= Pwm_ConfigPtr->ChannelCount) {
        return;
    }

    Pwm_ConfigPtr->Channels[Channel].Period = Period;
    if (DutyCycle > 10000u) {
        DutyCycle = 10000u;
    }
    Pwm_DutyCache[Channel] = DutyCycle;
    Pwm_OutputState[Channel] = (DutyCycle > 0u) ? PWM_HIGH : PWM_LOW;
}

Pwm_OutputStateType Pwm_GetOutputState(Pwm_ChannelType Channel)
{
    if (Pwm_Initialized == FALSE || Channel >= Pwm_ConfigPtr->ChannelCount) {
        return PWM_LOW;
    }

    return Pwm_OutputState[Channel];
}

void Pwm_MainFunction(void)
{
    if (Pwm_Initialized == FALSE) {
        return;
    }

    Pwm_Tick++;

    const Pwm_ChannelConfigType* ch = &Pwm_ConfigPtr->Channels[0];
    uint32 periodTicks = (ch->Period == 0u) ? 1u : ch->Period;
    uint32 onTicks = (periodTicks * Pwm_DutyCache[0]) / 10000u;
    uint32 phase = (uint32)(Pwm_Tick % periodTicks);

#if PWM_HW_ENABLE
    GTM->TOM0.CH[0].SR0 = periodTicks;
    GTM->TOM0.CH[0].SR1 = onTicks;
    GTM->TOM0.TGC0_GLB_CTRL = 1u;
    if (phase < onTicks && onTicks != 0u) {
        Pwm_OutputState[0] = PWM_HIGH;
    } else {
        Pwm_OutputState[0] = PWM_LOW;
    }
#else
    /* Software-emulated PWM — toggle a Dio pin via the MCAL Dio channel API.
     * The DIO_CHANNEL(port, pin) macro lives in mcal/TC3xx/Dio/Dio_Cfg.h;
     * unit_mcal_pwm must include mcal/TC3xx/Dio BEFORE src/Dio so that
     * this translation unit resolves "Dio.h" to the MCAL header rather
     * than the BSW 2-arg wrapper. */
    if (phase < onTicks) {
        Dio_WriteChannel(DIO_CHANNEL(BOARD_PWM_PORT, BOARD_PWM_PIN), DIO_LEVEL_LOW);
        Pwm_OutputState[0] = PWM_HIGH;
    } else {
        Dio_WriteChannel(DIO_CHANNEL(BOARD_PWM_PORT, BOARD_PWM_PIN), DIO_LEVEL_HIGH);
        Pwm_OutputState[0] = PWM_LOW;
    }
#endif
}
