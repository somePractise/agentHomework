/* CanNm.c
 * Skeleton implementation for Can Network Management (CanNm)
 */
#include "CanNm.h"

/* Simple internal state */
static CanNm_ModeType CanNm_CurrentMode = CANNM_MODE_UNINIT;

void CanNm_Init(void)
{
    /* Minimal init: set mode to INIT */
    CanNm_CurrentMode = CANNM_MODE_INIT;
}

void CanNm_DeInit(void)
{
    /* Minimal de-init: set mode to UNINIT */
    CanNm_CurrentMode = CANNM_MODE_UNINIT;
}

void CanNm_SetMode(CanNm_ModeType mode)
{
    /* Accept only known modes in this skeleton */
    if (mode == CANNM_MODE_INIT || mode == CANNM_MODE_UNINIT) {
        CanNm_CurrentMode = mode;
    }
}
#include "CanNm.h"
#include "CanNm_Cfg.h"
#include "CanIf.h"
#include "Det.h"

typedef struct {
    Nm_StateType State;
    Nm_ModeType Mode;
    uint8 Requested;
    uint16 MsgCycleTimer;
    uint16 TimeoutTimer;
    uint16 WaitSleepTimer;
    uint16 RepeatMessageTimer;
} CanNm_RuntimeType;

static boolean CanNm_Initialized = FALSE;
static const CanNm_ConfigType* CanNm_ConfigPtr = NULL_PTR;
static CanNm_RuntimeType CanNm_Runtime[CANNM_NETWORK_COUNT];

static uint8 CanNm_GetNetworkCount(void)
{
    if (CanNm_ConfigPtr == NULL_PTR) {
        return 0u;
    }
    if (CanNm_ConfigPtr->NetworkCount > CANNM_NETWORK_COUNT) {
        return CANNM_NETWORK_COUNT;
    }
    return CanNm_ConfigPtr->NetworkCount;
}

static const CanNm_NetworkConfigType* CanNm_GetNetwork(uint8 NetworkHandle)
{
    if (CanNm_ConfigPtr == NULL_PTR || CanNm_ConfigPtr->Networks == NULL_PTR) {
        return NULL_PTR;
    }
    if (NetworkHandle >= CanNm_GetNetworkCount()) {
        return NULL_PTR;
    }
    return &CanNm_ConfigPtr->Networks[NetworkHandle];
}

static void CanNm_SendNmMessage(const CanNm_NetworkConfigType* cfg)
{
    if (cfg == NULL_PTR) {
        return;
    }
    if (cfg->TxPduId == CANNM_INVALID_PDU_ID) {
        return;
    }

    uint8 payload[8] = {0u};
    PduInfoType pduInfo;

    payload[0] = cfg->NodeId;
    pduInfo.SduDataPtr = payload;
    pduInfo.SduLength = 8u;
    pduInfo.MetaDataPtr = NULL_PTR;

    (void)CanIf_Transmit(cfg->TxPduId, &pduInfo);
}

void CanNm_Init(const CanNm_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        ConfigPtr = &CanNm_Config;
    }

    CanNm_ConfigPtr = ConfigPtr;
    for (uint8 i = 0u; i < CanNm_GetNetworkCount(); i++) {
        CanNm_Runtime[i].State = NM_STATE_BUS_SLEEP;
        CanNm_Runtime[i].Mode = NM_MODE_BUS_SLEEP;
        CanNm_Runtime[i].Requested = 0u;
        CanNm_Runtime[i].MsgCycleTimer = 0u;
        CanNm_Runtime[i].TimeoutTimer = 0u;
        CanNm_Runtime[i].WaitSleepTimer = 0u;
        CanNm_Runtime[i].RepeatMessageTimer = 0u;
    }

    CanNm_Initialized = TRUE;
}

void CanNm_NetworkRequest(uint8 NetworkHandle)
{
    if (CanNm_Initialized == FALSE) {
        Det_ReportError(CANNM_MODULE_ID, 0u, CANNM_NETWORK_REQUEST_API_ID, CANNM_E_UNINIT);
        return;
    }

    if (NetworkHandle >= CanNm_GetNetworkCount()) {
        Det_ReportError(CANNM_MODULE_ID, 0u, CANNM_NETWORK_REQUEST_API_ID, CANNM_E_PARAM_NETWORK);
        return;
    }

    CanNm_Runtime[NetworkHandle].Requested = 1u;
    CanNm_Runtime[NetworkHandle].Mode = NM_MODE_NETWORK;
    CanNm_Runtime[NetworkHandle].State = NM_STATE_REPEAT_MESSAGE;
    CanNm_Runtime[NetworkHandle].RepeatMessageTimer =
        CanNm_ConfigPtr->Networks[NetworkHandle].RepeatMessageTimeMs;
    CanNm_Runtime[NetworkHandle].TimeoutTimer =
        CanNm_ConfigPtr->Networks[NetworkHandle].TimeoutTimeMs;
}

void CanNm_NetworkRelease(uint8 NetworkHandle)
{
    if (CanNm_Initialized == FALSE) {
        Det_ReportError(CANNM_MODULE_ID, 0u, CANNM_NETWORK_RELEASE_API_ID, CANNM_E_UNINIT);
        return;
    }

    if (NetworkHandle >= CanNm_GetNetworkCount()) {
        Det_ReportError(CANNM_MODULE_ID, 0u, CANNM_NETWORK_RELEASE_API_ID, CANNM_E_PARAM_NETWORK);
        return;
    }

    CanNm_Runtime[NetworkHandle].Requested = 0u;
    CanNm_Runtime[NetworkHandle].State = NM_STATE_PREPARE_BUS_SLEEP;
    CanNm_Runtime[NetworkHandle].WaitSleepTimer =
        CanNm_ConfigPtr->Networks[NetworkHandle].WaitBusSleepTimeMs;
}

Std_ReturnType CanNm_GetState(uint8 NetworkHandle, Nm_StateType* StatePtr, Nm_ModeType* ModePtr)
{
    if (StatePtr == NULL_PTR || ModePtr == NULL_PTR) {
        Det_ReportError(CANNM_MODULE_ID, 0u, CANNM_GET_STATE_API_ID, CANNM_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (CanNm_Initialized == FALSE) {
        Det_ReportError(CANNM_MODULE_ID, 0u, CANNM_GET_STATE_API_ID, CANNM_E_UNINIT);
        return E_NOT_OK;
    }

    if (NetworkHandle >= CanNm_GetNetworkCount()) {
        Det_ReportError(CANNM_MODULE_ID, 0u, CANNM_GET_STATE_API_ID, CANNM_E_PARAM_NETWORK);
        return E_NOT_OK;
    }

    *StatePtr = CanNm_Runtime[NetworkHandle].State;
    *ModePtr = CanNm_Runtime[NetworkHandle].Mode;
    return E_OK;
}

void CanNm_MainFunction(void)
{
    if (CanNm_Initialized == FALSE) {
        Det_ReportError(CANNM_MODULE_ID, 0u, CANNM_MAINFUNCTION_API_ID, CANNM_E_UNINIT);
        return;
    }

    for (uint8 net = 0u; net < CanNm_GetNetworkCount(); net++) {
        CanNm_RuntimeType* rt = &CanNm_Runtime[net];
        const CanNm_NetworkConfigType* cfg = CanNm_GetNetwork(net);
        if (cfg == NULL_PTR) {
            continue;
        }

        if (rt->Requested != 0u) {
            if (rt->State == NM_STATE_BUS_SLEEP || rt->State == NM_STATE_PREPARE_BUS_SLEEP) {
                rt->State = NM_STATE_REPEAT_MESSAGE;
                rt->RepeatMessageTimer = cfg->RepeatMessageTimeMs;
            }

            if (rt->State == NM_STATE_REPEAT_MESSAGE) {
                if (rt->RepeatMessageTimer > 0u) {
                    rt->RepeatMessageTimer--;
                } else {
                    rt->State = NM_STATE_NORMAL_OPERATION;
                }
            }

            if (rt->MsgCycleTimer > 0u) {
                rt->MsgCycleTimer--;
            } else {
                rt->MsgCycleTimer = cfg->MsgCycleTimeMs;
                CanNm_SendNmMessage(cfg);
            }

            rt->Mode = NM_MODE_NETWORK;
            rt->TimeoutTimer = cfg->TimeoutTimeMs;
        } else {
            if (rt->TimeoutTimer > 0u) {
                rt->TimeoutTimer--;
            }
            if (rt->State == NM_STATE_NORMAL_OPERATION || rt->State == NM_STATE_REPEAT_MESSAGE) {
                if (rt->TimeoutTimer == 0u) {
                    rt->State = NM_STATE_PREPARE_BUS_SLEEP;
                    rt->WaitSleepTimer = cfg->WaitBusSleepTimeMs;
                }
            }

            if (rt->State == NM_STATE_PREPARE_BUS_SLEEP) {
                if (rt->WaitSleepTimer > 0u) {
                    rt->WaitSleepTimer--;
                } else {
                    rt->State = NM_STATE_BUS_SLEEP;
                    rt->Mode = NM_MODE_BUS_SLEEP;
                }
            }
        }
    }
}

void CanNm_RxIndication(PduIdType RxPduId, const PduInfoType* PduInfoPtr)
{
    if (PduInfoPtr == NULL_PTR) {
        Det_ReportError(CANNM_MODULE_ID, 0u, CANNM_RXIND_API_ID, CANNM_E_PARAM_POINTER);
        return;
    }

    if (CanNm_Initialized == FALSE) {
        Det_ReportError(CANNM_MODULE_ID, 0u, CANNM_RXIND_API_ID, CANNM_E_UNINIT);
        return;
    }

    for (uint8 net = 0u; net < CanNm_GetNetworkCount(); net++) {
        const CanNm_NetworkConfigType* cfg = CanNm_GetNetwork(net);
        if (cfg == NULL_PTR) {
            continue;
        }
        if (cfg->RxPduId == RxPduId) {
            CanNm_Runtime[net].TimeoutTimer = cfg->TimeoutTimeMs;
            CanNm_Runtime[net].Mode = NM_MODE_NETWORK;
            if (CanNm_Runtime[net].State == NM_STATE_BUS_SLEEP) {
                CanNm_Runtime[net].State = NM_STATE_REPEAT_MESSAGE;
                CanNm_Runtime[net].RepeatMessageTimer = cfg->RepeatMessageTimeMs;
            }
            return;
        }
    }

    Det_ReportError(CANNM_MODULE_ID, 0u, CANNM_RXIND_API_ID, CANNM_E_PARAM_PDU_ID);
}

void CanNm_TxConfirmation(PduIdType TxPduId, Std_ReturnType result)
{
    (void)result;

    if (CanNm_Initialized == FALSE) {
        Det_ReportError(CANNM_MODULE_ID, 0u, CANNM_TXCONF_API_ID, CANNM_E_UNINIT);
        return;
    }

    for (uint8 net = 0u; net < CanNm_GetNetworkCount(); net++) {
        const CanNm_NetworkConfigType* cfg = CanNm_GetNetwork(net);
        if (cfg == NULL_PTR) {
            continue;
        }
        if (cfg->TxPduId == TxPduId) {
            CanNm_Runtime[net].TimeoutTimer = cfg->TimeoutTimeMs;
            return;
        }
    }

    Det_ReportError(CANNM_MODULE_ID, 0u, CANNM_TXCONF_API_ID, CANNM_E_PARAM_PDU_ID);
}
