/**
 * @file Dma.c
 * @brief DMA Driver - Implementation
 */

#include "Dma.h"
#include "Dma_Cfg.h"
#include <string.h>

static Dma_StatusType Dma_Status[1];
static boolean Dma_Initialized = FALSE;

void Dma_Init(void)
{
    Dma_Status[0] = DMA_STATUS_IDLE;
    Dma_Initialized = TRUE;
}

Std_ReturnType Dma_StartTransfer(Dma_ChannelType Channel, const void* Src, void* Dst, uint32 Length)
{
    if (Channel >= 1u || Src == NULL_PTR || Dst == NULL_PTR) {
        return E_NOT_OK;
    }

    if (Dma_Initialized == FALSE) {
        return E_NOT_OK;
    }

    Dma_Status[Channel] = DMA_STATUS_BUSY;
#if DMA_HW_ENABLE
    /* Hardware transfer is not modeled in this build. */
    (void)memcpy(Dst, Src, (size_t)Length);
#else
    (void)memcpy(Dst, Src, (size_t)Length);
#endif
    Dma_Status[Channel] = DMA_STATUS_COMPLETED;
    return E_OK;
}

Dma_StatusType Dma_GetStatus(Dma_ChannelType Channel)
{
    if (Channel >= 1u) {
        return DMA_STATUS_IDLE;
    }

    return Dma_Status[Channel];
}
