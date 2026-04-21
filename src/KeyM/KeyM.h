/**
 * @file KeyM.h
 * @brief Key Manager stubs
 */

#ifndef KEYM_H
#define KEYM_H

#include "Std_Types.h"

typedef uint8 KeyM_ResultType;
#define KEYM_OK     0u
#define KEYM_NOT_OK 1u

void KeyM_Init(const void* ConfigPtr);
KeyM_ResultType KeyM_LoadKey(uint32 keyId);

#endif /* KEYM_H */
