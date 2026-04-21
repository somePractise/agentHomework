/**
 * @file CanIf_Cfg.h
 * @brief CAN Interface - Configuration Header
 * @details Generated from ARXML
 */

#ifndef CANIF_CFG_H
#define CANIF_CFG_H

#include "Std_Types.h"
#include "CanIf_Types.h"

#define CANIF_MAX_CONTROLLERS    1u
#define CANIF_MAX_PDU_COUNT      6u
#define CANIF_MAX_HW_HANDLES     2u

#define CANIF_CONTROLLER_ID_0    0u

#define CANIF_HTH_0             0u
#define CANIF_HRH_0             0u

#define CANIF_PDU_ID_DemoStatus 0u
#define CANIF_PDU_ID_DemoCommand 1u
#define CANIF_PDU_ID_NmTx 2u
#define CANIF_PDU_ID_NmRx 3u
#define CANIF_PDU_ID_CanTpTx 4u
#define CANIF_PDU_ID_CanTpRx 5u

extern const CanIf_ConfigType CanIf_Config;

#endif /* CANIF_CFG_H */
