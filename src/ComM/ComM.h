/**
 * @file ComM.h
 * @brief Communication Manager
 */

#ifndef COMM_H
#define COMM_H

#include "Std_Types.h"
#include "ComM_Types.h"
#include "CanSM.h"

#define COMM_MODULE_ID 12u
#define COMM_INIT_API_ID 0u
#define COMM_REQUEST_COM_MODE_API_ID 1u
#define COMM_GET_CURRENT_COM_MODE_API_ID 2u
#define COMM_MAINFUNCTION_API_ID 3u
#define COMM_BUSSM_MODE_IND_API_ID 4u

#define COMM_E_UNINIT 0x01u
#define COMM_E_PARAM_POINTER 0x02u
#define COMM_E_PARAM_NETWORK 0x03u
#define COMM_E_PARAM_MODE 0x04u

extern const ComM_ConfigType ComM_Config;

void ComM_Init(const ComM_ConfigType* ConfigPtr);
Std_ReturnType ComM_RequestComMode(NetworkHandleType network, ComM_ModeType mode);
Std_ReturnType ComM_GetCurrentComMode(NetworkHandleType network, ComM_ModeType* mode);
void ComM_MainFunction(void);
void ComM_BusSm_ModeIndication(NetworkHandleType network, ComM_ModeType mode);

#endif /* COMM_H */
