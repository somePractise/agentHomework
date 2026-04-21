/**
 * @file ComM_Types.h
 * @brief Communication Manager - Type Definitions
 * @details AUTOSAR SWS R24-11 compliant
 */

#ifndef COMM_TYPES_H
#define COMM_TYPES_H

#include "Std_Types.h"

/* Communication Mode Type */
typedef uint8 ComM_ModeType;
#define COMM_NO_COMMUNICATION    0u
#define COMM_SILENT_COMMUNICATION 1u
#define COMM_FULL_COMMUNICATION  2u

typedef struct {
    uint8 NetworkCount;
} ComM_ConfigType;

#endif /* COMM_TYPES_H */

