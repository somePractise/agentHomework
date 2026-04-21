/**
 * @file Det.h
 * @brief Development Error Tracer - Header File
 * @details AUTOSAR SWS R24-11 compliant
 * @module Det
 */

#ifndef DET_H
#define DET_H

#include "Std_Types.h"
#include "Det_Cfg.h"

/* Module Version Information */
#define DET_SW_MAJOR_VERSION    1u
#define DET_SW_MINOR_VERSION    0u
#define DET_SW_PATCH_VERSION    0u

/* Module ID */
#define DET_MODULE_ID           15u

/* API IDs */
#define DET_INIT_API_ID         0u
#define DET_REPORT_ERROR_API_ID 1u
#define DET_GET_VERSION_INFO_API_ID 2u

/* Error IDs */
#define DET_E_UNINIT            0x01u
#define DET_E_PARAM_POINTER     0x02u
#define DET_E_PARAM_VALUE       0x03u

/**
 * @brief Error information structure
 */
typedef struct {
    uint16 ModuleId;
    uint8 InstanceId;
    uint8 ApiId;
    uint8 ErrorId;
} Det_ErrorType;

/**
 * @brief Initialize Development Error Tracer
 * @details SWS Requirement: Det_Init
 * @todo Implement error buffer initialization
 * @todo Initialize error counter
 */
void Det_Init(void);

/**
 * @brief Report development error
 * @param ModuleId Module identifier
 * @param InstanceId Instance identifier
 * @param ApiId API identifier
 * @param ErrorId Error identifier
 * @return E_OK if error logged successfully, E_NOT_OK otherwise
 * @details SWS Requirement: Det_ReportError
 * @todo Implement error logging to buffer
 * @todo Implement error counter increment
 * @todo Add debug output (if enabled)
 */
Std_ReturnType Det_ReportError(
    uint16 ModuleId,
    uint8 InstanceId,
    uint8 ApiId,
    uint8 ErrorId
);

/**
 * @brief Get version information
 * @param versioninfo Pointer to version information structure
 * @details SWS Requirement: Det_GetVersionInfo
 * @todo Implement version information retrieval
 */
void Det_GetVersionInfo(Std_VersionInfoType* versioninfo);

#endif /* DET_H */

