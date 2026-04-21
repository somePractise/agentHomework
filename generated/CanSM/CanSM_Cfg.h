/**
 * @file CanSM_Cfg.h
 * @brief CAN State Manager - Configuration Header
 * @details Generated from ARXML
 */

#ifndef CANSM_CFG_H
#define CANSM_CFG_H

#include "Std_Types.h"
#include "CanSM_Types.h"

#define CANSM_MAX_NETWORKS       1u
#define CANSM_CONTROLLER_ID_0    0u

#define CANSM_GET_CONTROLLER_ID(network)  CANSM_CONTROLLER_ID_0
#define CANSM_BUS_OFF_RECOVERY_TIME_MS  100u
#define CANSM_MAX_BUS_OFF_RECOVERY_ATTEMPTS 3u

#define CANSM_GET_NETWORK_FROM_CONTROLLER(ControllerId)  ((NetworkHandleType)0u)

extern const CanSM_ConfigType CanSM_Config;

#endif /* CANSM_CFG_H */
