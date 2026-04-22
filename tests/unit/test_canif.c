#include "test_framework.h"
#include "CanIf.h"
#include "CanIf_Cfg.h"
#include "Can_Stub.h"
#include "CanTrcv_Stub.h"
#include "PduR_Stub.h"

static void test_CanIf_PduModeBlocksTransmit(void)
{
    uint8 data[8] = {0u};
    PduInfoType pduInfo;
    Std_ReturnType ret;

    CanStub_Reset();
    CanIf_Init(&CanIf_Config);
    (void)CanIf_SetControllerMode(CANIF_CONTROLLER_ID_0, CANIF_CS_STARTED);
    (void)CanIf_SetPduMode(CANIF_CONTROLLER_ID_0, CANIF_OFFLINE);

    pduInfo.SduDataPtr = data;
    pduInfo.SduLength = 8u;
    pduInfo.MetaDataPtr = NULL_PTR;

    ret = CanIf_Transmit(CANIF_PDU_ID_DemoStatus, &pduInfo);
    TEST_ASSERT_EQ_UINT(E_NOT_OK, ret);
    TEST_ASSERT_EQ_UINT(0u, CanStub_WriteCalled());
}

static void test_CanIf_TransmitOnlineCallsCanWrite(void)
{
    uint8 data[2] = { 0xAAu, 0xBBu };
    PduInfoType pduInfo;
    Std_ReturnType ret;

    CanStub_Reset();
    CanIf_Init(&CanIf_Config);
    (void)CanIf_SetControllerMode(CANIF_CONTROLLER_ID_0, CANIF_CS_STARTED);
    (void)CanIf_SetPduMode(CANIF_CONTROLLER_ID_0, CANIF_ONLINE);

    pduInfo.SduDataPtr = data;
    pduInfo.SduLength = 2u;
    pduInfo.MetaDataPtr = NULL_PTR;

    ret = CanIf_Transmit(CANIF_PDU_ID_DemoStatus, &pduInfo);
    TEST_ASSERT_EQ_UINT(E_OK, ret);
    TEST_ASSERT_EQ_UINT(1u, CanStub_WriteCalled());
    TEST_ASSERT_EQ_UINT(0x100u, CanStub_LastId());
}

static void test_CanIf_DynamicTxIdOverrides(void)
{
    uint8 data[1] = { 0x10u };
    PduInfoType pduInfo;

    CanStub_Reset();
    CanIf_Init(&CanIf_Config);
    (void)CanIf_SetControllerMode(CANIF_CONTROLLER_ID_0, CANIF_CS_STARTED);
    (void)CanIf_SetPduMode(CANIF_CONTROLLER_ID_0, CANIF_ONLINE);
    CanIf_SetDynamicTxId(CANIF_PDU_ID_DemoStatus, 0x123u);

    pduInfo.SduDataPtr = data;
    pduInfo.SduLength = 1u;
    pduInfo.MetaDataPtr = NULL_PTR;

    (void)CanIf_Transmit(CANIF_PDU_ID_DemoStatus, &pduInfo);
    TEST_ASSERT_EQ_UINT(0x123u, CanStub_LastId());
}

static void test_CanIf_RxIndicationOfflineNoRoute(void)
{
    Can_HwType mailbox;
    PduInfoType pduInfo;
    uint8 data[2] = { 0x01u, 0x00u };

    PduRStub_Reset();
    CanIf_Init(&CanIf_Config);
    (void)CanIf_SetControllerMode(CANIF_CONTROLLER_ID_0, CANIF_CS_STARTED);
    (void)CanIf_SetPduMode(CANIF_CONTROLLER_ID_0, CANIF_OFFLINE);

    mailbox.CanId = 0x101u;
    mailbox.Hoh = 0u;
    mailbox.ControllerId = 0u;

    pduInfo.SduDataPtr = data;
    pduInfo.SduLength = 2u;
    pduInfo.MetaDataPtr = NULL_PTR;

    CanIf_RxIndication(&mailbox, &pduInfo);
    TEST_ASSERT_EQ_UINT(0u, PduRStub_RxCalled());
}

static void test_CanIf_RxIndicationOnlineRoutes(void)
{
    Can_HwType mailbox;
    PduInfoType pduInfo;
    uint8 data[2] = { 0x22u, 0x11u };

    PduRStub_Reset();
    CanIf_Init(&CanIf_Config);
    (void)CanIf_SetControllerMode(CANIF_CONTROLLER_ID_0, CANIF_CS_STARTED);
    (void)CanIf_SetPduMode(CANIF_CONTROLLER_ID_0, CANIF_ONLINE);

    mailbox.CanId = 0x101u;
    mailbox.Hoh = 0u;
    mailbox.ControllerId = 0u;

    pduInfo.SduDataPtr = data;
    pduInfo.SduLength = 2u;
    pduInfo.MetaDataPtr = NULL_PTR;

    CanIf_RxIndication(&mailbox, &pduInfo);
    TEST_ASSERT_EQ_UINT(1u, PduRStub_RxCalled());
    TEST_ASSERT_EQ_UINT(CANIF_PDU_ID_DemoCommand, PduRStub_LastPduId());
    TEST_ASSERT_EQ_UINT(2u, PduRStub_LastLength());
    TEST_ASSERT_MEM_EQ(data, PduRStub_LastData(), 2u);
}

static void test_CanIf_TransceiverModeAndWakeup(void)
{
    Std_ReturnType ret;
    CanTrcvStub_Reset();
    CanIf_Init(&CanIf_Config);

    ret = CanIf_SetTrcvMode(0u, CANTRCV_TRCVMODE_STANDBY);
    TEST_ASSERT_EQ_UINT(E_OK, ret);
    TEST_ASSERT_EQ_UINT(1u, CanTrcvStub_SetCalled());
    TEST_ASSERT_EQ_UINT(0u, CanTrcvStub_LastId());
    TEST_ASSERT_EQ_UINT(CANTRCV_TRCVMODE_STANDBY, CanTrcvStub_LastMode());

    CanTrcvStub_SetWakeupResult(E_OK);
    ret = CanIf_CheckWakeup(0u);
    TEST_ASSERT_EQ_UINT(E_OK, ret);
}

int main(void)
{
    Test_Reset();

    (void)Test_Run("CanIf transmit blocked when offline", test_CanIf_PduModeBlocksTransmit);
    (void)Test_Run("CanIf transmit online calls Can_Write", test_CanIf_TransmitOnlineCallsCanWrite);
    (void)Test_Run("CanIf dynamic Tx ID", test_CanIf_DynamicTxIdOverrides);
    (void)Test_Run("CanIf Rx offline blocks", test_CanIf_RxIndicationOfflineNoRoute);
    (void)Test_Run("CanIf Rx online routes", test_CanIf_RxIndicationOnlineRoutes);
    (void)Test_Run("CanIf transceiver mode/wakeup", test_CanIf_TransceiverModeAndWakeup);

    return Test_Summary();
}
