#include "App.h"
#include "Std_Types.h"
#include "EcuM.h"
#include "BswM.h"
#include "ComM.h"
#include "Dio.h"
#include "Adc.h"
#include "Pwm.h"
#include "Dma.h"
#include "Pwm_Cfg.h"
#include "Dma_Cfg.h"
#include "Board.h"
#include "Rte.h"
#include "TpUpper.h"

static uint16 g_adcResults[2];
static uint16 g_adcDmaBuffer[2];
static uint16 g_tick = 0u;
static uint32 g_adcNotifyCount = 0u;

void App_AdcGroup0Notification(Adc_GroupType Group)
{
    (void)Group;
    g_adcNotifyCount++;
}

void App_Init(void)
{
    Adc_EnableGroupNotification(0u);
    (void)ComM_RequestComMode(0u, COMM_FULL_COMMUNICATION);
    TpUpper_Init();
}

void App_MainFunction(void)
{
    uint8 flags = 0u;
    uint8 ledCommand = 0u;
    uint8 sleepReq = 0u;

    g_tick++;

    if ((g_tick % 500u) == 0u) {
        Dio_FlipChannel(DIO_CHANNEL_LED4);
    }

    if (Adc_ReadGroup(0u, g_adcResults) == E_OK) {
        (void)Dma_StartTransfer(DMA_CHANNEL_ADC0, g_adcResults, g_adcDmaBuffer, sizeof(g_adcResults));
    }

    (void)Rte_Write_TempC(g_adcDmaBuffer[0]);
    (void)Rte_Write_Vbatt(g_adcDmaBuffer[1]);
    (void)Rte_Write_Tick(g_tick);
    (void)Rte_Write_Flags(flags);

    (void)Rte_Read_LedCommand(&ledCommand);
    (void)Rte_Read_SleepReq(&sleepReq);

    if (ledCommand > 0u) {
        Pwm_SetDutyCycle(PWM_CHANNEL_LED, (Pwm_DutyCycleType)ledCommand * 100u);
    } else {
        Pwm_SetDutyCycle(PWM_CHANNEL_LED, (Pwm_DutyCycleType)((g_tick % 100u) * 100u));
    }

    if (Dio_ReadChannel(DIO_CHANNEL_BUTTON0) == DIO_LEVEL_LOW) {
        EcuM_RequestSHUTDOWN();
    }

    if (sleepReq != 0u) {
        EcuM_RequestSHUTDOWN();
    }
}
