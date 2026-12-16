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

static void test_Port_GetVersionInfo_before_init(void)
{
    /* TC-PORT-VERSION-001 */
    Std_VersionInfoType vi;

    /* Pre-fill with sentinels distinct from expected constants */
    vi.vendorID = (uint16)(PORT_VENDOR_ID + 1u);
    vi.moduleID = (uint16)(PORT_MODULE_ID + 1u);
    vi.sw_major_version = (uint8)(PORT_SW_MAJOR_VERSION + 1u);
    vi.sw_minor_version = (uint8)(PORT_SW_MINOR_VERSION + 1u);
    vi.sw_patch_version = (uint8)(PORT_SW_PATCH_VERSION + 1u);

    Port_GetVersionInfo(&vi);

    /* PORT_VENDOR_ID is defined in Port_Cfg.h; remaining constants are in Port.h */
    TEST_ASSERT_EQUAL_UINT16(PORT_VENDOR_ID, vi.vendorID);
    TEST_ASSERT_EQUAL_UINT16(PORT_MODULE_ID, vi.moduleID);
    TEST_ASSERT_EQUAL_UINT8(PORT_SW_MAJOR_VERSION, vi.sw_major_version);
    TEST_ASSERT_EQUAL_UINT8(PORT_SW_MINOR_VERSION, vi.sw_minor_version);
    TEST_ASSERT_EQUAL_UINT8(PORT_SW_PATCH_VERSION, vi.sw_patch_version);
}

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

    (void)Test_Run("Port_GetVersionInfo works without Port_Init", test_Port_GetVersionInfo_before_init);
    (void)Test_Run("Port_SetPinDirection toggles OMR bits", test_Port_SetPinDirection);

    return Test_Summary();
}
