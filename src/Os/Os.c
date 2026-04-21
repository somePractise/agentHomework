#include "Os.h"
#include "Os_Internal.h"
#include "Det.h"
#include "Os_Spinlock.h"

#define OS_SPINLOCK_SCHED 0u
#define OS_SPINLOCK_EVENTS 1u
#define OS_SCHEDULETABLE_INVALID 0xFFFFu
#define OS_INVALID_TASK ((TaskType)0xFFFFu)
#define OS_INVALID_ISR ((IsrType)0xFFFFu)

TaskStateType Os_TaskState[OS_TASK_COUNT];
uint8 Os_TaskActivations[OS_TASK_COUNT];
EventMaskType Os_TaskEvents[OS_TASK_COUNT];
EventMaskType Os_TaskWaitMask[OS_TASK_COUNT];
TaskType Os_CurrentTask[OS_NUM_CORES];
uint8 Os_CurrentPriority[OS_NUM_CORES];
uint8 Os_TaskPriority[OS_TASK_COUNT];
Os_CoreIdType Os_TaskCore[OS_TASK_COUNT];
Os_TaskKindType Os_TaskKind[OS_TASK_COUNT];
uint8 Os_TaskMaxActivations[OS_TASK_COUNT];
uint8 Os_TaskAutostart[OS_TASK_COUNT];
void (*Os_TaskEntry[OS_TASK_COUNT])(void);
uint8 Os_TaskResourceCount[OS_TASK_COUNT];
uint8 Os_TaskPriorityStack[OS_TASK_COUNT][OS_RESOURCE_COUNT];
ResourceType Os_TaskResourceStack[OS_TASK_COUNT][OS_RESOURCE_COUNT];

TickType Os_CounterValue[OS_COUNTER_COUNT];
TickType Os_AlarmRemaining[OS_ALARM_COUNT];
TickType Os_AlarmCycle[OS_ALARM_COUNT];
uint8 Os_AlarmActive[OS_ALARM_COUNT];

ScheduleTableStatusType Os_ScheduleTableStatus[OS_SCHEDULE_TABLE_COUNT];
TickType Os_ScheduleTableRemaining[OS_SCHEDULE_TABLE_COUNT];
uint8 Os_ScheduleTableIndex[OS_SCHEDULE_TABLE_COUNT];
ScheduleTableType Os_ScheduleTableNext[OS_SCHEDULE_TABLE_COUNT];
uint8 Os_ScheduleTableSyncEnabled[OS_SCHEDULE_TABLE_COUNT];

TaskType Os_ResourceOwner[OS_RESOURCE_COUNT];
uint8 Os_InIsr[OS_NUM_CORES];
IsrType Os_CurrentIsr[OS_NUM_CORES];
Os_IsrCategoryType Os_CurrentIsrCategory[OS_NUM_CORES];

TickType Os_TaskExecBudget[OS_TASK_COUNT];
TickType Os_TaskExecStart[OS_TASK_COUNT];
uint8 Os_TaskExecActive[OS_TASK_COUNT];
TickType Os_IsrExecBudget[OS_ISR_COUNT];
TickType Os_IsrExecStart[OS_ISR_COUNT];
uint8 Os_IsrExecActive[OS_ISR_COUNT];

static StatusType Os_ScheduleInternal(Os_CoreIdType coreId);
static Os_CoreIdType Os_ExecutingCore = OS_CORE0;
static void Os_PreemptIfNeeded(Os_CoreIdType coreId, uint8 newPriority);
static StatusType Os_CheckCallLevel(uint8 apiId);
static void Os_ProcessScheduleTables(CounterType CounterId);
static void Os_TimingProtectionInit(void);
static void Os_TimingProtectionTaskStart(TaskType TaskID);
static void Os_TimingProtectionTaskStop(TaskType TaskID);
static void Os_TimingProtectionIsrStart(IsrType IsrId);
static void Os_TimingProtectionIsrStop(IsrType IsrId);
static void Os_TimingProtectionTick(void);

void StartOS(void)
{
    Os_StartSystem();
}

void ShutdownOS(StatusType Error)
{
    (void)Error;
    while (1) {
    }
}

void Os_InitRuntime(void)
{
    for (uint8 i = 0u; i < OS_TASK_COUNT; i++) {
        Os_TaskState[i] = OS_TASK_SUSPENDED;
        Os_TaskActivations[i] = 0u;
        Os_TaskEvents[i] = 0u;
        Os_TaskWaitMask[i] = 0u;
        Os_TaskPriority[i] = 0u;
        Os_TaskCore[i] = 0u;
        Os_TaskKind[i] = OS_TASK_BASIC;
        Os_TaskMaxActivations[i] = 1u;
        Os_TaskAutostart[i] = 0u;
        Os_TaskEntry[i] = NULL_PTR;
        Os_TaskResourceCount[i] = 0u;
        Os_TaskExecBudget[i] = 0u;
        Os_TaskExecStart[i] = 0u;
        Os_TaskExecActive[i] = 0u;
        for (uint8 r = 0u; r < OS_RESOURCE_COUNT; r++) {
            Os_TaskPriorityStack[i][r] = 0u;
            Os_TaskResourceStack[i][r] = (ResourceType)0xFFu;
        }
    }

    for (uint8 core = 0u; core < OS_NUM_CORES; core++) {
        Os_CurrentTask[core] = OS_INVALID_TASK;
        Os_CurrentPriority[core] = 0u;
    }

    for (uint8 i = 0u; i < OS_COUNTER_COUNT; i++) {
        Os_CounterValue[i] = 0u;
    }

    for (uint8 i = 0u; i < OS_ALARM_COUNT; i++) {
        Os_AlarmRemaining[i] = 0u;
        Os_AlarmCycle[i] = 0u;
        Os_AlarmActive[i] = 0u;
    }

    for (uint8 i = 0u; i < OS_ISR_COUNT; i++) {
        Os_IsrExecBudget[i] = 0u;
        Os_IsrExecStart[i] = 0u;
        Os_IsrExecActive[i] = 0u;
    }

    for (uint8 i = 0u; i < OS_RESOURCE_COUNT; i++) {
        Os_ResourceOwner[i] = OS_INVALID_TASK;
    }

    for (uint8 i = 0u; i < OS_SCHEDULE_TABLE_COUNT; i++) {
        Os_ScheduleTableStatus[i] = SCHEDULETABLE_STOPPED;
        Os_ScheduleTableRemaining[i] = 0u;
        Os_ScheduleTableIndex[i] = 0u;
        Os_ScheduleTableNext[i] = (ScheduleTableType)OS_SCHEDULETABLE_INVALID;
        Os_ScheduleTableSyncEnabled[i] = 0u;
    }

    for (uint8 core = 0u; core < OS_NUM_CORES; core++) {
        Os_InIsr[core] = 0u;
        Os_CurrentIsr[core] = OS_INVALID_ISR;
        Os_CurrentIsrCategory[core] = OS_ISR_CATEGORY_2;
    }

    Os_TimingProtectionInit();

    for (uint8 core = 0u; core < OS_NUM_CORES; core++) {
        const Os_CoreConfigType* cfg = &Os_CoreConfigs[core];
        for (uint8 i = 0u; i < cfg->TaskCount; i++) {
            const Os_TaskConfigType* task = &cfg->Tasks[i];
            if (task->TaskId < OS_TASK_COUNT) {
                Os_TaskPriority[task->TaskId] = task->Priority;
                Os_TaskCore[task->TaskId] = task->CoreId;
                Os_TaskKind[task->TaskId] = task->Kind;
                Os_TaskMaxActivations[task->TaskId] = task->MaxActivations;
                Os_TaskAutostart[task->TaskId] = task->Autostart;
                Os_TaskEntry[task->TaskId] = task->Entry;
                Os_TaskEvents[task->TaskId] = task->AutoStartEvents;
                Os_TaskWaitMask[task->TaskId] = 0u;
                Os_TaskExecBudget[task->TaskId] = task->ExecutionBudget;
            }
        }
    }

    for (uint8 table = 0u; table < OS_SCHEDULE_TABLE_COUNT; table++) {
        Os_ScheduleTableSyncEnabled[table] =
            (Os_ScheduleTableConfigs[table].SyncStrategy != OS_SCHEDTBL_SYNC_NONE) ? 1u : 0u;
    }

    for (uint8 isr = 0u; isr < OS_ISR_COUNT; isr++) {
        Os_IsrExecBudget[isr] = Os_IsrConfigs[isr].ExecutionBudget;
    }
}

void Os_StartSystem(void)
{
    Os_InitRuntime();

    for (uint8 task = 0u; task < OS_TASK_COUNT; task++) {
        if (Os_TaskAutostart[task] != 0u) {
            (void)ActivateTask(task);
        }
    }

    while (1) {
        Os_ProcessCounters();
        for (uint8 core = 0u; core < OS_NUM_CORES; core++) {
            (void)Os_ScheduleInternal(core);
        }
    }
}

static StatusType Os_ScheduleInternal(Os_CoreIdType coreId)
{
    Os_ScheduleCore(coreId);
    return E_OS_OK;
}

static void Os_PreemptIfNeeded(Os_CoreIdType coreId, uint8 newPriority)
{
    TaskType current = Os_CurrentTask[coreId];
    if (Os_InIsr[coreId] != 0u) {
        return;
    }
    if (current == OS_INVALID_TASK) {
        Os_ScheduleCore(coreId);
        return;
    }

    if (Os_TaskState[current] != OS_TASK_RUNNING) {
        Os_ScheduleCore(coreId);
        return;
    }

    if (Os_TaskResourceCount[current] != 0u) {
        return;
    }

    if (newPriority > Os_CurrentPriority[coreId]) {
        Os_TaskState[current] = OS_TASK_READY;
        Os_CurrentTask[coreId] = OS_INVALID_TASK;
        Os_CurrentPriority[coreId] = 0u;
        Os_ScheduleCore(coreId);
    }
}

static StatusType Os_CheckCallLevel(uint8 apiId)
{
    Os_CoreIdType core = Os_ExecutingCore;
    if (core >= OS_NUM_CORES) {
        core = OS_CORE0;
    }

    if (Os_InIsr[core] != 0u && Os_CurrentIsrCategory[core] == OS_ISR_CATEGORY_1) {
        Det_ReportError(OS_MODULE_ID, 0u, apiId, E_OS_CALLEVEL);
        return E_OS_CALLEVEL;
    }

    return E_OS_OK;
}

void Os_ScheduleCore(Os_CoreIdType coreId)
{
    TaskType selected = OS_INVALID_TASK;
    uint8 bestPrio = 0u;

    if (Os_InIsr[coreId] != 0u) {
        return;
    }

    for (uint8 task = 0u; task < OS_TASK_COUNT; task++) {
        if (Os_TaskCore[task] != coreId) {
            continue;
        }
        if (Os_TaskState[task] == OS_TASK_READY) {
            if (selected == OS_INVALID_TASK || Os_TaskPriority[task] > bestPrio) {
                selected = task;
                bestPrio = Os_TaskPriority[task];
            }
        }
    }

    if (selected != OS_INVALID_TASK) {
        Os_CurrentTask[coreId] = selected;
        Os_CurrentPriority[coreId] = bestPrio;
        Os_TaskState[selected] = OS_TASK_RUNNING;
        if (Os_TaskEntry[selected] != NULL_PTR) {
            Os_ExecutingCore = coreId;
            Os_TimingProtectionTaskStart(selected);
            Os_TaskEntry[selected]();
            Os_TimingProtectionTaskStop(selected);
        }
        if (Os_TaskState[selected] == OS_TASK_RUNNING) {
            (void)TerminateTask();
        }
    }
}

StatusType ActivateTask(TaskType TaskID)
{
    StatusType status = Os_CheckCallLevel(OS_ACTIVATETASK_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    Os_GetSpinlock(OS_SPINLOCK_SCHED);
    if (TaskID >= OS_TASK_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_ACTIVATETASK_API_ID, E_OS_ID);
        Os_ReleaseSpinlock(OS_SPINLOCK_SCHED);
        return E_OS_ID;
    }
    if (Os_TaskActivations[TaskID] >= Os_TaskMaxActivations[TaskID]) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_ACTIVATETASK_API_ID, E_OS_LIMIT);
        Os_ReleaseSpinlock(OS_SPINLOCK_SCHED);
        return E_OS_LIMIT;
    }

    Os_TaskActivations[TaskID]++;
    Os_TaskState[TaskID] = OS_TASK_READY;
    Os_ReleaseSpinlock(OS_SPINLOCK_SCHED);
    Os_PreemptIfNeeded(Os_TaskCore[TaskID], Os_TaskPriority[TaskID]);
    return E_OS_OK;
}

StatusType TerminateTask(void)
{
    StatusType status = Os_CheckCallLevel(OS_TERMINATETASK_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    Os_CoreIdType core = Os_ExecutingCore;
    TaskType task = Os_CurrentTask[core];

    Os_GetSpinlock(OS_SPINLOCK_SCHED);
    if (task != OS_INVALID_TASK && Os_TaskState[task] == OS_TASK_RUNNING) {
        if (Os_TaskActivations[task] > 1u) {
            Os_TaskActivations[task]--;
            Os_TaskState[task] = OS_TASK_READY;
        } else {
            Os_TaskActivations[task] = 0u;
            Os_TaskState[task] = OS_TASK_SUSPENDED;
        }
        Os_CurrentTask[core] = OS_INVALID_TASK;
        Os_CurrentPriority[core] = 0u;
        Os_ReleaseSpinlock(OS_SPINLOCK_SCHED);
        Os_ScheduleCore(core);
        return E_OS_OK;
    }
    Os_ReleaseSpinlock(OS_SPINLOCK_SCHED);

    Det_ReportError(OS_MODULE_ID, 0u, OS_TERMINATETASK_API_ID, E_OS_STATE);
    return E_OS_STATE;
}

StatusType ChainTask(TaskType TaskID)
{
    StatusType status = Os_CheckCallLevel(OS_CHAINTASK_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    status = TerminateTask();
    if (status != E_OS_OK) {
        return status;
    }
    return ActivateTask(TaskID);
}

StatusType Schedule(void)
{
    StatusType status = Os_CheckCallLevel(OS_SCHEDULE_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    Os_ScheduleCore(Os_ExecutingCore);
    return E_OS_OK;
}

StatusType GetTaskState(TaskType TaskID, TaskStateType* State)
{
    StatusType status = Os_CheckCallLevel(OS_GETTASKSTATE_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (TaskID >= OS_TASK_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETTASKSTATE_API_ID, E_OS_ID);
        return E_OS_ID;
    }
    if (State == NULL_PTR) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETTASKSTATE_API_ID, E_OS_VALUE);
        return E_OS_VALUE;
    }
    *State = Os_TaskState[TaskID];
    return E_OS_OK;
}

StatusType SetEvent(TaskType TaskID, EventMaskType Mask)
{
    StatusType status = Os_CheckCallLevel(OS_SETEVENT_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    Os_GetSpinlock(OS_SPINLOCK_EVENTS);
    if (TaskID >= OS_TASK_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_SETEVENT_API_ID, E_OS_ID);
        Os_ReleaseSpinlock(OS_SPINLOCK_EVENTS);
        return E_OS_ID;
    }
    if (Os_TaskKind[TaskID] != OS_TASK_EXTENDED) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_SETEVENT_API_ID, E_OS_ACCESS);
        Os_ReleaseSpinlock(OS_SPINLOCK_EVENTS);
        return E_OS_ACCESS;
    }
    Os_TaskEvents[TaskID] |= Mask;
    if (Os_TaskState[TaskID] == OS_TASK_WAITING) {
        if ((Os_TaskEvents[TaskID] & Os_TaskWaitMask[TaskID]) != 0u) {
            Os_TaskState[TaskID] = OS_TASK_READY;
            Os_TaskWaitMask[TaskID] = 0u;
            Os_ReleaseSpinlock(OS_SPINLOCK_EVENTS);
            Os_PreemptIfNeeded(Os_TaskCore[TaskID], Os_TaskPriority[TaskID]);
            return E_OS_OK;
        }
    }
    Os_ReleaseSpinlock(OS_SPINLOCK_EVENTS);
    return E_OS_OK;
}

StatusType ClearEvent(EventMaskType Mask)
{
    StatusType status = Os_CheckCallLevel(OS_CLEAREVENT_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    for (uint8 core = 0u; core < OS_NUM_CORES; core++) {
        TaskType task = Os_CurrentTask[core];
        if (task != OS_INVALID_TASK) {
            if (Os_TaskKind[task] != OS_TASK_EXTENDED) {
                Det_ReportError(OS_MODULE_ID, 0u, OS_CLEAREVENT_API_ID, E_OS_ACCESS);
                return E_OS_ACCESS;
            }
            Os_GetSpinlock(OS_SPINLOCK_EVENTS);
            Os_TaskEvents[task] &= ~Mask;
            Os_ReleaseSpinlock(OS_SPINLOCK_EVENTS);
            return E_OS_OK;
        }
    }
    Det_ReportError(OS_MODULE_ID, 0u, OS_CLEAREVENT_API_ID, E_OS_STATE);
    return E_OS_STATE;
}

StatusType WaitEvent(EventMaskType Mask)
{
    StatusType status = Os_CheckCallLevel(OS_WAITEVENT_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    for (uint8 core = 0u; core < OS_NUM_CORES; core++) {
        TaskType task = Os_CurrentTask[core];
        if (task != OS_INVALID_TASK) {
            if (Os_TaskKind[task] != OS_TASK_EXTENDED) {
                Det_ReportError(OS_MODULE_ID, 0u, OS_WAITEVENT_API_ID, E_OS_ACCESS);
                return E_OS_ACCESS;
            }
            Os_GetSpinlock(OS_SPINLOCK_EVENTS);
            if ((Os_TaskEvents[task] & Mask) == 0u) {
                Os_TaskWaitMask[task] = Mask;
                Os_TaskState[task] = OS_TASK_WAITING;
                Os_ExecutingCore = core;
                Os_ReleaseSpinlock(OS_SPINLOCK_EVENTS);
                Os_ScheduleCore(core);
                return E_OS_OK;
            }
            Os_ReleaseSpinlock(OS_SPINLOCK_EVENTS);
            return E_OS_OK;
        }
    }
    Det_ReportError(OS_MODULE_ID, 0u, OS_WAITEVENT_API_ID, E_OS_STATE);
    return E_OS_STATE;
}

StatusType GetEvent(TaskType TaskID, EventMaskType* Event)
{
    StatusType status = Os_CheckCallLevel(OS_GETEVENT_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (TaskID >= OS_TASK_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETEVENT_API_ID, E_OS_ID);
        return E_OS_ID;
    }
    if (Event == NULL_PTR) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETEVENT_API_ID, E_OS_VALUE);
        return E_OS_VALUE;
    }
    if (Os_TaskKind[TaskID] != OS_TASK_EXTENDED) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETEVENT_API_ID, E_OS_ACCESS);
        return E_OS_ACCESS;
    }
    *Event = Os_TaskEvents[TaskID];
    return E_OS_OK;
}

StatusType GetResource(ResourceType ResID)
{
    StatusType status = Os_CheckCallLevel(OS_GETRESOURCE_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (ResID >= OS_RESOURCE_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETRESOURCE_API_ID, E_OS_ID);
        return E_OS_ID;
    }
    if (Os_ResourceOwner[ResID] != OS_INVALID_TASK) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETRESOURCE_API_ID, E_OS_RESOURCE);
        return E_OS_RESOURCE;
    }

    for (uint8 core = 0u; core < OS_NUM_CORES; core++) {
        TaskType task = Os_CurrentTask[core];
        if (task != OS_INVALID_TASK) {
            if (Os_TaskResourceCount[task] >= OS_RESOURCE_COUNT) {
                Det_ReportError(OS_MODULE_ID, 0u, OS_GETRESOURCE_API_ID, E_OS_LIMIT);
                return E_OS_LIMIT;
            }
            Os_ResourceOwner[ResID] = task;
            uint8 depth = Os_TaskResourceCount[task];
            Os_TaskPriorityStack[task][depth] = Os_CurrentPriority[core];
            Os_TaskResourceStack[task][depth] = ResID;
            Os_TaskResourceCount[task] = (uint8)(depth + 1u);
            if (Os_ResourceConfigs[ResID].CeilingPriority > Os_CurrentPriority[core]) {
                Os_CurrentPriority[core] = Os_ResourceConfigs[ResID].CeilingPriority;
            }
            return E_OS_OK;
        }
    }

    return E_OS_STATE;
}

StatusType ReleaseResource(ResourceType ResID)
{
    StatusType status = Os_CheckCallLevel(OS_RELEASERESOURCE_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (ResID >= OS_RESOURCE_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_RELEASERESOURCE_API_ID, E_OS_ID);
        return E_OS_ID;
    }

    if (Os_ResourceOwner[ResID] == OS_INVALID_TASK) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_RELEASERESOURCE_API_ID, E_OS_RESOURCE);
        return E_OS_RESOURCE;
    }

    for (uint8 core = 0u; core < OS_NUM_CORES; core++) {
        TaskType task = Os_CurrentTask[core];
        if (task == Os_ResourceOwner[ResID]) {
            if (Os_TaskResourceCount[task] == 0u) {
                Det_ReportError(OS_MODULE_ID, 0u, OS_RELEASERESOURCE_API_ID, E_OS_RESOURCE);
                return E_OS_RESOURCE;
            }
            uint8 depth = (uint8)(Os_TaskResourceCount[task] - 1u);
            if (Os_TaskResourceStack[task][depth] != ResID) {
                Det_ReportError(OS_MODULE_ID, 0u, OS_RELEASERESOURCE_API_ID, E_OS_RESOURCE);
                return E_OS_RESOURCE;
            }
            Os_TaskResourceCount[task] = depth;
            Os_ResourceOwner[ResID] = OS_INVALID_TASK;
            Os_CurrentPriority[core] = Os_TaskPriorityStack[task][depth];
            Os_TaskResourceStack[task][depth] = (ResourceType)0xFFu;
            Os_ScheduleCore(core);
            return E_OS_OK;
        }
    }

    Det_ReportError(OS_MODULE_ID, 0u, OS_RELEASERESOURCE_API_ID, E_OS_RESOURCE);
    return E_OS_RESOURCE;
}

StatusType SetRelAlarm(AlarmType AlarmID, TickType increment, TickType cycle)
{
    StatusType status = Os_CheckCallLevel(OS_SETRELALARM_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (AlarmID >= OS_ALARM_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_SETRELALARM_API_ID, E_OS_ID);
        return E_OS_ID;
    }
    Os_AlarmRemaining[AlarmID] = increment;
    Os_AlarmCycle[AlarmID] = cycle;
    Os_AlarmActive[AlarmID] = 1u;
    return E_OS_OK;
}

StatusType CancelAlarm(AlarmType AlarmID)
{
    StatusType status = Os_CheckCallLevel(OS_CANCELALARM_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (AlarmID >= OS_ALARM_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_CANCELALARM_API_ID, E_OS_ID);
        return E_OS_ID;
    }
    Os_AlarmActive[AlarmID] = 0u;
    return E_OS_OK;
}

StatusType GetAlarm(AlarmType AlarmID, TickType* Tick)
{
    StatusType status = Os_CheckCallLevel(OS_GETALARM_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (AlarmID >= OS_ALARM_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETALARM_API_ID, E_OS_ID);
        return E_OS_ID;
    }
    if (Tick == NULL_PTR) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETALARM_API_ID, E_OS_VALUE);
        return E_OS_ID;
    }
    *Tick = Os_AlarmRemaining[AlarmID];
    return E_OS_OK;
}

StatusType GetAlarmBase(AlarmType AlarmID, AlarmBaseType* Info)
{
    StatusType status = Os_CheckCallLevel(OS_GETALARMBASE_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (AlarmID >= OS_ALARM_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETALARMBASE_API_ID, E_OS_ID);
        return E_OS_ID;
    }
    if (Info == NULL_PTR) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETALARMBASE_API_ID, E_OS_VALUE);
        return E_OS_ID;
    }
    *Info = Os_CounterConfigs[Os_AlarmConfigs[AlarmID].CounterId].Base;
    return E_OS_OK;
}

StatusType IncrementCounter(CounterType CounterID)
{
    StatusType status = Os_CheckCallLevel(OS_INCREMENTCOUNTER_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (CounterID >= OS_COUNTER_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_INCREMENTCOUNTER_API_ID, E_OS_ID);
        return E_OS_ID;
    }
    Os_CounterValue[CounterID]++;
    Os_TimingProtectionTick();
    for (uint8 alarm = 0u; alarm < OS_ALARM_COUNT; alarm++) {
        if (Os_AlarmActive[alarm] == 0u) {
            continue;
        }
        if (Os_AlarmConfigs[alarm].CounterId != CounterID) {
            continue;
        }
        if (Os_AlarmRemaining[alarm] > 0u) {
            Os_AlarmRemaining[alarm]--;
        }
        if (Os_AlarmRemaining[alarm] == 0u) {
            const Os_AlarmConfigType* cfg = &Os_AlarmConfigs[alarm];
            if (cfg->ActivateTask != 0u) {
                (void)ActivateTask(cfg->TaskId);
            } else {
                (void)SetEvent(cfg->TaskId, cfg->EventMask);
            }
            if (Os_AlarmCycle[alarm] > 0u) {
                Os_AlarmRemaining[alarm] = Os_AlarmCycle[alarm];
            } else {
                Os_AlarmActive[alarm] = 0u;
            }
        }
    }
    Os_ProcessScheduleTables(CounterID);
    return E_OS_OK;
}

StatusType GetCounterValue(CounterType CounterID, TickType* Value)
{
    StatusType status = Os_CheckCallLevel(OS_GETCOUNTERVALUE_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (CounterID >= OS_COUNTER_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETCOUNTERVALUE_API_ID, E_OS_ID);
        return E_OS_ID;
    }
    if (Value == NULL_PTR) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETCOUNTERVALUE_API_ID, E_OS_VALUE);
        return E_OS_ID;
    }
    *Value = Os_CounterValue[CounterID];
    return E_OS_OK;
}

void Os_ProcessCounters(void)
{
    for (uint8 counter = 0u; counter < OS_COUNTER_COUNT; counter++) {
        (void)IncrementCounter(counter);
    }
}

StatusType StartScheduleTableRel(ScheduleTableType ScheduleTableID, TickType Offset)
{
    StatusType status = Os_CheckCallLevel(OS_STARTSCHEDULETABLEREL_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (ScheduleTableID >= OS_SCHEDULE_TABLE_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_STARTSCHEDULETABLEREL_API_ID, E_OS_ID);
        return E_OS_ID;
    }
    if (Os_ScheduleTableStatus[ScheduleTableID] != SCHEDULETABLE_STOPPED) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_STARTSCHEDULETABLEREL_API_ID, E_OS_STATE);
        return E_OS_STATE;
    }
    const Os_ScheduleTableConfigType* cfg = &Os_ScheduleTableConfigs[ScheduleTableID];
    if (cfg->ExpiryPointCount == 0u) {
        return E_OS_NOFUNC;
    }

    Os_ScheduleTableSyncEnabled[ScheduleTableID] =
        (cfg->SyncStrategy != OS_SCHEDTBL_SYNC_NONE) ? 1u : 0u;
    Os_ScheduleTableStatus[ScheduleTableID] = SCHEDULETABLE_RUNNING;
    Os_ScheduleTableIndex[ScheduleTableID] = 0u;
    Os_ScheduleTableRemaining[ScheduleTableID] = Offset;
    return E_OS_OK;
}

StatusType StartScheduleTableAbs(ScheduleTableType ScheduleTableID, TickType Start)
{
    TickType current;
    const Os_ScheduleTableConfigType* cfg;
    StatusType status = Os_CheckCallLevel(OS_STARTSCHEDULETABLEABS_API_ID);

    if (status != E_OS_OK) {
        return status;
    }

    if (ScheduleTableID >= OS_SCHEDULE_TABLE_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_STARTSCHEDULETABLEABS_API_ID, E_OS_ID);
        return E_OS_ID;
    }
    if (Os_ScheduleTableStatus[ScheduleTableID] != SCHEDULETABLE_STOPPED) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_STARTSCHEDULETABLEABS_API_ID, E_OS_STATE);
        return E_OS_STATE;
    }

    cfg = &Os_ScheduleTableConfigs[ScheduleTableID];
    if (cfg->ExpiryPointCount == 0u) {
        return E_OS_NOFUNC;
    }

    current = Os_CounterValue[cfg->CounterId];
    if (Start < current) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_STARTSCHEDULETABLEABS_API_ID, E_OS_VALUE);
        return E_OS_VALUE;
    }

    Os_ScheduleTableSyncEnabled[ScheduleTableID] =
        (cfg->SyncStrategy != OS_SCHEDTBL_SYNC_NONE) ? 1u : 0u;
    Os_ScheduleTableStatus[ScheduleTableID] = SCHEDULETABLE_WAITING;
    Os_ScheduleTableIndex[ScheduleTableID] = 0u;
    Os_ScheduleTableRemaining[ScheduleTableID] = (TickType)(Start - current);
    return E_OS_OK;
}

StatusType StopScheduleTable(ScheduleTableType ScheduleTableID)
{
    StatusType status = Os_CheckCallLevel(OS_STOPSCHEDULETABLE_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (ScheduleTableID >= OS_SCHEDULE_TABLE_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_STOPSCHEDULETABLE_API_ID, E_OS_ID);
        return E_OS_ID;
    }

    Os_ScheduleTableStatus[ScheduleTableID] = SCHEDULETABLE_STOPPED;
    Os_ScheduleTableRemaining[ScheduleTableID] = 0u;
    Os_ScheduleTableIndex[ScheduleTableID] = 0u;
    Os_ScheduleTableNext[ScheduleTableID] = (ScheduleTableType)OS_SCHEDULETABLE_INVALID;
    return E_OS_OK;
}

StatusType NextScheduleTable(ScheduleTableType ScheduleTableID_From, ScheduleTableType ScheduleTableID_To)
{
    StatusType status = Os_CheckCallLevel(OS_NEXTSCHEDULETABLE_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (ScheduleTableID_From >= OS_SCHEDULE_TABLE_COUNT ||
        ScheduleTableID_To >= OS_SCHEDULE_TABLE_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_NEXTSCHEDULETABLE_API_ID, E_OS_ID);
        return E_OS_ID;
    }
    if (Os_ScheduleTableStatus[ScheduleTableID_From] != SCHEDULETABLE_RUNNING) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_NEXTSCHEDULETABLE_API_ID, E_OS_STATE);
        return E_OS_STATE;
    }
    if (Os_ScheduleTableStatus[ScheduleTableID_To] != SCHEDULETABLE_STOPPED) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_NEXTSCHEDULETABLE_API_ID, E_OS_STATE);
        return E_OS_STATE;
    }

    Os_ScheduleTableNext[ScheduleTableID_From] = ScheduleTableID_To;
    Os_ScheduleTableStatus[ScheduleTableID_To] = SCHEDULETABLE_NEXT;
    return E_OS_OK;
}

StatusType GetScheduleTableStatus(ScheduleTableType ScheduleTableID, ScheduleTableStatusType* Status)
{
    StatusType status = Os_CheckCallLevel(OS_GETSCHEDULETABLESTATUS_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (ScheduleTableID >= OS_SCHEDULE_TABLE_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETSCHEDULETABLESTATUS_API_ID, E_OS_ID);
        return E_OS_ID;
    }
    if (Status == NULL_PTR) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_GETSCHEDULETABLESTATUS_API_ID, E_OS_VALUE);
        return E_OS_VALUE;
    }
    *Status = Os_ScheduleTableStatus[ScheduleTableID];
    return E_OS_OK;
}

StatusType SyncScheduleTable(ScheduleTableType ScheduleTableID, TickType Value)
{
    StatusType status = Os_CheckCallLevel(OS_SYNCSCHEDULETABLE_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (ScheduleTableID >= OS_SCHEDULE_TABLE_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_SYNCSCHEDULETABLE_API_ID, E_OS_ID);
        return E_OS_ID;
    }

    const Os_ScheduleTableConfigType* cfg = &Os_ScheduleTableConfigs[ScheduleTableID];
    if (cfg->SyncStrategy == OS_SCHEDTBL_SYNC_NONE || Os_ScheduleTableSyncEnabled[ScheduleTableID] == 0u) {
        return E_OS_NOFUNC;
    }

    if (Os_ScheduleTableStatus[ScheduleTableID] == SCHEDULETABLE_STOPPED ||
        Os_ScheduleTableStatus[ScheduleTableID] == SCHEDULETABLE_NEXT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_SYNCSCHEDULETABLE_API_ID, E_OS_STATE);
        return E_OS_STATE;
    }

    if (cfg->SyncMaxDeviation != 0u) {
        TickType current = Os_ScheduleTableRemaining[ScheduleTableID];
        TickType diff = (current > Value) ? (current - Value) : (Value - current);
        if (diff > cfg->SyncMaxDeviation) {
            Det_ReportError(OS_MODULE_ID, 0u, OS_SYNCSCHEDULETABLE_API_ID, E_OS_VALUE);
            return E_OS_VALUE;
        }
    }

    Os_ScheduleTableRemaining[ScheduleTableID] = Value;
    return E_OS_OK;
}

StatusType SetScheduleTableAsync(ScheduleTableType ScheduleTableID)
{
    StatusType status = Os_CheckCallLevel(OS_SETSCHEDULETABLEASYNC_API_ID);
    if (status != E_OS_OK) {
        return status;
    }

    if (ScheduleTableID >= OS_SCHEDULE_TABLE_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_SETSCHEDULETABLEASYNC_API_ID, E_OS_ID);
        return E_OS_ID;
    }

    if (Os_ScheduleTableConfigs[ScheduleTableID].SyncStrategy == OS_SCHEDTBL_SYNC_NONE) {
        return E_OS_NOFUNC;
    }

    Os_ScheduleTableSyncEnabled[ScheduleTableID] = 0u;
    return E_OS_OK;
}

void Os_IsrHandler(IsrType IsrId)
{
    if (IsrId >= OS_ISR_COUNT) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_ISRHANDLER_API_ID, E_OS_ID);
        return;
    }

    const Os_IsrConfigType* cfg = &Os_IsrConfigs[IsrId];
    Os_CoreIdType core = cfg->CoreId;

    Os_ExecutingCore = core;
    Os_InIsr[core] = 1u;
    Os_CurrentIsr[core] = IsrId;
    Os_CurrentIsrCategory[core] = cfg->Category;
    Os_TimingProtectionIsrStart(IsrId);

    if (cfg->Entry != NULL_PTR) {
        cfg->Entry();
    }

    Os_TimingProtectionIsrStop(IsrId);
    Os_CurrentIsr[core] = OS_INVALID_ISR;
    Os_CurrentIsrCategory[core] = OS_ISR_CATEGORY_2;
    Os_InIsr[core] = 0u;
    if (cfg->Category == OS_ISR_CATEGORY_2) {
        Os_ScheduleCore(core);
    }
}

static void Os_ProcessScheduleTables(CounterType CounterId)
{
    for (ScheduleTableType table = 0u; table < OS_SCHEDULE_TABLE_COUNT; table++) {
        const Os_ScheduleTableConfigType* cfg = &Os_ScheduleTableConfigs[table];
        if (cfg->CounterId != CounterId) {
            continue;
        }
        if (Os_ScheduleTableStatus[table] == SCHEDULETABLE_STOPPED ||
            Os_ScheduleTableStatus[table] == SCHEDULETABLE_NEXT) {
            continue;
        }

        if (Os_ScheduleTableRemaining[table] > 0u) {
            Os_ScheduleTableRemaining[table]--;
        }

        if (Os_ScheduleTableRemaining[table] != 0u) {
            continue;
        }

        if (Os_ScheduleTableStatus[table] == SCHEDULETABLE_WAITING) {
            Os_ScheduleTableStatus[table] = SCHEDULETABLE_RUNNING;
            Os_ScheduleTableIndex[table] = 0u;
            if (cfg->ExpiryPointCount == 0u) {
                Os_ScheduleTableStatus[table] = SCHEDULETABLE_STOPPED;
                continue;
            }
            Os_ScheduleTableRemaining[table] = cfg->ExpiryPoints[0].Offset;
            if (Os_ScheduleTableRemaining[table] != 0u) {
                continue;
            }
        }

        if (cfg->ExpiryPointCount == 0u || cfg->ExpiryPoints == NULL_PTR) {
            Os_ScheduleTableStatus[table] = SCHEDULETABLE_STOPPED;
            continue;
        }

        const Os_SchedTblExpiryPointType* ep = &cfg->ExpiryPoints[Os_ScheduleTableIndex[table]];
        if (ep->ActivateTask != 0u) {
            (void)ActivateTask(ep->TaskId);
        } else {
            (void)SetEvent(ep->TaskId, ep->EventMask);
        }

        Os_ScheduleTableIndex[table]++;
        if (Os_ScheduleTableIndex[table] >= cfg->ExpiryPointCount) {
            if (cfg->Repeating != 0u) {
                Os_ScheduleTableIndex[table] = 0u;
                Os_ScheduleTableRemaining[table] = cfg->ExpiryPoints[0].Offset;
            } else if (Os_ScheduleTableNext[table] != OS_SCHEDULETABLE_INVALID) {
                ScheduleTableType next = Os_ScheduleTableNext[table];
                Os_ScheduleTableNext[table] = (ScheduleTableType)OS_SCHEDULETABLE_INVALID;
                Os_ScheduleTableStatus[table] = SCHEDULETABLE_STOPPED;
                Os_ScheduleTableStatus[next] = SCHEDULETABLE_RUNNING;
                Os_ScheduleTableIndex[next] = 0u;
                Os_ScheduleTableRemaining[next] = Os_ScheduleTableConfigs[next].ExpiryPoints[0].Offset;
            } else {
                Os_ScheduleTableStatus[table] = SCHEDULETABLE_STOPPED;
            }
        } else {
            Os_ScheduleTableRemaining[table] = cfg->ExpiryPoints[Os_ScheduleTableIndex[table]].Offset;
        }
    }
}

static void Os_TimingProtectionInit(void)
{
    for (uint8 i = 0u; i < OS_TASK_COUNT; i++) {
        Os_TaskExecActive[i] = 0u;
    }

    for (uint8 i = 0u; i < OS_ISR_COUNT; i++) {
        Os_IsrExecActive[i] = 0u;
    }
}

static void Os_TimingProtectionTaskStart(TaskType TaskID)
{
    if (TaskID >= OS_TASK_COUNT) {
        return;
    }
    if (Os_TaskExecBudget[TaskID] == 0u) {
        Os_TaskExecActive[TaskID] = 0u;
        return;
    }
#if OS_COUNTER_COUNT > 0u
    Os_TaskExecStart[TaskID] = Os_CounterValue[0];
    Os_TaskExecActive[TaskID] = 1u;
#endif
}

static void Os_TimingProtectionTaskStop(TaskType TaskID)
{
    if (TaskID >= OS_TASK_COUNT) {
        return;
    }
    if (Os_TaskExecActive[TaskID] == 0u) {
        return;
    }
#if OS_COUNTER_COUNT > 0u
    TickType elapsed = Os_CounterValue[0] - Os_TaskExecStart[TaskID];
    if (elapsed > Os_TaskExecBudget[TaskID]) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_TIMING_PROTECTION_API_ID, E_OS_PROTECTION);
    }
#endif
    Os_TaskExecActive[TaskID] = 0u;
}

static void Os_TimingProtectionIsrStart(IsrType IsrId)
{
    if (IsrId >= OS_ISR_COUNT) {
        return;
    }
    if (Os_IsrExecBudget[IsrId] == 0u) {
        Os_IsrExecActive[IsrId] = 0u;
        return;
    }
#if OS_COUNTER_COUNT > 0u
    Os_IsrExecStart[IsrId] = Os_CounterValue[0];
    Os_IsrExecActive[IsrId] = 1u;
#endif
}

static void Os_TimingProtectionIsrStop(IsrType IsrId)
{
    if (IsrId >= OS_ISR_COUNT) {
        return;
    }
    if (Os_IsrExecActive[IsrId] == 0u) {
        return;
    }
#if OS_COUNTER_COUNT > 0u
    TickType elapsed = Os_CounterValue[0] - Os_IsrExecStart[IsrId];
    if (elapsed > Os_IsrExecBudget[IsrId]) {
        Det_ReportError(OS_MODULE_ID, 0u, OS_TIMING_PROTECTION_API_ID, E_OS_PROTECTION);
    }
#endif
    Os_IsrExecActive[IsrId] = 0u;
}

static void Os_TimingProtectionTick(void)
{
#if OS_COUNTER_COUNT > 0u
    TickType now = Os_CounterValue[0];
    for (uint8 core = 0u; core < OS_NUM_CORES; core++) {
        TaskType task = Os_CurrentTask[core];
        if (task != OS_INVALID_TASK && Os_TaskExecActive[task] != 0u) {
            if ((now - Os_TaskExecStart[task]) > Os_TaskExecBudget[task]) {
                Det_ReportError(OS_MODULE_ID, 0u, OS_TIMING_PROTECTION_API_ID, E_OS_PROTECTION);
                Os_TaskExecActive[task] = 0u;
            }
        }
        IsrType isr = Os_CurrentIsr[core];
        if (isr != OS_INVALID_ISR && Os_IsrExecActive[isr] != 0u) {
            if ((now - Os_IsrExecStart[isr]) > Os_IsrExecBudget[isr]) {
                Det_ReportError(OS_MODULE_ID, 0u, OS_TIMING_PROTECTION_API_ID, E_OS_PROTECTION);
                Os_IsrExecActive[isr] = 0u;
            }
        }
    }
#endif
}
