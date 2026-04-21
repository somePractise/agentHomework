/**
 * @file Os_Internal.h
 * @brief OS internal state
 */

#ifndef OS_INTERNAL_H
#define OS_INTERNAL_H

#include "Os_Cfg.h"

extern TaskStateType Os_TaskState[OS_TASK_COUNT];
extern uint8 Os_TaskActivations[OS_TASK_COUNT];
extern EventMaskType Os_TaskEvents[OS_TASK_COUNT];
extern EventMaskType Os_TaskWaitMask[OS_TASK_COUNT];
extern TaskType Os_CurrentTask[OS_NUM_CORES];
extern uint8 Os_CurrentPriority[OS_NUM_CORES];
extern uint8 Os_TaskPriority[OS_TASK_COUNT];
extern Os_CoreIdType Os_TaskCore[OS_TASK_COUNT];
extern Os_TaskKindType Os_TaskKind[OS_TASK_COUNT];
extern uint8 Os_TaskMaxActivations[OS_TASK_COUNT];
extern uint8 Os_TaskAutostart[OS_TASK_COUNT];
extern void (*Os_TaskEntry[OS_TASK_COUNT])(void);
extern uint8 Os_TaskResourceCount[OS_TASK_COUNT];
extern uint8 Os_TaskPriorityStack[OS_TASK_COUNT][OS_RESOURCE_COUNT];
extern ResourceType Os_TaskResourceStack[OS_TASK_COUNT][OS_RESOURCE_COUNT];

extern TickType Os_CounterValue[OS_COUNTER_COUNT];
extern TickType Os_AlarmRemaining[OS_ALARM_COUNT];
extern TickType Os_AlarmCycle[OS_ALARM_COUNT];
extern uint8 Os_AlarmActive[OS_ALARM_COUNT];

extern ScheduleTableStatusType Os_ScheduleTableStatus[OS_SCHEDULE_TABLE_COUNT];
extern TickType Os_ScheduleTableRemaining[OS_SCHEDULE_TABLE_COUNT];
extern uint8 Os_ScheduleTableIndex[OS_SCHEDULE_TABLE_COUNT];
extern ScheduleTableType Os_ScheduleTableNext[OS_SCHEDULE_TABLE_COUNT];
extern uint8 Os_ScheduleTableSyncEnabled[OS_SCHEDULE_TABLE_COUNT];

extern TaskType Os_ResourceOwner[OS_RESOURCE_COUNT];
extern uint8 Os_InIsr[OS_NUM_CORES];
extern IsrType Os_CurrentIsr[OS_NUM_CORES];
extern Os_IsrCategoryType Os_CurrentIsrCategory[OS_NUM_CORES];

extern TickType Os_TaskExecBudget[OS_TASK_COUNT];
extern TickType Os_TaskExecStart[OS_TASK_COUNT];
extern uint8 Os_TaskExecActive[OS_TASK_COUNT];
extern TickType Os_IsrExecBudget[OS_ISR_COUNT];
extern TickType Os_IsrExecStart[OS_ISR_COUNT];
extern uint8 Os_IsrExecActive[OS_ISR_COUNT];

void Os_InitRuntime(void);
void Os_ScheduleCore(Os_CoreIdType coreId);
void Os_ProcessCounters(void);

#endif /* OS_INTERNAL_H */
