/**
 * @file Port_Cfg.h
 * @brief Port Driver - Configuration Header
 * @details Generated from ARXML
 */

#ifndef PORT_CFG_H
#define PORT_CFG_H

#include "Std_Types.h"
#include "Port.h"

#define PORT_VENDOR_ID          0x01u
#define PORT_MAX_PORTS          40u
#define PORT_MAX_PINS_PER_PORT  16u

#define PORT_PIN_ID(port, pin) ((Port_PinType)(((port) << 4u) | ((pin) & 0x0Fu)))

extern const Port_ConfigType Port_Config;

#endif /* PORT_CFG_H */
