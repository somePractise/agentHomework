/**
 * @file test_mcal_port.c
 * @brief Unit tests for Port MCAL (host-safe)
 */

#include "test_framework.h"
#include "Port.h"
#include "Port_Cfg.h"
#include "Port_Reg.h"

#ifdef MCAL_HOST_TEST
extern volatile Port_Type Port_HalPorts[PORT_MAX_PORTS];
#endif

static void test_Port_SetPinDirection(void)
{
    const Port_PinType pin = PORT_PIN_ID(33u, 6u);
    const uint8 portIndex = 33u;
    const uint8 pinMask = (uint8)(1u << 6u);

    Port_Init(&Port_Config);
    Port_HalPorts[portIndex].OMR.U = 0u;

    Port_SetPinDirection(pin, PORT_PIN_OUT);
    TEST_ASSERT_TRUE((Port_HalPorts[portIndex].OMR.B.PS & pinMask) != 0u);

    Port_HalPorts[portIndex].OMR.U = 0u;
    Port_SetPinDirection(pin, PORT_PIN_IN);
    TEST_ASSERT_TRUE((Port_HalPorts[portIndex].OMR.B.PR & pinMask) != 0u);
}

int main(void)
{
    Test_Reset();

    (void)Test_Run("Port_SetPinDirection toggles OMR bits", test_Port_SetPinDirection);

    return Test_Summary();
}
