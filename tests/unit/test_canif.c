#include "test_framework.h"
#include "CanIf.h"
#include "CanIf_Cfg.h"
#include "Can_Stub.h"
#include "CanTrcv_Stub.h"
#include "Det_Stub.h"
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

static void test_CanIf_TransmitOnlineRejectsZeroLengthDemoStatus(void)
{
    uint8 data[1] = {0u};
    PduInfoType pduInfo = { .SduDataPtr = data, .SduLength = 0u, .MetaDataPtr = NULL_PTR };
    Std_ReturnType ret;
    uint32 detCount;
    uint8 writeCalled;
    const char* retName;

    CanIf_Init(&CanIf_Config);
    TEST_ASSERT_EQ_UINT(E_OK, CanIf_SetControllerMode(CANIF_CONTROLLER_ID_0, CANIF_CS_STARTED));
    TEST_ASSERT_EQ_UINT(E_OK, CanIf_SetPduMode(CANIF_CONTROLLER_ID_0, CANIF_ONLINE));
    DetStub_Reset();
    CanStub_Reset();

    ret = CanIf_Transmit(CANIF_PDU_ID_DemoStatus, &pduInfo);
    detCount = DetStub_GetErrorCount();
    writeCalled = CanStub_WriteCalled();
    retName = (ret == E_OK) ? "E_OK" : ((ret == E_NOT_OK) ? "E_NOT_OK" : "unexpected");

    /* Record all three observations before the first assertion can return. */
    printf("  DemoStatus zero-length: return=%s (%u), DET count=%lu, Can_Write called=%u\n",
           retName, (unsigned int)ret, (unsigned long)detCount, (unsigned int)writeCalled);
    if (detCount != 0u) {
        printf("  DET: module=%u, API=%u, error=%u\n",
               (unsigned int)DetStub_GetLastModuleId(), (unsigned int)DetStub_GetLastApiId(),
               (unsigned int)DetStub_GetLastErrorId());
    }

    TEST_ASSERT_EQ_UINT(E_NOT_OK, ret);
    TEST_ASSERT_EQ_UINT(1u, detCount);
    TEST_ASSERT_EQ_UINT(CANIF_MODULE_ID, DetStub_GetLastModuleId());
    TEST_ASSERT_EQ_UINT(CANIF_TRANSMIT_API_ID, DetStub_GetLastApiId());
    TEST_ASSERT_EQ_UINT(CANIF_E_PARAM_LENGTH, DetStub_GetLastErrorId());
    TEST_ASSERT_EQ_UINT(0u, writeCalled);
}

static void test_CanIf_TransmitOnlineAllowsZeroLengthNmTx(void)
{
    uint8 data[1] = {0u};
    PduInfoType pduInfo = { .SduDataPtr = data, .SduLength = 0u, .MetaDataPtr = NULL_PTR };

    CanIf_Init(&CanIf_Config);
    TEST_ASSERT_EQ_UINT(E_OK, CanIf_SetControllerMode(CANIF_CONTROLLER_ID_0, CANIF_CS_STARTED));
    TEST_ASSERT_EQ_UINT(E_OK, CanIf_SetPduMode(CANIF_CONTROLLER_ID_0, CANIF_ONLINE));
    DetStub_Reset();
    CanStub_Reset();

    TEST_ASSERT_EQ_UINT(E_OK, CanIf_Transmit(CANIF_PDU_ID_NmTx, &pduInfo));
    TEST_ASSERT_EQ_UINT(1u, CanStub_WriteCalled());
    TEST_ASSERT_EQ_UINT(0u, CanStub_LastLength());
    TEST_ASSERT_EQ_UINT(0u, DetStub_GetErrorCount());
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
    (void)Test_Run("CanIf rejects zero-length DemoStatus when online", test_CanIf_TransmitOnlineRejectsZeroLengthDemoStatus);
    (void)Test_Run("CanIf allows zero-length NmTx when online", test_CanIf_TransmitOnlineAllowsZeroLengthNmTx);
    (void)Test_Run("CanIf dynamic Tx ID", test_CanIf_DynamicTxIdOverrides);
    (void)Test_Run("CanIf Rx offline blocks", test_CanIf_RxIndicationOfflineNoRoute);
    (void)Test_Run("CanIf Rx online routes", test_CanIf_RxIndicationOnlineRoutes);
    (void)Test_Run("CanIf transceiver mode/wakeup", test_CanIf_TransceiverModeAndWakeup);

    return Test_Summary();
}
