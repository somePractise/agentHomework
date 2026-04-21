/**
 * @file Os.h
 * @brief AUTOSAR OS API (multicore)
 */

#ifndef OS_H
#define OS_H

#include "Std_Types.h"
#include "Os_Types.h"

#define OS_MODULE_ID 20u

/* API IDs */
#define OS_ACTIVATETASK_API_ID 0u
#define OS_TERMINATETASK_API_ID 1u
#define OS_CHAINTASK_API_ID 2u
#define OS_SCHEDULE_API_ID 3u
#define OS_GETTASKSTATE_API_ID 4u
#define OS_SETEVENT_API_ID 5u
#define OS_CLEAREVENT_API_ID 6u
#define OS_WAITEVENT_API_ID 7u
#define OS_GETEVENT_API_ID 8u
#define OS_GETRESOURCE_API_ID 9u
#define OS_RELEASERESOURCE_API_ID 10u
#define OS_SETRELALARM_API_ID 11u
#define OS_CANCELALARM_API_ID 12u
#define OS_GETALARM_API_ID 13u
#define OS_GETALARMBASE_API_ID 14u
#define OS_INCREMENTCOUNTER_API_ID 15u
#define OS_GETCOUNTERVALUE_API_ID 16u
#define OS_STARTSCHEDULETABLEREL_API_ID 17u
#define OS_STARTSCHEDULETABLEABS_API_ID 18u
#define OS_STOPSCHEDULETABLE_API_ID 19u
#define OS_NEXTSCHEDULETABLE_API_ID 20u
#define OS_GETSCHEDULETABLESTATUS_API_ID 21u
#define OS_ISRHANDLER_API_ID 22u
#define OS_SYNCSCHEDULETABLE_API_ID 23u
#define OS_SETSCHEDULETABLEASYNC_API_ID 24u
#define OS_TIMING_PROTECTION_API_ID 25u

void StartOS(void);
void ShutdownOS(StatusType Error);

StatusType ActivateTask(TaskType TaskID);
StatusType TerminateTask(void);
StatusType ChainTask(TaskType TaskID);
StatusType Schedule(void);
StatusType GetTaskState(TaskType TaskID, TaskStateType* State);

StatusType SetEvent(TaskType TaskID, EventMaskType Mask);
StatusType ClearEvent(EventMaskType Mask);
StatusType WaitEvent(EventMaskType Mask);
StatusType GetEvent(TaskType TaskID, EventMaskType* Event);

StatusType GetResource(ResourceType ResID);
StatusType ReleaseResource(ResourceType ResID);

StatusType SetRelAlarm(AlarmType AlarmID, TickType increment, TickType cycle);
StatusType CancelAlarm(AlarmType AlarmID);
StatusType GetAlarm(AlarmType AlarmID, TickType* Tick);
StatusType GetAlarmBase(AlarmType AlarmID, AlarmBaseType* Info);

StatusType IncrementCounter(CounterType CounterID);
StatusType GetCounterValue(CounterType CounterID, TickType* Value);

StatusType StartScheduleTableRel(ScheduleTableType ScheduleTableID, TickType Offset);
StatusType StartScheduleTableAbs(ScheduleTableType ScheduleTableID, TickType Start);
StatusType StopScheduleTable(ScheduleTableType ScheduleTableID);
StatusType NextScheduleTable(ScheduleTableType ScheduleTableID_From, ScheduleTableType ScheduleTableID_To);
StatusType GetScheduleTableStatus(ScheduleTableType ScheduleTableID, ScheduleTableStatusType* Status);
StatusType SyncScheduleTable(ScheduleTableType ScheduleTableID, TickType Value);
StatusType SetScheduleTableAsync(ScheduleTableType ScheduleTableID);

void Os_IsrHandler(IsrType IsrId);

/* Internal multicore scheduler */
void Os_StartSystem(void);

#endif /* OS_H */
