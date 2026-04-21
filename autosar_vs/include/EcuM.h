/* EcuM - simplified ASIL D state machine for unit tests */
#ifndef ECUM_H
#define ECUM_H

#include "../../include/Std_Types.h"
#include "CanSM.h"

typedef enum {
    ECUM_STATE_UNINIT = 0u,
    ECUM_STATE_STARTUP,
    ECUM_STATE_RUN,
    ECUM_STATE_SLEEP,
    ECUM_STATE_SHUTDOWN
} EcuM_StateType;

/* Initialize the EcuM module */
void EcuM_Init(void);

/* Request transitions */
Std_ReturnType EcuM_RequestRun(void);
Std_ReturnType EcuM_RequestSleep(void);

/* Wakeup handling */
void EcuM_SetWakeupEvent(uint32 source);
Std_ReturnType EcuM_ValidateWakeup(uint32 source);

/* Query */
EcuM_StateType EcuM_GetState(void);

#endif /* ECUM_H */
