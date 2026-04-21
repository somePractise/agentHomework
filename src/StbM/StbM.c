/**
 * @file StbM.c
 * @brief StbM module skeleton implementation
 */

#include "StbM.h"
#include <stdio.h>

void StbM_Init(const void* ConfigPtr)
{
    (void)ConfigPtr;
    /* Minimal init: placeholder for real initialization */
    puts("StbM: initialized (skeleton)");
}

Std_ReturnType StbM_DoAction(uint8 actionId)
{
    /* Placeholder behaviour: accept any action and return E_OK */
    (void)actionId;
    puts("StbM: DoAction called (skeleton)");
    return E_OK;
}
#include "StbM.h"

static boolean StbM_Initialized = FALSE;

void StbM_Init(const void* ConfigPtr)
{
    (void)ConfigPtr;
    StbM_Initialized = TRUE;
}
