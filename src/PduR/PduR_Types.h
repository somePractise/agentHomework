/**
 * @file PduR_Types.h
 * @brief PDU Router - Type Definitions
 * @details AUTOSAR SWS R24-11 compliant
 */

#ifndef PDUR_TYPES_H
#define PDUR_TYPES_H

#include "Std_Types.h"

/* PDU ID Type */
typedef uint16 PduIdType;
#define PDU_ID_TYPE_DEFINED 1

/* PDU Length Type */
typedef uint16 PduLengthType;

/* Buffer Request Return Type */
typedef uint8 BufReq_ReturnType;
#define BUFREQ_OK      0u
#define BUFREQ_NOT_OK  1u
#define BUFREQ_BUSY    2u
#define BUFREQ_OVFL    3u

/* PDU Information Type */
typedef struct {
    uint8* SduDataPtr;      /* Pointer to SDU data */
    uint8* MetaDataPtr;     /* Pointer to metadata */
    uint16 SduLength;       /* SDU length */
} PduInfoType;

/* Upper layer type for routing */
typedef uint8 PduR_UpperLayerType;
#define PDUR_UPPER_COM   0u
#define PDUR_UPPER_CANNM 1u
#define PDUR_UPPER_CANTP 2u

typedef struct {
    PduIdType UpperLayerPduId;
    PduIdType LowerLayerPduId;
    PduR_UpperLayerType UpperLayer;
} PduR_RoutingPathType;

typedef struct {
    const PduR_RoutingPathType* RoutingPaths;
    uint8 RoutingPathSize;
} PduR_ConfigType;

#endif /* PDUR_TYPES_H */
