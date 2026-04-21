/* Minimal PduR sandbox for unit tests */
#ifndef PDUR_H
#define PDUR_H

#include "../Com/Com.h"
#include "../../include/Std_Types.h"

/* API used by CanIf to notify upper layers */
void PduR_TxConfirmation(PduIdType pduId);

/* Test helpers */
void PduR_Reset(void);
uint8 PduR_WasConfirmed(void);
PduIdType PduR_LastConfirmed(void);

#endif /* PDUR_H */
