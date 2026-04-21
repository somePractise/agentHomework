/**
 * @file Os_Tasks.h
 * @brief Task entry points for OS schedule
 */

#ifndef OS_TASKS_H
#define OS_TASKS_H

void Task_EcuM_Init(void);
void Task_BswM_Main(void);
void Task_CanSM_Main(void);
void Task_ComTx_Main(void);
void Task_ComRx_Main(void);
void Task_Nm_Main(void);
void Task_CanNm_Main(void);
void Task_CanTp_Main(void);
void Task_WdgM_Main(void);
void Task_App_Main(void);
void Task_Adc_Main(void);
void Task_Pwm_Main(void);

#endif /* OS_TASKS_H */
