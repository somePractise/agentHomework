/**
 * @file mcal_hal.c
 * @brief Host-safe MCAL register stubs for unit tests
 */

#include "Std_Types.h"

#include "Port_Reg.h"
#include "Mcu_Reg.h"
#include "Adc_Reg.h"
#include "Pwm_Reg.h"
#include "Can_Reg.h"

#ifdef MCAL_HOST_TEST
volatile Port_Type Port_HalPorts[PORT_MAX_PORTS];
volatile Scu_Type Scu_Hal;
volatile Vadc_Type Vadc_Hal;
volatile Gtm_Type Gtm_Hal;
volatile Can_NodeType Can_HalNodes[CAN_MAX_CONTROLLERS];
volatile Can_MoType Can_HalMos[CAN_MAX_CONTROLLERS][CAN_MAX_MO_PER_CONTROLLER];

uint32 Mcu_GetCanClockFrequency(uint8 ControllerId)
{
	(void)ControllerId;
	/* Provide a stable non-zero CAN clock for host tests. */
	return 80000000u;
}
#endif
