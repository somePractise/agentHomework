/* Minimal PduR implementation for unit tests */

#include "PduR.h"
#include "../Det.h"

/* Local Det identifiers */
#define PDUR_MODULE_ID 21u
#define PDUR_TXCONF_API_ID 1u

static uint8 confirmed = 0u;
static PduIdType lastConfirmed = 0u;

void PduR_Reset(void)
{
    confirmed = 0u;
    lastConfirmed = 0u;
}

void PduR_TxConfirmation(PduIdType pduId)
{
    confirmed = 1u;
    lastConfirmed = pduId;
}

uint8 PduR_WasConfirmed(void) { return confirmed; }
PduIdType PduR_LastConfirmed(void) { return lastConfirmed; }
