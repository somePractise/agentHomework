/**
 * @file Os_Cfg.h
 * @brief AUTOSAR OS configuration (generated)
 * @details Generated from ARXML
 */

#ifndef OS_CFG_H
#define OS_CFG_H

#include "Std_Types.h"
#include "Os_Types.h"

#define OS_NUM_CORES 3u

typedef uint8 Os_CoreIdType;
#define OS_CORE0 0u
#define OS_CORE1 1u
#define OS_CORE2 2u

typedef uint8 Os_TaskKindType;
#define OS_TASK_BASIC    0u
#define OS_TASK_EXTENDED 1u

  typedef struct {
      TaskType TaskId;
      Os_CoreIdType CoreId;
      uint8 Priority;
      Os_TaskKindType Kind;
      uint8 Autostart;
      uint8 MaxActivations;
      EventMaskType AutoStartEvents;
      EventMaskType EventsMask;
      TickType ExecutionBudget;
      void (*Entry)(void);
  } Os_TaskConfigType;

typedef struct {
    Os_CoreIdType CoreId;
    const Os_TaskConfigType* Tasks;
    uint8 TaskCount;
} Os_CoreConfigType;

typedef struct {
    CounterType CounterId;
    AlarmBaseType Base;
} Os_CounterConfigType;

typedef struct {
    AlarmType AlarmId;
    CounterType CounterId;
    TaskType TaskId;
    EventMaskType EventMask;
    uint8 ActivateTask;
} Os_AlarmConfigType;

  typedef struct {
      ResourceType ResourceId;
      uint8 CeilingPriority;
  } Os_ResourceConfigType;

  typedef struct {
      TickType Offset;
      TaskType TaskId;
      EventMaskType EventMask;
      uint8 ActivateTask;
  } Os_SchedTblExpiryPointType;

  typedef struct {
      ScheduleTableType ScheduleTableId;
      CounterType CounterId;
      uint8 Repeating;
      uint8 ExpiryPointCount;
      Os_SchedTblSyncType SyncStrategy;
      TickType SyncMaxDeviation;
      const Os_SchedTblExpiryPointType* ExpiryPoints;
  } Os_ScheduleTableConfigType;

  typedef struct {
      IsrType IsrId;
      Os_CoreIdType CoreId;
      Os_IsrCategoryType Category;
      TickType ExecutionBudget;
      void (*Entry)(void);
  } Os_IsrConfigType;
  
  #define OS_TASK_COUNT 12u
  #define OS_COUNTER_COUNT 1u
  #define OS_ALARM_COUNT 5u
  #define OS_RESOURCE_COUNT 2u
  #define OS_SCHEDULE_TABLE_COUNT 1u
  #define OS_ISR_COUNT 1u
  
  extern const Os_CoreConfigType Os_CoreConfigs[OS_NUM_CORES];
  extern const Os_CounterConfigType Os_CounterConfigs[OS_COUNTER_COUNT];
  extern const Os_AlarmConfigType Os_AlarmConfigs[OS_ALARM_COUNT];
  extern const Os_ResourceConfigType Os_ResourceConfigs[OS_RESOURCE_COUNT];
  extern const Os_ScheduleTableConfigType Os_ScheduleTableConfigs[OS_SCHEDULE_TABLE_COUNT];
  extern const Os_IsrConfigType Os_IsrConfigs[OS_ISR_COUNT];

#endif /* OS_CFG_H */
