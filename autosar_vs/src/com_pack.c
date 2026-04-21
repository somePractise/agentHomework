#include "../include/com_pack.h"
#include <stddef.h>

void com_pack_bits(uint8_t* buf, size_t start_bit, size_t bit_length, uint64_t value)
{
    if (bit_length == 0 || bit_length > 64u || buf == NULL) {
        return;
    }

    for (size_t i = 0u; i < bit_length; ++i) {
        size_t pos = start_bit + i;
        size_t byte_index = pos / 8u;
        uint8_t bit_index = (uint8_t)(pos % 8u);
        uint8_t bit_val = (uint8_t)((value >> i) & 1u);
        if (bit_val)
            buf[byte_index] |= (uint8_t)(1u << bit_index);
        else
            buf[byte_index] &= (uint8_t)~(uint8_t)(1u << bit_index);
    }
}

uint64_t com_unpack_bits(const uint8_t* buf, size_t start_bit, size_t bit_length)
{
    if (bit_length == 0 || bit_length > 64u || buf == NULL) {
        return 0u;
    }

    uint64_t out = 0u;
    for (size_t i = 0u; i < bit_length; ++i) {
        size_t pos = start_bit + i;
        const uint8_t b = buf[pos / 8u];
        uint8_t bit = (uint8_t)((b >> (pos % 8u)) & 1u);
        out |= ((uint64_t)bit) << i;
    }
    return out;
}
