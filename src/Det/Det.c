/**
 * @file Det.c
 * @brief Development Error Tracer - Implementation
 * @details AUTOSAR SWS R24-11 compliant
 * @module Det
 */

#include "Det.h"
#include "Det_Cfg.h"

/* Internal state */
static boolean Det_Initialized = FALSE;
static Det_ErrorType Det_ErrorBuffer[DET_MAX_ERROR_BUFFER];
static uint16 Det_ErrorCount = 0u;
static uint16 Det_ErrorIndex = 0u;

/**
 * @brief Initialize Development Error Tracer
 * @details SWS Requirement: Det_Init
 */
void Det_Init(void)
{
    for (uint16 i = 0u; i < DET_MAX_ERROR_BUFFER; i++) {
        Det_ErrorBuffer[i].ModuleId = 0u;
        Det_ErrorBuffer[i].InstanceId = 0u;
        Det_ErrorBuffer[i].ApiId = 0u;
        Det_ErrorBuffer[i].ErrorId = 0u;
    }

    Det_ErrorCount = 0u;
    Det_ErrorIndex = 0u;

    Det_Initialized = TRUE;
}

/**
 * @brief Report development error
 * @param ModuleId Module identifier
 * @param InstanceId Instance identifier
 * @param ApiId API identifier
 * @param ErrorId Error identifier
 * @return E_OK if error logged successfully, E_NOT_OK otherwise
 * @details SWS Requirement: Det_ReportError
 */
Std_ReturnType Det_ReportError(
    uint16 ModuleId,
    uint8 InstanceId,
    uint8 ApiId,
    uint8 ErrorId
)
{
    Std_ReturnType ret = E_OK;
    
    if (Det_Initialized == FALSE) {
        /* Det not initialized - cannot report error */
        return E_NOT_OK;
    }

    if (Det_ErrorCount < DET_MAX_ERROR_BUFFER) {
        Det_ErrorBuffer[Det_ErrorIndex].ModuleId = ModuleId;
        Det_ErrorBuffer[Det_ErrorIndex].InstanceId = InstanceId;
        Det_ErrorBuffer[Det_ErrorIndex].ApiId = ApiId;
        Det_ErrorBuffer[Det_ErrorIndex].ErrorId = ErrorId;

        Det_ErrorCount++;
        Det_ErrorIndex = (Det_ErrorIndex + 1u) % DET_MAX_ERROR_BUFFER;

        /* Optional debug hook */
        #if (DET_DEBUG_ENABLED == STD_ON)
        /* Debug output implementation */
        #endif
    } else {
        /* Buffer overflow - error lost */
        ret = E_NOT_OK;
    }
    
    return ret;
}

/**
 * @brief Get version information
 * @param versioninfo Pointer to version information structure
 * @details SWS Requirement: Det_GetVersionInfo
 */
void Det_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
    if (versioninfo != NULL_PTR) {
        versioninfo->vendorID = DET_VENDOR_ID;
        versioninfo->moduleID = DET_MODULE_ID;
        versioninfo->sw_major_version = DET_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = DET_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = DET_SW_PATCH_VERSION;
    }
}

