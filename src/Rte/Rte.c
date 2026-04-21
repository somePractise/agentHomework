#include "Rte.h"
#include "Com.h"
#include "Com_Cfg.h"
#include "Os_Spinlock.h"
#include "Det.h"

#define RTE_SPINLOCK_ID 1u

typedef struct {
    uint16 temp;
    uint16 vbatt;
    uint16 tick;
    uint8 flags;
    uint8 ledCommand;
    uint8 sleepReq;
    boolean initialized;
} Rte_BufferType;

static Rte_BufferType Rte_Buffer;

static void Rte_Lock(void)
{
    Os_GetSpinlock(RTE_SPINLOCK_ID);
}

static void Rte_Unlock(void)
{
    Os_ReleaseSpinlock(RTE_SPINLOCK_ID);
}

void Rte_Init(void)
{
    Rte_Lock();
    Rte_Buffer.temp = 0u;
    Rte_Buffer.vbatt = 0u;
    Rte_Buffer.tick = 0u;
    Rte_Buffer.flags = 0u;
    Rte_Buffer.ledCommand = 0u;
    Rte_Buffer.sleepReq = 0u;
    Rte_Buffer.initialized = TRUE;
    Rte_Unlock();
}

void Rte_MainFunctionTx(void)
{
    static uint16 lastTick = 0u;
    uint16 temp;
    uint16 vbatt;
    uint16 tick;
    uint8 flags;

    if (Rte_Buffer.initialized == FALSE) {
        Det_ReportError(RTE_MODULE_ID, 0u, RTE_MAINTX_API_ID, RTE_E_UNINIT);
        return;
    }

    Rte_Lock();
    temp = Rte_Buffer.temp;
    vbatt = Rte_Buffer.vbatt;
    tick = Rte_Buffer.tick;
    flags = Rte_Buffer.flags;
    Rte_Unlock();

    if ((tick % 100u) == 0u && tick != lastTick) {
        lastTick = tick;
        (void)Com_SendSignal(COM_SIGNAL_ID_TempC, &temp);
        (void)Com_SendSignal(COM_SIGNAL_ID_Vbatt, &vbatt);
        (void)Com_SendSignal(COM_SIGNAL_ID_Tick, &tick);
        (void)Com_SendSignal(COM_SIGNAL_ID_Flags, &flags);
    }

    Com_MainFunctionTx();
}

void Rte_MainFunctionRx(void)
{
    uint8 ledCmd = 0u;
    uint8 sleepReq = 0u;

    if (Rte_Buffer.initialized == FALSE) {
        Det_ReportError(RTE_MODULE_ID, 0u, RTE_MAINRX_API_ID, RTE_E_UNINIT);
        return;
    }

    Com_ReceiveSignal(COM_SIGNAL_ID_LedCommand, &ledCmd);
    Com_ReceiveSignal(COM_SIGNAL_ID_SleepReq, &sleepReq);

    Rte_Lock();
    Rte_Buffer.ledCommand = ledCmd;
    Rte_Buffer.sleepReq = sleepReq;
    Rte_Unlock();

    Com_MainFunctionRx();
}

Std_ReturnType Rte_Write_TempC(uint16 value)
{
    if (Rte_Buffer.initialized == FALSE) {
        Det_ReportError(RTE_MODULE_ID, 0u, RTE_WRITE_TEMPC_API_ID, RTE_E_UNINIT);
        return E_NOT_OK;
    }

    Rte_Lock();
    Rte_Buffer.temp = value;
    Rte_Unlock();
    return E_OK;
}

Std_ReturnType Rte_Write_Vbatt(uint16 value)
{
    if (Rte_Buffer.initialized == FALSE) {
        Det_ReportError(RTE_MODULE_ID, 0u, RTE_WRITE_VBATT_API_ID, RTE_E_UNINIT);
        return E_NOT_OK;
    }

    Rte_Lock();
    Rte_Buffer.vbatt = value;
    Rte_Unlock();
    return E_OK;
}

Std_ReturnType Rte_Write_Tick(uint16 value)
{
    if (Rte_Buffer.initialized == FALSE) {
        Det_ReportError(RTE_MODULE_ID, 0u, RTE_WRITE_TICK_API_ID, RTE_E_UNINIT);
        return E_NOT_OK;
    }

    Rte_Lock();
    Rte_Buffer.tick = value;
    Rte_Unlock();
    return E_OK;
}

Std_ReturnType Rte_Write_Flags(uint8 value)
{
    if (Rte_Buffer.initialized == FALSE) {
        Det_ReportError(RTE_MODULE_ID, 0u, RTE_WRITE_FLAGS_API_ID, RTE_E_UNINIT);
        return E_NOT_OK;
    }

    Rte_Lock();
    Rte_Buffer.flags = value;
    Rte_Unlock();
    return E_OK;
}

Std_ReturnType Rte_Read_LedCommand(uint8* value)
{
    if (value == NULL_PTR) {
        Det_ReportError(RTE_MODULE_ID, 0u, RTE_READ_LEDCMD_API_ID, RTE_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (Rte_Buffer.initialized == FALSE) {
        Det_ReportError(RTE_MODULE_ID, 0u, RTE_READ_LEDCMD_API_ID, RTE_E_UNINIT);
        return E_NOT_OK;
    }

    Rte_Lock();
    *value = Rte_Buffer.ledCommand;
    Rte_Unlock();
    return E_OK;
}

Std_ReturnType Rte_Read_SleepReq(uint8* value)
{
    if (value == NULL_PTR) {
        Det_ReportError(RTE_MODULE_ID, 0u, RTE_READ_SLEEPREQ_API_ID, RTE_E_PARAM_POINTER);
        return E_NOT_OK;
    }

    if (Rte_Buffer.initialized == FALSE) {
        Det_ReportError(RTE_MODULE_ID, 0u, RTE_READ_SLEEPREQ_API_ID, RTE_E_UNINIT);
        return E_NOT_OK;
    }

    Rte_Lock();
    *value = Rte_Buffer.sleepReq;
    Rte_Unlock();
    return E_OK;
}
