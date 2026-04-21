/*
 * @file Std_Types.h
 * @brief Minimal AUTOSAR Std_Types definitions
 */

#ifndef STD_TYPES_H
#define STD_TYPES_H

#include <stdint.h>
#include <stddef.h>

/* Basic AUTOSAR integer types */
typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint64_t uint64;
typedef int8_t sint8;
typedef int16_t sint16;
typedef int32_t sint32;
typedef int64_t sint64;

/* Boolean */
typedef uint8 boolean;
#ifndef TRUE
#define TRUE 1u
#endif
#ifndef FALSE
#define FALSE 0u
#endif

/* Std_ReturnType */
typedef uint8 Std_ReturnType;
#define E_OK       ((Std_ReturnType)0u)
#define E_NOT_OK   ((Std_ReturnType)1u)
#define E_PENDING  ((Std_ReturnType)2u)

/* NULL pointer */
#ifndef NULL_PTR
#define NULL_PTR ((void*)0)
#endif

/* Version info */
typedef struct {
    uint16 vendorID;
    uint16 moduleID;
    uint8 sw_major_version;
    uint8 sw_minor_version;
    uint8 sw_patch_version;
} Std_VersionInfoType;

/* Standard ON/OFF */
typedef uint8 Std_OnOffType;
#define STD_ON  1u
#define STD_OFF 0u

#endif /* STD_TYPES_H */
