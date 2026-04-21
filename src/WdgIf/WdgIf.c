#include "WdgIf.h"
#include "WdgIf_Cfg.h"
#include "Det.h"

static boolean WdgIf_Initialized = FALSE;
static WdgIf_ModeType WdgIf_CurrentMode = WDGIF_OFF_MODE;
static WdgIf_ModeType WdgIf_DeviceMode[WDGIF_DEVICE_COUNT];
static uint16 WdgIf_TriggerTimeout[WDGIF_DEVICE_COUNT];
static const WdgIf_ConfigType* WdgIf_ConfigPtr = NULL_PTR;

static uint16 WdgIf_SelectTimeout(const WdgIf_DeviceConfigType* device, WdgIf_ModeType mode)
{
    if (device == NULL_PTR) {
        return 0u;
    }

    if (mode == WDGIF_FAST_MODE) {
        return (device->FastTimeout != 0u) ? device->FastTimeout : device->DefaultTimeout;
    }
    if (mode == WDGIF_SLOW_MODE) {
        return (device->SlowTimeout != 0u) ? device->SlowTimeout : device->DefaultTimeout;
    }
    return device->DefaultTimeout;
}

void WdgIf_Init(const WdgIf_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        Det_ReportError(WDGIF_MODULE_ID, 0u, WDGIF_INIT_API_ID, WDGIF_E_PARAM_POINTER);
        return;
    }

    WdgIf_ConfigPtr = ConfigPtr;
    WdgIf_CurrentMode = (ConfigPtr->DeviceCount > 0u) ? ConfigPtr->Devices[0].DefaultMode : WDGIF_OFF_MODE;

    uint8 device_count = ConfigPtr->DeviceCount;
    if (device_count > WDGIF_DEVICE_COUNT) {
        device_count = WDGIF_DEVICE_COUNT;
    }

    for (uint8 i = 0u; i < device_count; i++) {
        WdgIf_DeviceMode[i] = ConfigPtr->Devices[i].DefaultMode;
        WdgIf_TriggerTimeout[i] = WdgIf_SelectTimeout(&ConfigPtr->Devices[i], WdgIf_DeviceMode[i]);
    }

    WdgIf_Initialized = TRUE;
}

Std_ReturnType WdgIf_SetMode(WdgIf_ModeType Mode)
{
    if (WdgIf_Initialized == FALSE) {
        Det_ReportError(WDGIF_MODULE_ID, 0u, WDGIF_SETMODE_API_ID, WDGIF_E_UNINIT);
        return E_NOT_OK;
    }

    if (Mode > WDGIF_FAST_MODE) {
        Det_ReportError(WDGIF_MODULE_ID, 0u, WDGIF_SETMODE_API_ID, WDGIF_E_PARAM_MODE);
        return E_NOT_OK;
    }

    WdgIf_CurrentMode = Mode;

    uint8 device_count = (WdgIf_ConfigPtr != NULL_PTR) ? WdgIf_ConfigPtr->DeviceCount : 0u;
    if (device_count > WDGIF_DEVICE_COUNT) {
        device_count = WDGIF_DEVICE_COUNT;
    }

    for (uint8 i = 0u; i < device_count; i++) {
        WdgIf_DeviceMode[i] = Mode;
        WdgIf_TriggerTimeout[i] = WdgIf_SelectTimeout(&WdgIf_ConfigPtr->Devices[i], Mode);
    }

    return E_OK;
}

Std_ReturnType WdgIf_GetMode(WdgIf_ModeType* ModePtr)
{
    if (ModePtr == NULL_PTR) {
        Det_ReportError(WDGIF_MODULE_ID, 0u, WDGIF_GETMODE_API_ID, WDGIF_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (WdgIf_Initialized == FALSE) {
        Det_ReportError(WDGIF_MODULE_ID, 0u, WDGIF_GETMODE_API_ID, WDGIF_E_UNINIT);
        return E_NOT_OK;
    }

    *ModePtr = WdgIf_CurrentMode;
    return E_OK;
}

void WdgIf_SetTriggerCondition(uint16 timeout)
{
    if (WdgIf_Initialized == FALSE) {
        Det_ReportError(WDGIF_MODULE_ID, 0u, WDGIF_SETTRIGGER_API_ID, WDGIF_E_UNINIT);
        return;
    }

    uint8 device_count = (WdgIf_ConfigPtr != NULL_PTR) ? WdgIf_ConfigPtr->DeviceCount : 0u;
    if (device_count > WDGIF_DEVICE_COUNT) {
        device_count = WDGIF_DEVICE_COUNT;
    }

    for (uint8 i = 0u; i < device_count; i++) {
        WdgIf_TriggerTimeout[i] = timeout;
    }
}

void WdgIf_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
    if (versioninfo == NULL_PTR) {
        Det_ReportError(WDGIF_MODULE_ID, 0u, WDGIF_GETVERSION_API_ID, WDGIF_E_PARAM_POINTER);
        return;
    }

    versioninfo->vendorID = 0u;
    versioninfo->moduleID = WDGIF_MODULE_ID;
    versioninfo->sw_major_version = WDGIF_SW_MAJOR_VERSION;
    versioninfo->sw_minor_version = WDGIF_SW_MINOR_VERSION;
    versioninfo->sw_patch_version = WDGIF_SW_PATCH_VERSION;
}
