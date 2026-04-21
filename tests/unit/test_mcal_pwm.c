/**
 * @file test_mcal_pwm.c
 * @brief Unit tests for PWM MCAL (host-safe)
 */

#include "test_framework.h"
#include "Pwm.h"
#include "Pwm_Cfg.h"

static void test_Pwm_OutputState(void)
{
    Pwm_Init(&Pwm_Config);

    Pwm_SetDutyCycle(0u, 0u);
    TEST_ASSERT_EQ_UINT(PWM_LOW, Pwm_GetOutputState(0u));

    Pwm_SetDutyCycle(0u, 10000u);
    TEST_ASSERT_EQ_UINT(PWM_HIGH, Pwm_GetOutputState(0u));
}

int main(void)
{
    Test_Reset();

    (void)Test_Run("Pwm_GetOutputState reflects duty cycle", test_Pwm_OutputState);

    return Test_Summary();
}
