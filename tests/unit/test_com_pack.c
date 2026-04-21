#include "test_framework.h"
#include "com_pack.h"
#include <string.h>
#include <stdint.h>

static void test_ComPack_Unpack_Aligned(void)
{
    uint8_t buf[8];
    memset(buf, 0, sizeof(buf));

    com_pack_bits(buf, 0u, 16u, 0xABCDu);
    uint64_t v = com_unpack_bits(buf, 0u, 16u);

    TEST_ASSERT_EQ_UINT((uint32_t)v, 0xABCDu);
}

static void test_ComPack_Unpack_Unaligned(void)
{
    uint8_t buf[8];
    memset(buf, 0, sizeof(buf));

    com_pack_bits(buf, 3u, 13u, 0x1F3Bu);
    uint64_t v = com_unpack_bits(buf, 3u, 13u);

    TEST_ASSERT_EQ_UINT((uint32_t)v, 0x1F3Bu);
}

int main(void)
{
    Test_Reset();

    (void)Test_Run("Com pack/unpack aligned", test_ComPack_Unpack_Aligned);
    (void)Test_Run("Com pack/unpack unaligned", test_ComPack_Unpack_Unaligned);

    return Test_Summary();
}
