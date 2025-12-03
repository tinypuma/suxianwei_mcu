/*
 * Copyright (c) 2019 Nuclei Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
/******************************************************************************
 * \file     startup_demosoc.S
 * \brief    NMSIS Nuclei N/NX Class Core based Core Device Startup File for
 *  Nuclei Demo SoC which support Nuclei N/NX class cores
 * \version  V1.00
 * \date     17. Dec 2019
 *
 ******************************************************************************/

#include "riscv_encoding.h"
#include "gc90xx_cpu_core.h"

.macro DECLARE_INT_HANDLER  INT_HDL_NAME
#if defined(__riscv_xlen) && (__riscv_xlen == 32)
    .word \INT_HDL_NAME
#else
    .dword \INT_HDL_NAME
#endif
.endm

/*
 * === Different Download and Running Mode ===
 * flashxip: Program will to be download into flash and run directly in Flash
 * flash: Program will be download into flash, when running, program will be copied to ilm/ram and run in ilm/ram
 * ilm: Program will be download into ilm/ram and run directly in ilm/ram, program lost when poweroff
 */

/*** Vector Table Code Section ***/
    /*
     * Put the interrupt vectors in this section according to the run mode:
     * FlashXIP: .vtable
     * ILM: .vtable
     * Flash: .vtable_ilm
     */
//#if defined(DOWNLOAD_MODE) && (DOWNLOAD_MODE == DOWNLOAD_MODE_FLASH)
    .section .vtable_ilm
//#else
//    .section .vtable
//#endif

    .weak  eclic_msip_handler
    .weak  eclic_mtip_handler
    .weak  CANFD0_IRQHandler
    .weak  CANFD1_IRQHandler
    .weak  TIM0_IRQHandler
    .weak  TIM1_IRQHandler
    .weak  TIM2_IRQHandler
    .weak  TIM3_IRQHandler
    .weak  TIM4_IRQHandler
    .weak  TIM5_IRQHandler
    .weak  TIM6_IRQHandler
#if (defined CPU_CORE_0)
    .weak  CPU0_EVENT_IRQHandler
    .weak  I2S_IRQHandler
    .weak  H264_PP_IRQHandler
    .weak  TIM10_IRQHandler
    .weak  AHMI_CORE_IRQHandler
    .weak  DISPLAY_IRQHandler
    .weak  VIDEO_CAP_IRQHandler
    .weak  WDG_CPU1_IRQHandler
    .weak  H264_IRQHandler
#elif (defined CPU_CORE_1)
    .weak  CPU1_EVENT_IRQHandler
    .weak  I2S_IRQHandler
    .weak  eclic_irq30_handler
    .weak  eclic_irq31_handler
    .weak  eclic_irq32_handler
    .weak  eclic_irq33_handler
    .weak  eclic_irq34_handler
    .weak  eclic_irq35_handler
    .weak  eclic_irq36_handler
#else
    #error cpu core error
#endif
    .weak  FIREWALL0TO1_IRQHandler
    .weak  FIREWALL1TO0_IRQHandler
    .weak  DC_FIREWALL_IRQHandler
    .weak  WDG_CPU1RST_IRQHandler
    .weak  MUSBHFSC_IRQHandler
    .weak  GPIOA_EXTI_IRQHandler
    .weak  GPIOB_EXTI_IRQHandler
    .weak  GPIOC_EXTI_IRQHandler
    .weak  GPIOD_EXTI_IRQHandler
    .weak  MAC_PTP_IRQHandler
    .weak  I2C0_IRQHandler
    .weak  I2C1_IRQHandler
    .weak  I2C2_IRQHandler
    .weak  I2C3_IRQHandler
    .weak  UART0_IRQHandler
    .weak  UART1_IRQHandler
    .weak  UART2_IRQHandler
    .weak  UART3_IRQHandler
    .weak  UART4_IRQHandler
    .weak  SPI0_IRQHandler
    .weak  SPI1_IRQHandler
    .weak  SPI2_IRQHandler
    .weak  SPI3_IRQHandler
    .weak  SPI4_IRQHandler
    .weak  AUDIO_CODEC_IRQHandler
    .weak  ADC0_IRQHandler
    .weak  ADC1_IRQHandler
    .weak  MOTOR_IRQHandler
    .weak  WDG_CPU0_IRQHandler
    .weak  SXDLA_IRQHandler
    .weak  QSPI_IRQHandler
    .weak  MAC_IRQHandler
    .weak  RTC_IRQHandler
    .weak  SHARE_MEMORY_IRQHandler
    .weak  SDIO_IRQHandler
    .weak  USB_OTG_IRQHandler
    .weak  DMA_IRQHandler
    .weak  DRAM_CACHE_IRQHandler
    .weak  CAN2_IRQHandler
    .weak  CAN3_IRQHandler
    .weak  UART5_IRQHandler
    .weak  eclic_irq78_handler
#if (defined CPU_CORE_1)
    .weak  eclic_irq79_handler
    .weak  eclic_irq80_handler
    .weak  eclic_irq81_handler
    .weak  eclic_irq82_handler
    .weak  eclic_irq83_handler
    .weak  eclic_irq84_handler
    .weak  eclic_irq85_handler
    .weak  eclic_irq86_handler
    .weak  eclic_irq87_handler
    .weak  eclic_irq88_handler
    .weak  eclic_irq89_handler
    .weak  eclic_irq90_handler
    .weak  eclic_irq91_handler
    .weak  H264_PP_IRQHandler
    .weak  TIM10_IRQHandler
    .weak  AHMI_CORE_IRQHandler
    .weak  DISPLAY_IRQHandler
    .weak  VIDEO_CAP_IRQHandler
    .weak  WDG_CPU1_IRQHandler
    .weak  H264_IRQHandler
#endif

    .globl vector_base
    .type vector_base, @object
vector_base:
//#if defined(DOWNLOAD_MODE) && (DOWNLOAD_MODE != DOWNLOAD_MODE_FLASH)
    j Reset_Handler                                                /* 0: Reserved, Jump to Reset_Handler when reset for ILM/FlashXIP mode.*/
    .align LOG_REGBYTES                                     /*    Need to align 4 byte for RV32, 8 Byte for RV64 */
//#else
//    DECLARE_INT_HANDLER     default_intexc_handler          /* 0: Reserved, default handler for Flash download mode */
//#endif
    DECLARE_INT_HANDLER     default_intexc_handler          /* 1: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 2: Reserved */
    DECLARE_INT_HANDLER     eclic_msip_handler              /* 3: Machine software interrupt */

    DECLARE_INT_HANDLER     default_intexc_handler          /* 4: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 5: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 6: Reserved */
    DECLARE_INT_HANDLER     eclic_mtip_handler              /* 7: Machine timer interrupt */

    DECLARE_INT_HANDLER     default_intexc_handler          /* 8: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 9: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 10: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 11: Reserved */

    DECLARE_INT_HANDLER     default_intexc_handler          /* 12: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 13: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 14: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 15: Reserved */

    DECLARE_INT_HANDLER     default_intexc_handler          /* 16: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 17: Reserved */
    DECLARE_INT_HANDLER     default_intexc_handler          /* 18: Reserved */
    DECLARE_INT_HANDLER     CANFD0_IRQHandler               /* 19: Interrupt 19 */

    DECLARE_INT_HANDLER     CANFD1_IRQHandler               /* 20: Interrupt 20 */
    DECLARE_INT_HANDLER     TIM0_IRQHandler                 /* 21: Interrupt 21 */
    DECLARE_INT_HANDLER     TIM1_IRQHandler                 /* 22: Interrupt 22 */
    DECLARE_INT_HANDLER     TIM2_IRQHandler                 /* 23: Interrupt 23 */

    DECLARE_INT_HANDLER     TIM3_IRQHandler                 /* 24: Interrupt 24 */
    DECLARE_INT_HANDLER     TIM4_IRQHandler                 /* 25: Interrupt 25 */
    DECLARE_INT_HANDLER     TIM5_IRQHandler                 /* 26: Interrupt 26 */
    DECLARE_INT_HANDLER     TIM6_IRQHandler                 /* 27: Interrupt 27 */

#if (defined CPU_CORE_0)
    DECLARE_INT_HANDLER     CPU0_EVENT_IRQHandler           /* 28: Interrupt 28 */
    DECLARE_INT_HANDLER     I2S_IRQHandler                  /* 29: Interrupt 29 */
    DECLARE_INT_HANDLER     H264_PP_IRQHandler              /* 30: Interrupt 30 */
    DECLARE_INT_HANDLER     TIM10_IRQHandler                /* 31: Interrupt 31 */
    DECLARE_INT_HANDLER     AHMI_CORE_IRQHandler            /* 32: Interrupt 32 */
    DECLARE_INT_HANDLER     DISPLAY_IRQHandler              /* 33: Interrupt 33 */
    DECLARE_INT_HANDLER     VIDEO_CAP_IRQHandler            /* 34: Interrupt 34 */

    DECLARE_INT_HANDLER     WDG_CPU1_IRQHandler             /* 35: Interrupt 35 */
    DECLARE_INT_HANDLER     H264_IRQHandler                 /* 36: Interrupt 36 */
#elif (defined CPU_CORE_1)
    DECLARE_INT_HANDLER     CPU1_EVENT_IRQHandler           /* 28: Interrupt 28 */
    DECLARE_INT_HANDLER     I2S_IRQHandler                  /* 29: Interrupt 29 */
    DECLARE_INT_HANDLER     eclic_irq30_handler             /* 30: Interrupt 30 */
    DECLARE_INT_HANDLER     eclic_irq31_handler             /* 31: Interrupt 31 */

    DECLARE_INT_HANDLER     eclic_irq32_handler             /* 32: Interrupt 32 */
    DECLARE_INT_HANDLER     eclic_irq33_handler             /* 33: Interrupt 33 */
    DECLARE_INT_HANDLER     eclic_irq34_handler             /* 34: Interrupt 34 */
    DECLARE_INT_HANDLER     eclic_irq35_handler             /* 35: Interrupt 35 */

    DECLARE_INT_HANDLER     eclic_irq36_handler             /* 36: Interrupt 36 */
#else
    #error cpu core error
#endif
    DECLARE_INT_HANDLER     FIREWALL0TO1_IRQHandler         /* 37: Interrupt 37 */
    DECLARE_INT_HANDLER     FIREWALL1TO0_IRQHandler         /* 38: Interrupt 38 */
    DECLARE_INT_HANDLER     DC_FIREWALL_IRQHandler          /* 39: Interrupt 39 */

    DECLARE_INT_HANDLER     WDG_CPU1RST_IRQHandler          /* 40: Interrupt 40 */
    DECLARE_INT_HANDLER     MUSBHFSC_IRQHandler             /* 41: Interrupt 41 */
    DECLARE_INT_HANDLER     GPIOA_EXTI_IRQHandler           /* 42: Interrupt 42 */
    DECLARE_INT_HANDLER     GPIOB_EXTI_IRQHandler           /* 43: Interrupt 43 */

    DECLARE_INT_HANDLER     GPIOC_EXTI_IRQHandler           /* 44: Interrupt 44 */
    DECLARE_INT_HANDLER     GPIOD_EXTI_IRQHandler           /* 45: Interrupt 45 */
    DECLARE_INT_HANDLER     MAC_PTP_IRQHandler              /* 46: Interrupt 46 */
    DECLARE_INT_HANDLER     I2C0_IRQHandler                 /* 47: Interrupt 47 */

    DECLARE_INT_HANDLER     I2C1_IRQHandler                 /* 48: Interrupt 48 */
    DECLARE_INT_HANDLER     I2C2_IRQHandler                 /* 49: Interrupt 49 */
    DECLARE_INT_HANDLER     I2C3_IRQHandler                 /* 50: Interrupt 50 */
    DECLARE_INT_HANDLER     UART0_IRQHandler                /* 51: Interrupt 51 */

    DECLARE_INT_HANDLER     UART1_IRQHandler                /* 52: Interrupt 52 */
    DECLARE_INT_HANDLER     UART2_IRQHandler                /* 53: Interrupt 53 */
    DECLARE_INT_HANDLER     UART3_IRQHandler                /* 54: Interrupt 54 */
    DECLARE_INT_HANDLER     UART4_IRQHandler                /* 55: Interrupt 55 */

    DECLARE_INT_HANDLER     SPI0_IRQHandler                 /* 56: Interrupt 56 */
    DECLARE_INT_HANDLER     SPI1_IRQHandler                 /* 57: Interrupt 57 */
    DECLARE_INT_HANDLER     SPI2_IRQHandler                 /* 58: Interrupt 58 */
    DECLARE_INT_HANDLER     SPI3_IRQHandler                 /* 59: Interrupt 59 */

    DECLARE_INT_HANDLER     SPI4_IRQHandler                 /* 60: Interrupt 60 */
    DECLARE_INT_HANDLER     AUDIO_CODEC_IRQHandler          /* 61: Interrupt 61 */
    DECLARE_INT_HANDLER     ADC0_IRQHandler                 /* 62: Interrupt 62 */
    DECLARE_INT_HANDLER     ADC1_IRQHandler                 /* 63: Interrupt 63 */

    DECLARE_INT_HANDLER     MOTOR_IRQHandler                /* 64: Interrupt 64 */
    DECLARE_INT_HANDLER     WDG_CPU0_IRQHandler             /* 65: Interrupt 65 */
    DECLARE_INT_HANDLER     SXDLA_IRQHandler                /* 66: Interrupt 66 */
    DECLARE_INT_HANDLER     QSPI_IRQHandler                 /* 67: Interrupt 67 */

    DECLARE_INT_HANDLER     MAC_IRQHandler                  /* 68: Interrupt 68 */
    DECLARE_INT_HANDLER     RTC_IRQHandler                  /* 69: Interrupt 69 */
    DECLARE_INT_HANDLER     SHARE_MEMORY_IRQHandler         /* 70: Interrupt 70 */
    DECLARE_INT_HANDLER     SDIO_IRQHandler                 /* 71: Interrupt 71 */

    DECLARE_INT_HANDLER     USB_OTG_IRQHandler              /* 72: Interrupt 72 */
    DECLARE_INT_HANDLER     DMA_IRQHandler                  /* 73: Interrupt 73 */
    DECLARE_INT_HANDLER     DRAM_CACHE_IRQHandler           /* 74: Interrupt 74 */
    DECLARE_INT_HANDLER     CAN2_IRQHandler                 /* 75: Interrupt 75 */

    DECLARE_INT_HANDLER     CAN3_IRQHandler                 /* 76: Interrupt 76 */
    DECLARE_INT_HANDLER     UART5_IRQHandler                /* 77: Interrupt 77 */
    DECLARE_INT_HANDLER     eclic_irq78_handler             /* 78: Interrupt 78 */
#if (defined CPU_CORE_1)
    DECLARE_INT_HANDLER     eclic_irq79_handler             /* 79: Interrupt 79 */

    DECLARE_INT_HANDLER     eclic_irq80_handler             /* 80: Interrupt 80 */
    DECLARE_INT_HANDLER     eclic_irq81_handler             /* 81: Interrupt 81 */
    DECLARE_INT_HANDLER     eclic_irq82_handler             /* 82: Interrupt 82 */
    DECLARE_INT_HANDLER     eclic_irq83_handler             /* 83: Interrupt 83 */

    DECLARE_INT_HANDLER     eclic_irq84_handler             /* 84: Interrupt 84 */
    DECLARE_INT_HANDLER     eclic_irq85_handler             /* 85: Interrupt 85 */
    DECLARE_INT_HANDLER     eclic_irq86_handler             /* 86: Interrupt 86 */
    DECLARE_INT_HANDLER     eclic_irq87_handler             /* 87: Interrupt 87 */

    DECLARE_INT_HANDLER     eclic_irq88_handler             /* 88: Interrupt 88 */
    DECLARE_INT_HANDLER     eclic_irq89_handler             /* 89: Interrupt 89 */
    DECLARE_INT_HANDLER     eclic_irq90_handler             /* 90: Interrupt 90 */
    DECLARE_INT_HANDLER     eclic_irq91_handler             /* 91: Interrupt 91 */

    DECLARE_INT_HANDLER     H264_PP_IRQHandler              /* 92: Interrupt 92 */
    DECLARE_INT_HANDLER     TIM10_IRQHandler                /* 93: Interrupt 93 */
    DECLARE_INT_HANDLER     AHMI_CORE_IRQHandler            /* 94: Interrupt 94 */
    DECLARE_INT_HANDLER     DISPLAY_IRQHandler              /* 95: Interrupt 95 */
    DECLARE_INT_HANDLER     VIDEO_CAP_IRQHandler            /* 96: Interrupt 96 */

    DECLARE_INT_HANDLER     WDG_CPU1_IRQHandler             /* 97: Interrupt 97 */
    DECLARE_INT_HANDLER     H264_IRQHandler                 /* 98: Interrupt 98 */
#endif


    .section .init

    .globl Reset_Handler
    .type Reset_Handler, @function

/**
 * Reset Handler called on controller reset
 */
Reset_Handler:
    /* ===== Startup Stage 1 ===== */
    /* Disable Global Interrupt */
    csrc CSR_MSTATUS, MSTATUS_MIE

    /* Initialize GP and Stack Pointer SP */
    .option push
    .option norelax
    la gp, __global_pointer$
    .option pop
    la sp, _sp

    /* do _cache_init steps before main */
    call _cache_init

    /*
     * Set the the NMI base mnvec to share
     * with mtvec by setting CSR_MMISC_CTL
     * bit 9 NMI_CAUSE_FFF to 1
     */
    li t0, MMISC_CTL_NMI_CAUSE_FFF
    csrs CSR_MMISC_CTL, t0

    /*
     * Intialize ECLIC vector interrupt
     * base address mtvt to vector_base
     */
    la t0, vector_base
    csrw CSR_MTVT, t0

    /*
     * Set ECLIC non-vector entry to be controlled
     * by mtvt2 CSR register.
     * Intialize ECLIC non-vector interrupt
     * base address mtvt2 to irq_entry.
     */
    la t0, irq_entry
    csrw CSR_MTVT2, t0
    csrs CSR_MTVT2, 0x1

    /*
     * Set Exception Entry MTVEC to exc_entry
     * Due to settings above, Exception and NMI
     * will share common entry.
     */
    la t0, exc_entry
    csrw CSR_MTVEC, t0

    /* Set the interrupt processing mode to ECLIC mode */
    li t0, 0x3f
    csrc CSR_MTVEC, t0
    csrs CSR_MTVEC, 0x3

    /* ===== Startup Stage 2 ===== */

#ifdef __riscv_flen
    /* Enable FPU */
    li t0, MSTATUS_FS
    csrs mstatus, t0
    csrw fcsr, x0
#endif

    /* Enable mcycle and minstret counter */
    csrci CSR_MCOUNTINHIBIT, 0x5

#if (defined CPU0_BOOTLOADER)
    /* ===== Startup Stage 3 ===== */
    /*
     * Load code section from FLASH to ILM
     * when code LMA is different with VMA
     */
    la a0, _ilm_lma
    la a1, _ilm
    /* If the ILM phy-address same as the logic-address, then quit */
    beq a0, a1, 2f
    la a2, _eilm
    bgeu a1, a2, 2f

1:
    /* Load code section if necessary */
    lw t0, (a0)
    sw t0, (a1)
    addi a0, a0, 4
    addi a1, a1, 4
    bltu a1, a2, 1b
2:
#endif

    /* Load data section */
    la a0, _data_lma
    la a1, _data
    la a2, _edata
    bgeu a1, a2, 2f
1:
    lw t0, (a0)
    sw t0, (a1)
    addi a0, a0, 4
    addi a1, a1, 4
    bltu a1, a2, 1b
2:
    /* Clear bss section */
    la a0, __bss_start
    la a1, _end
    bgeu a0, a1, 2f
1:
    sw zero, (a0)
    addi a0, a0, 4
    bltu a0, a1, 1b
2:

    /*
     * Call vendor defined SystemInit to
     * initialize the micro-controller system
     */
    call SystemInit

    /* Call global constructors */
    la a0, __libc_fini_array
    call atexit
    /* Call C/C++ constructor start up code */
    call __libc_init_array

    /* do _excep_eclic_init steps before main */
    call _excep_eclic_init

    /* ===== Call Main Function  ===== */
    /* argc = argv = 0 */
    li a0, 0
    li a1, 0

#ifdef SYSTEM_RTTHREAD
    // Call entry function when using RT-Thread
    call entry
#else
    call main
#endif
    /* do post-main steps after main */
    call _postmain_fini

1:
    j 1b
