/*
 * Minimal AUTOSAR-like Com module header for integration tests
 * Implemented for R24-11 trace exercise (subset, MISRA-aware)
 */
#ifndef AUTOSAR_VS_COM_IMPL_H
#define AUTOSAR_VS_COM_IMPL_H

#include "../../include/Std_Types.h"
#include "../../include/com_pack.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint32_t PduIdType;

/* Minimal PduInfoType matching common AUTOSAR test usage */
typedef struct {
    uint8* SduDataPtr;
    uint32 SduLength;
} PduInfoType;

/* Configuration: PDU length and optional callbacks */
typedef void (*Com_TxConfirmationType)(PduIdType);
typedef void (*Com_RxIndicationType)(PduIdType, const PduInfoType*);

typedef struct {
    uint32 Length; /* bytes */
    Com_TxConfirmationType TxConfirmation;
    Com_RxIndicationType RxIndication;
} Com_PduConfigType;

typedef struct {
    const Com_PduConfigType* PduConfig;
    uint32 PduCount;
} Com_ConfigType;

/* Public API (subset of SWS) */
Std_ReturnType Com_Init(const Com_ConfigType* config);
Std_ReturnType Com_TriggerTransmit(PduIdType pduId, PduInfoType* PduInfoPtr);
Std_ReturnType Com_SendSignal(PduIdType pduId, uint32 startBit, uint8 bitLength, uint64 value);
Std_ReturnType Com_ReceiveSignal(PduIdType pduId, uint32 startBit, uint8 bitLength, uint64* outValue);
void Com_MainFunctionTx(void);

#ifdef __cplusplus
}
#endif

#endif /* AUTOSAR_VS_COM_IMPL_H */
