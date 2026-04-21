/**
 * @file CanTrcv.h
 * @brief CAN Transceiver - Header File (stub)
 * @details AUTOSAR SWS R24-11 compliant
 * @module CanTrcv
 */

#ifndef CANTRCV_H
#define CANTRCV_H

#include "Std_Types.h"
#include "CanTrcv_Types.h"

#define CANTRCV_SW_MAJOR_VERSION 1u
#define CANTRCV_SW_MINOR_VERSION 0u
#define CANTRCV_SW_PATCH_VERSION 0u

#define CANTRCV_MODULE_ID 70u

#define CANTRCV_INIT_API_ID        0u
#define CANTRCV_SET_OPMODE_API_ID  1u
#define CANTRCV_GET_OPMODE_API_ID  2u
#define CANTRCV_CHECK_WAKEUP_API_ID 3u

#define CANTRCV_E_UNINIT       0x01u
#define CANTRCV_E_PARAM_TRCV   0x02u
#define CANTRCV_E_PARAM_POINTER 0x03u
#define CANTRCV_E_PARAM_MODE   0x04u

typedef struct {
    uint8 TransceiverId;
    uint8 ControllerId;
    uint8 NetworkId;
    uint8 WakeupSource;
} CanTrcv_ChannelConfigType;

typedef struct {
    const CanTrcv_ChannelConfigType* Channels;
    uint8 ChannelCount;
} CanTrcv_ConfigType;

extern const CanTrcv_ConfigType CanTrcv_Config;

void CanTrcv_Init(const CanTrcv_ConfigType* ConfigPtr);

Std_ReturnType CanTrcv_SetOpMode(uint8 TransceiverId, CanTrcv_TrcvModeType OpMode);
Std_ReturnType CanTrcv_GetOpMode(uint8 TransceiverId, CanTrcv_TrcvModeType* OpMode);
Std_ReturnType CanTrcv_CheckWakeup(uint8 TransceiverId);

#endif /* CANTRCV_H */
