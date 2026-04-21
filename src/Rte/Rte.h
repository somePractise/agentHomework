/**
 * @file Rte.h
 * @brief Minimal RTE API for demo SWCs
 */

#ifndef RTE_H
#define RTE_H

#include "Std_Types.h"

#define RTE_E_OK E_OK
#define RTE_MODULE_ID 90u
#define RTE_INIT_API_ID 0u
#define RTE_MAINTX_API_ID 1u
#define RTE_MAINRX_API_ID 2u
#define RTE_WRITE_TEMPC_API_ID 3u
#define RTE_WRITE_VBATT_API_ID 4u
#define RTE_WRITE_TICK_API_ID 5u
#define RTE_WRITE_FLAGS_API_ID 6u
#define RTE_READ_LEDCMD_API_ID 7u
#define RTE_READ_SLEEPREQ_API_ID 8u

#define RTE_E_UNINIT 0x01u
#define RTE_E_PARAM_POINTER 0x02u

void Rte_Init(void);
void Rte_MainFunctionTx(void);
void Rte_MainFunctionRx(void);

Std_ReturnType Rte_Write_TempC(uint16 value);
Std_ReturnType Rte_Write_Vbatt(uint16 value);
Std_ReturnType Rte_Write_Tick(uint16 value);
Std_ReturnType Rte_Write_Flags(uint8 value);

Std_ReturnType Rte_Read_LedCommand(uint8* value);
Std_ReturnType Rte_Read_SleepReq(uint8* value);

#endif /* RTE_H */
