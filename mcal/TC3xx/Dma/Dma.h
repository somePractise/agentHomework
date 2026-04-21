/**
 * @file Dma.h
 * @brief DMA Driver - Header File
 */

#ifndef DMA_H
#define DMA_H

#include "Std_Types.h"

#define DMA_SW_MAJOR_VERSION   1u
#define DMA_SW_MINOR_VERSION   0u
#define DMA_SW_PATCH_VERSION   0u

#define DMA_MODULE_ID          125u

typedef uint8 Dma_ChannelType;

typedef uint8 Dma_StatusType;
#define DMA_STATUS_IDLE       0u
#define DMA_STATUS_BUSY       1u
#define DMA_STATUS_COMPLETED  2u

void Dma_Init(void);
Std_ReturnType Dma_StartTransfer(Dma_ChannelType Channel, const void* Src, void* Dst, uint32 Length);
Dma_StatusType Dma_GetStatus(Dma_ChannelType Channel);

#endif /* DMA_H */
