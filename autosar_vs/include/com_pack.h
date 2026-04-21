#ifndef COM_PACK_H
#define COM_PACK_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Pack `bit_length` bits of `value` into `buf` starting at `start_bit`.
 * Little-endian bit ordering within bytes is used (LSB at bit 0).
 */
void com_pack_bits(uint8_t* buf, size_t start_bit, size_t bit_length, uint64_t value);

/*
 * Unpack `bit_length` bits from `buf` starting at `start_bit` and return
 * them in the least-significant bits of the returned value.
 */
uint64_t com_unpack_bits(const uint8_t* buf, size_t start_bit, size_t bit_length);

#ifdef __cplusplus
}
#endif

#endif /* COM_PACK_H */
