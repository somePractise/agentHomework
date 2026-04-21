/**
 * @file Os_Types.h
 * @brief AUTOSAR OS types
 */

#ifndef OS_TYPES_H
#define OS_TYPES_H

#include "Std_Types.h"

typedef uint8 StatusType;

#define E_OS_OK            0u
#define E_OS_ACCESS        1u
#define E_OS_CALLEVEL      2u
#define E_OS_ID            3u
#define E_OS_LIMIT         4u
#define E_OS_NOFUNC        5u
#define E_OS_RESOURCE      6u
#define E_OS_STATE         7u
#define E_OS_VALUE         8u
#define E_OS_PROTECTION    9u

typedef uint16 TaskType;
typedef uint8 TaskStateType;

#define OS_TASK_SUSPENDED  0u
#define OS_TASK_READY      1u
#define OS_TASK_RUNNING    2u
#define OS_TASK_WAITING    3u

typedef uint32 EventMaskType;

typedef uint8 ResourceType;

typedef uint8 CounterType;

typedef uint8 AlarmType;

typedef uint32 TickType;

typedef uint16 ScheduleTableType;
typedef uint8 ScheduleTableStatusType;
#define SCHEDULETABLE_STOPPED 0u
#define SCHEDULETABLE_NEXT    1u
#define SCHEDULETABLE_WAITING 2u
#define SCHEDULETABLE_RUNNING 3u

typedef uint8 Os_SchedTblSyncType;
#define OS_SCHEDTBL_SYNC_NONE     0u
#define OS_SCHEDTBL_SYNC_EXPLICIT 1u
#define OS_SCHEDTBL_SYNC_IMPLICIT 2u

typedef uint16 IsrType;
typedef uint8 Os_IsrCategoryType;
#define OS_ISR_CATEGORY_1 1u
#define OS_ISR_CATEGORY_2 2u

typedef struct {
    TickType maxallowedvalue;
    TickType ticksperbase;
    TickType mincycle;
} AlarmBaseType;

#endif /* OS_TYPES_H */
