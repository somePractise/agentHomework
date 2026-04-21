/*
 * Lightweight skeleton of ComM implementation for reference and unit-test scaffolding.
 * This file is intentionally added as a non-invasive companion (ComM_skeleton.c).
 * Do NOT overwrite the production `ComM.c` in this patch.
 */

#include "ComM.h"

static int ComM_initialized = 0;
static ComM_ModeType ComM_current = COMM_NO_COMMUNICATION;

void ComM_Init(void)
{
    /* Minimal init for skeleton */
    ComM_initialized = 1;
    ComM_current = COMM_NO_COMMUNICATION;
}

int ComM_RequestComMode(ComM_ModeType mode)
{
    if (!ComM_initialized) {
        return -1; /* E_NOT_OK / uninitialized */
    }

    if (mode < COMM_NO_COMMUNICATION || mode > COMM_FULL_COMMUNICATION) {
        return -2; /* invalid mode */
    }

    ComM_current = mode;
    return 0; /* E_OK */
}
