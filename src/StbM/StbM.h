/**
 * @file StbM.h
 * @brief StbM module public header (skeleton)
 */

#ifndef STBM_H
#define STBM_H

#include "Std_Types.h"

/* Module version */
#define STBM_SW_MAJOR_VERSION 0u
#define STBM_SW_MINOR_VERSION 1u

/* Module ID and API IDs (placeholder values) */
#define STBM_MODULE_ID  240u
#define STBM_INIT_API_ID 0u

/* Public API */
void StbM_Init(const void* ConfigPtr);
Std_ReturnType StbM_DoAction(uint8 actionId);

#endif /* STBM_H */
/**
 * @file StbM.h
 * @brief Time Base Manager stubs
 */

#ifndef STBM_H
#define STBM_H

#include "Std_Types.h"

typedef uint8 StbM_SynchronizedType;

void StbM_Init(const void* ConfigPtr);

#endif /* STBM_H */
