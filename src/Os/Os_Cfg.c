#include "Os_Cfg.h"
#include "Os_Tasks.h"

static const Os_TaskConfigType Os_Core0_Tasks[] = {
    { 0u, OS_CORE0, 5u, OS_TASK_BASIC, 1u, 1u, 0u, 0u, Task_EcuM_Init },
    { 1u, OS_CORE0, 4u, OS_TASK_BASIC, 1u, 1u, 0u, 0u, Task_BswM_Main },
    { 2u, OS_CORE0, 3u, OS_TASK_BASIC, 1u, 1u, 0u, 0u, Task_WdgM_Main }
};

static const Os_TaskConfigType Os_Core1_Tasks[] = {
    { 3u, OS_CORE1, 4u, OS_TASK_BASIC, 1u, 1u, 0u, 0u, Task_CanSM_Main },
    { 4u, OS_CORE1, 3u, OS_TASK_BASIC, 1u, 1u, 0u, 0u, Task_ComTx_Main },
    { 5u, OS_CORE1, 3u, OS_TASK_BASIC, 1u, 1u, 0u, 0u, Task_ComRx_Main }
};

static const Os_TaskConfigType Os_Core2_Tasks[] = {
    { 6u, OS_CORE2, 3u, OS_TASK_BASIC, 1u, 1u, 0u, 0u, Task_Adc_Main },
    { 7u, OS_CORE2, 2u, OS_TASK_BASIC, 1u, 1u, 0u, 0u, Task_Pwm_Main },
    { 8u, OS_CORE2, 1u, OS_TASK_BASIC, 1u, 1u, 0u, 0u, Task_App_Main }
};

const Os_CoreConfigType Os_CoreConfigs[OS_NUM_CORES] = {
    { OS_CORE0, Os_Core0_Tasks, (uint8)(sizeof(Os_Core0_Tasks) / sizeof(Os_Core0_Tasks[0])) },
    { OS_CORE1, Os_Core1_Tasks, (uint8)(sizeof(Os_Core1_Tasks) / sizeof(Os_Core1_Tasks[0])) },
    { OS_CORE2, Os_Core2_Tasks, (uint8)(sizeof(Os_Core2_Tasks) / sizeof(Os_Core2_Tasks[0])) }
};

const Os_CounterConfigType Os_CounterConfigs[OS_COUNTER_COUNT] = {
    { 0u, { 0xFFFFFFFFu, 1u, 1u } }
};

const Os_AlarmConfigType Os_AlarmConfigs[OS_ALARM_COUNT] = {
    { 0u, 0u, 4u, 0u, 1u },
    { 1u, 0u, 5u, 0u, 1u }
};

const Os_ResourceConfigType Os_ResourceConfigs[OS_RESOURCE_COUNT] = {
    { 0u, 5u },
    { 1u, 4u }
};
