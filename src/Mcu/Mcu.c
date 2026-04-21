/**
 * @file Mcu.c
 * @brief BSW-level MCU wrapper (skeleton)
 * @note This file provides a lightweight skeleton implementation intended
 *       as a host/build-time stub and developer starting point. The full
 *       MCAL implementation lives in mcal/TC3xx/Mcu/Mcu.c.
 */

#include "Mcu.h"
#include <stddef.h>

/* Weak attribute so MCAL implementation (if linked) can override this stub. */
#if defined(__GNUC__)
# define MCU_WEAK __attribute__((weak))
#else
# define MCU_WEAK
#endif

/* Minimal internal state for host simulation */
static const Mcu_ConfigType* Mcu_ConfigPtr = NULL;
static unsigned long Mcu_ClockFrequencies[4] = {0};

/* Simple clock configuration stub. Real register programming is platform-specific. */
static void Mcu_ConfigureClocks(const Mcu_ConfigType* cfg)
{
    if (cfg == NULL) return;
    /* Store provided frequencies for basic use by other BSW modules. */
    for (unsigned i = 0; i < (unsigned)(cfg->ClockConfigSize && cfg->ClockConfig != NULL ? cfg->ClockConfigSize : 0u); ++i) {
        const Mcu_ClockConfigType* cc = &cfg->ClockConfig[i];
        if (cc->ClockSource < (Mcu_ClockType)4u) {
            Mcu_ClockFrequencies[cc->ClockSource] = cc->ClockFrequency;
        }
    }
}

/* Public API - weak to allow MCAL to override */
void MCU_WEAK Mcu_Init(const Mcu_ConfigType* ConfigPtr)
{
    /* Basic validation */
    if (ConfigPtr == NULL) {
        return;
    }

    Mcu_ConfigPtr = ConfigPtr;
    Mcu_ConfigureClocks(ConfigPtr);
    /* TODO: integrate with DET/DEM and real register init for target platforms */
}

uint32 Mcu_GetClockFrequency(Mcu_ClockType Clock)
{
    if ((unsigned)Clock >= sizeof(Mcu_ClockFrequencies)/sizeof(Mcu_ClockFrequencies[0])) return 0u;
    return (uint32)Mcu_ClockFrequencies[Clock];
}
