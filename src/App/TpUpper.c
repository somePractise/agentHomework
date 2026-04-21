/**
 * @file TpUpper.c
 * @brief Minimal TP upper-layer stub
 */

#include "TpUpper.h"
#include "PduR.h"
#include "CanIf_Cfg.h"
#include "PduR_Cfg.h"
#include "Std_Types.h"

#define TPUPPER_TX_LEN 12u
#define TPUPPER_TX_PERIOD 200u

static uint16 TpUpper_Tick = 0u;
static uint32 TpUpper_RxCount = 0u;
static uint8 TpUpper_RxBuffer[PDUR_TP_BUFFER_LENGTH];
static uint8 TpUpper_TxPayload[TPUPPER_TX_LEN] = {
    0x22u, 0xF1u, 0x90u, 0x00u, 0x00u, 0xA5u,
    0x5Au, 0x01u, 0x02u, 0x03u, 0x04u, 0x05u
};

void TpUpper_Init(void)
{
    TpUpper_Tick = 0u;
    TpUpper_RxCount = 0u;
}

void TpUpper_MainFunction(void)
{
    TpUpper_Tick++;

    if ((TpUpper_Tick % TPUPPER_TX_PERIOD) == 0u) {
        TpUpper_TxPayload[3] = (uint8)(TpUpper_Tick & 0xFFu);
        TpUpper_TxPayload[4] = (uint8)((TpUpper_Tick >> 8u) & 0xFFu);
        (void)PduR_TpTransmit(CANIF_PDU_ID_CanTpTx, TpUpper_TxPayload, TPUPPER_TX_LEN);
    }

    PduLengthType rx_len = (PduLengthType)sizeof(TpUpper_RxBuffer);
    if (PduR_TpReceive(CANIF_PDU_ID_CanTpRx, TpUpper_RxBuffer, &rx_len) == E_OK) {
        TpUpper_RxCount++;
    }
}
