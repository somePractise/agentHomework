/**
 * @file Port.h
 * @brief Port Driver - Header File
 * @details AUTOSAR MCAL SWS compliant implementation for TC3xx family
 * @module Port
 * @target TC3xx (TC397, TC387, etc.)
 */

#ifndef PORT_H
#define PORT_H

#include "Std_Types.h"

/* Module Version Information */
#define PORT_SW_MAJOR_VERSION   1u
#define PORT_SW_MINOR_VERSION   0u
#define PORT_SW_PATCH_VERSION   0u

/* Module ID */
#define PORT_MODULE_ID          31u

/* API IDs */
#define PORT_INIT_API_ID        0u
#define PORT_SET_PIN_MODE_API_ID 1u
#define PORT_SET_PIN_DIRECTION_API_ID 2u

/* Error IDs */
#define PORT_E_UNINIT           0x01u
#define PORT_E_PARAM_POINTER    0x02u
#define PORT_E_PARAM_PIN        0x03u
#define PORT_E_PARAM_MODE       0x04u

/* Port Pin Type */
typedef uint16 Port_PinType;

/* Port Pin Mode Type */
typedef uint8 Port_PinModeType;
#define PORT_PIN_MODE_CAN       0x00u
#define PORT_PIN_MODE_GPIO      0x01u
#define PORT_PIN_MODE_ALT1      0x02u
#define PORT_PIN_MODE_ALT2      0x03u
#define PORT_PIN_MODE_ALT3      0x04u
#define PORT_PIN_MODE_ANALOG    0x05u
#define PORT_PIN_MODE_PWM       0x06u


/* Port Pin Direction Type */
typedef uint8 Port_PinDirectionType;
#define PORT_PIN_IN             0x00u
#define PORT_PIN_OUT            0x01u

/* Port Pin Level Type */
typedef uint8 Port_PinLevelType;
#define PORT_PIN_LEVEL_LOW      0x00u
#define PORT_PIN_LEVEL_HIGH     0x01u

/* Port Pin Configuration Type */
typedef struct {
    Port_PinType PinId;
    Port_PinModeType PinMode;
    Port_PinDirectionType PinDirection;
    Port_PinLevelType PinLevelValue;
    boolean PinPullUp;
    boolean PinPullDown;
} Port_PinConfigType;

/* Configuration Type */
typedef struct {
    const Port_PinConfigType* PinConfig;
    uint8 PinConfigSize;
} Port_ConfigType;

/**
 * @brief Initialize Port driver
 * @param ConfigPtr Pointer to configuration
 * @details AUTOSAR MCAL SWS: Port_Init
 */
void Port_Init(const Port_ConfigType* ConfigPtr);

/**
 * @brief Set pin mode
 * @param Pin Pin identifier
 * @param Mode Pin mode
 * @details AUTOSAR MCAL SWS: Port_SetPinMode
 */
void Port_SetPinMode(
    Port_PinType Pin,
    Port_PinModeType Mode
);

/**
 * @brief Set pin direction
 * @param Pin Pin identifier
 * @param Direction Pin direction
 * @details AUTOSAR MCAL SWS: Port_SetPinDirection
 */
void Port_SetPinDirection(
    Port_PinType Pin,
    Port_PinDirectionType Direction
);

/**
 * @brief Refresh port configuration
 * @details AUTOSAR MCAL SWS: Port_RefreshPortDirection
 */
void Port_RefreshPortDirection(void);

/**
 * @brief Get version information
 * @param versioninfo Pointer to version information structure
 * @details AUTOSAR MCAL SWS: Port_GetVersionInfo
 */
void Port_GetVersionInfo(Std_VersionInfoType* versioninfo);

#endif /* PORT_H */

