/**
 * @file CanTrcv_Stub.c
 * @brief Stub implementation for CanTrcv in unit tests
 */

#include "CanTrcv.h"
#include "CanTrcv_Cfg.h"
#include "CanTrcv_Stub.h"

static uint8 g_setCalled = 0u;
static uint8 g_lastId = 0u;
static CanTrcv_TrcvModeType g_lastMode = CANTRCV_TRCVMODE_NORMAL;
static Std_ReturnType g_checkWakeupResult = E_NOT_OK;

void CanTrcvStub_Reset(void)
{
    g_setCalled = 0u;
    g_lastId = 0u;
    g_lastMode = CANTRCV_TRCVMODE_NORMAL;
    g_checkWakeupResult = E_NOT_OK;
}

uint8 CanTrcvStub_SetCalled(void)
{
    return g_setCalled;
}

uint8 CanTrcvStub_LastId(void)
{
    return g_lastId;
}

CanTrcv_TrcvModeType CanTrcvStub_LastMode(void)
{
    return g_lastMode;
}

void CanTrcvStub_SetWakeupResult(Std_ReturnType result)
{
    g_checkWakeupResult = result;
}

void CanTrcv_Init(const CanTrcv_ConfigType* ConfigPtr)
{
    (void)ConfigPtr;
    CanTrcvStub_Reset();
}

Std_ReturnType CanTrcv_SetOpMode(uint8 TransceiverId, CanTrcv_TrcvModeType OpMode)
{
    if (TransceiverId >= CanTrcv_Config.ChannelCount) {
        return E_NOT_OK;
    }
    g_setCalled = 1u;
    g_lastId = TransceiverId;
    g_lastMode = OpMode;
    return E_OK;
}

Std_ReturnType CanTrcv_GetOpMode(uint8 TransceiverId, CanTrcv_TrcvModeType* OpMode)
{
    if (OpMode == NULL_PTR) {
        return E_NOT_OK;
    }
    if (TransceiverId >= CanTrcv_Config.ChannelCount) {
        return E_NOT_OK;
    }
    *OpMode = g_lastMode;
    return E_OK;
}

Std_ReturnType CanTrcv_CheckWakeup(uint8 TransceiverId)
{
    if (TransceiverId >= CanTrcv_Config.ChannelCount) {
        return E_NOT_OK;
    }
    return g_checkWakeupResult;
}
