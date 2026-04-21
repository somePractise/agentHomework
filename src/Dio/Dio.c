/*
 * Dio.c
 * Minimal Dio module stub for unit testing and host integration.
 */
#include "Dio.h"
#include <string.h>

/* simple flat state: 16 pins per port, support up to 16 ports => 256 pins */
#define DIO_PORT_COUNT 16U
#define DIO_PINS_PER_PORT 16U
#define DIO_TOTAL_PINS (DIO_PORT_COUNT * DIO_PINS_PER_PORT)

static Dio_LevelType dio_state[DIO_TOTAL_PINS];

static inline unsigned idx(uint8_t port, uint8_t pin)
{
    return ((unsigned)port << 4) | ((unsigned)pin & 0x0FU);
}

void Dio_Init(void)
{
    for (unsigned i = 0; i < DIO_TOTAL_PINS; ++i) {
        dio_state[i] = DIO_LOW;
    }
}

void Dio_WritePin(uint8_t port, uint8_t pin, Dio_LevelType level)
{
    unsigned i = idx(port, pin);
    if (i < DIO_TOTAL_PINS) {
        dio_state[i] = level;
    }
}

Dio_LevelType Dio_ReadPin(uint8_t port, uint8_t pin)
{
    unsigned i = idx(port, pin);
    if (i < DIO_TOTAL_PINS) {
        return dio_state[i];
    }
    return DIO_LOW;
}
#include "Dio.h"

/*
 * Simple, portable stub implementation for Dio.
 * - This file contains minimal in-memory behavior useful for unit tests
 *   and as a starting point for hardware integration.
 * - Replace or extend with hardware register mapping in target-specific code.
 */

/* Naive flat state: index = (port << 4) | (pin & 0x0F)
 * Supports up to 16 pins per port and 256 total entries.
 */
static Dio_LevelType s_pin_states[256];

void Dio_Init(void)
{
    /* TODO: perform any required hardware initialization here */
    for (int i = 0; i < (int)(sizeof(s_pin_states) / sizeof(s_pin_states[0])); ++i) {
        s_pin_states[i] = DIO_LOW;
    }
}

void Dio_WritePin(uint8_t port, uint8_t pin, Dio_LevelType level)
{
    /* TODO: implement hardware write sequence (synchronization, locks, register writes) */
    uint16_t idx = ((uint16_t)port << 4) | (pin & 0x0Fu);
    s_pin_states[idx] = (level == DIO_HIGH) ? DIO_HIGH : DIO_LOW;
}

Dio_LevelType Dio_ReadPin(uint8_t port, uint8_t pin)
{
    /* TODO: implement hardware read (account for input configuration, buffering) */
    uint16_t idx = ((uint16_t)port << 4) | (pin & 0x0Fu);
    return s_pin_states[idx];
}
#include "Dio.h"
