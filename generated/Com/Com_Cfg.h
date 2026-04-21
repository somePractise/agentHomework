/**
 * @file Com_Cfg.h
 * @brief Communication - Configuration Header
 * @details Generated from ARXML
 */

#ifndef COM_CFG_H
#define COM_CFG_H

#include "Std_Types.h"
#include "Com_Types.h"

#define COM_MAX_SIGNAL_COUNT     6u
#define COM_MAX_SIGNAL_LENGTH    2u
#define COM_MAX_PDU_LENGTH       8u
#define COM_MAX_PDU_COUNT        2u

#define COM_SIGNAL_ID_TempC 0u
#define COM_SIGNAL_ID_Vbatt 1u
#define COM_SIGNAL_ID_Tick 2u
#define COM_SIGNAL_ID_Flags 3u
#define COM_SIGNAL_ID_LedCommand 4u
#define COM_SIGNAL_ID_SleepReq 5u

#define COM_PDU_ID_DemoStatus 0u
#define COM_PDU_ID_DemoCommand 1u

extern const Com_ConfigType Com_Config;

#endif /* COM_CFG_H */
