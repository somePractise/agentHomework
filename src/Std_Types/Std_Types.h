/**
 * @file Std_Types.h
 * @brief Standard Types - Header File
 * @details AUTOSAR SWS R24-11 compliant
 */

#ifndef STD_TYPES_H
#define STD_TYPES_H

#include <stdint.h>
#include <stddef.h>

/* AUTOSAR Standard Integer Types */
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef int8_t sint8;
typedef int16_t sint16;
typedef int32_t sint32;

/* Boolean Type */
typedef uint8 boolean;
#ifndef TRUE
#define TRUE    1u
#endif
#ifndef FALSE
#define FALSE   0u
#endif

/* Standard Return Type */
typedef uint8 Std_ReturnType;
#define E_OK            0x00u
#define E_NOT_OK        0x01u
#define E_PENDING       0x02u

/* NULL Pointer */
#ifndef NULL_PTR
#define NULL_PTR        ((void*)0)
#endif

/* Version Information Type */
typedef struct {
    uint16 vendorID;
    uint16 moduleID;
    uint8 sw_major_version;
    uint8 sw_minor_version;
    uint8 sw_patch_version;
} Std_VersionInfoType;

/* Standard ON/OFF */
typedef uint8 Std_OnOffType;
#define STD_ON          1u
#define STD_OFF         0u

#endif /* STD_TYPES_H */

