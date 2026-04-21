/**
 * @file Dma.c
 * @brief BSW DMA wrapper - skeleton implementation
 */

#include "Dma.h"

static boolean Dma_Initialized = FALSE;

/**
 * @brief Initialize DMA wrapper
 * @details Minimal skeleton used by host/unit tests.
 */
void Dma_Init(void)
{
    /* Mark module as initialized; real HW setup is in MCAL implementation */
    Dma_Initialized = TRUE;
}
#include "Dma.h"
