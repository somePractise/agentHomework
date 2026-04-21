#ifndef CANSM_H
#define CANSM_H

#include <stdint.h>

typedef enum {
    CANSM_UNINIT = 0,
    CANSM_INIT,
    CANSM_LIMITED,
    CANSM_FULL
} CanSM_StateType;

/* Initialize the Can State Manager */
void CanSM_Init(void);

/* Get current CanSM state */
CanSM_StateType CanSM_GetState(void);

/* Set CanSM state (basic API for tests / simulation) */
void CanSM_SetState(CanSM_StateType state);

#endif /* CANSM_H */
