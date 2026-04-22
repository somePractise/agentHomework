/**
 * @file mcal_hal.c
 * @brief Host-safe MCAL register stubs for unit tests
 *
 * Provides the backing storage that the remaining TC3xx *_Reg.h headers
 * rebind `*_BASE_ADDRESS` onto in MCAL_HOST_TEST mode (Port, Adc, Pwm),
 * plus a stable CAN clock value for tests that reach Mcu_GetCanClockFrequency
 * through the host path. Can/Mcu register shims are no longer present — the
 * legacy skeleton was removed in Phase 4a and the iLLD adapter took its place.
 */

#include "Std_Types.h"

#include "Port_Reg.h"
#include "Adc_Reg.h"
#include "Pwm_Reg.h"

#ifdef MCAL_HOST_TEST
volatile Port_Type Port_HalPorts[PORT_MAX_PORTS];
volatile Vadc_Type Vadc_Hal;
volatile Gtm_Type Gtm_Hal;

uint32 Mcu_GetCanClockFrequency(uint8 ControllerId)
{
	(void)ControllerId;
	/* Provide a stable non-zero CAN clock for host tests. */
	return 80000000u;
}
#endif
