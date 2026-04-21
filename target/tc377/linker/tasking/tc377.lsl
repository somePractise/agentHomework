//****************************************************************************
//**
//**  FILE        :  tc377.lsl
//**
//**  DESCRIPTION :  LSL description: Infineon TC377 (TC37xEXT)
//**                 3 TriCore cores, 6MB PFlash, 384KB DFlash
//**
//**  NOTE        :  Memory sizes follow TC37xEXT datasheet summary.
//**                Addresses follow TC38x mapping (same TC3xx family).
//**
//****************************************************************************

#define __BMHD0_CONFIG __BMHD_GENERATE

#include "tc1v1_6_2.lsl"
#define GTM_BASE_ADDR           0xf0100000
#define GTM_MCS_COPYTABLE_SPACE vtc:linear
#define GTM_CPU_ENDIANNESS little

#ifdef    __REDEFINE_ON_CHIP_ITEMS
#define GTM_REDEFINE_ON_CHIP_ITEMS
#endif  // __REDEFINE_ON_CHIP_ITEMS

#ifndef GTM_MCS_RAM0_SIZE
# define GTM_MCS_RAM0_SIZE              0x2000
#endif

#include "gtm31_07.lsl"

#ifndef __VSTACK_XDATA
#define __VSTACK_XDATA 1k
#endif

#include "arch_scr2g.lsl"

#ifndef XC800INIT_FILL
#define XC800INIT_FILL          0
#endif

#define SCR_BASE_ADDR           0xf0240000

#ifndef    __REDEFINE_ON_CHIP_ITEMS
processor mpe
{
        derivative = tc377;
}
#endif  // __REDEFINE_ON_CHIP_ITEMS

#ifndef CSA_TC0
#define CSA_TC0         64                      /* number of context blocks tc0 */
#endif

#ifndef CSA_TC1
#define CSA_TC1         64                      /* number of context blocks tc1 */
#endif

#ifndef CSA_TC2
#define CSA_TC2         64                      /* number of context blocks tc2 */
#endif

#ifndef CSA_START_TC0
#define CSA_START_TC0   0xd0004000              /* start address of CSA tc0 */
#endif

#ifndef CSA_START_TC1
#define CSA_START_TC1   0xd0004000              /* start address of CSA tc1 */
#endif

#ifndef CSA_START_TC2
#define CSA_START_TC2   0xd0004000              /* start address of CSA tc2 */
#endif

#ifndef USTACK_TC0
#define USTACK_TC0      16k                     /* user stack size tc0 */
#endif

#ifndef USTACK_TC1
#define USTACK_TC1      1k                      /* user stack size tc1 */
#endif

#ifndef USTACK_TC2
#define USTACK_TC2      1k                      /* user stack size tc2 */
#endif

#ifndef ISTACK_TC0
#define ISTACK_TC0      1k                      /* interrupt stack size tc0 */
#endif

#ifndef ISTACK_TC1
#define ISTACK_TC1      1k                      /* interrupt stack size tc1 */
#endif

#ifndef ISTACK_TC2
#define ISTACK_TC2      1k                      /* interrupt stack size tc2 */
#endif

#ifndef XVWBUF
#define XVWBUF          0                       /* buffer used by debugger */
#endif

#ifndef INTTAB
#define INTTAB          0xa00f0000              /* start address of interrupt table */
#endif
#ifndef TRAPTAB
#define TRAPTAB         (INTTAB + 0x6000)       /* start address of trap table */
#endif

#ifndef INTTAB0
#define INTTAB0         (INTTAB)
#endif
#ifndef INTTAB1
#define INTTAB1         (INTTAB0 + 0x2000)
#endif
#ifndef INTTAB2
#define INTTAB2         (INTTAB1 + 0x2000)
#endif

#ifndef TRAPTAB0
#define TRAPTAB0        (TRAPTAB)
#endif
#ifndef TRAPTAB1
#define TRAPTAB1        (TRAPTAB0 + 0x100)
#endif
#ifndef TRAPTAB2
#define TRAPTAB2        (TRAPTAB1 + 0x100)
#endif

#ifndef RESET
#define RESET           0xa0000020              /* internal flash start address tc0 */
#endif

/***********************************/
/* Because ECLIPSE is generating Ax_START instead of Ax_START_ADDRESS */
/***********************************/
#ifndef A0_START_ADDRESS
#ifdef  A0_START
#define A0_START_ADDRESS A0_START
#endif
#endif
#ifndef A1_START_ADDRESS
#ifdef  A1_START
#define A1_START_ADDRESS A1_START
#endif
#endif
#ifndef A8_START_ADDRESS
#ifdef  A8_START
#define A8_START_ADDRESS A8_START
#endif
#endif
#ifndef A9_START_ADDRESS
#ifdef  A9_START
#define A9_START_ADDRESS A9_START
#endif
#endif
/***********************************/

derivative tc377
extends gtm31_07
{
        core tc0
        {
                architecture = TC1V1.6.2;
                space_id_offset = 100;
                copytable_space = vtc:linear;
        }

        core tc1
        {
                architecture = TC1V1.6.2;
                space_id_offset = 200;
                copytable_space = vtc:linear;
        }

        core tc2
        {
                architecture = TC1V1.6.2;
                space_id_offset = 300;
                copytable_space = vtc:linear;
        }

        core vtc
        {
                architecture = TC1V1.6.2;
                import tc0;
                import tc1;
                import tc2;
        }

        core xc800
        {
                architecture = scr2g;
        }

        bus sri
        {
                mau = 8;
                width = 32;

                // map shared addresses one-to-one to real cores and virtual core, segments starting from 0x0
                map (dest=bus:tc0:fpi_bus, src_offset=0, dest_offset=0, size=0x10000000);
                map (dest=bus:tc0:fpi_bus, src_offset=0x20000000, dest_offset=0x20000000, size=0x10000000);
                map (dest=bus:tc1:fpi_bus, src_offset=0, dest_offset=0, size=0x10000000);
                map (dest=bus:tc1:fpi_bus, src_offset=0x20000000, dest_offset=0x20000000, size=0x10000000);
                map (dest=bus:tc2:fpi_bus, src_offset=0, dest_offset=0, size=0x10000000);
                map (dest=bus:tc2:fpi_bus, src_offset=0x20000000, dest_offset=0x20000000, size=0x10000000);
                map (dest=bus:vtc:fpi_bus, src_offset=0, dest_offset=0, size=0x10000000);
                map (dest=bus:vtc:fpi_bus, src_offset=0x20000000, dest_offset=0x20000000, size=0x10000000);

                // map shared addresses one-to-one to real cores and virtual core, segments starting from 0x8
                map (dest=bus:tc0:fpi_bus, src_offset=0x80000000, dest_offset=0x80000000, size=0x40000000);
                map (dest=bus:tc1:fpi_bus, src_offset=0x80000000, dest_offset=0x80000000, size=0x40000000);
                map (dest=bus:tc2:fpi_bus, src_offset=0x80000000, dest_offset=0x80000000, size=0x40000000);
                map (dest=bus:vtc:fpi_bus, src_offset=0x80000000, dest_offset=0x80000000, size=0x40000000);

                // map shared addresses one-to-one to real cores and virtual core, segments starting from 0xe
                map (dest=bus:tc0:fpi_bus, src_offset=0xe0000000, dest_offset=0xe0000000, size=0x20000000);
                map (dest=bus:tc1:fpi_bus, src_offset=0xe0000000, dest_offset=0xe0000000, size=0x20000000);
                map (dest=bus:tc2:fpi_bus, src_offset=0xe0000000, dest_offset=0xe0000000, size=0x20000000);
                map (dest=bus:vtc:fpi_bus, src_offset=0xe0000000, dest_offset=0xe0000000, size=0x20000000);

                // map local memory
                map (dest=bus:tc0:fpi_bus, src_offset=0x70000000, dest_offset=0x70000000, size=0x00100000, priority=2, exec_priority=0);
                map (dest=bus:tc1:fpi_bus, src_offset=0x60000000, dest_offset=0x60000000, size=0x00100000, priority=2, exec_priority=0);
                map (dest=bus:tc2:fpi_bus, src_offset=0x50000000, dest_offset=0x50000000, size=0x00100000, priority=2, exec_priority=0);
                map (dest=bus:tc0:fpi_bus, src_offset=0x70100000, dest_offset=0x70100000, size=0xff00000, exec_priority=2);
                map (dest=bus:tc1:fpi_bus, src_offset=0x60100000, dest_offset=0x60100000, size=0xff00000, exec_priority=2);
                map (dest=bus:tc2:fpi_bus, src_offset=0x50100000, dest_offset=0x50100000, size=0xff00000, exec_priority=2);
                map (dest=bus:tc0:fpi_bus, src_offset=0x10000000, dest_offset=0x10000000, size=0x10000000);
                map (dest=bus:tc0:fpi_bus, src_offset=0x30000000, dest_offset=0x30000000, size=0x40000000);
                map (dest=bus:tc1:fpi_bus, src_offset=0x10000000, dest_offset=0x10000000, size=0x10000000);
                map (dest=bus:tc1:fpi_bus, src_offset=0x30000000, dest_offset=0x30000000, size=0x30000000);
                map (dest=bus:tc1:fpi_bus, src_offset=0x70000000, dest_offset=0x70000000, size=0x10000000);
                map (dest=bus:tc2:fpi_bus, src_offset=0x10000000, dest_offset=0x10000000, size=0x10000000);
                map (dest=bus:tc2:fpi_bus, src_offset=0x30000000, dest_offset=0x30000000, size=0x20000000);
                map (dest=bus:tc2:fpi_bus, src_offset=0x60000000, dest_offset=0x60000000, size=0x20000000);
                map (dest=bus:vtc:fpi_bus, src_offset=0x30000000, dest_offset=0x30000000, size=0x40000000);
                map (dest=bus:aei, src_offset=GTM_BASE_ADDR, dest_offset=0, size=0x100000000-GTM_BASE_ADDR);
                map (dest=bus:xc800:code_bus, src_offset=SCR_BASE_ADDR, dest_offset=0, size=8k);
        }

#ifndef    __REDEFINE_ON_CHIP_ITEMS
#ifndef __CPP_RUN_TIME_ENTRY_FLAG
#define __CPP_RUN_TIME_ENTRY_FLAG mem:dspr0
#endif

        section_layout :vtc:linear
        {
                group (ordered, run_addr=__CPP_RUN_TIME_ENTRY_FLAG)
                {
                        select ".data.__section_main_called";
                        select ".data.__section_dtor_finalizer";
                }
        }
#endif  // __REDEFINE_ON_CHIP_ITEMS

#ifndef    __REDEFINE_ON_CHIP_ITEMS

        memory dspr0 // Data Scratch Pad Ram CPU0
        {
                mau = 8;
                size = 240k;
                type = ram;
                map (dest=bus:tc0:fpi_bus, dest_offset=0xd0000000, size=240k, priority=1, exec_priority=0);
                map (dest=bus:sri, dest_offset=0x70000000, size=240k);
        }

        memory pspr0 // Program Scratch Pad Ram CPU0
        {
                mau = 8;
                size = 64k;
                type = ram;
                map (dest=bus:tc0:fpi_bus, dest_offset=0xc0000000, size=64k, exec_priority=1);
                map (dest=bus:sri, dest_offset=0x70100000, size=64k);
        }

        memory dspr1 // Data Scratch Pad Ram CPU1
        {
                mau = 8;
                size = 240k;
                type = ram;
                map (dest=bus:tc1:fpi_bus, dest_offset=0xd0000000, size=240k, priority=1, exec_priority=0);
                map (dest=bus:sri, dest_offset=0x60000000, size=240k);
        }

        memory pspr1 // Program Scratch Pad Ram CPU1
        {
                mau = 8;
                size = 64k;
                type = ram;
                map (dest=bus:tc1:fpi_bus, dest_offset=0xc0000000, size=64k, exec_priority=1);
                map (dest=bus:sri, dest_offset=0x60100000, size=64k);
        }

        memory dspr2 // Data Scratch Pad Ram CPU2
        {
                mau = 8;
                size = 96k;
                type = ram;
                map (dest=bus:tc2:fpi_bus, dest_offset=0xd0000000, size=96k, priority=1, exec_priority=0);
                map (dest=bus:sri, dest_offset=0x50000000, size=96k);
        }

        memory pspr2 // Program Scratch Pad Ram CPU2
        {
                mau = 8;
                size = 64k;
                type = ram;
                map (dest=bus:tc2:fpi_bus, dest_offset=0xc0000000, size=64k, exec_priority=1);
                map (dest=bus:sri, dest_offset=0x50100000, size=64k);
        }

        memory pflash0 // Program Flash CPU0
        {
                mau = 8;
                size = 3M;
                type = rom;
                map     cached (dest=bus:sri, dest_offset=0x80000000,           size=3M);
                map not_cached (dest=bus:sri, dest_offset=0xa0000000, reserved, size=3M);
        }
        memory pflash1 // Program Flash CPU1
        {
                mau = 8;
                size = 3M;
                type = rom;
                map     cached (dest=bus:sri, dest_offset=0x80300000,           size=3M);
                map not_cached (dest=bus:sri, dest_offset=0xa0300000, reserved, size=3M);
        }

        memory brom
        {
                mau = 8;
                size = 64k;
                type = reserved rom;
                map     cached (dest=bus:sri, dest_offset=0x8fff0000,           size=64k);
                map not_cached (dest=bus:sri, dest_offset=0xafff0000, reserved, size=64k);
        }

        memory dflash0
        {
                mau = 8;
                size = 384k;
                type = reserved nvram;
                map (dest=bus:sri, dest_offset=0xaf000000, size=384k);
        }

        memory dflash0_ucb
        {
                mau = 8;
                size = 24k;
                type = reserved nvram;
                map (dest=bus:sri, dest_offset=0xaf400000, size=24k);
        }

        memory dlmucpu0 // DLMU CPU0
        {
                mau = 8;
                size = 64k;
                type = ram;
                map     cached (dest=bus:sri, dest_offset=0x90000000,           size=64k);
                map not_cached (dest=bus:sri, dest_offset=0xb0000000, reserved, size=64k);
        }
        memory dlmucpu1 // DLMU CPU1
        {
                mau = 8;
                size = 64k;
                type = ram;
                map     cached (dest=bus:sri, dest_offset=0x90010000,           size=64k);
                map not_cached (dest=bus:sri, dest_offset=0xb0010000, reserved, size=64k);
        }
        memory dlmucpu2 // DLMU CPU2
        {
                mau = 8;
                size = 64k;
                type = ram;
                map     cached (dest=bus:sri, dest_offset=0x90020000,           size=64k);
                map not_cached (dest=bus:sri, dest_offset=0xb0020000, reserved, size=64k);
        }

        memory lmuram0
        {
                mau = 8;
                size = 128k;
                type = ram;
                priority = 2;
                map     cached (dest=bus:sri, dest_offset=0x90040000,           size=128k);
                map not_cached (dest=bus:sri, dest_offset=0xb0040000, reserved, size=128k);
        }

        memory dam0ram0
        {
                mau = 8;
                size = 32k;
                type = reserved ram;
                map     cached (dest=bus:sri, dest_offset=0x90400000,           size=32k);
                map not_cached (dest=bus:sri, dest_offset=0xb0400000, reserved, size=32k);
        }
        memory dam0ram1
        {
                mau = 8;
                size = 32k;
                type = reserved ram;
                map     cached (dest=bus:sri, dest_offset=0x90408000,           size=32k);
                map not_cached (dest=bus:sri, dest_offset=0xb0408000, reserved, size=32k);
        }

        memory tram
        {
                mau = 8;
                size = 8k;
                type = reserved ram;
                map     cached (dest=bus:sri, dest_offset=0x98000000,           size=8k);
                map not_cached (dest=bus:sri, dest_offset=0xb8000000, reserved, size=8k);
        }

        memory scr_iram
        {
            mau = 8;
            type = ram;
            size = 256;
            map ( dest=bus:xc800:idata_bus, src_offset=0x0, dest_offset=0x0, size=256 );
        }
        memory scr_xram
        {
            mau = 8;
            type = nvram;
            size = 8k;
            map ( dest=bus:xc800:xdata_bus, src_offset=0x0, dest_offset=0x0, size=8k );
            map ( dest=bus:xc800:code_bus, src_offset=0x0, dest_offset=0x0, size=8k );
        }
        memory scr_bootrom
        {
            mau = 8;
            type = reserved rom;
            size = 2k;
            map ( dest=bus:xc800:code_bus, src_offset=0x0, dest_offset=0xd000, size=2k );
        }

#endif  // __REDEFINE_ON_CHIP_ITEMS

        section_setup :vtc:linear
        {
#ifndef __LINKONLY__
                start_address
                (
                        run_addr = (RESET),
                        symbol = "_START"
                );
#endif
        }

        section_setup :tc0:linear
        {
                stack "ustack_tc0"
                (
                        min_size = (USTACK_TC0),
                        fixed,
                        align = 8,
                        id = 0
                );

                stack "istack_tc0"
                (
                        min_size = (ISTACK_TC0),
                        fixed,
                        align = 8,
                        id = 1
                );
        }

        section_setup :tc1:linear
        {
                stack "ustack_tc1"
                (
                        min_size = (USTACK_TC1),
                        fixed,
                        align = 8,
                        id = 2
                );

                stack "istack_tc1"
                (
                        min_size = (ISTACK_TC1),
                        fixed,
                        align = 8,
                        id = 3
                );
        }

        section_setup :tc2:linear
        {
                stack "ustack_tc2"
                (
                        min_size = (USTACK_TC2),
                        fixed,
                        align = 8,
                        id = 4
                );

                stack "istack_tc2"
                (
                        min_size = (ISTACK_TC2),
                        fixed,
                        align = 8,
                        id = 5
                );
        }

        section_layout :tc0:linear
        {
                "_lc_ue_ustack" := "_lc_ue_ustack_tc0";
                "_lc_ue_istack" := "_lc_ue_istack_tc0";
        }

        section_setup :vtc:linear
        {
                copytable
                (
                        align = 4,
                        dest = linear
                        ,
                        table
                        {
                                symbol = "_lc_ub_table_tc1";
                                space = :tc1:linear, :tc1:abs24, :tc1:abs18, :tc1:csa;
                        }
                        ,
                        table
                        {
                                symbol = "_lc_ub_table_tc2";
                                space = :tc2:linear, :tc2:abs24, :tc2:abs18, :tc2:csa;
                        }
                );

                mpu_data_table;
        }

        section_layout :tc0:csa
        {
                group  (ordered, align = 64, attributes=rw, run_addr=(CSA_START_TC0))
                        reserved "csa_tc0" (size = 64 * (CSA_TC0));
                "_lc_ub_csa_01" := "_lc_ub_csa_tc0";
                "_lc_ue_csa_01" := "_lc_ue_csa_tc0";
        }

        section_layout :tc1:csa
        {
                group  (ordered, align = 64, attributes=rw, run_addr=(CSA_START_TC1))
                        reserved "csa_tc1" (size = 64 * (CSA_TC1));
        }

        section_layout :tc2:csa
        {
                group  (ordered, align = 64, attributes=rw, run_addr=(CSA_START_TC2))
                        reserved "csa_tc2" (size = 64 * (CSA_TC2));
        }

        section_layout :vtc:linear
        {
#if (XVWBUF>0)
                group (align = 4) reserved "_xvwbuffer_" (size=XVWBUF, attributes=rw);
                "_lc_ub_xvwbuffer" = "_lc_ub__xvwbuffer_";
                "_lc_ue_xvwbuffer" = "_lc_ue__xvwbuffer_";
#endif

#ifndef __REDEFINE_BASE_ADDRESS_GROUPS
#include        "base_address_groups.lsl"
#endif

                "_SMALL_DATA_TC0" := "_SMALL_DATA_";
                "_SMALL_DATA_TC1" := "_SMALL_DATA_";
                "_SMALL_DATA_TC2" := "_SMALL_DATA_";

                "_LITERAL_DATA_TC0" := "_LITERAL_DATA_";
                "_LITERAL_DATA_TC1" := "_LITERAL_DATA_";
                "_LITERAL_DATA_TC2" := "_LITERAL_DATA_";

                "_A8_DATA_TC0" := "_A8_DATA_";
                "_A8_DATA_TC1" := "_A8_DATA_";
                "_A8_DATA_TC2" := "_A8_DATA_";

                "_A9_DATA_TC0" := "_A9_DATA_";
                "_A9_DATA_TC1" := "_A9_DATA_";
                "_A9_DATA_TC2" := "_A9_DATA_";
        }

        section_layout :vtc:linear
        {
                        "_lc_u_int_tab_tc0" = (INTTAB0);
                        "_lc_u_int_tab_tc1" = (INTTAB1);
                        "_lc_u_int_tab_tc2" = (INTTAB2);
                        "_lc_u_int_tab" = "_lc_u_int_tab_tc0";

                        group int_tab_tc0 (ordered)
                        {
#                               include "inttab0.lsl"
                        }
                        group int_tab_tc1 (ordered)
                        {
#                               include "inttab1.lsl"
                        }
                        group int_tab_tc2 (ordered)
                        {
#                               include "inttab2.lsl"
                        }

                        "_lc_u_trap_tab_tc0" = (TRAPTAB0);
                        "_lc_u_trap_tab_tc1" = (TRAPTAB1);
                        "_lc_u_trap_tab_tc2" = (TRAPTAB2);
                        "_lc_u_trap_tab" = "_lc_u_trap_tab_tc0";

                        group trap_tab_tc0 (ordered)
                        {
#                               include "traptab0.lsl"
                        }
                        group trap_tab_tc1 (ordered)
                        {
#                               include "traptab1.lsl"
                        }
                        group trap_tab_tc2 (ordered)
                        {
#                               include "traptab2.lsl"
                        }
        }

#ifndef NOXC800INIT
        section_layout :vtc:linear
        {
                group (ordered, align=4) memcopy ".rodata.xc800init" (memory = scr_xram, fill=XC800INIT_FILL);
        }
#endif
        section_layout :vtc:linear
        {
#include        "tc1v1_6_2.bmhd.lsl"
        }

#if !defined(__DISABLE_SCR_BOOT_MAGIC)
        section_layout :xc800:xdata
        {
                group(ordered, run_addr=0x1ff8)
                {
                        struct "scr_boot_magic"
                        {
                                0x55:1; 0xaa:1;
                                0x55:1; 0xaa:1;
                                0x55:1; 0xaa:1;
                                0x55:1; 0xaa:1;
                        }
                }
        }
#endif
}

//
//      The following macros are required for extmem.lsl
//
#define HAS_ON_CHIP_FLASH       // This derivative has on-chip flash
#define HAS_NO_EXTERNAL_RAM     // Exclude xram_8_a
