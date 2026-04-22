#include "CanTp.h"
#include "CanTp_Cfg.h"
#include "CanIf.h"
#include "Det.h"
#include "PduR.h"

#define CANTP_FRAME_LEN 8u
#define CANTP_SF_MAX_DATA 7u
#define CANTP_FF_DATA_LEN 6u
#define CANTP_CF_DATA_LEN 7u

typedef enum {
    CANTP_TX_IDLE = 0u,
    CANTP_TX_WAIT_FC,
    CANTP_TX_SENDING_CF
} CanTp_TxStateType;

typedef enum {
    CANTP_RX_IDLE = 0u,
    CANTP_RX_RECEIVING
} CanTp_RxStateType;

typedef struct {
    CanTp_TxStateType TxState;
    CanTp_RxStateType RxState;
    uint16 TxLength;
    uint16 TxIndex;
    uint8 TxSN;
    uint8 TxBlockSize;
    uint8 TxBlockCounter;
    uint8 TxStminTimer;
    uint16 TxFcTimeout;
    uint16 TxCfTimeout;
    /* Phase 5b: N_As (sender-ack timeout). Armed when we hand a frame to
     * CanIf, disarmed in CanTp_TxConfirmation. If it reaches zero while the
     * confirmation is still outstanding we abort the segmented session. */
    uint16 TxAsTimeout;
    uint8  TxAsPending;    /* 0 = no frame in-flight, 1 = awaiting confirm  */
    uint16 RxLength;
    uint16 RxIndex;
    uint8 RxSN;
    uint8 RxComplete;
    uint16 RxCfTimeout;
    /* Phase 5b: N_Ar (receiver processing deadline). Armed when we enter
     * CanTp_RxIndication on FF/CF and disarmed when PduR_CanTpCopyRxData
     * succeeds. Expiry inside MainFunction aborts the Rx session. */
    uint16 RxArTimeout;
    PduIdType ActiveTxPduId;
    PduIdType ActiveRxPduId;
    uint8 TxFrame[CANTP_FRAME_LEN];
} CanTp_RuntimeType;

static boolean CanTp_Initialized = FALSE;
static const CanTp_ConfigType* CanTp_ConfigPtr = NULL_PTR;
static CanTp_RuntimeType CanTp_Runtime[CANTP_CHANNEL_COUNT];

static uint8 CanTp_GetChannelCount(void)
{
    if (CanTp_ConfigPtr == NULL_PTR) {
        return 0u;
    }
    if (CanTp_ConfigPtr->ChannelCount > CANTP_CHANNEL_COUNT) {
        return CANTP_CHANNEL_COUNT;
    }
    return CanTp_ConfigPtr->ChannelCount;
}

static const CanTp_ChannelConfigType* CanTp_FindChannelByTxPdu(PduIdType TxPduId, uint8* index)
{
    if (index == NULL_PTR || CanTp_ConfigPtr == NULL_PTR) {
        return NULL_PTR;
    }

    for (uint8 i = 0u; i < CanTp_GetChannelCount(); i++) {
        const CanTp_ChannelConfigType* cfg = &CanTp_ConfigPtr->Channels[i];
        if (cfg->TxPduId == TxPduId) {
            *index = i;
            return cfg;
        }
    }

    return NULL_PTR;
}

static const CanTp_ChannelConfigType* CanTp_FindChannelByRxPdu(PduIdType RxPduId, uint8* index)
{
    if (index == NULL_PTR || CanTp_ConfigPtr == NULL_PTR) {
        return NULL_PTR;
    }

    for (uint8 i = 0u; i < CanTp_GetChannelCount(); i++) {
        const CanTp_ChannelConfigType* cfg = &CanTp_ConfigPtr->Channels[i];
        if (cfg->RxPduId == RxPduId) {
            *index = i;
            return cfg;
        }
    }

    return NULL_PTR;
}

static void CanTp_SendFrame(PduIdType TxPduId, uint8* data, uint8 len)
{
    PduInfoType pduInfo;
    pduInfo.SduDataPtr = data;
    pduInfo.SduLength = len;
    pduInfo.MetaDataPtr = NULL_PTR;
    (void)CanIf_Transmit(TxPduId, &pduInfo);
}

/* ISO 15765-2 N_As — arm the sender-ack watchdog after handing a frame to
 * CanIf. Non-zero N_AsTimeoutMs enables enforcement; 0 keeps it disabled
 * (backwards compatible with Cfg.c sources that haven't been regenerated
 * with the new field). Disarm in CanTp_TxConfirmation. */
static void CanTp_ArmNAs(CanTp_RuntimeType *rt, const CanTp_ChannelConfigType *cfg)
{
    if (cfg->N_AsTimeoutMs != 0u) {
        rt->TxAsPending = 1u;
        rt->TxAsTimeout = cfg->N_AsTimeoutMs;
    }
}

static void CanTp_DisarmNAs(CanTp_RuntimeType *rt)
{
    rt->TxAsPending = 0u;
    rt->TxAsTimeout = 0u;
}

/* ISO 15765-2 N_Ar — receiver-side watchdog, armed inside RxIndication and
 * cleared at end of successful processing. Zero disables enforcement. */
static void CanTp_ArmNAr(CanTp_RuntimeType *rt, const CanTp_ChannelConfigType *cfg)
{
    if (cfg->N_ArTimeoutMs != 0u) {
        rt->RxArTimeout = cfg->N_ArTimeoutMs;
    }
}

static void CanTp_DisarmNAr(CanTp_RuntimeType *rt)
{
    rt->RxArTimeout = 0u;
}

void CanTp_Init(const CanTp_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        ConfigPtr = &CanTp_Config;
    }

    CanTp_ConfigPtr = ConfigPtr;
    for (uint8 i = 0u; i < CanTp_GetChannelCount(); i++) {
        CanTp_Runtime[i].TxState = CANTP_TX_IDLE;
        CanTp_Runtime[i].RxState = CANTP_RX_IDLE;
        CanTp_Runtime[i].TxLength = 0u;
        CanTp_Runtime[i].TxIndex = 0u;
        CanTp_Runtime[i].TxSN = 0u;
        CanTp_Runtime[i].TxBlockSize = 0u;
        CanTp_Runtime[i].TxBlockCounter = 0u;
        CanTp_Runtime[i].TxStminTimer = 0u;
        CanTp_Runtime[i].TxFcTimeout = 0u;
        CanTp_Runtime[i].TxCfTimeout = 0u;
        CanTp_Runtime[i].TxAsTimeout = 0u;
        CanTp_Runtime[i].TxAsPending = 0u;
        CanTp_Runtime[i].RxLength = 0u;
        CanTp_Runtime[i].RxIndex = 0u;
        CanTp_Runtime[i].RxSN = 0u;
        CanTp_Runtime[i].RxComplete = 0u;
        CanTp_Runtime[i].RxCfTimeout = 0u;
        CanTp_Runtime[i].RxArTimeout = 0u;
        CanTp_Runtime[i].ActiveTxPduId = CANTP_INVALID_PDU_ID;
        CanTp_Runtime[i].ActiveRxPduId = CANTP_INVALID_PDU_ID;
        for (uint8 j = 0u; j < CANTP_FRAME_LEN; j++) {
            CanTp_Runtime[i].TxFrame[j] = 0u;
        }
    }

    CanTp_Initialized = TRUE;
}

Std_ReturnType CanTp_Transmit(PduIdType TxPduId, const PduInfoType* PduInfoPtr)
{
    uint8 channel = 0u;
    const CanTp_ChannelConfigType* cfg;
    CanTp_RuntimeType* rt;

    if (PduInfoPtr == NULL_PTR) {
        Det_ReportError(CANTP_MODULE_ID, 0u, CANTP_TRANSMIT_API_ID, CANTP_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (CanTp_Initialized == FALSE) {
        Det_ReportError(CANTP_MODULE_ID, 0u, CANTP_TRANSMIT_API_ID, CANTP_E_UNINIT);
        return E_NOT_OK;
    }

    cfg = CanTp_FindChannelByTxPdu(TxPduId, &channel);
    if (cfg == NULL_PTR || cfg->TxPduId == CANTP_INVALID_PDU_ID) {
        Det_ReportError(CANTP_MODULE_ID, 0u, CANTP_TRANSMIT_API_ID, CANTP_E_PARAM_CHANNEL);
        return E_NOT_OK;
    }

    rt = &CanTp_Runtime[channel];
    rt->ActiveTxPduId = TxPduId;
    if (rt->TxState != CANTP_TX_IDLE) {
        Det_ReportError(CANTP_MODULE_ID, 0u, CANTP_TRANSMIT_API_ID, CANTP_E_INVALID_STATE);
        return E_NOT_OK;
    }

    uint16 tx_length = (uint16)PduInfoPtr->SduLength;
    const uint8* tx_data_ptr = PduInfoPtr->SduDataPtr;
    if (tx_length == 0u) {
        Det_ReportError(CANTP_MODULE_ID, 0u, CANTP_TRANSMIT_API_ID, CANTP_E_PARAM_LENGTH);
        return E_NOT_OK;
    }
    if (tx_data_ptr == NULL_PTR) {
        PduInfoType txInfo;
        PduLengthType available = 0u;
        txInfo.SduDataPtr = cfg->TxBuffer;
        txInfo.SduLength = tx_length;
        txInfo.MetaDataPtr = NULL_PTR;
        if (PduR_CanTpCopyTxData(TxPduId, &txInfo, &available) != BUFREQ_OK) {
            Det_ReportError(CANTP_MODULE_ID, 0u, CANTP_TRANSMIT_API_ID, CANTP_E_PARAM_POINTER);
            return E_NOT_OK;
        }
        tx_length = (uint16)txInfo.SduLength;
        tx_data_ptr = txInfo.SduDataPtr;
    }

    if (tx_length <= CANTP_SF_MAX_DATA) {
        rt->TxFrame[0] = (uint8)(tx_length & 0x0Fu);
        for (uint8 i = 0u; i < tx_length; i++) {
            rt->TxFrame[1u + i] = tx_data_ptr[i];
        }
        CanTp_SendFrame(cfg->TxPduId, rt->TxFrame, CANTP_FRAME_LEN);
        CanTp_ArmNAs(rt, cfg);  /* N_As: watchdog for the SF's TxConfirmation */
        rt->TxState = CANTP_TX_IDLE;
        rt->TxLength = 0u;
        rt->TxIndex = 0u;
        rt->TxFcTimeout = 0u;
        rt->TxCfTimeout = 0u;
        return E_OK;
    }

    if (tx_length > cfg->TxBufferLength) {
        Det_ReportError(CANTP_MODULE_ID, 0u, CANTP_TRANSMIT_API_ID, CANTP_E_PARAM_LENGTH);
        return E_NOT_OK;
    }

    for (uint16 i = 0u; i < tx_length; i++) {
        cfg->TxBuffer[i] = tx_data_ptr[i];
    }

    rt->TxLength = tx_length;
    rt->TxIndex = CANTP_FF_DATA_LEN;
    rt->TxSN = 1u;
    rt->TxBlockCounter = 0u;
    rt->TxBlockSize = cfg->BlockSize;
    rt->TxState = CANTP_TX_WAIT_FC;
    rt->TxFcTimeout = cfg->N_BsTimeoutMs;
    rt->TxCfTimeout = cfg->N_CsTimeoutMs;

    rt->TxFrame[0] = (uint8)(0x10u | ((rt->TxLength >> 8u) & 0x0Fu));
    rt->TxFrame[1] = (uint8)(rt->TxLength & 0xFFu);
    for (uint8 i = 0u; i < CANTP_FF_DATA_LEN; i++) {
        rt->TxFrame[2u + i] = cfg->TxBuffer[i];
    }
    CanTp_SendFrame(cfg->TxPduId, rt->TxFrame, CANTP_FRAME_LEN);
    CanTp_ArmNAs(rt, cfg);      /* N_As: watchdog for the FF's TxConfirmation */

    return E_OK;
}

void CanTp_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr)
{
    uint8 channel = 0u;
    const CanTp_ChannelConfigType* cfg;
    CanTp_RuntimeType* rt;
    uint8 pci;

    if (PduInfoPtr == NULL_PTR || PduInfoPtr->SduDataPtr == NULL_PTR) {
        Det_ReportError(CANTP_MODULE_ID, 0u, CANTP_RXIND_API_ID, CANTP_E_PARAM_POINTER);
        return;
    }

    if (CanTp_Initialized == FALSE) {
        Det_ReportError(CANTP_MODULE_ID, 0u, CANTP_RXIND_API_ID, CANTP_E_UNINIT);
        return;
    }

    cfg = CanTp_FindChannelByRxPdu(RxPduId, &channel);
    if (cfg == NULL_PTR) {
        Det_ReportError(CANTP_MODULE_ID, 0u, CANTP_RXIND_API_ID, CANTP_E_PARAM_CHANNEL);
        return;
    }

    rt = &CanTp_Runtime[channel];
    pci = (uint8)((PduInfoPtr->SduDataPtr[0] >> 4u) & 0x0Fu);

    if (pci == 0x0u) {
        uint8 len = (uint8)(PduInfoPtr->SduDataPtr[0] & 0x0Fu);
        PduLengthType bufferSize = 0u;
        PduInfoType rxInfo;
        CanTp_ArmNAr(rt, cfg);   /* N_Ar watchdog for SF processing */
        BufReq_ReturnType bufResult = PduR_CanTpStartOfReception(
            RxPduId,
            PduInfoPtr,
            len,
            &bufferSize
        );
        if (bufResult != BUFREQ_OK) {
            PduR_CanTpRxIndication(RxPduId, E_NOT_OK);
            return;
        }
        rxInfo.SduDataPtr = (uint8*)&PduInfoPtr->SduDataPtr[1u];
        rxInfo.SduLength = len;
        rxInfo.MetaDataPtr = NULL_PTR;
        bufResult = PduR_CanTpCopyRxData(RxPduId, &rxInfo, &bufferSize);
        if (bufResult != BUFREQ_OK) {
            PduR_CanTpRxIndication(RxPduId, E_NOT_OK);
            return;
        }
        rt->RxLength = len;
        rt->RxIndex = len;
        rt->RxComplete = 1u;
        rt->RxState = CANTP_RX_IDLE;
        rt->ActiveRxPduId = RxPduId;
        PduR_CanTpRxIndication(RxPduId, E_OK);
        rt->ActiveRxPduId = CANTP_INVALID_PDU_ID;
        CanTp_DisarmNAr(rt);     /* SF consumed — clear N_Ar */
        return;
    }

    if (pci == 0x1u) {
        CanTp_ArmNAr(rt, cfg);   /* N_Ar watchdog covers FF→FC processing */
        uint16 len = (uint16)(((PduInfoPtr->SduDataPtr[0] & 0x0Fu) << 8u) |
                              PduInfoPtr->SduDataPtr[1]);
        PduLengthType bufferSize = 0u;
        PduInfoType rxInfo;
        BufReq_ReturnType bufResult = PduR_CanTpStartOfReception(
            RxPduId,
            PduInfoPtr,
            len,
            &bufferSize
        );
        if (bufResult != BUFREQ_OK) {
            PduR_CanTpRxIndication(RxPduId, E_NOT_OK);
            return;
        }
        rxInfo.SduDataPtr = (uint8*)&PduInfoPtr->SduDataPtr[2u];
        rxInfo.SduLength = CANTP_FF_DATA_LEN;
        rxInfo.MetaDataPtr = NULL_PTR;
        bufResult = PduR_CanTpCopyRxData(RxPduId, &rxInfo, &bufferSize);
        if (bufResult != BUFREQ_OK) {
            PduR_CanTpRxIndication(RxPduId, E_NOT_OK);
            return;
        }
        rt->RxLength = len;
        rt->RxIndex = CANTP_FF_DATA_LEN;
        rt->RxSN = 1u;
        rt->RxState = CANTP_RX_RECEIVING;
        rt->RxCfTimeout = cfg->N_CrTimeoutMs;
        rt->ActiveRxPduId = RxPduId;

        if (cfg->TxPduId != CANTP_INVALID_PDU_ID) {
            rt->TxFrame[0] = 0x30u;
            rt->TxFrame[1] = cfg->BlockSize;
            rt->TxFrame[2] = cfg->STmin;
            for (uint8 i = 3u; i < CANTP_FRAME_LEN; i++) {
                rt->TxFrame[i] = 0u;
            }
            CanTp_SendFrame(cfg->TxPduId, rt->TxFrame, CANTP_FRAME_LEN);
            CanTp_ArmNAs(rt, cfg);  /* N_As: FC frame awaits its own confirm */
        }
        CanTp_DisarmNAr(rt);        /* Receiver done processing the FF frame */
        return;
    }

    if (pci == 0x2u) {
        uint8 sn = (uint8)(PduInfoPtr->SduDataPtr[0] & 0x0Fu);
        CanTp_ArmNAr(rt, cfg);   /* N_Ar watchdog for CF processing */
        if (rt->RxState != CANTP_RX_RECEIVING || sn != rt->RxSN) {
            Det_ReportError(CANTP_MODULE_ID, 0u, CANTP_RXIND_API_ID, CANTP_E_INVALID_STATE);
            rt->RxState = CANTP_RX_IDLE;
            PduR_CanTpRxIndication(RxPduId, E_NOT_OK);
            rt->ActiveRxPduId = CANTP_INVALID_PDU_ID;
            rt->RxLength = 0u;
            rt->RxIndex = 0u;
            CanTp_DisarmNAr(rt);
            return;
        }
        uint16 remaining = (uint16)(rt->RxLength - rt->RxIndex);
        uint8 to_copy = (remaining > CANTP_CF_DATA_LEN) ? CANTP_CF_DATA_LEN : (uint8)remaining;
        PduInfoType rxInfo;
        PduLengthType bufferSize = 0u;
        rxInfo.SduDataPtr = (uint8*)&PduInfoPtr->SduDataPtr[1u];
        rxInfo.SduLength = to_copy;
        rxInfo.MetaDataPtr = NULL_PTR;
        if (PduR_CanTpCopyRxData(RxPduId, &rxInfo, &bufferSize) != BUFREQ_OK) {
            PduR_CanTpRxIndication(RxPduId, E_NOT_OK);
            rt->RxState = CANTP_RX_IDLE;
            return;
        }
        rt->RxIndex = (uint16)(rt->RxIndex + to_copy);
        rt->RxSN = (uint8)((rt->RxSN + 1u) & 0x0Fu);
        rt->RxCfTimeout = cfg->N_CrTimeoutMs;
        if (rt->RxIndex >= rt->RxLength) {
            rt->RxComplete = 1u;
            rt->RxState = CANTP_RX_IDLE;
            PduR_CanTpRxIndication(RxPduId, E_OK);
            rt->ActiveRxPduId = CANTP_INVALID_PDU_ID;
        }
        CanTp_DisarmNAr(rt);     /* CF consumed — N_Ar obligation cleared */
        return;
    }

    if (pci == 0x3u) {
        uint8 fs = (uint8)(PduInfoPtr->SduDataPtr[0] & 0x0Fu);
        if (rt->TxState != CANTP_TX_WAIT_FC) {
            return;
        }
        if (fs == 0x0u) {
            rt->TxBlockSize = PduInfoPtr->SduDataPtr[1];
            rt->TxStminTimer = PduInfoPtr->SduDataPtr[2];
            rt->TxBlockCounter = 0u;
            rt->TxState = CANTP_TX_SENDING_CF;
            rt->TxFcTimeout = 0u;
            rt->TxCfTimeout = cfg->N_CsTimeoutMs;
        } else if (fs == 0x1u) {
            rt->TxState = CANTP_TX_WAIT_FC;
        } else {
            rt->TxState = CANTP_TX_IDLE;
        }
    }
}

void CanTp_TxConfirmation(PduIdType TxPduId, Std_ReturnType result)
{
    if (CanTp_Initialized == FALSE) {
        Det_ReportError(CANTP_MODULE_ID, 0u, CANTP_TXCONF_API_ID, CANTP_E_UNINIT);
        return;
    }

    uint8 channel = 0u;
    const CanTp_ChannelConfigType* cfg = CanTp_FindChannelByTxPdu(TxPduId, &channel);
    if (cfg == NULL_PTR) {
        Det_ReportError(CANTP_MODULE_ID, 0u, CANTP_TXCONF_API_ID, CANTP_E_PARAM_CHANNEL);
        return;
    }

    CanTp_RuntimeType* rt = &CanTp_Runtime[channel];
    (void)cfg;
    /* Any frame-level ack disarms N_As — a confirmation arrived within the
     * allowed window, regardless of whether the session is complete. */
    CanTp_DisarmNAs(rt);
    if (rt->TxState == CANTP_TX_IDLE && rt->ActiveTxPduId == TxPduId) {
        PduR_CanTpTxConfirmation(TxPduId, result);
        rt->ActiveTxPduId = CANTP_INVALID_PDU_ID;
        rt->TxLength = 0u;
        rt->TxIndex = 0u;
    }
}

void CanTp_MainFunction(void)
{
    if (CanTp_Initialized == FALSE) {
        Det_ReportError(CANTP_MODULE_ID, 0u, CANTP_MAINFUNCTION_API_ID, CANTP_E_UNINIT);
        return;
    }

    for (uint8 ch = 0u; ch < CanTp_GetChannelCount(); ch++) {
        const CanTp_ChannelConfigType* cfg = &CanTp_ConfigPtr->Channels[ch];
        CanTp_RuntimeType* rt = &CanTp_Runtime[ch];

        /* ISO 15765-2 N_As: a TxConfirmation that never arrives must abort
         * the session (sender stuck on CAN layer or wire disconnected).
         * Runs before the state-specific blocks so an expired N_As takes
         * precedence over N_Bs / N_Cs timeouts. */
        if (rt->TxAsPending != 0u && rt->TxAsTimeout > 0u) {
            rt->TxAsTimeout--;
            if (rt->TxAsTimeout == 0u) {
                CanTp_DisarmNAs(rt);
                rt->TxState = CANTP_TX_IDLE;
                PduR_CanTpTxConfirmation(rt->ActiveTxPduId, E_NOT_OK);
                rt->ActiveTxPduId = CANTP_INVALID_PDU_ID;
                rt->TxLength = 0u;
                rt->TxIndex = 0u;
                rt->TxFcTimeout = 0u;
                rt->TxCfTimeout = 0u;
            }
        }

        /* ISO 15765-2 N_Ar: receiver-side processing deadline. In this
         * synchronous implementation CopyRxData returns before the tick
         * has a chance to fire, so this only trips on pathological paths
         * (PduR stuck between calls) — but the infrastructure matches the
         * async implementation variant an integrator may swap in. */
        if (rt->RxArTimeout > 0u) {
            rt->RxArTimeout--;
            if (rt->RxArTimeout == 0u && rt->RxState != CANTP_RX_IDLE) {
                rt->RxState = CANTP_RX_IDLE;
                PduR_CanTpRxIndication(rt->ActiveRxPduId, E_NOT_OK);
                rt->ActiveRxPduId = CANTP_INVALID_PDU_ID;
                rt->RxLength = 0u;
                rt->RxIndex = 0u;
                rt->RxCfTimeout = 0u;
            }
        }

        if (rt->TxState == CANTP_TX_WAIT_FC) {
            if (rt->TxFcTimeout > 0u) {
                rt->TxFcTimeout--;
            } else {
                rt->TxState = CANTP_TX_IDLE;
                PduR_CanTpTxConfirmation(rt->ActiveTxPduId, E_NOT_OK);
                rt->ActiveTxPduId = CANTP_INVALID_PDU_ID;
                rt->TxLength = 0u;
                rt->TxIndex = 0u;
            }
        }

        if (rt->TxState == CANTP_TX_SENDING_CF) {
            if (rt->TxCfTimeout > 0u) {
                rt->TxCfTimeout--;
            } else {
                rt->TxState = CANTP_TX_IDLE;
                PduR_CanTpTxConfirmation(rt->ActiveTxPduId, E_NOT_OK);
                rt->ActiveTxPduId = CANTP_INVALID_PDU_ID;
                rt->TxLength = 0u;
                rt->TxIndex = 0u;
            }
        }

        if (rt->RxState == CANTP_RX_RECEIVING) {
            if (rt->RxCfTimeout > 0u) {
                rt->RxCfTimeout--;
            } else {
                rt->RxState = CANTP_RX_IDLE;
                PduR_CanTpRxIndication(rt->ActiveRxPduId, E_NOT_OK);
                rt->ActiveRxPduId = CANTP_INVALID_PDU_ID;
                rt->RxLength = 0u;
                rt->RxIndex = 0u;
            }
        }

        if (rt->TxState == CANTP_TX_SENDING_CF) {
            if (rt->TxStminTimer > 0u) {
                rt->TxStminTimer--;
                continue;
            }

            if (rt->TxIndex >= rt->TxLength) {
                rt->TxState = CANTP_TX_IDLE;
                continue;
            }

            uint16 remaining = (uint16)(rt->TxLength - rt->TxIndex);
            uint8 to_copy = (remaining > CANTP_CF_DATA_LEN) ? CANTP_CF_DATA_LEN : (uint8)remaining;
            rt->TxFrame[0] = (uint8)(0x20u | (rt->TxSN & 0x0Fu));
            for (uint8 i = 0u; i < to_copy; i++) {
                rt->TxFrame[1u + i] = cfg->TxBuffer[rt->TxIndex + i];
            }
            for (uint8 i = (uint8)(1u + to_copy); i < CANTP_FRAME_LEN; i++) {
                rt->TxFrame[i] = 0u;
            }
            CanTp_SendFrame(cfg->TxPduId, rt->TxFrame, CANTP_FRAME_LEN);
            CanTp_ArmNAs(rt, cfg);   /* N_As: CF frame awaits TxConfirmation */

            rt->TxIndex = (uint16)(rt->TxIndex + to_copy);
            rt->TxSN = (uint8)((rt->TxSN + 1u) & 0x0Fu);
            rt->TxBlockCounter++;
            rt->TxStminTimer = cfg->STmin;
            rt->TxCfTimeout = cfg->N_CsTimeoutMs;

            if (rt->TxIndex >= rt->TxLength) {
                rt->TxState = CANTP_TX_IDLE;
            } else if (rt->TxBlockSize != 0u && rt->TxBlockCounter >= rt->TxBlockSize) {
                rt->TxState = CANTP_TX_WAIT_FC;
                rt->TxBlockCounter = 0u;
                rt->TxFcTimeout = cfg->N_BsTimeoutMs;
            }
        }
    }
}
