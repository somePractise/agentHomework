#include "WdgM.h"
#include "WdgM_Cfg.h"
#include "WdgIf.h"
#include "Det.h"

static WdgM_ModeType WdgM_CurrentMode = WDGM_MODE_OFF;
static boolean WdgM_Initialized = FALSE;
static WdgM_GlobalStatusType WdgM_GlobalStatus = WDGM_GLOBAL_STATUS_STOPPED;
static WdgM_LocalStatusType WdgM_LocalStatus[WDGM_SUPERVISED_ENTITY_COUNT];
static uint16 WdgM_AliveCounter[WDGM_SUPERVISED_ENTITY_COUNT];
static const WdgM_ConfigType* WdgM_ConfigPtr = NULL_PTR;

static Std_ReturnType WdgM_FindEntity(WdgM_SupervisedEntityIdType seid, uint8* index)
{
    if (index == NULL_PTR || WdgM_ConfigPtr == NULL_PTR || WdgM_ConfigPtr->Entities == NULL_PTR) {
        return E_NOT_OK;
    }

    uint8 entity_count = WdgM_ConfigPtr->EntityCount;
    if (entity_count > WDGM_SUPERVISED_ENTITY_COUNT) {
        entity_count = WDGM_SUPERVISED_ENTITY_COUNT;
    }

    for (uint8 i = 0u; i < entity_count; i++) {
        if (WdgM_ConfigPtr->Entities[i].EntityId == seid) {
            *index = i;
            return E_OK;
        }
    }

    return E_NOT_OK;
}

static uint16 WdgM_GetTriggerTimeout(WdgM_ModeType mode)
{
    if (WdgM_ConfigPtr == NULL_PTR) {
        return 0u;
    }

    if (mode == WDGM_MODE_FAST) {
        return WdgM_ConfigPtr->FastTriggerTimeout;
    }
    if (mode == WDGM_MODE_SLOW) {
        return WdgM_ConfigPtr->SlowTriggerTimeout;
    }
    return 0u;
}

void WdgM_Init(const WdgM_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        Det_ReportError(WDGM_MODULE_ID, 0u, WDGM_INIT_API_ID, WDGM_E_PARAM_POINTER);
        return;
    }

    WdgM_ConfigPtr = ConfigPtr;
    WdgM_CurrentMode = ConfigPtr->DefaultMode;

    uint8 entity_count = ConfigPtr->EntityCount;
    if (entity_count > WDGM_SUPERVISED_ENTITY_COUNT) {
        entity_count = WDGM_SUPERVISED_ENTITY_COUNT;
    }

    for (uint8 i = 0u; i < entity_count; i++) {
        WdgM_AliveCounter[i] = 0u;
        WdgM_LocalStatus[i] = WDGM_LOCAL_STATUS_OK;
    }

    for (uint8 i = entity_count; i < WDGM_SUPERVISED_ENTITY_COUNT; i++) {
        WdgM_AliveCounter[i] = 0u;
        WdgM_LocalStatus[i] = WDGM_LOCAL_STATUS_DEACTIVATED;
    }

    WdgM_GlobalStatus = (WdgM_CurrentMode == WDGM_MODE_OFF)
        ? WDGM_GLOBAL_STATUS_STOPPED
        : WDGM_GLOBAL_STATUS_OK;

    WdgM_Initialized = TRUE;

    (void)WdgIf_SetMode((WdgIf_ModeType)WdgM_CurrentMode);
    if (WdgM_CurrentMode != WDGM_MODE_OFF) {
        WdgIf_SetTriggerCondition(WdgM_GetTriggerTimeout(WdgM_CurrentMode));
    }
}

Std_ReturnType WdgM_SetMode(WdgM_ModeType Mode)
{
    if (WdgM_Initialized == FALSE) {
        Det_ReportError(WDGM_MODULE_ID, 0u, WDGM_SETMODE_API_ID, WDGM_E_UNINIT);
        return E_NOT_OK;
    }

    if (Mode > WDGM_MODE_FAST) {
        Det_ReportError(WDGM_MODULE_ID, 0u, WDGM_SETMODE_API_ID, WDGM_E_PARAM_MODE);
        return E_NOT_OK;
    }

    WdgM_CurrentMode = Mode;
    WdgM_GlobalStatus = (Mode == WDGM_MODE_OFF)
        ? WDGM_GLOBAL_STATUS_STOPPED
        : WDGM_GLOBAL_STATUS_OK;

    if (WdgIf_SetMode((WdgIf_ModeType)Mode) != E_OK) {
        return E_NOT_OK;
    }

    if (Mode != WDGM_MODE_OFF) {
        WdgIf_SetTriggerCondition(WdgM_GetTriggerTimeout(Mode));
    }

    return E_OK;
}

Std_ReturnType WdgM_GetMode(WdgM_ModeType* ModePtr)
{
    if (ModePtr == NULL_PTR) {
        Det_ReportError(WDGM_MODULE_ID, 0u, WDGM_GETMODE_API_ID, WDGM_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (WdgM_Initialized == FALSE) {
        Det_ReportError(WDGM_MODULE_ID, 0u, WDGM_GETMODE_API_ID, WDGM_E_UNINIT);
        return E_NOT_OK;
    }

    *ModePtr = WdgM_CurrentMode;
    return E_OK;
}

Std_ReturnType WdgM_CheckpointReached(
    WdgM_SupervisedEntityIdType SEID,
    WdgM_CheckpointIdType CheckpointId
)
{
    uint8 index = 0u;

    (void)CheckpointId;

    if (WdgM_Initialized == FALSE) {
        Det_ReportError(WDGM_MODULE_ID, 0u, WDGM_CHECKPOINT_API_ID, WDGM_E_UNINIT);
        return E_NOT_OK;
    }

    if (WdgM_FindEntity(SEID, &index) != E_OK) {
        Det_ReportError(WDGM_MODULE_ID, 0u, WDGM_CHECKPOINT_API_ID, WDGM_E_PARAM_SEID);
        return E_NOT_OK;
    }

    if (WdgM_AliveCounter[index] < 0xFFFFu) {
        WdgM_AliveCounter[index]++;
    }

    return E_OK;
}

Std_ReturnType WdgM_GetGlobalStatus(WdgM_GlobalStatusType* StatusPtr)
{
    if (StatusPtr == NULL_PTR) {
        Det_ReportError(WDGM_MODULE_ID, 0u, WDGM_GETGLOBAL_API_ID, WDGM_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (WdgM_Initialized == FALSE) {
        Det_ReportError(WDGM_MODULE_ID, 0u, WDGM_GETGLOBAL_API_ID, WDGM_E_UNINIT);
        return E_NOT_OK;
    }

    *StatusPtr = WdgM_GlobalStatus;
    return E_OK;
}

Std_ReturnType WdgM_GetLocalStatus(
    WdgM_SupervisedEntityIdType SEID,
    WdgM_LocalStatusType* StatusPtr
)
{
    uint8 index = 0u;

    if (StatusPtr == NULL_PTR) {
        Det_ReportError(WDGM_MODULE_ID, 0u, WDGM_GETLOCAL_API_ID, WDGM_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (WdgM_Initialized == FALSE) {
        Det_ReportError(WDGM_MODULE_ID, 0u, WDGM_GETLOCAL_API_ID, WDGM_E_UNINIT);
        return E_NOT_OK;
    }

    if (WdgM_FindEntity(SEID, &index) != E_OK) {
        Det_ReportError(WDGM_MODULE_ID, 0u, WDGM_GETLOCAL_API_ID, WDGM_E_PARAM_SEID);
        return E_NOT_OK;
    }

    *StatusPtr = WdgM_LocalStatus[index];
    return E_OK;
}

void WdgM_MainFunction(void)
{
    if (WdgM_Initialized == FALSE) {
        return;
    }

    if (WdgM_CurrentMode == WDGM_MODE_OFF) {
        WdgM_GlobalStatus = WDGM_GLOBAL_STATUS_STOPPED;
        return;
    }

    boolean global_ok = TRUE;
    uint8 entity_count = (WdgM_ConfigPtr != NULL_PTR) ? WdgM_ConfigPtr->EntityCount : 0u;
    if (entity_count > WDGM_SUPERVISED_ENTITY_COUNT) {
        entity_count = WDGM_SUPERVISED_ENTITY_COUNT;
    }

    for (uint8 i = 0u; i < entity_count; i++) {
        const WdgM_EntityConfigType* cfg = &WdgM_ConfigPtr->Entities[i];
        uint16 alive = WdgM_AliveCounter[i];

        if (alive < cfg->MinAlive || alive > cfg->MaxAlive) {
            WdgM_LocalStatus[i] = WDGM_LOCAL_STATUS_FAILED;
            global_ok = FALSE;
        } else {
            WdgM_LocalStatus[i] = WDGM_LOCAL_STATUS_OK;
        }

        WdgM_AliveCounter[i] = 0u;
    }

    WdgM_GlobalStatus = global_ok ? WDGM_GLOBAL_STATUS_OK : WDGM_GLOBAL_STATUS_FAILED;
    WdgIf_SetTriggerCondition(WdgM_GetTriggerTimeout(WdgM_CurrentMode));
}

void WdgM_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
    if (versioninfo == NULL_PTR) {
        Det_ReportError(WDGM_MODULE_ID, 0u, WDGM_GETVERSION_API_ID, WDGM_E_PARAM_POINTER);
        return;
    }

    versioninfo->vendorID = 0u;
    versioninfo->moduleID = WDGM_MODULE_ID;
    versioninfo->sw_major_version = WDGM_SW_MAJOR_VERSION;
    versioninfo->sw_minor_version = WDGM_SW_MINOR_VERSION;
    versioninfo->sw_patch_version = WDGM_SW_PATCH_VERSION;
}
