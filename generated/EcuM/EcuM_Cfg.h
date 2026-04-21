/**
 * @file EcuM_Cfg.h
 * @brief ECU State Manager - Configuration Header
 * @details Generated from ARXML
 */

#ifndef ECUM_CFG_H
#define ECUM_CFG_H

#include "Std_Types.h"
#include "CanSM_Types.h"
#include "EcuM.h"

#define ECUM_SHUTDOWN_TARGET_OFF_ENABLED   STD_ON
#define ECUM_SHUTDOWN_TARGET_RESET_ENABLED STD_OFF

#define ECUM_WKSOURCE_CAN_ENABLED          STD_ON
#define ECUM_WKSOURCE_POWER_ENABLED        STD_OFF

#define ECUM_DEFAULT_NETWORK               0u

extern const EcuM_ConfigType EcuM_Config;

#endif /* ECUM_CFG_H */
