/**
 * @file Port.c
 * @brief Port Driver - Implementation
 * @details AUTOSAR MCAL SWS compliant implementation for TC3xx family
 * @module Port
 * @target TC3xx (TC397, TC387, etc.)
 */

#include "Port.h"
#include "Port_Cfg.h"
#include "Port_Reg.h"
#include <stdint.h>

/* Det.h is optional - define stub if not available */
#ifndef DET_H
#define DET_MODULE_ID 15u
#define DET_INIT_API_ID 0u
static inline void Det_ReportError(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId) {
    (void)ModuleId; (void)InstanceId; (void)ApiId; (void)ErrorId;
}
#endif

/* Forward declaration for Std_VersionInfoType if not available */
#ifndef STD_TYPES_H
typedef struct {
    uint16 vendorID;
    uint16 moduleID;
    uint8 sw_major_version;
    uint8 sw_minor_version;
    uint8 sw_patch_version;
} Std_VersionInfoType;
#endif

/* Internal state */
static boolean Port_Initialized = FALSE;
static const Port_ConfigType* Port_ConfigPtr = NULL_PTR;

/**
 * @brief Get port base address
 * @param PinId Pin identifier
 * @return Port base address, NULL if invalid
 */
static volatile Port_Type* Port_GetPortBase(Port_PinType PinId)
{
    uint8 portIndex = (PinId >> 4u);  /* Extract port number */
    
    if (portIndex < PORT_MAX_PORTS) {
        return (volatile Port_Type*)((uintptr_t)(PORT0_BASE_ADDRESS + (portIndex * PORT_PORT_SIZE)));
    }
    
    return NULL_PTR;
}

/**
 * @brief Get pin number
 * @param PinId Pin identifier
 * @return Pin number (0-15)
 */
static uint8 Port_GetPinNumber(Port_PinType PinId)
{
    return PinId & 0x0Fu;
}

/**
 * @brief Initialize Port driver
 * @param ConfigPtr Pointer to configuration
 * @details AUTOSAR MCAL SWS: Port_Init
 */
void Port_Init(const Port_ConfigType* ConfigPtr)
{
    if (ConfigPtr == NULL_PTR) {
        Det_ReportError(PORT_MODULE_ID, 0u, PORT_INIT_API_ID, PORT_E_PARAM_POINTER);
        return;
    }
    
    Port_ConfigPtr = ConfigPtr;
    
    /* Configure all pins */
    for (uint8 i = 0u; i < Port_ConfigPtr->PinConfigSize; i++) {
        const Port_PinConfigType* pinConfig = &Port_ConfigPtr->PinConfig[i];
        volatile Port_Type* port = Port_GetPortBase(pinConfig->PinId);
        uint8 pinNum = Port_GetPinNumber(pinConfig->PinId);
        
        if (port == NULL_PTR) {
            Det_ReportError(PORT_MODULE_ID, pinConfig->PinId, PORT_INIT_API_ID, PORT_E_PARAM_PIN);
            continue;
        }
        
        /* Set pin mode */
        port->IOCR[pinNum].U = (uint32)pinConfig->PinMode;
        
        /* Set pin direction */
        if (pinConfig->PinDirection == PORT_PIN_OUT) {
            port->OMR.B.PS = (1u << pinNum);  /* Set output */
        } else {
            port->OMR.B.PR = (1u << pinNum);  /* Reset output (input mode) */
        }
        
        /* Set initial level (for output pins) */
        if (pinConfig->PinDirection == PORT_PIN_OUT) {
            if (pinConfig->PinLevelValue == PORT_PIN_LEVEL_HIGH) {
                port->OMR.B.PS = (1u << pinNum);
            } else {
                port->OMR.B.PR = (1u << pinNum);
            }
        }
        
        /* Pull-up/pull-down requires pad driver registers not modeled here. */
    }
    
    Port_Initialized = TRUE;
}

/**
 * @brief Set pin mode
 * @param Pin Pin identifier
 * @param Mode Pin mode
 * @details AUTOSAR MCAL SWS: Port_SetPinMode
 */
void Port_SetPinMode(
    Port_PinType Pin,
    Port_PinModeType Mode
)
{
    volatile Port_Type* port = Port_GetPortBase(Pin);
    uint8 pinNum = Port_GetPinNumber(Pin);
    
    if (port == NULL_PTR) {
        Det_ReportError(PORT_MODULE_ID, Pin, PORT_SET_PIN_MODE_API_ID, PORT_E_PARAM_PIN);
        return;
    }
    
    if (Port_Initialized == FALSE) {
        Det_ReportError(PORT_MODULE_ID, Pin, PORT_SET_PIN_MODE_API_ID, PORT_E_UNINIT);
        return;
    }
    
    if (Mode > PORT_PIN_MODE_PWM) {
        Det_ReportError(PORT_MODULE_ID, Pin, PORT_SET_PIN_MODE_API_ID, PORT_E_PARAM_MODE);
        return;
    }
    
    /* Set pin mode */
    port->IOCR[pinNum].U = (uint32)Mode;
}

void Port_SetPinDirection(
    Port_PinType Pin,
    Port_PinDirectionType Direction
)
{
    volatile Port_Type* port = Port_GetPortBase(Pin);
    uint8 pinNum = Port_GetPinNumber(Pin);

    if (port == NULL_PTR) {
        Det_ReportError(PORT_MODULE_ID, Pin, PORT_SET_PIN_DIRECTION_API_ID, PORT_E_PARAM_PIN);
        return;
    }

    if (Port_Initialized == FALSE) {
        Det_ReportError(PORT_MODULE_ID, Pin, PORT_SET_PIN_DIRECTION_API_ID, PORT_E_UNINIT);
        return;
    }

    if (Direction != PORT_PIN_IN && Direction != PORT_PIN_OUT) {
        Det_ReportError(PORT_MODULE_ID, Pin, PORT_SET_PIN_DIRECTION_API_ID, PORT_E_PARAM_MODE);
        return;
    }

    if (Direction == PORT_PIN_OUT) {
        port->OMR.B.PS = (1u << pinNum);
    } else {
        port->OMR.B.PR = (1u << pinNum);
    }
}

/**
 * @brief Refresh port configuration
 * @details AUTOSAR MCAL SWS: Port_RefreshPortDirection
 */
void Port_RefreshPortDirection(void)
{
    if (Port_Initialized == FALSE || Port_ConfigPtr == NULL_PTR) {
        return;
    }

    for (uint8 i = 0u; i < Port_ConfigPtr->PinConfigSize; i++) {
        const Port_PinConfigType* pinConfig = &Port_ConfigPtr->PinConfig[i];
        volatile Port_Type* port = Port_GetPortBase(pinConfig->PinId);
        uint8 pinNum = Port_GetPinNumber(pinConfig->PinId);

        if (port == NULL_PTR) {
            continue;
        }

        if (pinConfig->PinDirection == PORT_PIN_OUT) {
            port->OMR.B.PS = (1u << pinNum);
        } else {
            port->OMR.B.PR = (1u << pinNum);
        }
    }
}

/**
 * @brief Get version information
 * @param versioninfo Pointer to version information structure
 * @details AUTOSAR MCAL SWS: Port_GetVersionInfo
 */
void Port_GetVersionInfo(Std_VersionInfoType* versioninfo)
{
    if (versioninfo != NULL_PTR) {
        versioninfo->vendorID = PORT_VENDOR_ID;
        versioninfo->moduleID = PORT_MODULE_ID;
        versioninfo->sw_major_version = PORT_SW_MAJOR_VERSION;
        versioninfo->sw_minor_version = PORT_SW_MINOR_VERSION;
        versioninfo->sw_patch_version = PORT_SW_PATCH_VERSION;
    }
}

