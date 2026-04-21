#include <stdint.h>

#define CPU_PSW   0xFE04u
#define CPU_PCXI  0xFE00u
#define CPU_BIV   0xFE20u
#define CPU_BTV   0xFE24u
#define CPU_ISP   0xFE28u
#define CPU_FCX   0xFE38u
#define CPU_LCX   0xFE3Cu

#define CPU1_PC       0xF883FE08u
#define CPU2_PC       0xF885FE08u
#define CPU1_SYSCON   0xF883FE14u
#define CPU2_SYSCON   0xF885FE14u
#define CPU_SYSCON_BHALT (1u << 24)

#define TC_PSW_DEFAULT 0x00000980u

#define tc_mtcr(reg, val) __asm__ volatile ("mtcr %0, %1" :: "i"(reg), "d"(val) : "memory")
#define tc_mfcr(reg) ({ uint32_t __v; __asm__ volatile ("mfcr %0, %1" : "=d"(__v) : "i"(reg)); __v; })

static inline void tc_dsync(void)
{
    __asm__ volatile ("dsync" ::: "memory");
}

static inline void tc_isync(void)
{
    __asm__ volatile ("isync" ::: "memory");
}

static inline void tc_set_a0(uint32_t value)
{
    __asm__ volatile ("mov.a %%a0, %0" :: "d"(value));
}

static inline void tc_set_a1(uint32_t value)
{
    __asm__ volatile ("mov.a %%a1, %0" :: "d"(value));
}

static inline void tc_set_a8(uint32_t value)
{
    __asm__ volatile ("mov.a %%a8, %0" :: "d"(value));
}

static inline void tc_set_a9(uint32_t value)
{
    __asm__ volatile ("mov.a %%a9, %0" :: "d"(value));
}

static inline void tc_write32(uint32_t addr, uint32_t value)
{
    *(volatile uint32_t *)addr = value;
}

static inline uint32_t tc_read32(uint32_t addr)
{
    return *(volatile uint32_t *)addr;
}

extern uint32_t __A0_MEM[];
extern uint32_t __A1_MEM[];
extern uint32_t __A8_MEM[];
extern uint32_t __A9_MEM[];

extern uint32_t __INTTAB_CPU0[];
extern uint32_t __INTTAB_CPU1[];
extern uint32_t __INTTAB_CPU2[];
extern uint32_t __TRAPTAB_CPU0[];
extern uint32_t __TRAPTAB_CPU1[];
extern uint32_t __TRAPTAB_CPU2[];

extern uint32_t __ISTACK0[];
extern uint32_t __ISTACK1[];
extern uint32_t __ISTACK2[];

extern uint32_t __CSA0[];
extern uint32_t __CSA0_END[];
extern uint32_t __CSA1[];
extern uint32_t __CSA1_END[];
extern uint32_t __CSA2[];
extern uint32_t __CSA2_END[];

extern uint32_t __data_load_start[];
extern uint32_t __data_start[];
extern uint32_t __data_end[];
extern uint32_t __bss_start[];
extern uint32_t __bss_end[];

extern void _start_tc1(void);
extern void _start_tc2(void);

extern int main(void);

static volatile uint32_t g_tc377_core0_ready;

static void tc_init_csa(uint32_t *csa_begin, uint32_t *csa_end)
{
    uint32_t k;
    uint32_t nxt_cxi_val = 0u;
    uint32_t *prv_csa = 0u;
    uint32_t *nxt_csa = csa_begin;

    for (k = 0; k < (((uint32_t)csa_end - (uint32_t)csa_begin) / 64u); k++) {
        nxt_cxi_val = (((uint32_t)nxt_csa & (0xFU << 28)) >> 12)
                    | (((uint32_t)nxt_csa & (0xFFFFU << 6)) >> 6);

        if (k == 0u) {
            tc_mtcr(CPU_FCX, nxt_cxi_val);
        } else {
            *prv_csa = nxt_cxi_val;
        }

        prv_csa = nxt_csa;
        nxt_csa += 16;
    }

    *prv_csa = 0u;
    tc_mtcr(CPU_LCX, nxt_cxi_val);
}

static void tc_init_data_bss(void)
{
    uint32_t *src = __data_load_start;
    uint32_t *dst = __data_start;

    while (dst < __data_end) {
        *dst++ = *src++;
    }

    dst = __bss_start;
    while (dst < __bss_end) {
        *dst++ = 0u;
    }
}

static void tc_core_common_init(uint32_t inttab, uint32_t traptab, uint32_t istack,
                                uint32_t *csa_begin, uint32_t *csa_end)
{
    uint32_t pcxi = tc_mfcr(CPU_PCXI);

    tc_dsync();
    tc_mtcr(CPU_PSW, TC_PSW_DEFAULT);

    pcxi &= 0xFFF00000u;
    tc_mtcr(CPU_PCXI, pcxi);

    tc_mtcr(CPU_BTV, traptab);
    tc_mtcr(CPU_BIV, inttab);
    tc_mtcr(CPU_ISP, istack);

    tc_set_a0((uint32_t)__A0_MEM);
    tc_set_a1((uint32_t)__A1_MEM);
    tc_set_a8((uint32_t)__A8_MEM);
    tc_set_a9((uint32_t)__A9_MEM);

    tc_init_csa(csa_begin, csa_end);
    tc_isync();
}

static void tc_start_core(uint32_t pc_reg, uint32_t syscon_reg, uint32_t start_addr)
{
    tc_write32(pc_reg, start_addr);
    tc_dsync();

    uint32_t syscon = tc_read32(syscon_reg);
    syscon &= ~CPU_SYSCON_BHALT;
    tc_write32(syscon_reg, syscon);
    tc_dsync();
}

__attribute__((weak)) void core0_main(void)
{
    (void)main();
    while (1) {
    }
}

__attribute__((weak)) void core1_main(void)
{
    while (1) {
    }
}

__attribute__((weak)) void core2_main(void)
{
    while (1) {
    }
}

void core0_startup(void) __attribute__((noreturn));
void core1_startup(void) __attribute__((noreturn));
void core2_startup(void) __attribute__((noreturn));

void core0_startup(void)
{
    tc_core_common_init((uint32_t)__INTTAB_CPU0, (uint32_t)__TRAPTAB_CPU0,
                        (uint32_t)__ISTACK0, __CSA0, __CSA0_END);

    tc_init_data_bss();

    g_tc377_core0_ready = 1u;
    tc_dsync();

    tc_start_core(CPU1_PC, CPU1_SYSCON, (uint32_t)&_start_tc1);
    tc_start_core(CPU2_PC, CPU2_SYSCON, (uint32_t)&_start_tc2);

    core0_main();
}

void core1_startup(void)
{
    tc_core_common_init((uint32_t)__INTTAB_CPU1, (uint32_t)__TRAPTAB_CPU1,
                        (uint32_t)__ISTACK1, __CSA1, __CSA1_END);

    while (g_tc377_core0_ready == 0u) {
    }

    core1_main();
}

void core2_startup(void)
{
    tc_core_common_init((uint32_t)__INTTAB_CPU2, (uint32_t)__TRAPTAB_CPU2,
                        (uint32_t)__ISTACK2, __CSA2, __CSA2_END);

    while (g_tc377_core0_ready == 0u) {
    }

    core2_main();
}

void __attribute__((interrupt_handler)) __int_default(void)
{
    while (1) {
    }
}

void __trap_default(void)
{
    while (1) {
    }
}

/* BMHD0 from Infineon iLLD defaults (verify for your UCB/boot setup). */
__attribute__((section(".bmhd_0"), used))
const uint32_t tc377_bmhd_0[] = {
    0x00000000u,
    0xB3590070u,
    0x00000000u,
    0x00000000u,
    0x00000000u,
    0x00000000u,
    0x791EB864u,
    0x86E1479Bu
};
