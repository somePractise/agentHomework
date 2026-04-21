#include "test_framework.h"
#include "Can.h"
#include "Can_Cfg.h"
#include "Can_Sim.h"

static int tx_confirmed = 0;
static uint32 last_tx_handle = 0;

static void tx_confirmation_cb(PduIdType swPduHandle)
{
    tx_confirmed++;
    last_tx_handle = swPduHandle;
}

static int rx_indicated = 0;
static Can_HwType last_mailbox;

static void rx_indication_cb(Can_HwHandleType Hth, const Can_HwType* Mailbox)
{
    (void)Hth;
    rx_indicated++;
    last_mailbox = *Mailbox;
}

static int busoff_called = 0;
static void busoff_cb(uint8 ControllerId)
{
    (void)ControllerId;
    busoff_called++;
}

static void mode_ind_cb(uint8 ControllerId, Can_ControllerStateType Transition)
{
    (void)ControllerId; (void)Transition;
}

static void setup_can(void)
{
    tx_confirmed = 0; rx_indicated = 0; busoff_called = 0; last_tx_handle = 0;

    /* Initialize CAN driver with generated configuration */
    Can_Init(&Can_Config);
    Can_RegisterCallbacks(rx_indication_cb, tx_confirmation_cb, busoff_cb, mode_ind_cb);
    /* Bring controller 0 to started */
    (void)Can_SetControllerMode(0u, CAN_CS_STARTED);
}

static void test_tx_and_confirmation(void)
{
    setup_can();

    Can_PduType pdu;
    uint8 data[3] = {0x11, 0x22, 0x33};
    pdu.id = 0x123u;
    pdu.length = 3u;
    pdu.sdu = data;
    /* PduIdType is commonly 16-bit; keep the handle within range. */
    pdu.swPduHandle = (PduIdType)0xBABEu;

    /* Use HTH encoding controller 0, MO1 (TX) */
    Can_HwHandleType hth = (0u << 4u) | 1u;
    TEST_ASSERT_EQ_UINT(E_OK, Can_Write(hth, &pdu));

    /* Simulate completion */
    Can_Sim_CompleteTx(0u, 1u);

    TEST_ASSERT_EQ_UINT(1, tx_confirmed);
    TEST_ASSERT_EQ_UINT(0xBABEu, (uint32)last_tx_handle);
}

static void test_rx_and_indication(void)
{
    setup_can();

    uint8 data[8] = {0xAA,0xBB,0xCC,0xDD,0xEE,0xFF,0x00,0x11};
    Can_Sim_InjectRxFrame(0u, 0u, 0x321u, data, 8u);

    TEST_ASSERT_EQ_UINT(1, rx_indicated);
    TEST_ASSERT_EQ_UINT(0x321u, last_mailbox.CanId);
}

static void test_bus_off_and_recovery(void)
{
    setup_can();

    /* Simulate bus-off */
    Can_Sim_SetBusOff(0u);
    TEST_ASSERT_EQ_UINT(1, busoff_called);

    /* Controller reports bus-off via error state */
    Can_ErrorStateType err;
    TEST_ASSERT_EQ_UINT(E_OK, Can_GetControllerErrorState(0u, &err));
    TEST_ASSERT_EQ_UINT(CAN_ERRORSTATE_BUSOFF, err);

    /* Clear bus-off and verify recovery path (reset counters) */
    Can_Sim_ClearBusOff(0u);
    TEST_ASSERT_EQ_UINT(E_OK, Can_GetControllerErrorState(0u, &err));
    TEST_ASSERT_EQ_UINT(CAN_ERRORSTATE_ACTIVE, err);
}

static void test_wakeup_detection(void)
{
    setup_can();

    Can_Sim_TriggerWakeup(0u);
    TEST_ASSERT_TRUE(Can_CheckWakeup(0u));
}

int main(void)
{
    Test_Reset();

    (void)Test_Run("MCAL_CAN Tx and confirmation", test_tx_and_confirmation);
    (void)Test_Run("MCAL_CAN Rx and indication", test_rx_and_indication);
    (void)Test_Run("MCAL_CAN Bus-off and recovery", test_bus_off_and_recovery);
    (void)Test_Run("MCAL_CAN Wakeup detection", test_wakeup_detection);

    return Test_Summary();
}
