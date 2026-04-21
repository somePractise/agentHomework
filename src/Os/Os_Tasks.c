#include "Os_Tasks.h"
#include "EcuM.h"
#include "EcuM_Cfg.h"
#include "BswM.h"
#include "CanSM.h"
#include "Os.h"
#include "Rte.h"
#include "WdgM.h"
#include "WdgM_Cfg.h"
#include "Adc.h"
#include "Pwm.h"
#include "Nm.h"
#include "CanNm.h"
#include "CanTp.h"
#include "TpUpper.h"
#include "App.h"

static uint8 EcuM_InitializedOnce = 0u;
static uint8 WdgM_Ready = 0u;

#define OS_ALARM_COMTX 0u
#define OS_ALARM_COMRX 1u
#define OS_ALARM_NM    2u
#define OS_ALARM_CANNM 3u
#define OS_ALARM_CANTP 4u

#define OS_TICK_COM    5u
#define OS_TICK_NM     10u
#define OS_TICK_CANTP  5u

static void Os_ReportWdgCheckpoint(uint16 checkpointId)
{
    if (WdgM_Ready != 0u) {
        (void)WdgM_CheckpointReached(WDGM_SEID_Main, checkpointId);
    }
}

void Task_EcuM_Init(void)
{
    if (EcuM_InitializedOnce == 0u) {
        EcuM_Init(&EcuM_Config);
        EcuM_StartupOne();
        EcuM_StartupTwo();
        EcuM_StartupThree();
        EcuM_InitializedOnce = 1u;
        WdgM_Ready = 1u;
        App_Init();
        (void)SetRelAlarm(OS_ALARM_COMTX, OS_TICK_COM, OS_TICK_COM);
        (void)SetRelAlarm(OS_ALARM_COMRX, OS_TICK_COM, OS_TICK_COM);
        (void)SetRelAlarm(OS_ALARM_NM, OS_TICK_NM, OS_TICK_NM);
        (void)SetRelAlarm(OS_ALARM_CANNM, OS_TICK_NM, OS_TICK_NM);
        (void)SetRelAlarm(OS_ALARM_CANTP, OS_TICK_CANTP, OS_TICK_CANTP);
    }
}

void Task_BswM_Main(void)
{
    BswM_MainFunction();
    Os_ReportWdgCheckpoint(0u);
}

void Task_CanSM_Main(void)
{
    CanSM_MainFunction();
    Os_ReportWdgCheckpoint(1u);
}

void Task_ComTx_Main(void)
{
    Rte_MainFunctionTx();
    Os_ReportWdgCheckpoint(2u);
}

void Task_ComRx_Main(void)
{
    Rte_MainFunctionRx();
    Os_ReportWdgCheckpoint(3u);
}

void Task_Nm_Main(void)
{
    Nm_MainFunction();
    Os_ReportWdgCheckpoint(7u);
}

void Task_CanNm_Main(void)
{
    CanNm_MainFunction();
    Os_ReportWdgCheckpoint(8u);
}

void Task_CanTp_Main(void)
{
    CanTp_MainFunction();
    TpUpper_MainFunction();
    Os_ReportWdgCheckpoint(9u);
}

void Task_WdgM_Main(void)
{
    WdgM_MainFunction();
}

void Task_App_Main(void)
{
    App_MainFunction();
    Os_ReportWdgCheckpoint(4u);
}

void Task_Adc_Main(void)
{
    Adc_StartGroupConversion(0u);
    Os_ReportWdgCheckpoint(5u);
}

void Task_Pwm_Main(void)
{
    Pwm_MainFunction();
    Os_ReportWdgCheckpoint(6u);
}
