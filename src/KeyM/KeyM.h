/*
 * KeyM.h
 * Minimal public API for Key Manager (KeyM) module - placeholder
 */
#ifndef KEYM_H
#define KEYM_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    KEYM_UNINITIALIZED = 0,
    KEYM_INITIALIZED,
    KEYM_ERROR
} KeyM_Status_t;

/**
 * Initialize the KeyM module. Idempotent.
 */
void KeyM_Init(void);

/**
 * De-initialize the KeyM module and release resources.
 */
void KeyM_Deinit(void);

/**
 * Periodic processing function to be called from the main loop or scheduler.
 */
void KeyM_Process(void);

/**
 * Get current status of KeyM module.
 * @return KeyM_Status_t current status
 */
KeyM_Status_t KeyM_GetStatus(void);

#endif /* KEYM_H */
/**
 * @file KeyM.h
 * @brief Key Manager stubs
 */

#ifndef KEYM_H
#define KEYM_H

#include "Std_Types.h"

typedef uint8 KeyM_ResultType;
#define KEYM_OK 0u
#define KEYM_NOT_OK 1u

void KeyM_Init(const void* ConfigPtr);
KeyM_ResultType KeyM_LoadKey(uint32 keyId);

#endif /* KEYM_H */
