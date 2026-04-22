/* Host mock — all CAN MCAL functions return safe no-op values.
 * Signatures must match Can_Arch.h exactly so host CI compiles without iLLD. */
#include "Can_Arch.h"

void           Can_Init(const Can_ConfigType *ConfigPtr)                            { (void)ConfigPtr; }
Std_ReturnType Can_SetControllerMode(uint8 ControllerId, Can_ControllerStateType t) { (void)ControllerId; (void)t; return E_OK; }
Std_ReturnType Can_GetControllerMode(uint8 ControllerId, Can_ControllerStateType *p){ (void)ControllerId; if (p) *p = CAN_CS_STOPPED; return E_OK; }
Std_ReturnType Can_GetControllerErrorState(uint8 id, Can_ErrorStateType *p)         { (void)id; if (p) *p = CAN_ERRORSTATE_ACTIVE; return E_OK; }
Std_ReturnType Can_GetControllerRxErrorCounter(uint8 id, uint8 *p)                 { (void)id; if (p) *p = 0u; return E_OK; }
Std_ReturnType Can_GetControllerTxErrorCounter(uint8 id, uint8 *p)                 { (void)id; if (p) *p = 0u; return E_OK; }
Std_ReturnType Can_Write(Can_HwHandleType hth, const Can_PduType *pdu)             { (void)hth; (void)pdu; return E_OK; }
void           Can_DisableControllerInterrupt(uint8 id)                             { (void)id; }
void           Can_EnableControllerInterrupt(uint8 id)                              { (void)id; }
boolean        Can_CheckWakeup(uint8 id)                                            { (void)id; return FALSE; }
void           Can_GetVersionInfo(Std_VersionInfoType *v)                           { (void)v; }
void           Can_MainFunction_Read(void)                                          { }
void           Can_MainFunction_Write(void)                                         { }
void           Can_MainFunction_BusOff(void)                                        { }
void           Can_MainFunction_Mode(void)                                          { }
void           Can_IsrHandler(uint8 id)                                             { (void)id; }
void           Can_RegisterCallbacks(Can_RxIndicationFuncType rx, Can_TxConfirmationFuncType tx,
                                     Can_ControllerBusOffFuncType busoff,
                                     Can_ControllerModeIndicationFuncType mode)
               { (void)rx; (void)tx; (void)busoff; (void)mode; }
