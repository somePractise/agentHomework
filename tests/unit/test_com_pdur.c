#include "test_framework.h"
#include "Com.h"
#include "Com_Cfg.h"
#include "PduR.h"
#include "PduR_Cfg.h"
#include "CanIf_Cfg.h"
#include "CanIf_Stub.h"
#include "Det_Stub.h"
#include <string.h>

static void test_ComSendSignal_RoutesToCanIf(void)
{
    uint16 temp = 0x1234u;

    CanIfStub_Reset();
    Com_Init(&Com_Config);
    PduR_Init(&PduR_Config);

    TEST_ASSERT_EQ_UINT(E_OK, Com_SendSignal(COM_SIGNAL_ID_TempC, &temp));
    Com_MainFunctionTx();
    TEST_ASSERT_TRUE(CanIfStub_WasCalled() != 0u);
    TEST_ASSERT_EQ_UINT(CANIF_PDU_ID_DemoStatus, CanIfStub_LastPduId());
    TEST_ASSERT_EQ_UINT(Com_Config.PduConfig[COM_PDU_ID_DemoStatus].Length, CanIfStub_LastLength());

    TEST_ASSERT_EQ_UINT(((uint8*)&temp)[0], CanIfStub_LastData()[0]);
    TEST_ASSERT_EQ_UINT(((uint8*)&temp)[1], CanIfStub_LastData()[1]);
}

static void test_ComRxIndication_UnpacksSignals(void)
{
    uint8 payload[2] = { 0x55u, 0x01u };
    PduInfoType pduInfo;
    uint8 led = 0u;
    uint8 sleepReq = 0u;

    Com_Init(&Com_Config);
    PduR_Init(&PduR_Config);

    pduInfo.SduDataPtr = payload;
    pduInfo.SduLength = 2u;
    pduInfo.MetaDataPtr = NULL_PTR;

    PduR_CanIfRxIndication(COM_PDU_ID_DemoCommand, &pduInfo);

    Com_ReceiveSignal(COM_SIGNAL_ID_LedCommand, &led);
    Com_ReceiveSignal(COM_SIGNAL_ID_SleepReq, &sleepReq);

    TEST_ASSERT_EQ_UINT(0x55u, led);
    TEST_ASSERT_EQ_UINT(0x01u, sleepReq);
}

static void test_ComSendSignal_NullPointer(void)
{
    Com_Init(&Com_Config);
    DetStub_Reset();
    TEST_ASSERT_EQ_UINT(E_NOT_OK, Com_SendSignal(COM_SIGNAL_ID_TempC, NULL_PTR));
    TEST_ASSERT_EQ_UINT(1u, DetStub_GetErrorCount());
    TEST_ASSERT_EQ_UINT(COM_MODULE_ID, DetStub_GetLastModuleId());
    TEST_ASSERT_EQ_UINT(COM_SEND_SIGNAL_API_ID, DetStub_GetLastApiId());
    TEST_ASSERT_EQ_UINT(COM_E_PARAM_POINTER, DetStub_GetLastErrorId());
}

static void test_PduR_Transmit_InvalidPduId(void)
{
    PduInfoType pduInfo;
    uint8 data[1] = { 0u };

    PduR_Init(&PduR_Config);
    pduInfo.SduDataPtr = data;
    pduInfo.SduLength = 1u;
    pduInfo.MetaDataPtr = NULL_PTR;

    TEST_ASSERT_EQ_UINT(E_NOT_OK, PduR_Transmit(99u, &pduInfo));
}

static void test_ComMainFunctionTx_Periodic(void)
{
    CanIfStub_Reset();
    Com_Init(&Com_Config);
    PduR_Init(&PduR_Config);

    for (uint8 i = 0u; i < 12u; i++) {
        Com_MainFunctionTx();
    }

    TEST_ASSERT_TRUE(CanIfStub_WasCalled() != 0u);
}

static void test_ComMainFunctionRx_Deadline(void)
{
    DetStub_Reset();
    Com_Init(&Com_Config);

    for (uint8 i = 0u; i < 60u; i++) {
        Com_MainFunctionRx();
    }

    TEST_ASSERT_TRUE(DetStub_GetErrorCount() > 0u);
    TEST_ASSERT_EQ_UINT(COM_MODULE_ID, DetStub_GetLastModuleId());
    TEST_ASSERT_EQ_UINT(COM_MAINFUNCTION_RX_API_ID, DetStub_GetLastApiId());
    TEST_ASSERT_EQ_UINT(COM_E_RX_TIMEOUT, DetStub_GetLastErrorId());
}

int main(void)
{
    Test_Reset();

    (void)Test_Run("Com_SendSignal routes to CanIf", test_ComSendSignal_RoutesToCanIf);
    (void)Test_Run("Com_RxIndication unpacks", test_ComRxIndication_UnpacksSignals);
    (void)Test_Run("Com_SendSignal null", test_ComSendSignal_NullPointer);
    (void)Test_Run("PduR invalid PDU", test_PduR_Transmit_InvalidPduId);
    (void)Test_Run("Com periodic Tx", test_ComMainFunctionTx_Periodic);
    (void)Test_Run("Com Rx deadline timeout", test_ComMainFunctionRx_Deadline);

    return Test_Summary();
}
