/* Simple Det implementation storing recent errors for unit tests */
#include "Det.h"

/* configurable buffer size */
#ifndef AUTOSAR_VS_DET_BUFFER
#define AUTOSAR_VS_DET_BUFFER 8u
#endif

static Det_ErrorType g_buffer[AUTOSAR_VS_DET_BUFFER];
static uint16 g_count = 0u;
static uint16 g_index = 0u;
static boolean g_initialized = FALSE;

void Det_Init(void)
{
    for (uint16 i = 0u; i < AUTOSAR_VS_DET_BUFFER; ++i) {
        g_buffer[i].ModuleId = 0u;
        g_buffer[i].InstanceId = 0u;
        g_buffer[i].ApiId = 0u;
        g_buffer[i].ErrorId = 0u;
    }
    g_count = 0u;
    g_index = 0u;
    g_initialized = TRUE;
}

Std_ReturnType Det_ReportError(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId)
{
    if (g_initialized == FALSE) {
        return E_NOT_OK;
    }

    g_buffer[g_index].ModuleId = ModuleId;
    g_buffer[g_index].InstanceId = InstanceId;
    g_buffer[g_index].ApiId = ApiId;
    g_buffer[g_index].ErrorId = ErrorId;

    g_index = (uint16)((g_index + 1u) % AUTOSAR_VS_DET_BUFFER);
    if (g_count < AUTOSAR_VS_DET_BUFFER) {
        ++g_count;
    }

    return E_OK;
}

uint16 Det_GetErrorCount(void) { return g_count; }

Det_ErrorType Det_GetLastError(void)
{
    Det_ErrorType err = {0u, 0u, 0u, 0u};
    if (g_count == 0u) return err;
    uint16 idx = (g_index == 0u) ? (AUTOSAR_VS_DET_BUFFER - 1u) : (g_index - 1u);
    return g_buffer[idx];
}

void Det_Reset(void)
{
    g_count = 0u;
    g_index = 0u;
    g_initialized = FALSE;
}
