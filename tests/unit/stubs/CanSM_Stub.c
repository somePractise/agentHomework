#include "CanSM.h"

void CanSM_Init(const CanSM_ConfigType* ConfigPtr)
{
    (void)ConfigPtr;
}

Std_ReturnType CanSM_RequestComMode(NetworkHandleType network, ComM_ModeType mode)
{
    (void)network;
    (void)mode;
    return E_OK;
}

Std_ReturnType CanSM_GetCurrentComMode(NetworkHandleType network, ComM_ModeType* mode)
{
    (void)network;
    if (mode == NULL_PTR) {
        return E_NOT_OK;
    }
    *mode = COMM_NO_COMMUNICATION;
    return E_OK;
}

void CanSM_MainFunction(void)
{
}

void CanSM_ControllerBusOff(uint8 ControllerId)
{
    (void)ControllerId;
}

void CanSM_ControllerModeIndication(uint8 ControllerId, CanIf_ControllerModeType ControllerMode)
{
    (void)ControllerId;
    (void)ControllerMode;
}

void CanSM_TransceiverModeIndication(NetworkHandleType network, CanTrcv_TrcvModeType TransceiverMode)
{
    (void)network;
    (void)TransceiverMode;
}

Std_ReturnType CanSM_CheckWakeup(NetworkHandleType network)
{
    (void)network;
    return E_NOT_OK;
}
