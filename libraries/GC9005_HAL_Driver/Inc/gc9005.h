/******************************************************************************
 * @file     gc9005.h
 * @brief    NMSIS Core Peripheral Access Layer Header File for
 *           Nuclei Demo SoC which support Nuclei N/NX class cores
 * @version  V1.00
 * @date     2022-07-25
 ******************************************************************************/

#ifndef __GC9005_H__
#define __GC9005_H__

#ifdef __cplusplus
extern "C" {
#endif


#include <stddef.h>
#include "gc90xx_cpu_core.h"


typedef enum IRQn
{
    /******  RISC-V Processor Exceptions Numbers ***************************************************/
    RESERVED0_IRQn                = 0,        /*!<  Internal reserved                              */
    RESERVED1_IRQn                = 1,        /*!<  Internal reserved                              */
    RESERVED2_IRQn                = 2,        /*!<  Internal reserved                              */
    MSIP_IRQn                     = 3,        /*!<  Software interrupt                             */
    RESERVED4_IRQn                = 4,        /*!<  Internal reserved                              */
    RESERVED5_IRQn                = 5,        /*!<  Internal reserved                              */
    RESERVED6_IRQn                = 6,        /*!<  Internal reserved                              */
    SYSTIMER_IRQn                 = 7,        /*!<  System Timer Interrupt                         */
    RESERVED8_IRQn                = 8,        /*!<  Internal reserved                              */
    RESERVED9_IRQn                = 9,        /*!<  Internal reserved                              */
    RESERVED10_IRQn               = 10,       /*!<  Internal reserved                              */
    RESERVED11_IRQn               = 11,       /*!<  Internal reserved                              */
    RESERVED12_IRQn               = 12,       /*!<  Internal reserved                              */
    RESERVED13_IRQn               = 13,       /*!<  Internal reserved                              */
    RESERVED14_IRQn               = 14,       /*!<  Internal reserved                              */
    RESERVED15_IRQn               = 15,       /*!<  Internal reserved                              */
    RESERVED16_IRQn               = 16,       /*!<  Internal reserved                              */
    RESERVED17_IRQn               = 17,       /*!<  Bus Error interrupt                            */
    RESERVED18_IRQn               = 18,       /*!<  Performance Monitor                            */
    /******  RISC-V Specific Interrupt Numbers *****************************************************/
    CANFD0_IRQn                   = 19,       /*!<  CAN_FD0 Interrupt                              */
    CANFD1_IRQn                   = 20,       /*!<  CAN_FD1 Interrupt                              */
    TIM0_IRQn                     = 21,       /*!<  TIMER0 Interrupt                               */
    TIM1_IRQn                     = 22,       /*!<  TIMER1 Interrupt                               */
    TIM2_IRQn                     = 23,       /*!<  TIMER2 Interrupt                               */
    TIM3_IRQn                     = 24,       /*!<  TIMER3 Interrupt                               */
    TIM4_IRQn                     = 25,       /*!<  TIMER4 Interrupt                               */
    TIM5_IRQn                     = 26,       /*!<  TIMER5 Interrupt                               */
    TIM6_IRQn                     = 27,       /*!<  TIMER6 Interrupt                               */
#if (defined CPU_CORE_0)
    CPU1_EVENT_IRQn               = 28,       /*!<  cpu1 event Interrupt                           */
    I2S_IRQn                      = 29,       /*!<  I2S Interrupt                                  */
    H264_PP_IRQn                  = 30,       /*!<  H264_PP Interrupt                              */
    TIM10_IRQn                    = 31,       /*!<  TIMER10 Interrupt                              */
    AHMI_IRQn                     = 32,       /*!<  AHMI Core Interrupt                            */
    DISPLAY_IRQn                  = 33,       /*!<  DISPLAY Interrupt                              */
    VIDEO_CAP_IRQn                = 34,       /*!<  Video_Cap Interrupt                            */
    WDG_CPU1_IRQn                 = 35,       /*!<  cpu1 WWatchdog Interrupt                       */
    H264_IRQn                     = 36,       /*!<  H264 Interrupt                                 */
#elif (defined CPU_CORE_1)
    CPU0_EVENT_IRQn               = 28,       /*!< cpu0 event Interrupt                            */
    I2S_IRQn                      = 29,       /*!< I2S Interrupt                                   */
    RESERVED30_IRQn               = 30,       /*!<  RESERVED30 Interrupt                           */
    RESERVED31_IRQn               = 31,       /*!<  RESERVED31 Interrupt                           */
    RESERVED32_IRQn               = 32,       /*!<  RESERVED32 Interrupt                           */
    RESERVED33_IRQn               = 33,       /*!<  RESERVED33 Interrupt                           */
    RESERVED34_IRQn               = 34,       /*!<  RESERVED34 Interrupt                           */
    RESERVED35_IRQn               = 35,       /*!<  RESERVED35 Interrupt                           */
    RESERVED36_IRQn               = 36,       /*!<  RESERVED36 Interrupt                           */
#else
    #error cpu core error
#endif /* (defined CPU_CORE_1) */
    RESERVED37_IRQn               = 37,       /*!<  RESERVED37 Interrupt                           */
    RESERVED38_IRQn               = 38,       /*!<  RESERVED38 Interrupt                           */
    RESERVED39_IRQn               = 39,       /*!<  RESERVED39 Interrupt                           */
#if (defined CPU_CORE_0)
    WDG_CPU1_RST_IRQn             = 40,       /*!< cpu1 wdg rst Interrupt                          */
#elif (defined CPU_CORE_1)
    RESERVED40_IRQn               = 40,       /*!<  RESERVED40 Interrupt                           */
#else
    #error cpu core error
#endif /* (defined CPU_CORE_0) */
    MUSBHFSC_IRQn                 = 41,       /*!<  MUSBHFSC Interrupt (high speed)                */
    GPIOA_IRQn                    = 42,       /*!<  PORTA combined Interrupt                       */
    GPIOB_IRQn                    = 43,       /*!<  PORTB combined Interrupt                       */
    GPIOC_IRQn                    = 44,       /*!<  PORTC combined Interrupt                       */
    GPIOD_IRQn                    = 45,       /*!<  PORTD combined Interrupt                       */
    MAC_PTP_IRQn                  = 46,       /*!<  MAC PTP Interrupt                              */
    I2C0_IRQn                     = 47,       /*!<  I2C0 Interrupt                                 */
    I2C1_IRQn                     = 48,       /*!<  I2C1 Interrupt                                 */
    I2C2_IRQn                     = 49,       /*!<  I2C2 Interrupt                                 */
    I2C3_IRQn                     = 50,       /*!<  I2C3 Interrupt                                 */
    UART0_IRQn                    = 51,       /*!<  UART0 Interrupt                                */
    UART1_IRQn                    = 52,       /*!<  UART1 Interrupt                                */
    UART2_IRQn                    = 53,       /*!<  UART2 Interrupt                                */
    UART3_IRQn                    = 54,       /*!<  UART3 Interrupt                                */
    UART4_IRQn                    = 55,       /*!<  UART4 Interrupt                                */
    SPI0_IRQn                     = 56,       /*!<  SPI0 Interrupt                                 */
    SPI1_IRQn                     = 57,       /*!<  SPI1 Interrupt                                 */
    SPI2_IRQn                     = 58,       /*!<  SPI2 Interrupt                                 */
    SPI3_IRQn                     = 59,       /*!<  SPI3 Interrupt                                 */
    SPI4_IRQn                     = 60,       /*!<  SPI4 Interrupt                                 */
    AUDIO_IRQn                    = 61,       /*!<  Audio Interrupt                                */
    ADC0_IRQn                     = 62,       /*!<  ADC0 Interrupt                                 */
    ADC1_IRQn                     = 63,       /*!<  ADC1 Interrupt                                 */
    MOTOR_IRQn                    = 64,       /*!<  StepMotor Interrupt                            */
    WDG_CPU0_IRQn                 = 65,       /*!<  cpu0 WWatchdog Interrupt                       */
    RESERVED66_IRQn               = 66,       /*!<  RESERVED66 Interrupt                           */
    QSPI_IRQn                     = 67,       /*!<  QSPI Interrupt                                 */
    MAC_IRQn                      = 68,       /*!<  MAC Interrupt                                  */
    RTC_IRQn                      = 69,       /*!<  RTC Interrupt                                  */
    SHMEM_IRQn                    = 70,       /*!<  Share memory Interrupt                         */
    SDIO_IRQn                     = 71,       /*!<  SDIO Interrupt                                 */
    USB_IRQn                      = 72,       /*!<  USB Interrupt (full speed)                     */
    DMA_IRQn                      = 73,       /*!<  DMA Interrupt                                  */
    DRAMCACHE_IRQn                = 74,       /*!<  dramcache Interrupt                            */
    CAN0_IRQn                     = 75,       /*!<  CAN0 Interrupt                                 */
    CAN1_IRQn                     = 76,       /*!<  CAN1 Interrupt                                 */
    UART5_IRQn                    = 77,       /*!<  UART5 Interrupt                                */
    RESERVED78_IRQn               = 78,       /*!<  RESERVED78 Interrupt                           */
#if (defined CPU_CORE_1)
    RESERVED79_IRQn               = 79,       /*!<  RESERVED79 Interrupt                           */
    RESERVED80_IRQn               = 80,       /*!<  RESERVED80 Interrupt                           */
    RESERVED81_IRQn               = 81,       /*!<  RESERVED81 Interrupt                           */
    RESERVED82_IRQn               = 82,       /*!<  RESERVED82 Interrupt                           */
    RESERVED83_IRQn               = 83,       /*!<  RESERVED83 Interrupt                           */
    RESERVED84_IRQn               = 84,       /*!<  RESERVED84 Interrupt                           */
    RESERVED85_IRQn               = 85,       /*!<  RESERVED85 Interrupt                           */
    RESERVED86_IRQn               = 86,       /*!<  RESERVED86 Interrupt                           */
    RESERVED87_IRQn               = 87,       /*!<  RESERVED87 Interrupt                           */
    RESERVED88_IRQn               = 88,       /*!<  RESERVED88 Interrupt                           */
    RESERVED89_IRQn               = 89,       /*!<  RESERVED89 Interrupt                           */
    RESERVED90_IRQn               = 90,       /*!<  RESERVED90 Interrupt                           */
    RESERVED91_IRQn               = 91,       /*!<  RESERVED91 Interrupt                           */
    H264_PP_IRQn                  = 92,       /*!<  H264_PP Interrupt                              */
    TIM10_IRQn                    = 93,       /*!<  TIMER10 Interrupt                              */
    AHMI_IRQn                     = 94,       /*!<  AHMI Core Interrupt                            */
    DISPLAY_IRQn                  = 95,       /*!<  DISPLAY Interrupt                              */
    VIDEO_CAP_IRQn                = 96,       /*!<  Video_Cap Interrupt                            */
    WDG_CPU1_IRQn                 = 97,       /*!<  cpu1 WWatchdog Interrupt                       */
    H264_IRQn                     = 98,       /*!<  H264 Interrupt                                 */
#endif /* (defined CPU_CORE_1) */
    SOC_INT_MAX,
} IRQn_Type;
/* =========================================================================================================================== */
/* ================                                  Exception Code Definition                                ================ */
/* =========================================================================================================================== */

typedef enum EXCn {
    /* =======================================  Nuclei N/NX Specific Exception Code  ======================================== */
    InsUnalign_EXCn          =   0,              /*!<  Instruction address misaligned */
    InsAccFault_EXCn         =   1,              /*!<  Instruction access fault */
    IlleIns_EXCn             =   2,              /*!<  Illegal instruction */
    Break_EXCn               =   3,              /*!<  Beakpoint */
    LdAddrUnalign_EXCn       =   4,              /*!<  Load address misaligned */
    LdFault_EXCn             =   5,              /*!<  Load access fault */
    StAddrUnalign_EXCn       =   6,              /*!<  Store or AMO address misaligned */
    StAccessFault_EXCn       =   7,              /*!<  Store or AMO access fault */
    UmodeEcall_EXCn          =   8,              /*!<  Environment call from User mode */
    MmodeEcall_EXCn          =   11,             /*!<  Environment call from Machine mode */
    NMI_EXCn                 =   0xfff,          /*!<  NMI interrupt */
} EXCn_Type;

/* =========================================================================================================================== */
/* ================                           Processor and Core Peripheral Section                           ================ */
/* =========================================================================================================================== */

#if __riscv_xlen == 32

#ifndef __NUCLEI_CORE_REV
#define __NUCLEI_N_REV            0x0104    /*!< Core Revision r1p4 */
#else
#define __NUCLEI_N_REV            __NUCLEI_CORE_REV
#endif /* __NUCLEI_CORE_REV */

#elif __riscv_xlen == 64

#ifndef __NUCLEI_CORE_REV
#define __NUCLEI_NX_REV           0x0100    /*!< Core Revision r1p0 */
#else
#define __NUCLEI_NX_REV           __NUCLEI_CORE_REV
#endif /* __NUCLEI_CORE_REV */

#endif /* __riscv_xlen == 32 */

/* ToDo: define the correct core features for the demosoc */
#define __ECLIC_PRESENT           1                     /*!< Set to 1 if ECLIC is present */
#define __ECLIC_BASEADDR          0xE0000000UL          /*!< Set to ECLIC baseaddr of your device */

//#define __ECLIC_INTCTLBITS        3                     /*!< Set to 1 - 8, the number of hardware bits are actually implemented in the clicintctl registers. */
#define __ECLIC_INTNUM            51                    /*!< Set to 1 - 1024, total interrupt number of ECLIC Unit */
#define __SYSTIMER_PRESENT        1                     /*!< Set to 1 if System Timer is present */
#define __SYSTIMER_BASEADDR       0xE0030000UL          /*!< Set to SysTimer baseaddr of your device */

/*!< Set to 0, 1, or 2, 0 not present, 1 single floating point unit present, 2 double floating point unit present */
#if (!defined(__riscv_flen))
#define __FPU_PRESENT             0
#elif __riscv_flen == 32
#define __FPU_PRESENT             1
#else
#define __FPU_PRESENT             2
#endif  /* !defined(__riscv_flen) */

/**
 * @brief Configuration of the RISC-V Processor and Core Peripherals
 */
#define __DSP_PRESENT             1                     /*!< Set to 1 if DSP is present */
#define __PMP_PRESENT             1                     /*!< Set to 1 if PMP is present */
#define __PMP_ENTRY_NUM           16                    /*!< Set to 8 or 16, the number of PMP entries */
#define __ICACHE_PRESENT          1U                    /*!< Set to 1 if I-Cache is present */
#if defined(CPU0_BOOTLOADER)
#define __DCACHE_PRESENT          1U                    /*!< Set to 1 if D-Cache is present */
#else
#define __DCACHE_PRESENT          1U                    /*!< Set to 1 if D-Cache is present */
#endif
#define __Vendor_SysTickConfig    0                     /*!< Set to 1 if different SysTick Config is used */
#define __Vendor_EXCEPTION        0                     /*!< Set to 1 if vendor exception hander is present */
#define __CCM_PRESENT             0

#include <nmsis_core.h>                         /*!< Nuclei N/NX class processor and core peripherals */
/* ToDo: include your system_demosoc.h file
         replace 'Device' with your device name */
#include <system_gc9005.h>                    /*!< demosoc System */

/* ========================================  Start of section using anonymous unions  ======================================== */
#if(defined (__GNUC__))
/* anonymous unions are enabled by default */
#else
#warning Not supported compiler type
#endif /* defined (__GNUC__) */
#define RTC_FREQ                    32768
#define SYSCLK_FREQ                 (2*RTC_FREQ)
// The TIMER frequency is just the RTC frequency
#define SOC_TIMER_FREQ              SYSCLK_FREQ

/* =========================================  End of section using anonymous unions  ========================================= */
#if(defined (__GNUC__))
/* anonymous unions are enabled by default */
#else
#warning Not supported compiler type
#endif /* defined (__GNUC__) */

/* =========================================================================================================================== */
/* ================                                  Peripheral declaration                                   ================ */
/* =========================================================================================================================== */


uint32_t get_cpu_freq(void);
void delay_1ms(uint32_t count);


union CANFD_RX_FrameIdentifier
{
    __IO uint32_t reg_u32val;
    struct{
        uint32_t ID10_0 : 11;
        uint32_t        : 20;
        uint32_t ESI    : 1;
    }std_bits;
    struct{
        uint32_t ID28_0 : 29;
        uint32_t        : 2;
        uint32_t ESI    : 1;
    }ext_bits;
};
union CANFD_RX_FrameCtrlField
{
    __IO uint32_t reg_u32val;
    struct{
        uint32_t DLC        : 4;
        uint32_t BRS        : 1;
        uint32_t FDF        : 1;
        uint32_t RTR        : 1;
        uint32_t IDE        : 1;
        uint32_t            : 4;
        uint32_t TX         : 1;/* Loopback flag */
        uint32_t KOER       : 3;
        uint32_t CYCLE_TIME : 16;
    }bits;
};
typedef struct
{/* 18*4 bytes */
    union CANFD_RX_FrameIdentifier FrameIdentifier;
    union CANFD_RX_FrameCtrlField FrameCtrlField;
    __IO uint32_t DATA[16];
    __IO uint32_t RTS_LSB;/* Reception Time Stamps Bit[31:0] */
    __IO uint32_t RTS_MSB;/* Reception Time Stamps Bit[63:32] */
}CANFD_RXFrame_TypeDef;
union CANFD_TX_FrameIdentifier
{
    __IO uint32_t reg_u32val;
    struct{
        uint32_t ID10_0 : 11;
        uint32_t        : 20;
        uint32_t TTSEN  : 1;
    }std_bits;
    struct{
        uint32_t ID28_0 : 29;
        uint32_t        : 2;
        uint32_t TTSEN  : 1;
    }ext_bits;
};
union CANFD_TX_FrameCtrlField
{
    __IO uint32_t reg_u32val;
    struct{
        uint32_t DLC : 4;
        uint32_t BRS : 1;
        uint32_t FDF : 1;
        uint32_t RTR : 1;
        uint32_t IDE : 1;
        uint32_t     : 24;
    }bits;
};
typedef struct
{/* 18*4 bytes */
    union CANFD_TX_FrameIdentifier FrameIdentifier;
    union CANFD_TX_FrameCtrlField FrameCtrlField;
    __IO uint32_t DATA[16];
}CANFD_TXFrame_TypeDef;
union _CANFD_RegA0
{
    __IO uint32_t value;              //OFFSET:0xa0
    struct
    {
        uint8_t CFG_STAT;
        uint8_t TCMD;
        uint8_t TCTRL;
        uint8_t RCTRL;
    }bits;
};
union _CANFD_RegB0
{
    __IO uint32_t value;              //OFFSET:0xb0
    struct
    {
        uint8_t EALCAP;
        uint8_t TDC;
        uint8_t RECNT;
        uint8_t TECNT;
    }bits;
};
typedef struct
{
    union
    {
        __IO uint32_t RBUF[20];             //OFFSET:0x00~0x4C,(R)
        CANFD_RXFrame_TypeDef RxBuff;
    };
    union
    {
        __IO uint32_t TBUF[18];             //OFFSET:0x50~0x94
        CANFD_TXFrame_TypeDef TxBuff;
    };
    __IO uint32_t TTS0;                     //OFFSET:0x98
    __IO uint32_t TTS1;                     //OFFSET:0x9c
    union _CANFD_RegA0 RCTRL_TCTRL_TCMD_CFGSTAT;//OFFSET:0xa0
    union
    {
        __IO uint32_t LIMIT_ERRINT_RTIF_RTIE;              //OFFSET:0xa4
        struct
        {
            uint8_t RTIE;
            uint8_t RTIF;
            uint8_t ERRINT;
            uint8_t LIMIT;
        }reg_0xA4;
    };
    union
    {
        __IO uint32_t S_PRESC_SJW_Seg2_Seg1;              //OFFSET:0xa8
        struct
        {
            uint8_t S_Seg_1;
            uint8_t S_Seg_2;
            uint8_t S_SJW;
            uint8_t S_PRESC;
        }reg_0xA8;
    };
    union
    {
        __IO uint32_t F_PRESC_SJW_Seg2_Seg1;              //OFFSET:0xac
        struct
        {
            uint8_t F_Seg_1;
            uint8_t F_Seg_2;
            uint8_t F_SJW;
            uint8_t F_PRESC;
        }reg_0xAC;
    };
    union _CANFD_RegB0 TECNT_RECNT_TDC_EALCAP;              //OFFSET:0xb0
    union
    {
        __IO uint32_t ACFEN10_TIMECFG_ACFCTRL;              //OFFSET:0xb4
        struct
        {
            uint8_t ACFCTRL;
            uint8_t TIMECFG;
            uint8_t ACF_EN_0;
            uint8_t ACF_EN_1;
        }reg_0xB4;
    };
    union
    {
        __IO uint32_t ACFx;                 //OFFSET:0xb8
        __IO uint32_t AMFx;                 //OFFSET:0xb8
        struct
        {
            uint32_t _7_0   : 8;
            uint32_t _15_8  : 8;
            uint32_t _23_16 : 8;
            uint32_t _28_24 : 5;
            uint32_t        : 3;
        }ACODE;
        struct
        {
            uint32_t _7_0   : 8;
            uint32_t _15_8  : 8;
            uint32_t _23_16 : 8;
            uint32_t _28_24 : 5;
            uint32_t AIDEE  : 1;
            uint32_t AIDE   : 1;
            uint32_t        : 1;
        }AMODE;
    };
    union
    {
        __IO uint32_t TTCFG_TBSLOT_VER1_VER0;              //OFFSET:0xbc ,TTCFG and TBSLOT Reserved
        struct
        {
            uint8_t VER0;
            uint8_t VER1;
            uint8_t TBSLOT;
            uint8_t TTCFG;
        };
    };
    union
    {
        __IO uint32_t REF_MSG_x;              //OFFSET:0xc0 ,Reserved
        struct
        {
            uint8_t REF_ID_7_0;
            uint8_t REF_ID_15_8;
            uint8_t REF_ID_23_16;
            uint8_t REF_ID_28_24    : 5;
            uint8_t                 : 2;
            uint8_t REF_IDE         : 1;
        }REF_MSG;
    };
    union
    {
        __IO uint32_t TTTRIG10_TRIGCFG10;              //OFFSET:0xc4 ,Reserved
        struct
        {
            uint8_t TRIG_CFG_0;
            uint8_t TRIG_CFG_1;
            uint8_t TT_TRIG_0;
            uint8_t TT_TRIG_1;
        };
    };
    union
    {
        __IO uint32_t TT_WTRIG10;              //OFFSET:0xc8 ,
        struct
        {
            uint8_t TT_WTRIG_0;
            uint8_t TT_WTRIG_1;
            uint16_t Reserved;
        };
    };
} CANFD_TypeDef;

typedef struct
{
    __IO uint32_t CR1;         /*!< TIM control register 1,              Address offset: 0x00 */
    __IO uint32_t CR2;         /*!< TIM control register 2,              Address offset: 0x04 */
    __IO uint32_t SMCR;        /*!< TIM slave mode control register,     Address offset: 0x08 */
    __IO uint32_t DIER;        /*!< TIM DMA/interrupt enable register,   Address offset: 0x0C */
    __IO uint32_t SR;          /*!< TIM status register,                 Address offset: 0x10 */
    __IO uint32_t EGR;         /*!< TIM event generation register,       Address offset: 0x14 */
    __IO uint32_t CCMR1;       /*!< TIM capture/compare mode register 1, Address offset: 0x18 */
    __IO uint32_t CCMR2;       /*!< TIM capture/compare mode register 2, Address offset: 0x1C */
    __IO uint32_t CCER;        /*!< TIM capture/compare enable register, Address offset: 0x20 */
    __IO uint32_t CNT;         /*!< TIM counter register,                Address offset: 0x24 */
    __IO uint32_t PSC;         /*!< TIM prescaler,                       Address offset: 0x28 */
    __IO uint32_t ARR;         /*!< TIM auto-reload register,            Address offset: 0x2C */
    __IO uint32_t RCR;         /*!< TIM repetition counter register,     Address offset: 0x30 */
    __IO uint32_t CCR1;        /*!< TIM capture/compare register 1,      Address offset: 0x34 */
    __IO uint32_t CCR2;        /*!< TIM capture/compare register 2,      Address offset: 0x38 */
    __IO uint32_t CCR3;        /*!< TIM capture/compare register 3,      Address offset: 0x3C */
    __IO uint32_t CCR4;        /*!< TIM capture/compare register 4,      Address offset: 0x40 */
    __IO uint32_t BDTR;        /*!< TIM break and dead-time register,    Address offset: 0x44 */
    __IO uint32_t DCR;         /*!< TIM DMA control register,            Address offset: 0x48 */
    __IO uint32_t DMAR;        /*!< TIM DMA address for full transfer,   Address offset: 0x4C */
} TIM_TypeDef;

typedef struct
{
    uint8_t reg;
    uint8_t Reserved[3];
} CAN_REG;

typedef struct
{
    __IO CAN_REG ACR0;          /*!< CAN Filter bank register 1 */
    __IO CAN_REG ACR1;          /*!< CAN Filter bank register 1 */
    __IO CAN_REG ACR2;          /*!< CAN Filter bank register 1 */
    __IO CAN_REG ACR3;          /*!< CAN Filter bank register 1 */
    __IO CAN_REG AMR0;          /*!< CAN Filter bank register 1 */
    __IO CAN_REG AMR1;          /*!< CAN Filter bank register 1 */
    __IO CAN_REG AMR2;          /*!< CAN Filter bank register 1 */
    __IO CAN_REG AMR3;          /*!< CAN Filter bank register 1 */
} CAN_FilterRegister_TypeDef;

typedef struct
{/* 13*4 bytes */
    union
    {
        __IO CAN_REG val;
        struct{
            __IO uint32_t DLC   : 4;
            __IO uint32_t X     : 2;
            __IO uint32_t RTR   : 1;
            __IO uint32_t IDE   : 1;
            uint32_t            : 24;
        }bits;
    }FrameCtrlField;
    union
    {
        __IO CAN_REG val;
        struct{
            __IO uint32_t ID10_3    : 8;
            uint32_t                : 24;
        }bits;
    }FrameIdentifier1;
    union
    {
        __IO CAN_REG val;
        struct{
            uint32_t            : 5;
            __IO uint32_t ID2_0 : 3;
            uint32_t            : 24;
        }bits;
    }FrameIdentifier2;
    __IO CAN_REG DATA[8];
} CAN_StdFrame_TypeDef;

typedef struct
{/* 13*4 bytes */
    union
    {
        __IO CAN_REG val;
        struct{
            __IO uint32_t DLC   : 4;
            __IO uint32_t X     : 2;
            __IO uint32_t RTR   : 1;
            __IO uint32_t IDE   : 1;
            uint32_t            : 24;
        }bits;
    }FrameCtrlField;
    union
    {
        __IO CAN_REG val;
        struct{
            __IO uint32_t ID28_21   : 8;
            uint32_t                : 24;
        }bits;
    }FrameIdentifier1;
    union
    {
        __IO CAN_REG val;
        struct{
            __IO uint32_t ID20_13   : 8;
            uint32_t                : 24;
        }bits;
    }FrameIdentifier2;
    union
    {
        __IO CAN_REG val;
        struct{
            __IO uint32_t ID12_5    : 8;
            uint32_t                : 24;
        }bits;
    }FrameIdentifier3;
    union
    {
        __IO CAN_REG val;
        struct{
            uint32_t            : 3;
            __IO uint32_t ID4_0 : 5;
            uint32_t            : 24;
        }bits;
    }FrameIdentifier4;
    __IO CAN_REG DATA[8];
} CAN_ExtFrame_TypeDef;

typedef struct
{
    __IO CAN_REG MOD;           /* Offset: 0x000 Mode Register (R/W) */
    __IO CAN_REG CMR;           /* Offset: 0x004 Command Register (R/W) */
    __IO CAN_REG SR;            /* Offset: 0x008 Status Register (R/W) */
    __IO CAN_REG ISR;           /* Offset: 0x00c Interrupt Status Register (R/W) */
    __IO CAN_REG IER;           /* Offset: 0x010 Interrupt Enable Register (R/W) */
    __IO CAN_REG Reserved14;    /* Offset: 0x014 */
    __IO CAN_REG BTR0;          /* Offset: 0x018 Bus Timing Register 0 (R/W) */
    __IO CAN_REG BTR1;          /* Offset: 0x01c Bus Timing Register 1 (R/W) */
    __IO CAN_REG OCR;           /* Offset: 0x020 Output Control Register (R/W) */
    __IO CAN_REG Reserved24;    /* Offset: 0x024 */
    __IO CAN_REG Reserved28;    /* Offset: 0x028 */
    __IO CAN_REG ALC;           /* Offset: 0x02C Arbitration Lost Capture Register (R/W) */
    __IO CAN_REG ECC;           /* Offset: 0x030 Error Code Capture Register (R/W) */
    __IO CAN_REG EWLR;          /* Offset: 0x034 Error Warning Limit Register (R/W) */
    __IO CAN_REG RXERR;         /* Offset: 0x038 Receive Error Counter Register (R/W) */
    __IO CAN_REG TXERR;         /* Offset: 0x03C Transmit Error Counter Register (R/W) */
    union{
        CAN_FilterRegister_TypeDef FilterRegister0; /* Offset: 0x40 ~ 0x5C Filter Register 0 */
        CAN_StdFrame_TypeDef TxBuffStd_WO;        /* Offset: 0x40 ~ 0x5C,0x60 ~ 0x68 Standard Frame Transmit Buffer(WO) */
        CAN_ExtFrame_TypeDef TxBuffExt_WO;        /* Offset: 0x40 ~ 0x5C,0x60 ~ 0x70 Extended Frame Transmit Buffer(WO) */
        CAN_StdFrame_TypeDef RxBuffStd_RO;        /* Offset: 0x40 ~ 0x5C,0x60 ~ 0x68 Standard Frame Receive Buffer(RO) */
        CAN_ExtFrame_TypeDef RxBuffExt_RO;        /* Offset: 0x40 ~ 0x5C,0x60 ~ 0x70 Extended Frame Receive Buffer(RO) */
    };
    __IO CAN_REG RMC;               /* Offset: 0x074 Receive Message Counter Register (R/W) */
    __IO CAN_REG RBSA;              /* Offset: 0x078 Receive Buffer Start Register (R/W) */
    __IO CAN_REG CDR;               /* Offset: 0x07C Clock Divider Register (R/W) */
    __IO CAN_REG RFIFO[64];         /* Offset: 0x080~0x17C */
    union
    {
        __IO CAN_REG TRANSBUFFER[13];           /* Offset: 0x180 ~ 0x1B0 (R/W) */
        CAN_StdFrame_TypeDef TxBuffStd_RO;    /* Offset: 0x180 ~ 0x1A8 Standard Frame Transmit Buffer(RO) */
        CAN_ExtFrame_TypeDef TxBuffExt_RO;    /* Offset: 0x180 ~ 0x1B0 Extended Frame Transmit Buffer(RO) */
    };
    __IO CAN_REG Reserved_1B4_1fc[19];      /* Offset: 0x1B4~0x1fc */
    CAN_FilterRegister_TypeDef FilterRegisterX[14]; /* Offset: 0x200 ~ 0x3BC Filter Register Buff */
    __IO CAN_REG Reserved_3C0_3F8[15];      /* Offset: 0x3C0~0x3F8 */
    __IO CAN_REG EX_REG_EN;         /* Offset: 0x3FC Ext REG En Register (R/W) */
} CAN_TypeDef;

/**
  * @brief General Purpose I/O
  */
typedef struct
{
    __IO uint32_t P0;
    __IO uint32_t P1;
    __IO uint32_t P2;
    __IO uint32_t P3;
    __IO uint32_t P4;
    __IO uint32_t P5;
    __IO uint32_t P6;
    __IO uint32_t P7;
    __IO uint32_t P8;
    __IO uint32_t P9;
    __IO uint32_t P10;
    __IO uint32_t P11;
    __IO uint32_t P12;
    __IO uint32_t P13;
    __IO uint32_t P14;
    __IO uint32_t P15;
    __IO uint32_t P16;
    __IO uint32_t P17;
    __IO uint32_t P18;
    __IO uint32_t P19;
    __IO uint32_t P20;
    __IO uint32_t P21;
    __IO uint32_t P22;
    __IO uint32_t P23;
    __IO uint32_t P24;
    __IO uint32_t P25;
    __IO uint32_t P26;
    __IO uint32_t P27;
    __IO uint32_t P28;
    __IO uint32_t P29;
    __IO uint32_t P30;
    __IO uint32_t P31;
    __IO uint32_t IntrFlag;
    uint32_t RESERVED[0xDF];
    __IO uint32_t MODE;
} GPIO_TypeDef;

typedef struct
{
    __IO uint32_t CR;           /*!< I2C：Control Register.                                      Address offset: 0x00 */
    __IO uint32_t TAR;          /*!< I2C：Target Address Register.                               Address offset: 0x04 */
    __IO uint32_t SAR;          /*!< I2C：Slave Address Register.                                Address offset: 0x08 */
    __IO uint32_t HS_MADDR;     /*!< I2C：High Speed Master Mode Code Address Register.          Address offset: 0x0C */
    __IO uint32_t DATA_CMD;     /*!< I2C：Rx/Tx Data Buffer and Command Register.                Address offset: 0x10 */
    union
    {
        __IO uint32_t SS_SCL_HCNT;  /*!< I2C：Standard Speed I2C Clock SCL High Count Register.      Address offset: 0x14 */
        __IO uint32_t UFM_SCL_HCNT; /*!< I2C：Ultra-Fast Speed I2C Clock SCL High Count Register.    Address offset: 0x14 */
    };
    union
    {
        __IO uint32_t SS_SCL_LCNT;  /*!< I2C：Standard Speed I2C Clock SCL Low Count Register.       Address offset: 0x18 */
        __IO uint32_t UFM_SCL_LCNT; /*!< I2C：Ultra-Fast Speed I2C Clock SCL Low Count Register.     Address offset: 0x18 */
    };
    union
    {
        __IO uint32_t FS_SCL_HCNT;  /*!< I2C：Fast Mode or Fast Mode Plus I2C Clock SCL High Count Register.     Address offset: 0x1C */
        __IO uint32_t UFM_TBUF_CNT ;/*!< I2C：Ultra-Fast Speed mode TBuf Idle Count Register.                    Address offset: 0x1C */
    };
    __IO uint32_t FS_SCL_LCNT;  /*!< I2C：Fast Mode or Fast Mode Plus I2C Clock SCL Low Count Register.      Address offset: 0x20 */
    __IO uint32_t HS_SCL_HCNT;  /*!< I2C：High Speed I2C Clock SCL High Count Register.                      Address offset: 0x24 */
    __IO uint32_t HS_SCL_LCNT;  /*!< I2C：High Speed I2C Clock SCL Low Count Register.                       Address offset: 0x28 */
    __IO uint32_t ISR;          /*!< I2C：Interrupt Status Register.                                         Address offset: 0x2C */
    __IO uint32_t IMR;          /*!< I2C：Interrupt Mask Register.                                           Address offset: 0x30 */
    __IO uint32_t RISR;         /*!< I2C：Raw Interrupt Status Register.                                     Address offset: 0x34 */
    __IO uint32_t RX_TL;        /*!< I2C：Receive FIFO Threshold Register.                                   Address offset: 0x38 */
    __IO uint32_t TX_TL;        /*!< I2C：Transmit FIFO Threshold Register.                                  Address offset: 0x3C */
    __IO uint32_t CLR_INTR;     /*!< I2C：Clear Combined and Individual Interrupt Register.                  Address offset: 0x40 */
    __IO uint32_t CLR_RX_UNDER; /*!< I2C：Clear RX_UNDER Interrupt Register.                                 Address offset: 0x44 */
    __IO uint32_t CLR_RX_OVER;  /*!< I2C：Clear RX_OVER Interrupt Register.                                  Address offset: 0x48 */
    __IO uint32_t CLR_TX_OVER;  /*!< I2C：Clear TX_OVER Interrupt Register.                                  Address offset: 0x4C */
    __IO uint32_t CLR_RD_REQ;   /*!< I2C：Clear RD_REQ Interrupt Register.                                   Address offset: 0x50 */
    __IO uint32_t CLR_TX_ABRT;  /*!< I2C：Clear TX_ABRT Interrupt Register.                                  Address offset: 0x54 */
    __IO uint32_t CLR_RX_DONE;  /*!< I2C：Clear RX_DONE Interrupt Register.                                  Address offset: 0x58 */
    __IO uint32_t CLR_ACTIVITY; /*!< I2C：Clear ACTIVITY Interrupt Register.                                 Address offset: 0x5C */
    __IO uint32_t CLR_STOP_DET; /*!< I2C：Clear STOP_DET Interrupt Register.                                 Address offset: 0x60 */
    __IO uint32_t CLR_START_DET;/*!< I2C：Clear START_DET Interrupt Register.                                Address offset: 0x64 */
    __IO uint32_t CLR_GEN_CALL; /*!< I2C：Clear GEN_CALL Interrupt Register.                                 Address offset: 0x68 */
    __IO uint32_t ENR;          /*!< I2C：Enable Register.                                                   Address offset: 0x6C */
    __IO uint32_t SR;           /*!< I2C：Status Register.                                                   Address offset: 0x70 */
    __IO uint32_t TXFLR;        /*!< I2C：Transmit FIFO Level Register.                                      Address offset: 0x74 */
    __IO uint32_t RXFLR;        /*!< I2C：Receive FIFO Level Register.                                       Address offset: 0x78 */
    __IO uint32_t SDA_HOLD;     /*!< I2C：SDA Hold Time Length Register.                                     Address offset: 0x7C */
    __IO uint32_t TX_ABRT_SOURCE;       /*!< I2C：Transmit Abort Source Register.                            Address offset: 0x80 */
    __IO uint32_t SLV_DATA_NACK_ONLY;   /*!< I2C：Generate Slave Data NACK Register.                         Address offset: 0x84 */
    __IO uint32_t DMA_CR;               /*!< I2C：DMA Control Register.                                      Address offset: 0x88 */
    __IO uint32_t DMA_TDLR;             /*!< I2C：DMA Transmit Data Level Register.                          Address offset: 0x8C */
    __IO uint32_t DMA_RDLR;             /*!< I2C：Receive Data Level Register.                               Address offset: 0x90 */
    __IO uint32_t SDA_SETUP;            /*!< I2C：SDA Setup Register This register.                          Address offset: 0x94 */
    __IO uint32_t ACK_GENERAL_CALL;     /*!< I2C：ACK General Call Register.                                 Address offset: 0x98 */
    __IO uint32_t ENSR;                 /*!< I2C：Enable Status Register.                                    Address offset: 0x9C */
    union
    {
        __IO uint32_t FS_SPKLEN;        /*!< I2C：SS, FS or FM+ spike suppression limit Register.            Address offset: 0xA0 */
        __IO uint32_t UFM_SPKLEN;       /*!< I2C：UFM spike suppression limit Register.                      Address offset: 0xA0 */
    };
    __IO uint32_t HS_SPKLEN;            /*!< I2C：HS spike suppression limit register .                              Address offset: 0xA4 */
    __IO uint32_t CLR_RESTART_DET;      /*!< I2C：Clear RESTART_DET Interrupt Register.                              Address offset: 0xA8 */
    __IO uint32_t SCL_STUCK_AT_LOW_TIMEOUT; /*!< I2C：SCL Stuck at Low Timeout Register(Reserved).                   Address offset: 0xAC */
    __IO uint32_t SDA_STUCK_AT_LOW_TIMEOUT; /*!< I2C：SDA Stuck at Low Timeout Register(Reserved).                   Address offset: 0xB0 */
    __IO uint32_t CLR_SCL_STUCK_DET;        /*!< I2C：Clear SCL Stuck at Low Detect Interrupt Register(Reserved).    Address offset: 0xB4 */
    __IO uint32_t DEVICE_ID;                /*!< I2C：Device-ID Register(Reserved).                                  Address offset: 0xB8 */
    __IO uint32_t SMBUS_CLK_LOW_SEXT;           /*!< I2C：SMBus Slave Clock Extend Timeout Register(Reserved).           Address offset: 0xBC */
    __IO uint32_t SMBUS_CLK_LOW_MEXT;           /*!< I2C：SMBus Master Clock Extend Timeout Register(Reserved).          Address offset: 0xC0 */
    __IO uint32_t SMBUS_THIGH_MAX_IDLE_COUNT;   /*!< I2C：SMBus Master THigh MAX Bus-idle count Register(Reserved).      Address offset: 0xC4 */
    __IO uint32_t SMBUS_ISR;                    /*!< I2C：SMBUS Interrupt Status Register(Reserved).                     Address offset: 0xC8 */
    __IO uint32_t SMBUS_IMR;                    /*!< I2C：SMBus Interrupt Mask Register(Reserved).                       Address offset: 0xCC */
    __IO uint32_t SMBUS_RISR;                   /*!< I2C：SMBus Raw Interrupt Status Register(Reserved).                 Address offset: 0xD0 */
    __IO uint32_t SMBUS_CIR;                    /*!< I2C：SMBus Clear Interrupt Register(Reserved).                      Address offset: 0xD4 */
    __IO uint32_t OPTIONAL_SAR;                 /*!< I2C：Optional Slave Address Register(Reserved).                     Address offset: 0xD8 */
    union
    {
        __IO uint32_t SMBUS_UDID_LSB;           /*!< I2C：SMBUS ARP UDID LSB Register(Reserved).                         Address offset: 0xDC */
        __IO uint32_t SMBUS_UDID_WORD0;         /*!< I2C：SMBUS UDID WORD0 Register(Reserved).                           Address offset: 0xDC */
    };
    __IO uint32_t SMBUS_UDID_WORD1;             /*!< I2C：SMBUS UDID WORD1 Register(Reserved).                           Address offset: 0xE0 */
    __IO uint32_t SMBUS_UDID_WORD2;             /*!< I2C：SMBUS UDID WORD2 Register(Reserved).                           Address offset: 0xE4 */
    __IO uint32_t SMBUS_UDID_WORD3;             /*!< I2C：SMBUS UDID WORD3 Register(Reserved).                           Address offset: 0xE8 */
    __IO uint32_t Reserved;                     /*!< I2C：Reserved Register.                                             Address offset: 0xEC */
    __IO uint32_t REG_TIMEOUT_RST;  /*!< I2C：Register timeout counter reset register(Reserved).             Address offset: 0xF0 */
    __IO uint32_t COMP_PARAM_1;     /*!< I2C：Component Parameter Register 1.                                Address offset: 0xF4 */
    __IO uint32_t COMP_VERSION;     /*!< I2C：Component Version Register.                                    Address offset: 0xF8 */
    __IO uint32_t COMP_TYPE;        /*!< I2C：Component Type Register.                                       Address offset: 0xFC */
} I2C_TypeDef;

/**
  * @brief Universal Synchronous Asynchronous Receiver Transmitter
  */
typedef struct
{
    __IO uint32_t SR;         /*!< UART Status register,                   Address offset: 0x00 */
    __IO uint32_t DR;         /*!< UART Data register,                     Address offset: 0x04 */
    __IO uint32_t BRR;        /*!< UART Baud rate register,                Address offset: 0x08 */
    __IO uint32_t CR1;        /*!< UART Control register 1,                Address offset: 0x0C */
    __IO uint32_t CR2;        /*!< UART Control register 2,                Address offset: 0x10 */
    __IO uint32_t CR3;        /*!< UART Control register 3,                Address offset: 0x14 */
    __IO uint32_t GTPR;       /*!< UART Guard time and prescaler register, Address offset: 0x18 */
} UART_TypeDef;

typedef struct
{
    __IO uint32_t CR0;
    __IO uint32_t CR1;
    __IO uint32_t DR;
    __IO uint32_t SR;
    __IO uint32_t CPSR;
    __IO uint32_t IMSC;
    __IO uint32_t RIS;
    __IO uint32_t MIS;
    __IO uint32_t ICR;
    __IO uint32_t DMACR;
    __IO uint32_t RSV0[(0xFE0-0x024)/4-1];
    __IO uint32_t PeriphID0;
    __IO uint32_t PeriphID1;
    __IO uint32_t PeriphID2;
    __IO uint32_t PeriphID3;
    __IO uint32_t PCellID0;
    __IO uint32_t PCellID1;
    __IO uint32_t PCellID2;
    __IO uint32_t PCellID3;
} SPI_TypeDef;

/**
  * @brief DW_apb_i2s_mem_map/DW_apb_i2s_addr_block1
  */
typedef struct
{
    union
    {
        __IO uint32_t LRBR;            /*!< I2S：Left Receive Buffer Register x                 Address offset: 0x020+0x40*x */
        __IO uint32_t LTHR;            /*!< I2S：Left Transmit Holding Register x               Address offset: 0x020+0x40*x */
    };
    union
    {
        __IO uint32_t RRBR;            /*!< I2S：Right Receive Buffer Register x                Address offset: 0x024+0x40*x */
        __IO uint32_t RTHR;            /*!< I2S：Right Transmit Holding Register x              Address offset: 0x024+0x40*x */
    };
    __IO uint32_t RER;              /*!< I2S：Receive Enable Register x                      Address offset: 0x028+0x40*x */
    __IO uint32_t TER;              /*!< I2S：Transmit Enable Register x                     Address offset: 0x02C+0x40*x */
    __IO uint32_t RCR;              /*!< I2S：Receive Configuration Register x               Address offset: 0x030+0x40*x */
    __IO uint32_t TCR;              /*!< I2S：Transmit Configuration Register x              Address offset: 0x034+0x40*x */
    __IO uint32_t ISR;              /*!< I2S：Interrupt status Register x                    Address offset: 0x038+0x40*x */
    __IO uint32_t IMR;              /*!< I2S：Interrupt Mask Register x                      Address offset: 0x03C+0x40*x */
    __IO uint32_t ROR;              /*!< I2S：Receive Overrun Register x                     Address offset: 0x040+0x40*x */
    __IO uint32_t TOR;              /*!< I2S：Transmit Overrun Register x                    Address offset: 0x044+0x40*x */
    __IO uint32_t RFCR;             /*!< I2S：Receive FIFO Configuration Register x          Address offset: 0x048+0x40*x */
    __IO uint32_t TFCR;             /*!< I2S：Transmit FIFO Configuration Register x         Address offset: 0x04C+0x40*x */
    __IO uint32_t RFF;              /*!< I2S：Receive FIFO Flush Register x                  Address offset: 0x050+0x40*x */
    __IO uint32_t TFF;              /*!< I2S：Transmit FIFO Flush Register x                 Address offset: 0x054+0x40*x */
    __IO uint32_t Reserved[2];      /*!< I2S：Reserved Register                              Address offset: 0x058+0x40*x ~ 0x05C+0x40*x */
} I2SChannel_TypeDef;

typedef struct
{
    __IO uint32_t IER;              /*!< I2S：DW_apb_i2s Enable Register                     Address offset: 0x00 */
    __IO uint32_t IRER;             /*!< I2S：I2S Receiver Block Enable Register             Address offset: 0x04 */
    __IO uint32_t ITER;             /*!< I2S：I2S Transmitter Block Enable Register          Address offset: 0x08 */
    __IO uint32_t CER;              /*!< I2S：Clock Enable Register                          Address offset: 0x0C */
    __IO uint32_t CCR;              /*!< I2S：Clock Configuration Register                   Address offset: 0x10 */
    __IO uint32_t RXFFR;            /*!< I2S：Receiver Block FIFO Reset Register             Address offset: 0x14 */
    __IO uint32_t TXFFR;            /*!< I2S：Transmitter Block FIFO Reset Register          Address offset: 0x18 */
    __IO uint32_t Reserved0;        /*!< I2S：Reserved0 Register                             Address offset: 0x1C */
    I2SChannel_TypeDef Chx[4];      /*!< I2S：Channelx Register                              Address offset: 0x020+0x40*x ~ 0x05C+0x40*x
                                                                                             0x020 ~ 0x11C>!*/
    __IO uint32_t Reserved1[40];    /*!< I2S：Reserved1 Register                             Address offset: 0x120~0x1BC */
    __IO uint32_t RXDMA;            /*!< I2S：Receiver Block DMA Register                    Address offset: 0x1C0 */
    __IO uint32_t RRXDMA;           /*!< I2S：Reset Receiver Block DMA Register              Address offset: 0x1C4 */
    __IO uint32_t TXDMA;            /*!< I2S：Transmitter Block DMA Register                 Address offset: 0x1C8 */
    __IO uint32_t RTXDMA;           /*!< I2S：Reset Transmitter Block DMA Register           Address offset: 0x1CC */
    __IO uint32_t Reserved2[8];     /*!< I2S：Reserved2 Register                             Address offset: 0x1D0~0x1EC */
    __IO uint32_t I2S_COMP_PARAM_2; /*!< I2S：Component Parameter Register 2                 Address offset: 0x1F0 */
    __IO uint32_t I2S_COMP_PARAM_1; /*!< I2S：Component Parameter Register 1                 Address offset: 0x1F4 */
    __IO uint32_t I2S_COMP_VERSION; /*!< I2S：I2S Component Version Register                 Address offset: 0x1F8 */
    __IO uint32_t I2S_COMP_TYPE;    /*!< I2S：I2S Component Type Register                    Address offset: 0x1FC */
    __IO uint32_t DMACR;            /*!< I2S：DMA Control Register                           Address offset: 0x200 */
    __IO uint32_t RXDMA_CHx[4];     /*!< I2S：Receiver Block DMA Register                    Address offset: 0x204 ~ 0x210 */
    __IO uint32_t TXDMA_CHx[4];     /*!< I2S：Transmitter Block DMA Register                 Address offset: 0x214 ~ 0x220 */
} I2S_TypeDef;

union _CODEC_Channel
{
    volatile uint32_t value;        //offset 0x08~0x10
    struct{
        uint32_t LINE1_EN       : 1;
        uint32_t LINE2_EN       : 1;
        uint32_t MIC_N_EN       : 1;
        uint32_t MIC_P_EN       : 1;
        uint32_t VMID_EN        : 1;
        uint32_t                : 1;
        uint32_t MIC_PGA_RIN    : 2;
        uint32_t VMID_RIN       : 2;
        uint32_t                : 2;
        uint32_t MIC_PGA_RF     : 4;
        uint32_t                : 16;
    }bits;
};
union _CODEC_Reg00
{
    volatile uint32_t value;        //offset 0x00
    struct{
        uint32_t SUSPEND    : 1;
        uint32_t PD_BIAS    : 1;
        uint32_t PD_BUFFER  : 1;
        uint32_t            : 5;
        uint32_t PD_ADC1    : 1;
        uint32_t PD_ADC2    : 1;
        uint32_t PD_ADC3    : 1;
        uint32_t PD_CHOP    : 1;
        uint32_t PM_ADC     : 2;
        uint32_t            : 2;
        uint32_t PD_DAC     : 1;
        uint32_t            : 1;
        uint32_t PM_DAC     : 2;
        uint32_t            : 12;
    }bits;
};
union _CODEC_Reg04
{
    volatile uint32_t value;        //offset 0x04
    struct{
        uint32_t ADC_MUTE_EN    : 1;
        uint32_t                : 1;
        uint32_t ADC_MUTE_SEL   : 2;
        uint32_t CHOP_CLK       : 2;
        uint32_t                : 2;
        uint32_t HP_PREV_EN     : 2;
        uint32_t HP_TIME_SET    : 2;
        uint32_t CIC_MUX_EN     : 1;
        uint32_t CIC_DOWN_MUX   : 1;
        uint32_t HPF_MUX_EN     : 1;
        uint32_t MICBIAS_EN     : 1;
        uint32_t                : 16;
    }bits;
};
union _CODEC_Reg14
{
    volatile uint32_t value;        //offset 0x14
    struct{
        uint32_t DATA_MUTE      : 1;
        uint32_t DATA_CLEAR     : 1;
        uint32_t RAM_CLEAR      : 1;
        uint32_t LINE_MUTE      : 1;
        uint32_t DWA_EN         : 1;
        uint32_t SDM_FPS        : 1;
        uint32_t SDM_GAIN       : 2;
        uint32_t LINEOUT_GAIN   : 5;
        uint32_t                : 19;
    }bits;
};
typedef struct
{
    union _CODEC_Reg00 POWER;
    union _CODEC_Reg04 ADC;
    union _CODEC_Channel ADC_CH1;//offset 0x08
    union _CODEC_Channel ADC_CH2;//offset 0x0C
    union _CODEC_Channel ADC_CH3;//offset 0x10
    union _CODEC_Reg14 DAC;
    union _CODEC_Reg18
    {
        volatile uint32_t value;        //offset 0x18
        struct{
            uint32_t CHANNEL_SET    : 2;
            uint32_t ADC_MODE       : 1;
            uint32_t DAC_MODE       : 1;
            uint32_t                : 29;
        }bits;
    }IIS;
} CODEC_TypeDef;

typedef struct
{
    __IO uint32_t ADCSTAT;
    __IO uint32_t ADCSTART;
    __IO uint32_t ADCINT;
    __IO uint32_t CHSEL;
    __IO uint32_t DATA;
    __IO uint32_t RFIFO;
} ADC_TypeDef;

typedef struct
{
    __IO uint32_t CR;   //Control Register
    __IO uint32_t TORR; //Timeout Range Register
    __IO uint32_t CCVR; //Current Counter Value Register
    __IO uint32_t CRR;  //Counter Restart Register
    __IO uint32_t STAT; //Interrupt Status Register
    __IO uint32_t EOI;  //Interrupt Clear Register
    __IO uint32_t Reserveds[51];
    __IO uint32_t COMP_PARAM_5;
    __IO uint32_t COMP_PARAM_4;
    __IO uint32_t COMP_PARAM_3;
    __IO uint32_t COMP_PARAM_2;
    __IO uint32_t COMP_PARAM_1;
    __IO uint32_t COMP_VERSION;
    __IO uint32_t COMP_TYPE;
} IWDG_TypeDef;

typedef struct
{
    __IO uint32_t CR;
    __IO uint32_t DATE;
    __IO uint32_t TIME;
    __IO uint32_t INTR_TIME;
    __IO uint32_t IMR;
    __IO uint32_t ISR;
} RTC_TypeDef;

typedef struct
{
    __IO uint32_t DELAY_TIME;
    union _PMU_Reg04
    {
        volatile uint32_t value;        //offset 0x04
        struct{
            uint32_t WKUPIOMSK : 1;
            uint32_t RTCMSK    : 1;
            uint32_t           : 30;
        }bits;
    }WEAKUP_MASK;
    union _PMU_Reg08
    {
        volatile uint32_t value;        //offset 0x08
        struct{
            uint32_t GPIO       : 1;
            uint32_t RTC        : 1;
            uint32_t EXT_PWR    : 1;
            uint32_t SOC_WDG    : 1;
            uint32_t GPU_WDG    : 1;
            uint32_t            : 1;
            uint32_t SOFT_RST   : 1;
            uint32_t            : 25;
        }bits;
    }RST_STATUS;
    __IO uint32_t ADJ_32K;
    uint32_t Reserved;
    __IO uint32_t POWER;
    union _PMU_Reg18
    {
        volatile uint32_t value;        //offset 0x18
        struct{
            uint32_t ADJ_BOD    : 3;
            uint32_t            : 1;
            uint32_t TRT_OSC    : 4;
            uint32_t ADJ_TEMP   : 3;
            uint32_t            : 1;
            uint32_t PM_OSC     : 2;
            uint32_t            : 18;
        }bits;
    }ADJ_OTHER;
    __IO uint32_t ADJ_LDO;
    __IO uint32_t INTER_PWR_SEL;
} PMU_TypeDef;

typedef struct
{
    __IO uint32_t MACCR;
    __IO uint32_t MACFFR;
    __IO uint32_t MACHTHR;
    __IO uint32_t MACHTLR;
    __IO uint32_t MACMIIAR;
    __IO uint32_t MACMIIDR;
    __IO uint32_t MACFCR;
    __IO uint32_t MACVLANTR;             /*    8 */
    uint32_t      MACVERR;
    uint32_t      MACDBGR;
    __IO uint32_t MACRWUFFR;             /*   11 */
    __IO uint32_t MACPMTCSR;
    uint32_t      RESERVED0;
    uint32_t      RESERVED1;
    __IO uint32_t MACSR;                 /*   15 */
    __IO uint32_t MACIMR;
    __IO uint32_t MACA0HR;
    __IO uint32_t MACA0LR;
    __IO uint32_t MACA1HR;
    __IO uint32_t MACA1LR;
    __IO uint32_t MACA2HR;
    __IO uint32_t MACA2LR;
    __IO uint32_t MACA3HR;
    __IO uint32_t MACA3LR;               /*   24 */
    uint32_t      RESERVED2[40];
    __IO uint32_t MMCCR;                 /*   65 */
    __IO uint32_t MMCRIR;
    __IO uint32_t MMCTIR;
    __IO uint32_t MMCRIMR;
    __IO uint32_t MMCTIMR;               /*   69 */
    uint32_t      RESERVED3[14];
    __IO uint32_t MMCTGFSCCR;            /*   84 */
    __IO uint32_t MMCTGFMSCCR;
    uint32_t      RESERVED4[5];
    __IO uint32_t MMCTGFCR;
    uint32_t      RESERVED5[10];
    __IO uint32_t MMCRFCECR;
    __IO uint32_t MMCRFAECR;
    uint32_t      RESERVED6[10];
    __IO uint32_t MMCRGUFCR;
    uint32_t      RESERVED7[334];
    __IO uint32_t PTPTSCR;
    __IO uint32_t PTPSSIR;
    __IO uint32_t PTPTSHR;
    __IO uint32_t PTPTSLR;
    __IO uint32_t PTPTSHUR;
    __IO uint32_t PTPTSLUR;
    __IO uint32_t PTPTSAR;
    __IO uint32_t PTPTTHR;
    __IO uint32_t PTPTTLR;
    __IO uint32_t RESERVED8;
    __IO uint32_t PTPTSSR;
    uint32_t      RESERVED9[565];
    __IO uint32_t DMABMR;                /*0x1000*/
    __IO uint32_t DMATPDR;
    __IO uint32_t DMARPDR;
    __IO uint32_t DMARDLAR;
    __IO uint32_t DMATDLAR;
    __IO uint32_t DMASR;
    __IO uint32_t DMAOMR;
    __IO uint32_t DMAIER;
    __IO uint32_t DMAMFBOCR;
    __IO uint32_t DMARSWTR;
    uint32_t      RESERVED10[8];
    __IO uint32_t DMACHTDR;
    __IO uint32_t DMACHRDR;
    __IO uint32_t DMACHTBAR;
    __IO uint32_t DMACHRBAR;
} ETH_TypeDef;

/**
  * @brief Reset and Clock Control
  */
typedef struct
{
    __IO uint32_t DISP_PLL_CTRL;
    __IO uint32_t DDR_PLL_CTRL;
    __IO uint32_t AUD_PLL_CTRL;
    __IO uint32_t SYS_PLL_CTRL;
    __IO uint32_t DDR_CTRL;
    __IO uint32_t AUD_CTRL;
    __IO uint32_t DISP_CTRL;
    __IO uint32_t I2S_CTRL;
    __IO uint32_t SYS_CTRL;
    __IO uint32_t FD_CAN0_CTRL;
    __IO uint32_t FD_CAN1_CTRL;
    __IO uint32_t H264_CTRL;
    __IO uint32_t GPU_CTRL;
    __IO uint32_t CPU0_CTRL;
    __IO uint32_t CPU1_CTRL;
    __IO uint32_t QSPI_CTRL;
    __IO uint32_t CLK48_CTRL;
    __IO uint32_t SD_CTRL;
    __IO uint32_t USB_CTRL;
    __IO uint32_t GMAC_PTP_CTRL;
    __IO uint32_t SPI0_CTRL;
    __IO uint32_t SPI1_CTRL;
    __IO uint32_t SPI2_CTRL;
    __IO uint32_t SPI3_CTRL;
    __IO uint32_t SPI4_CTRL;
    __IO uint32_t I2C0_CTRL;
    __IO uint32_t I2C1_CTRL;
    __IO uint32_t I2C2_CTRL;
    __IO uint32_t I2C3_CTRL;
    __IO uint32_t CPU1_RESET_VECTOR_CTRL;
    __IO uint32_t CLK32K_CNT_CTRL;
    __IO uint32_t NO_DLA_RAM_CTRL;
    __IO uint32_t CAN0_CTRL;
    __IO uint32_t CAN1_CTRL;
    __IO uint32_t CPU1_NMI_CTRL;
    __IO uint32_t Reserved[12];
    __IO uint32_t CLKOUT_CTRL;
    __IO uint32_t RSTN_CTRL;
    __IO uint32_t ROM_CTRL;
    __IO uint32_t WDG_CTRL;
    __IO uint32_t ADC0_CTRL;
    __IO uint32_t ADC1_CTRL;
    __IO uint32_t MOTOR_CTRL;
    uint32_t RESERVED[0x1C8];
    __IO uint32_t WRITE_PROTECT_CTRL;/*!< WRITE_PROTECT_CTRL={0x50,0x4f,0x46,0x46}，即"POFF"时，写保护关闭 */
} RCC_TypeDef;

typedef struct
{
    __IO uint32_t GIR;              /*!< SDIO Host： General information register,             Address offset: 0x00 */
    __IO uint32_t DSR;              /*!< SDIO Host： Debounce settings register,               Address offset: 0x04 */
    __IO uint32_t BSR;              /*!< SDIO Host： Bus settings register,                    Address offset: 0x08 */
    __IO uint32_t Reserved;         /*!< SDIO Host： Reserved register,                        Address offset: 0x0C */
    __IO uint32_t HWInit_CR1_0;     /*!< SDIO Host： HWInit SRS16 configuration for slot #0    Address offset: 0x10 */
    __IO uint32_t HWInit_CR2_0;     /*!< SDIO Host： HWInit SRS17 configuration for slot #0    Address offset: 0x14 */
    __IO uint32_t HWInit_CR3_0;     /*!< SDIO Host： HWInit SRS18 configuration for slot #0    Address offset: 0x18 */
    __IO uint32_t Reserved0;        /*!< SDIO Host： Reserved0 register,                       Address offset: 0x1C */
    __IO uint32_t HWInit_CR1_1;     /*!< SDIO Host： HWInit SRS16 configuration for slot #1    Address offset: 0x20 */
    __IO uint32_t HWInit_CR2_1;     /*!< SDIO Host： HWInit SRS17 configuration for slot #1    Address offset: 0x24 */
    __IO uint32_t HWInit_CR3_1;     /*!< SDIO Host： HWInit SRS18 configuration for slot #1    Address offset: 0x28 */
    __IO uint32_t Reserved1;        /*!< SDIO Host： Reserved1 register,                       Address offset: 0x2C */
    __IO uint32_t HWInit_CR1_2;     /*!< SDIO Host： HWInit SRS16 configuration for slot #2    Address offset: 0x30 */
    __IO uint32_t HWInit_CR2_2;     /*!< SDIO Host： HWInit SRS17 configuration for slot #2    Address offset: 0x34 */
    __IO uint32_t HWInit_CR3_2;     /*!< SDIO Host： HWInit SRS18 configuration for slot #2    Address offset: 0x38 */
    __IO uint32_t Reserved2;        /*!< SDIO Host： Reserved2 register,                       Address offset: 0x3C */
    __IO uint32_t HWInit_CR1_3;     /*!< SDIO Host： HWInit SRS16 configuration for slot #3    Address offset: 0x40 */
    __IO uint32_t HWInit_CR2_3;     /*!< SDIO Host： HWInit SRS17 configuration for slot #3    Address offset: 0x44 */
    __IO uint32_t HWInit_CR3_3;     /*!< SDIO Host： HWInit SRS18 configuration for slot #3    Address offset: 0x48 */
    __IO uint32_t Reserved3;        /*!< SDIO Host： Reserved3 register,                       Address offset: 0x4C */
    __IO uint32_t CPRM_SR;          /*!< SDIO Host： CPRM information/settings register        Address offset: 0x50 */
    __IO uint32_t CPRM_CBC_SR;      /*!< SDIO Host： CPRM CBC settings register                Address offset: 0x54 */
    __IO uint32_t Reserved4[2];     /*!< SDIO Host： Reserved4 register,                       Address offset: 0x58/0x5C */
    __IO uint32_t HWInit_Preset0_0; /*!< SDIO Host： HWInit SRS24 preset for slot #0           Address offset: 0x60 */
    __IO uint32_t HWInit_Preset1_0; /*!< SDIO Host： HWInit SRS25 preset for slot #0           Address offset: 0x64 */
    __IO uint32_t HWInit_Preset2_0; /*!< SDIO Host： HWInit SRS26 preset for slot #0           Address offset: 0x68 */
    __IO uint32_t HWInit_Preset3_0; /*!< SDIO Host： HWInit SRS27 preset for slot #0           Address offset: 0x6C */
    __IO uint32_t HWInit_Preset0_1; /*!< SDIO Host： HWInit SRS24 preset for slot #1           Address offset: 0x70 */
    __IO uint32_t HWInit_Preset1_1; /*!< SDIO Host： HWInit SRS25 preset for slot #1           Address offset: 0x74 */
    __IO uint32_t HWInit_Preset2_1; /*!< SDIO Host： HWInit SRS26 preset for slot #1           Address offset: 0x78 */
    __IO uint32_t HWInit_Preset3_1; /*!< SDIO Host： HWInit SRS27 preset for slot #1           Address offset: 0x7C */
    __IO uint32_t HWInit_Preset0_2; /*!< SDIO Host： HWInit SRS24 preset for slot #2           Address offset: 0x80 */
    __IO uint32_t HWInit_Preset1_2; /*!< SDIO Host： HWInit SRS25 preset for slot #2           Address offset: 0x84 */
    __IO uint32_t HWInit_Preset2_2; /*!< SDIO Host： HWInit SRS26 preset for slot #2           Address offset: 0x88 */
    __IO uint32_t HWInit_Preset3_2; /*!< SDIO Host： HWInit SRS27 preset for slot #2           Address offset: 0x8C */
    __IO uint32_t HWInit_Preset0_3; /*!< SDIO Host： HWInit SRS24 preset for slot #3           Address offset: 0x90 */
    __IO uint32_t HWInit_Preset1_3; /*!< SDIO Host： HWInit SRS25 preset for slot #3           Address offset: 0x94 */
    __IO uint32_t HWInit_Preset2_3; /*!< SDIO Host： HWInit SRS26 preset for slot #3           Address offset: 0x98 */
    __IO uint32_t HWInit_Preset3_3; /*!< SDIO Host： HWInit SRS27 preset for slot #3           Address offset: 0x9C */
    __IO uint32_t HWInit_SBCR0;     /*!< SDIO Host： HWInit SRS56 preset for slot #0           Address offset: 0xA0 */
    __IO uint32_t HWInit_SBCR1;     /*!< SDIO Host： HWInit SRS56 preset for slot #1           Address offset: 0xA4 */
    __IO uint32_t HWInit_SBCR2;     /*!< SDIO Host： HWInit SRS56 preset for slot #2           Address offset: 0xA8 */
    __IO uint32_t HWInit_SBCR3;     /*!< SDIO Host： HWInit SRS56 preset for slot #3           Address offset: 0xAC */
} SDIO_HostTypeDef;

typedef struct
{
    union
    {
        __IO uint32_t SAR;          /*!< SDIO Slot：System address                       Address offset: Offset+0x00 */
        __IO uint32_t ARG2;         /*!< SDIO Slot：Argument #2                          Address offset: Offset+0x00 */
    };
    __IO uint32_t BLOCK_CSR;        /*!< SDIO Slot：Block count and size                 Address offset: Offset+0x04 */
    __IO uint32_t ARG1;             /*!< SDIO Slot：Argument #1 register                 Address offset: Offset+0x08 */
    union
    {
        __IO uint32_t TMR;         /*!< SDIO Slot：Transfer mode                        Address offset: Offset+0x0C */
        __IO uint32_t CIR;         /*!< SDIO Slot：command information                  Address offset: Offset+0x0C */
    };
    __IO uint32_t RESP0;            /*!< SDIO Slot：Response #0                          Address offset: Offset+0x10 */
    __IO uint32_t RESP1;            /*!< SDIO Slot：Response #1                          Address offset: Offset+0x14 */
    __IO uint32_t RESP2;            /*!< SDIO Slot：Response #2                          Address offset: Offset+0x18 */
    __IO uint32_t RESP3;            /*!< SDIO Slot：Response #3                          Address offset: Offset+0x1C */
    __IO uint32_t BDPR;             /*!< SDIO Slot：Buffer data port                     Address offset: Offset+0x20 */
    __IO uint32_t PSR;              /*!< SDIO Slot：Present state                        Address offset: Offset+0x24 */
    __IO uint32_t HCSR0;            /*!< SDIO Slot：Host control settings #0             Address offset: Offset+0x28 */
    __IO uint32_t HCSR1;            /*!< SDIO Slot：Host control settings #1             Address offset: Offset+0x2C */
    __IO uint32_t ISR;              /*!< SDIO Slot：Interrupt status                     Address offset: Offset+0x30 */
    __IO uint32_t ISER;             /*!< SDIO Slot：Interrupt Status Enable Register     Address offset: Offset+0x34 */
    __IO uint32_t IER;              /*!< SDIO Slot：Interrupt Enable Register            Address offset: Offset+0x38 */
    union
    {
        __IO uint32_t AutoCMD12_ESR; /*!< SDIO Slot：Auto CMD12 Error status               Address offset: Offset+0x3C */
        __IO uint32_t HCSR2;         /*!< SDIO Slot：Host control register #2              Address offset: Offset+0x3C */
    };
    __IO uint32_t Capabilities0;    /*!< SDIO Slot：Capabilities #0                      Address offset: Offset+0x40 */
    __IO uint32_t Capabilities1;    /*!< SDIO Slot：Capabilities #1                      Address offset: Offset+0x44 */
    __IO uint32_t Capabilities2;    /*!< SDIO Slot：Capabilities #2                      Address offset: Offset+0x48 */
    __IO uint32_t Reserved;         /*!< SDIO Slot：Reserved register                    Address offset: Offset+0x4C */
    __IO uint32_t FETR;             /*!< SDIO Slot：Event Trigger Register               Address offset: Offset+0x50 */
    __IO uint32_t ADMA_ESR;         /*!< SDIO Slot：ADMA error status                    Address offset: Offset+0x54 */
    __IO uint32_t ADMA_SAR;         /*!< SDIO Slot：ADMA system address                  Address offset: Offset+0x58 */
    __IO uint32_t Reserved1;        /*!< SDIO Slot：Reserved1 register                   Address offset: Offset+0x5C */
    __IO uint32_t PVR0;             /*!< SDIO Slot：Preset Values #0                     Address offset: Offset+0x60 */
    __IO uint32_t PVR1;             /*!< SDIO Slot：Preset Values #1                     Address offset: Offset+0x64 */
    __IO uint32_t PVR2;             /*!< SDIO Slot：Preset Values #2                     Address offset: Offset+0x68 */
    __IO uint32_t PVR3;             /*!< SDIO Slot：Preset Values #3                     Address offset: Offset+0x6C */
    __IO uint32_t Reserved2[0x1C];  /*!< SDIO Slot：Reserved2 register                   Address offset: Offset+[0x70~0xDC] */
    __IO uint32_t SBCR;             /*!< SDIO Slot：Shared Bus Control                   Address offset: Offset+0xE0 */
    __IO uint32_t Reserved3[3];     /*!< SDIO Slot：Reserved3 register                   Address offset: Offset+[0xE4~0xEC] */
    __IO uint32_t Reserved4[3];     /*!< SDIO Slot：Reserved4 register                   Address offset: Offset+[0xF0~0xF8] */
    union
    {
        __IO uint32_t C_HVR;        /*!< SDIO Common：Host version                       Address offset: Offset+0xFC */
        __IO uint32_t C_ISR;        /*!< SDIO Common：Interrupt status                   Address offset: Offset+0xFC */
    };
} SDIO_SlotTypeDef;

typedef struct
{
    SDIO_HostTypeDef *Host;/*!< SD Host registers base address      */
    SDIO_SlotTypeDef *Slot;/*!< SD Slot registers base address      */
} SDIO_TypeDef;
/**
  * @brief DW_axi_dmac_mem_map/Channelx_Registers_Address_Block Registers
  */
typedef struct
{
    __IO uint64_t SAR;          /*!< Address offset: 0x100 */
    __IO uint64_t DAR;          /*!< Address offset: 0x108 */
    __IO uint64_t BLOCK_TS;     /*!< Address offset: 0x110 */
    __IO uint64_t CTL;          /*!< Address offset: 0x118 */
    union                       /*!< Address offset: 0x120 */
    {
        __IO uint64_t CFG;
        __IO uint64_t CFG2;
    };
    __IO uint64_t LLP;          /*!< Address offset: 0x128 */
    __IO uint64_t STATUS;       /*!< Address offset: 0x130 */
    __IO uint64_t SWHSSRC;      /*!< Address offset: 0x138 */
    __IO uint64_t SWHSDST;      /*!< Address offset: 0x140 */
    __IO uint64_t RESUME;       /*!< Address offset: 0x148 */
    __IO uint64_t AXIID;        /*!< Address offset: 0x150 */
    __IO uint64_t AXIQOS;       /*!< Address offset: 0x158 */
    __IO uint64_t SSTAT;        /*!< Address offset: 0x160 */
    __IO uint64_t DSTAT;        /*!< Address offset: 0x168 */
    __IO uint64_t SSTATAR;      /*!< Address offset: 0x170 */
    __IO uint64_t DSTATAR;      /*!< Address offset: 0x178 */
    __IO uint64_t INTSTATUS_EN; /*!< Address offset: 0x180 */
    __IO uint64_t INTSTATUS;    /*!< Address offset: 0x188 */
    __IO uint64_t INTSIGNAL_EN; /*!< Address offset: 0x190 */
    __IO uint64_t INTCLEAR;     /*!< Address offset: 0x198 */
    __IO uint64_t Reserved[12]; /*!< Address offset: 0x1A0~0x1F8 */
}DMAChannel_TypeDef;

/**
  * @brief DW_axi_dmac_mem_map/Common_Registers_Address_Block Registers
  */
typedef struct
{
    __IO uint64_t ID;               /*!< Address offset: 0x00 */
    __IO uint64_t COMPVER;          /*!< Address offset: 0x08 */
    __IO uint64_t CFG;              /*!< Address offset: 0x10 */
    union                           /*!< Address offset: 0x18 */
    {
        __IO uint64_t CH_EN;            //CH = Channel
        __IO uint64_t CH_EN2;           //CH = Channel
    };
    __IO uint64_t CHSUSPREG;        /*!< Address offset: 0x20 */
    __IO uint64_t CHABORTREG ;      /*!< Address offset: 0x28 */
    union                           /*!< Address offset: 0x30 */
    {
        __IO uint64_t INTSTATUS;
        __IO uint64_t INTSTATUS2;
    };
    __IO uint64_t C_INTCLEAR;       /*!< Address offset: 0x38 */
    __IO uint64_t C_INTSTATUS_EN;   /*!< Address offset: 0x40 */
    __IO uint64_t C_INTSIGNAL_EN;   /*!< Address offset: 0x48 */
    __IO uint64_t C_INTSTATUS;      /*!< Address offset: 0x50 */
    __IO uint64_t RESET;            /*!< Address offset: 0x58 */
    __IO uint64_t LOWPOWER_CFG;     /*!< Address offset: 0x60 */
    __IO uint64_t Reserved[19];     /*!< Address offset: 0x68 ~ 0x0F8 */
    DMAChannel_TypeDef CH[8];      /*!< Address Offset: 0x100 ~ 0x798  (R/W) */
}DMA_TypeDef;

typedef struct
{
    __IO uint32_t CR;           //0x00
    __IO uint32_t DRIR;         //0x04
    __IO uint32_t DWICR;        //0x08
    __IO uint32_t DDR;          //0x0C
    __IO uint32_t RDCAPR;       //0x10
    __IO uint32_t DSCR;         //0x14
    __IO uint32_t SRAMPSR;      //0x18
    __IO uint32_t IAHBATR;      //0x1C
    __IO uint32_t DMAPCR;       //0x20
    __IO uint32_t RAR;          //0x24
    __IO uint32_t MCR;          //0x28
    __IO uint32_t SRAMFLR;      //0x2C
    __IO uint32_t TXTR;         //0x30
    __IO uint32_t RXTR;         //0x34
    __IO uint32_t WCCR;         //0x38
    __IO uint32_t PER;          //0x3C
    __IO uint32_t ISR;          //0x40
    __IO uint32_t IMR;          //0x44
    __IO uint32_t Reserved0;    //0x48
    __IO uint32_t Reserved1;    //0x4C
    __IO uint32_t LWPR;         //0x50
    __IO uint32_t UWPR;         //0x54
    __IO uint32_t WPR;          //0x58
    __IO uint32_t Reserved2;    //0x5C
    __IO uint32_t IRTCR;        //0x60
    __IO uint32_t IRTWR;        //0x64
    __IO uint32_t IRTSAR;       //0x68
    __IO uint32_t IRTNR;        //0x6C
    __IO uint32_t IWTCR;        //0x70
    __IO uint32_t IWTWR;        //0x74
    __IO uint32_t IWTSAR;       //0x78
    __IO uint32_t IWTNR;        //0x7C
    __IO uint32_t ITARR;        //0x80
    __IO uint32_t Reserved3;    //0x84
    __IO uint32_t Reserved4;    //0x88
    __IO uint32_t Reserved5;    //0x8C
    __IO uint32_t FCCR;         //0x90
    __IO uint32_t FCAR;         //0x94
    __IO uint32_t Reserved6;    //0x98
    __IO uint32_t Reserved7;    //0x9C
    __IO uint32_t FCRLDR;       //0xA0
    __IO uint32_t FCRUDR;       //0xA4
    __IO uint32_t FCWLDR;       //0xA8
    __IO uint32_t FCWUDR;       //0xAC
    __IO uint32_t PFSR;         //0xB0
    __IO uint32_t REGB4;
    __IO uint32_t REGB8;
    __IO uint32_t REGBC;
    __IO uint32_t REGC0;
    __IO uint32_t REGC4;
    __IO uint32_t PageInfo;  //c8
    __IO uint32_t BaseAddr;  //cc
    __IO uint32_t FlashRdDelay;//d0
    __IO uint32_t DramCacheFlush;//d4
    __IO uint32_t Gzip_EN;       //d8
    __IO uint32_t RequestNUM;    //dc
    __IO uint32_t LastRequestAddr;//e0
    __IO uint32_t SingleWay_EN;   //e4
    __IO uint32_t MaxReadCycle;   //e8
    __IO uint32_t ReadOvertime;   //ec
    __IO uint32_t ReadBL;   //f0
    __IO uint32_t ReadErrorAddr;   //f4
    __IO uint32_t ReadErrorBurst;   //f8
    __IO uint32_t ReadAddrOffset;         //0xfc
    __IO uint32_t DMAStart;         //0x100
    __IO uint32_t DMAStartAddr;         //0x104
    __IO uint32_t DMABurstLength;         //0x108
    __IO uint32_t DMADestinyAddr;         //0x10C
    __IO uint32_t DMAInt;         //0x110
    __IO uint32_t GzipBaseAddr;         //0x114
    __IO uint32_t OvertimeMaxCont;         //0x118
} QSPI_TypeDef;

typedef struct
{
    union
    {
        QSPI_TypeDef QSPI_REG;
        struct{
            __IO uint32_t Reserved[48];     //0x00~0xBC
            __IO uint32_t CMDInfo;          //0xC0
            __IO uint32_t PageStartAddr;    //0xC4
            __IO uint32_t PageInfo;         //0xC8
            __IO uint32_t BaseAddr;         //0xCC
            __IO uint32_t FlashRdDelay;     //0xD0
            __IO uint32_t DramCacheFlush;   //0xD4
            __IO uint32_t Gzip_EN;          //0xD8
            __IO uint32_t RequestNUM;       //0xDC
            __IO uint32_t LastRequestAddr;  //0xE0
            __IO uint32_t SingleWay_EN;     //0xE4
            __IO uint32_t MaxFlashRDCycle;  //0xE8
            __IO uint32_t FlashRDInfTine;   //0xEC
            __IO uint32_t FlashRDBL;        //0xF0
            __IO uint32_t FlashRDErrAddr;   //0xF4
            __IO uint32_t FlashRDErrBurst;  //0xF8
            __IO uint32_t FlashRDAddrOffset;//0xFC
            __IO uint32_t DMAStart;         //0x100
            __IO uint32_t DMAStartAddr;     //0x104
            __IO uint32_t DMABurstLen;      //0x108
            __IO uint32_t DMADestinyAddr;   //0x10C
            __IO uint32_t DMAInt;           //0x110
            __IO uint32_t GzipBaseAddr;     //0x114
            __IO uint32_t OverTimeMaxCnt;   //0x118
        };
    };
} QSPI_DRAM_CACHE_TypeDef;

typedef struct
{
    __IO uint32_t CR;
    __IO uint32_t IER;
    __IO uint32_t ISR;
    uint32_t  RESERVED0[1];
    __IO uint32_t CH0_PR1;
    __IO uint32_t CH0_PR2;
    __IO uint32_t CH0_PR3;
    __IO uint32_t CH0_PR4;
    __IO uint32_t CH0_FTB;
    __IO uint32_t CH0_CC_MAT_R;
    __IO uint32_t CH0_CC_MAT_G;
    __IO uint32_t CH0_BASE_ADDR;
    __IO uint32_t CH0_CC_MAT_B;
    uint32_t  RESERVED1[1];
    __IO uint32_t CH0_PR1_15;
    __IO uint32_t CH0_PR2_15;
    __IO uint32_t CH0_PR3_15;
    __IO uint32_t CH0_PR4_15;
    __IO uint32_t CH0_STC;
    __IO uint32_t CH0_CO_CG_FAC;
    uint32_t  RESERVED2[1];
    __IO uint32_t CH1_BASE_ADDR;
    __IO uint32_t BURST_LEN;
    __IO uint32_t CH1_FTB;
    __IO uint32_t CH1_CC_MAT_R;
    __IO uint32_t CH1_CC_MAT_G;
    __IO uint32_t CH1_CC_MAT_B;
    __IO uint32_t CH1_CO_CG_FAC;
    __IO uint32_t CH1_PR1;
    __IO uint32_t CH1_PR2;
    __IO uint32_t CH1_PR3;
    __IO uint32_t CH1_PR4;
} DISPLAY_TypeDef;

typedef struct
{
    __IO uint32_t CR;                   /* Offset: 0x00 */
    union
    {
        __IO uint32_t IER;              /* Offset: 0x04 */
        struct
        {
            __IO uint32_t DrawDoneIT_En          : 1;
            uint32_t                             : 6;
            __IO uint32_t ADCIT_En               : 1;
            __IO uint32_t WriteFullIT_En         : 1;
            __IO uint32_t FrameOversizeErrIT_En  : 1;
            uint32_t                             : 22;
        };
    };
    union
    {
        __IO uint32_t ISR;              /* Offset: 0x08 */
        struct
        {
            __IO uint32_t DrawDoneIT         : 1;
            uint32_t                         : 6;
            __IO uint32_t ADCIT              : 1;
            __IO uint32_t WriteFullIT        : 1;
            __IO uint32_t FrameOversizeErrIT : 1;
            uint32_t                         : 22;
        };
    };
    __IO uint32_t MaxSize;              /* Offset: 0x0C */
    union
    {
        __IO uint32_t CH0FieldPara;     /* Offset: 0x10 */
        struct
        {
            __IO uint32_t VideoWidth        : 16;
            __IO uint32_t VideoHeight       : 16;
        };
    };
    __IO uint32_t CH0BaseAddr;          /* Offset: 0x14 */
    __IO uint32_t FrameNumCnt;          /* Offset: 0x18 */
    __IO uint32_t MaxADCFrameNum;       /* Offset: 0x1C */
} VIDEOCAP_TypeDef;

typedef struct
{
    __IO uint32_t CTRL;
    __IO uint32_t H264_DATA_BASE_ADDR;
    __IO uint32_t H264_HEIGHT_WIDTH;
    __IO uint32_t H264_DATA_DEST_ADDR;
    __IO uint32_t INTERRUPT_ENABLE;
    __IO uint32_t DONE;
    __IO uint32_t TILE_X_Y_SIZE;
    __IO uint32_t TOTAL_TILE_NUM_X_Y;
    __IO uint32_t TOTAL_TILE_NUM;
    __IO uint32_t OFFSET_PER_TILE;
    __IO uint32_t TOTAL_Y_SIZE;
    __IO uint32_t OFFSET_PER_LINE;
    __IO uint32_t TILE_SIZE;
} H264PP_TypeDef;

typedef struct
{
    __IO uint32_t MCSR;     //memory controller status register
    __IO uint32_t MCCMDR;   //memory controller command register
    __IO uint32_t DCMDR;    //direct command register
    __IO uint32_t MCR;      //memory configuration register
    __IO uint32_t RPR;      //refresh period register
    __IO uint32_t CLR;      //cas latency register
    __IO uint32_t TDQSSR;   //t_dqss register
    __IO uint32_t TMRDR;    //t_mrd register
    __IO uint32_t TRASR;    //t_ras register
    __IO uint32_t TRCR;     //t_rc register
    __IO uint32_t TRCDR;    //t_rcd register
    __IO uint32_t TRFCR;    //t_rfc register
    __IO uint32_t TRPR;     //t_rp register
    __IO uint32_t TRRDR;    //t_rrd register
    __IO uint32_t TWRR;     //t_wr register
    __IO uint32_t TWTRR;    //t_wtr register
    __IO uint32_t TXPR;     //t_xp register
    __IO uint32_t TXSRR;    //t_xsr register
    __IO uint32_t TESRR;    //t_esr register
    __IO uint32_t MCFG2R;   //memory cfg2 register
    __IO uint32_t MCFG3R;   //memory cfg3 register
    uint32_t RESERVED1[171];
    __IO uint32_t USR;      //user status register
    __IO uint32_t UCR;      //user config register
} MEM_CTRL_TypeDef;

#if(defined CHIP_GC9002)
typedef struct
{
    union
    {
        __IO uint32_t CR;
        struct
        {
            __IO uint32_t START      : 1;
            __IO uint32_t RES_VALID  : 1;
            __IO uint32_t IDLE       : 1;
            __IO uint32_t            : 29;
        };
    };
    __IO uint32_t AR;
    __IO uint32_t LR;
    __IO uint32_t DR;
}CRC32_Typedef;
/* CRC32 definitions */
#define CRC32_BASE                      (0x41001000UL)
#define CRC32                           (CRC32_Typedef *)CRC32_BASE
#endif /* (defined CHIP_GC9002) */

#if(defined CHIP_GC9002)
typedef struct
{
    __IO uint32_t  CTRL;            /*!< Offset: 0x00  (R/W) */
    __IO uint32_t  FATCH;           /*!< Offset: 0x04  (R/W) */
    __IO uint32_t  MISS;            /*!< Offset: 0x08  (R/W) */
    __IO uint32_t  PNLT;            /*!< Offset: 0x0c  (R/W) */
    __IO uint32_t  PNLT;            /*!< Offset: 0x10  (R/W) */
    __IO uint32_t  ADDR;            /*!< Offset: 0x14  (R/W) */
    __IO uint32_t  RANGE;           /*!< Offset: 0x18  (R/W) */
} DCACHE_TypeDef;
#define DCACHE_BASE             (0x40102000UL)
#define DCACHE                  ((DCACHE_TypeDef *)DCACHE_BASE)
#endif /* (defined CHIP_GC9002) */


#define CANFD_BASE              (0x40000000UL)
#define CANFD0_BASE             (CANFD_BASE)
#define CANFD1_BASE             (CANFD_BASE + 0x800UL)

#define TIM_BASE                (0x40002000UL)
#define TIM0_BASE               (TIM_BASE + 0x0UL)
#define TIM1_BASE               (TIM_BASE + 0x100UL)
#define TIM2_BASE               (TIM_BASE + 0x200UL)
#define TIM3_BASE               (TIM_BASE + 0x300UL)
#define TIM4_BASE               (TIM_BASE + 0x400UL)
#define TIM5_BASE               (TIM_BASE + 0x500UL)
#define TIM6_BASE               (TIM_BASE + 0x600UL)

#define CAN_BASE                (0x40003000UL)
#define CAN0_BASE               (CAN_BASE)
#define CAN1_BASE               (CAN_BASE + 0x800UL)

#define EFUSE_BASE              (0x40004000UL)
#define GPIOB_BASE              (0x40005000UL)

#define I2C_BASE                (0x40006000UL)
#define I2C0_BASE               (I2C_BASE + 0x0UL)
#define I2C1_BASE               (I2C_BASE + 0x400UL)
#define I2C2_BASE               (I2C_BASE + 0x800UL)
#define I2C3_BASE               (I2C_BASE + 0xC00UL)

#define UART_BASE               (0x40007000UL)
#define UART0_BASE              (UART_BASE + 0x0UL)
#define UART1_BASE              (UART_BASE + 0x200UL)
#define UART2_BASE              (UART_BASE + 0x400UL)
#define UART3_BASE              (UART_BASE + 0x600UL)
#define UART4_BASE              (UART_BASE + 0x800UL)
#define UART5_BASE              (UART_BASE + 0xA00UL)

#define SPI_BASE                (0x40008000UL)
#define SPI0_BASE               (SPI_BASE + 0x0UL)
#define SPI1_BASE               (SPI_BASE + 0x200UL)
#define SPI2_BASE               (SPI_BASE + 0x400UL)
#define SPI3_BASE               (SPI_BASE + 0x600UL)
#define SPI4_BASE               (SPI_BASE + 0x800UL)

#define I2S_BASE                (0x40100000UL)

#define ADC_BASE                (0x40101000UL)
#define ADC0_BASE               (ADC_BASE + 0x0UL)
#define ADC1_BASE               (ADC_BASE + 0x800UL)

#define CODEC_BASE              (0x40102000UL)
#define STEP_MOTOR_BASE         (0x40103000UL)
#define IWDG_CPU0_BASE          (0x40104000UL)
#define FIREWALL_DC_BASE        (0x40105000UL)
#define QSPI_DRAM_CACHE_BASE    (0x40106000UL)

#define GPIOC_BASE              (0x40107000UL)
#define GPIOD_BASE              (0x40108000UL)
#define MIPI_GPIO_D_BASE        GPIOD_BASE

#define MIPI_DPHY_BASE          (0x40108400UL)
#define DRAM_CACHE_RAM_BASE     (0x40109000UL)
#define FIREWALL_0_TO_1_BASE    (0x4010A000UL)
#define FIREWALL_1_TO_0_BASE    (0x4010B000UL)
#define RTC_BASE                (0x40200000UL)
#define PMU_BASE                (0x40201000UL)
#define STATUS_RAM_BASE         (0x40202000UL)
#define GPIOA_BASE              (0x40203000UL)
#define ETH_BASE                (0x40300000UL)
#define ETH_MAC_BASE            (ETH_BASE)
#define ETH_MMC_BASE            (ETH_BASE + 0x0100UL)
#define ETH_PTP_BASE            (ETH_BASE + 0x0700UL)
#define ETH_DMA_BASE            (ETH_BASE + 0x1000UL)
#define SHARED_RAM_BASE         (0x41000000UL)
#define RCC_BASE                (0x41001000UL)
#define RST_CLK_CTRL            RCC_BASE

#define SDIO_BASE               (0x41002000UL)
#define SDIO_HRS_BASE           SDIO_BASE
#define SDIO_SRS0_BASE          (SDIO_BASE + 0x100UL)
#define SDIO_SRS1_BASE          (SDIO_BASE + 0x200UL)
#define SDIO_SRS2_BASE          (SDIO_BASE + 0x300UL)
#define SDIO_SRS3_BASE          (SDIO_BASE + 0x400UL)

#define MUSBFDRC_BASE           (0x41003000UL)

#define DMA_BASE                (0x41004000UL)

#define MUSBHDRC_BASE           (0x41005000UL)
#define SXDLA_BASE              (0x41006000UL)
#define QSPI_DATA_BASE          (0x42000000UL)
#define QSPI_DMA_DATA_BASE      (0x42008000UL)
#define MIPI_HOST_BASE          (0x50002000UL)
#define TIM10_BASE              (0x50003000UL)
#define MIPI_DATA_CONVERT_BASE  (0x50004000UL)
#define AHMI_CORE_BASE          (0x50005000UL)
#define DISPLAY_BASE            (0x50006000UL)
#define VIDEOCAP_BASE           (0x50007000UL)
#define IWDG_CPU1_BASE          (0x50008100UL)
#define H264PP_BASE             (0x50009000UL)
#define MEM_CTRL_BASE           (0x50010000UL)
#define RGB2LVDS_BASE           (0x50001000UL)
#define H264_BASE               (0x50020000UL)

/*!< AHB1 peripherals */
#define CANFD0                  ((CANFD_TypeDef *)CANFD0_BASE)
#define CANFD1                  ((CANFD_TypeDef *)CANFD1_BASE)
#define CAN0                    ((CAN_TypeDef*)CAN0_BASE)
#define CAN1                    ((CAN_TypeDef*)CAN1_BASE)

#define TIM0                    ((TIM_TypeDef*)TIM0_BASE)
#define TIM1                    ((TIM_TypeDef*)TIM1_BASE)
#define TIM2                    ((TIM_TypeDef*)TIM2_BASE)
#define TIM3                    ((TIM_TypeDef*)TIM3_BASE)
#define TIM4                    ((TIM_TypeDef*)TIM4_BASE)
#define TIM5                    ((TIM_TypeDef*)TIM5_BASE)
#define TIM6                    ((TIM_TypeDef*)TIM6_BASE)
#define TIM10                   ((TIM_TypeDef*)TIM10_BASE)

#define GPIOA                   ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB                   ((GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC                   ((GPIO_TypeDef *)GPIOC_BASE)
#define GPIOD                   ((GPIO_TypeDef *)GPIOD_BASE)

#define I2C0                    ((I2C_TypeDef *)I2C0_BASE)
#define I2C1                    ((I2C_TypeDef *)I2C1_BASE)
#define I2C2                    ((I2C_TypeDef *)I2C2_BASE)
#define I2C3                    ((I2C_TypeDef *)I2C3_BASE)

#define UART0                   ((UART_TypeDef *)UART0_BASE)
#define UART1                   ((UART_TypeDef *)UART1_BASE)
#define UART2                   ((UART_TypeDef *)UART2_BASE)
#define UART3                   ((UART_TypeDef *)UART3_BASE)
#define UART4                   ((UART_TypeDef *)UART4_BASE)
#define UART5                   ((UART_TypeDef *)UART5_BASE)

#define SPI0                    ((SPI_TypeDef*)SPI0_BASE)
#define SPI1                    ((SPI_TypeDef*)SPI1_BASE)
#define SPI2                    ((SPI_TypeDef*)SPI2_BASE)
#define SPI3                    ((SPI_TypeDef*)SPI3_BASE)
#define SPI4                    ((SPI_TypeDef*)SPI4_BASE)

#define I2S                     ((I2S_TypeDef *)I2S_BASE)
#define CODEC                   ((CODEC_TypeDef*)CODEC_BASE)

#define ADC0                    ((ADC_TypeDef*)ADC0_BASE)
#define ADC1                    ((ADC_TypeDef*)ADC1_BASE)

#define IWDG_CPU0               ((IWDG_TypeDef *)IWDG_CPU0_BASE)
#define IWDG_CPU1               ((IWDG_TypeDef *)IWDG_CPU1_BASE)

#define QSPI_DRAM_CACHE         ((QSPI_DRAM_CACHE_TypeDef *)QSPI_DRAM_CACHE_BASE)

#define RTC                     ((RTC_TypeDef *)RTC_BASE)
#define PMU                     ((PMU_TypeDef *)PMU_BASE)
#define ETH                     ((ETH_TypeDef *)ETH_BASE)
#define RCC                     ((RCC_TypeDef *)RCC_BASE)

#define SDIO_Host               ((SDIO_HostTypeDef *)SDIO_HRS_BASE)
#define SDIO_Slot0              ((SDIO_SlotTypeDef *)SDIO_SRS0_BASE)
#define SDIO_Slot1              ((SDIO_SlotTypeDef *)SDIO_SRS1_BASE)
#define SDIO_Slot2              ((SDIO_SlotTypeDef *)SDIO_SRS2_BASE)
#define SDIO_Slot3              ((SDIO_SlotTypeDef *)SDIO_SRS3_BASE)

#define DMA                     ((DMA_TypeDef *)DMA_BASE)

#define DISPLAY                 ((DISPLAY_TypeDef *)DISPLAY_BASE)
#define VIDEOCAP                ((VIDEOCAP_TypeDef *)VIDEOCAP_BASE)
#define H264PP                  ((H264PP_TypeDef*)H264PP_BASE)
#define MEMCTRL                 ((MEM_CTRL_TypeDef*)MEM_CTRL_BASE)

/******************************** ADC Instances ******************************/
#define IS_ADC_ALL_INSTANCE(INSTANCE)       ((INSTANCE) == ADC0 || (INSTANCE) == ADC1)
/******************************** GPIO Instances ******************************/
#define IS_GPIO_ALL_INSTANCE(PERIPH) (((PERIPH) == GPIOA) || \
                                      ((PERIPH) == GPIOB) || \
                                      ((PERIPH) == GPIOC) || \
                                      ((PERIPH) == GPIOD))
/******************************** CANFD Instances *****************************/
#define IS_CANFD_ALL_INSTANCE(INSTANCE)       ((INSTANCE) == CANFD0 || (INSTANCE) == CANFD1)
/******************************** CAN Instances *****************************/
#define IS_CAN_ALL_INSTANCE(INSTANCE)         ((INSTANCE) == CAN0 || (INSTANCE) == CAN1)

/******************************** I2C Instances *******************************/
#define IS_I2C_ALL_INSTANCE(INSTANCE) (((INSTANCE) == I2C0) || \
                                       ((INSTANCE) == I2C1) || \
                                       ((INSTANCE) == I2C2) || \
                                       ((INSTANCE) == I2C3))

/******************************** I2S Instances *******************************/
#define IS_I2S_INSTANCE(INSTANCE)       ((INSTANCE) == I2S)
/******************************** PMU Instances *******************************/
#define IS_PMU_INSTANCE(INSTANCE)       ((INSTANCE) == PMU)

/******************************** SDIO Instances *******************************/
#define IS_SDIO_ALL_INSTANCE(INSTANCE)      (((INSTANCE)->Host == SDIO_Host) && \
                                             (((INSTANCE)->Slot == SDIO_Slot0) || \
                                              ((INSTANCE)->Slot == SDIO_Slot1) || \
                                              ((INSTANCE)->Slot == SDIO_Slot2) || \
                                              ((INSTANCE)->Slot == SDIO_Slot3)))
/******************** UART Instances : Half-Duplex mode **********************/
#define IS_UART_HALFDUPLEX_INSTANCE(INSTANCE)  (((INSTANCE) == UART0) || \
                                                ((INSTANCE) == UART1) || \
                                                ((INSTANCE) == UART2) || \
                                                ((INSTANCE) == UART3) || \
                                                ((INSTANCE) == UART4) || \
                                                ((INSTANCE) == UART5))

/******************************************************************************/
/*                                                                            */
/*                    Controller Area Network and Flexible Data-Rate          */
/*                                                                            */
/******************************************************************************/

/******************************************************************************/
/*                                                                            */
/*                                    TIM                                     */
/*                                                                            */
/******************************************************************************/
/*******************  Bit definition for TIM_CR1 register  ********************/
#define TIM_CR1_CEN_Pos           (0U)
#define TIM_CR1_CEN_Msk           (0x1UL << TIM_CR1_CEN_Pos)                   /*!< 0x00000001 */
#define TIM_CR1_CEN               TIM_CR1_CEN_Msk                              /*!<Counter enable        */
#define TIM_CR1_UDIS_Pos          (1U)
#define TIM_CR1_UDIS_Msk          (0x1UL << TIM_CR1_UDIS_Pos)                  /*!< 0x00000002 */
#define TIM_CR1_UDIS              TIM_CR1_UDIS_Msk                             /*!<Update disable        */
#define TIM_CR1_URS_Pos           (2U)
#define TIM_CR1_URS_Msk           (0x1UL << TIM_CR1_URS_Pos)                   /*!< 0x00000004 */
#define TIM_CR1_URS               TIM_CR1_URS_Msk                              /*!<Update request source */
#define TIM_CR1_OPM_Pos           (3U)
#define TIM_CR1_OPM_Msk           (0x1UL << TIM_CR1_OPM_Pos)                   /*!< 0x00000008 */
#define TIM_CR1_OPM               TIM_CR1_OPM_Msk                              /*!<One pulse mode        */
#define TIM_CR1_DIR_Pos           (4U)
#define TIM_CR1_DIR_Msk           (0x1UL << TIM_CR1_DIR_Pos)                   /*!< 0x00000010 */
#define TIM_CR1_DIR               TIM_CR1_DIR_Msk                              /*!<Direction             */

#define TIM_CR1_CMS_Pos           (5U)
#define TIM_CR1_CMS_Msk           (0x3UL << TIM_CR1_CMS_Pos)                   /*!< 0x00000060 */
#define TIM_CR1_CMS               TIM_CR1_CMS_Msk                              /*!<CMS[1:0] bits (Center-aligned mode selection) */
#define TIM_CR1_CMS_0             (0x1UL << TIM_CR1_CMS_Pos)                   /*!< 0x0020 */
#define TIM_CR1_CMS_1             (0x2UL << TIM_CR1_CMS_Pos)                   /*!< 0x0040 */

#define TIM_CR1_ARPE_Pos          (7U)
#define TIM_CR1_ARPE_Msk          (0x1UL << TIM_CR1_ARPE_Pos)                  /*!< 0x00000080 */
#define TIM_CR1_ARPE              TIM_CR1_ARPE_Msk                             /*!<Auto-reload preload enable     */

#define TIM_CR1_CKD_Pos           (8U)
#define TIM_CR1_CKD_Msk           (0x3UL << TIM_CR1_CKD_Pos)                   /*!< 0x00000300 */
#define TIM_CR1_CKD               TIM_CR1_CKD_Msk                              /*!<CKD[1:0] bits (clock division) */
#define TIM_CR1_CKD_0             (0x1UL << TIM_CR1_CKD_Pos)                   /*!< 0x0100 */
#define TIM_CR1_CKD_1             (0x2UL << TIM_CR1_CKD_Pos)                   /*!< 0x0200 */

/*******************  Bit definition for TIM_CR2 register  ********************/
#define TIM_CR2_CCPC_Pos          (0U)
#define TIM_CR2_CCPC_Msk          (0x1UL << TIM_CR2_CCPC_Pos)                  /*!< 0x00000001 */
#define TIM_CR2_CCPC              TIM_CR2_CCPC_Msk                             /*!<Capture/Compare Preloaded Control        */
#define TIM_CR2_CCUS_Pos          (2U)
#define TIM_CR2_CCUS_Msk          (0x1UL << TIM_CR2_CCUS_Pos)                  /*!< 0x00000004 */
#define TIM_CR2_CCUS              TIM_CR2_CCUS_Msk                             /*!<Capture/Compare Control Update Selection */
#define TIM_CR2_CCDS_Pos          (3U)
#define TIM_CR2_CCDS_Msk          (0x1UL << TIM_CR2_CCDS_Pos)                  /*!< 0x00000008 */
#define TIM_CR2_CCDS              TIM_CR2_CCDS_Msk                             /*!<Capture/Compare DMA Selection            */

#define TIM_CR2_MMS_Pos           (4U)
#define TIM_CR2_MMS_Msk           (0x7UL << TIM_CR2_MMS_Pos)                   /*!< 0x00000070 */
#define TIM_CR2_MMS               TIM_CR2_MMS_Msk                              /*!<MMS[2:0] bits (Master Mode Selection) */
#define TIM_CR2_MMS_0             (0x1UL << TIM_CR2_MMS_Pos)                   /*!< 0x0010 */
#define TIM_CR2_MMS_1             (0x2UL << TIM_CR2_MMS_Pos)                   /*!< 0x0020 */
#define TIM_CR2_MMS_2             (0x4UL << TIM_CR2_MMS_Pos)                   /*!< 0x0040 */

#define TIM_CR2_TI1S_Pos          (7U)
#define TIM_CR2_TI1S_Msk          (0x1UL << TIM_CR2_TI1S_Pos)                  /*!< 0x00000080 */
#define TIM_CR2_TI1S              TIM_CR2_TI1S_Msk                             /*!<TI1 Selection */
#define TIM_CR2_OIS1_Pos          (8U)
#define TIM_CR2_OIS1_Msk          (0x1UL << TIM_CR2_OIS1_Pos)                  /*!< 0x00000100 */
#define TIM_CR2_OIS1              TIM_CR2_OIS1_Msk                             /*!<Output Idle state 1 (OC1 output)  */
#define TIM_CR2_OIS1N_Pos         (9U)
#define TIM_CR2_OIS1N_Msk         (0x1UL << TIM_CR2_OIS1N_Pos)                 /*!< 0x00000200 */
#define TIM_CR2_OIS1N             TIM_CR2_OIS1N_Msk                            /*!<Output Idle state 1 (OC1N output) */
#define TIM_CR2_OIS2_Pos          (10U)
#define TIM_CR2_OIS2_Msk          (0x1UL << TIM_CR2_OIS2_Pos)                  /*!< 0x00000400 */
#define TIM_CR2_OIS2              TIM_CR2_OIS2_Msk                             /*!<Output Idle state 2 (OC2 output)  */
#define TIM_CR2_OIS2N_Pos         (11U)
#define TIM_CR2_OIS2N_Msk         (0x1UL << TIM_CR2_OIS2N_Pos)                 /*!< 0x00000800 */
#define TIM_CR2_OIS2N             TIM_CR2_OIS2N_Msk                            /*!<Output Idle state 2 (OC2N output) */
#define TIM_CR2_OIS3_Pos          (12U)
#define TIM_CR2_OIS3_Msk          (0x1UL << TIM_CR2_OIS3_Pos)                  /*!< 0x00001000 */
#define TIM_CR2_OIS3              TIM_CR2_OIS3_Msk                             /*!<Output Idle state 3 (OC3 output)  */
#define TIM_CR2_OIS3N_Pos         (13U)
#define TIM_CR2_OIS3N_Msk         (0x1UL << TIM_CR2_OIS3N_Pos)                 /*!< 0x00002000 */
#define TIM_CR2_OIS3N             TIM_CR2_OIS3N_Msk                            /*!<Output Idle state 3 (OC3N output) */
#define TIM_CR2_OIS4_Pos          (14U)
#define TIM_CR2_OIS4_Msk          (0x1UL << TIM_CR2_OIS4_Pos)                  /*!< 0x00004000 */
#define TIM_CR2_OIS4              TIM_CR2_OIS4_Msk                             /*!<Output Idle state 4 (OC4 output)  */

/*******************  Bit definition for TIM_SMCR register  *******************/
#define TIM_SMCR_SMS_Pos          (0U)
#define TIM_SMCR_SMS_Msk          (0x7UL << TIM_SMCR_SMS_Pos)                  /*!< 0x00000007 */
#define TIM_SMCR_SMS              TIM_SMCR_SMS_Msk                             /*!<SMS[2:0] bits (Slave mode selection)    */
#define TIM_SMCR_SMS_0            (0x1UL << TIM_SMCR_SMS_Pos)                  /*!< 0x0001 */
#define TIM_SMCR_SMS_1            (0x2UL << TIM_SMCR_SMS_Pos)                  /*!< 0x0002 */
#define TIM_SMCR_SMS_2            (0x4UL << TIM_SMCR_SMS_Pos)                  /*!< 0x0004 */

#define TIM_SMCR_TS_Pos           (4U)
#define TIM_SMCR_TS_Msk           (0x7UL << TIM_SMCR_TS_Pos)                   /*!< 0x00000070 */
#define TIM_SMCR_TS               TIM_SMCR_TS_Msk                              /*!<TS[2:0] bits (Trigger selection)        */
#define TIM_SMCR_TS_0             (0x1UL << TIM_SMCR_TS_Pos)                   /*!< 0x0010 */
#define TIM_SMCR_TS_1             (0x2UL << TIM_SMCR_TS_Pos)                   /*!< 0x0020 */
#define TIM_SMCR_TS_2             (0x4UL << TIM_SMCR_TS_Pos)                   /*!< 0x0040 */

#define TIM_SMCR_MSM_Pos          (7U)
#define TIM_SMCR_MSM_Msk          (0x1UL << TIM_SMCR_MSM_Pos)                  /*!< 0x00000080 */
#define TIM_SMCR_MSM              TIM_SMCR_MSM_Msk                             /*!<Master/slave mode                       */

#define TIM_SMCR_ETF_Pos          (8U)
#define TIM_SMCR_ETF_Msk          (0xFUL << TIM_SMCR_ETF_Pos)                  /*!< 0x00000F00 */
#define TIM_SMCR_ETF              TIM_SMCR_ETF_Msk                             /*!<ETF[3:0] bits (External trigger filter) */
#define TIM_SMCR_ETF_0            (0x1UL << TIM_SMCR_ETF_Pos)                  /*!< 0x0100 */
#define TIM_SMCR_ETF_1            (0x2UL << TIM_SMCR_ETF_Pos)                  /*!< 0x0200 */
#define TIM_SMCR_ETF_2            (0x4UL << TIM_SMCR_ETF_Pos)                  /*!< 0x0400 */
#define TIM_SMCR_ETF_3            (0x8UL << TIM_SMCR_ETF_Pos)                  /*!< 0x0800 */

#define TIM_SMCR_ETPS_Pos         (12U)
#define TIM_SMCR_ETPS_Msk         (0x3UL << TIM_SMCR_ETPS_Pos)                 /*!< 0x00003000 */
#define TIM_SMCR_ETPS             TIM_SMCR_ETPS_Msk                            /*!<ETPS[1:0] bits (External trigger prescaler) */
#define TIM_SMCR_ETPS_0           (0x1UL << TIM_SMCR_ETPS_Pos)                 /*!< 0x1000 */
#define TIM_SMCR_ETPS_1           (0x2UL << TIM_SMCR_ETPS_Pos)                 /*!< 0x2000 */

#define TIM_SMCR_ECE_Pos          (14U)
#define TIM_SMCR_ECE_Msk          (0x1UL << TIM_SMCR_ECE_Pos)                  /*!< 0x00004000 */
#define TIM_SMCR_ECE              TIM_SMCR_ECE_Msk                             /*!<External clock enable     */
#define TIM_SMCR_ETP_Pos          (15U)
#define TIM_SMCR_ETP_Msk          (0x1UL << TIM_SMCR_ETP_Pos)                  /*!< 0x00008000 */
#define TIM_SMCR_ETP              TIM_SMCR_ETP_Msk                             /*!<External trigger polarity */

/*******************  Bit definition for TIM_DIER register  *******************/
#define TIM_DIER_UIE_Pos          (0U)
#define TIM_DIER_UIE_Msk          (0x1UL << TIM_DIER_UIE_Pos)                  /*!< 0x00000001 */
#define TIM_DIER_UIE              TIM_DIER_UIE_Msk                             /*!<Update interrupt enable */
#define TIM_DIER_CC1IE_Pos        (1U)
#define TIM_DIER_CC1IE_Msk        (0x1UL << TIM_DIER_CC1IE_Pos)                /*!< 0x00000002 */
#define TIM_DIER_CC1IE            TIM_DIER_CC1IE_Msk                           /*!<Capture/Compare 1 interrupt enable   */
#define TIM_DIER_CC2IE_Pos        (2U)
#define TIM_DIER_CC2IE_Msk        (0x1UL << TIM_DIER_CC2IE_Pos)                /*!< 0x00000004 */
#define TIM_DIER_CC2IE            TIM_DIER_CC2IE_Msk                           /*!<Capture/Compare 2 interrupt enable   */
#define TIM_DIER_CC3IE_Pos        (3U)
#define TIM_DIER_CC3IE_Msk        (0x1UL << TIM_DIER_CC3IE_Pos)                /*!< 0x00000008 */
#define TIM_DIER_CC3IE            TIM_DIER_CC3IE_Msk                           /*!<Capture/Compare 3 interrupt enable   */
#define TIM_DIER_CC4IE_Pos        (4U)
#define TIM_DIER_CC4IE_Msk        (0x1UL << TIM_DIER_CC4IE_Pos)                /*!< 0x00000010 */
#define TIM_DIER_CC4IE            TIM_DIER_CC4IE_Msk                           /*!<Capture/Compare 4 interrupt enable   */
#define TIM_DIER_COMIE_Pos        (5U)
#define TIM_DIER_COMIE_Msk        (0x1UL << TIM_DIER_COMIE_Pos)                /*!< 0x00000020 */
#define TIM_DIER_COMIE            TIM_DIER_COMIE_Msk                           /*!<COM interrupt enable                 */
#define TIM_DIER_TIE_Pos          (6U)
#define TIM_DIER_TIE_Msk          (0x1UL << TIM_DIER_TIE_Pos)                  /*!< 0x00000040 */
#define TIM_DIER_TIE              TIM_DIER_TIE_Msk                             /*!<Trigger interrupt enable             */
#define TIM_DIER_BIE_Pos          (7U)
#define TIM_DIER_BIE_Msk          (0x1UL << TIM_DIER_BIE_Pos)                  /*!< 0x00000080 */
#define TIM_DIER_BIE              TIM_DIER_BIE_Msk                             /*!<Break interrupt enable               */
#define TIM_DIER_UDE_Pos          (8U)
#define TIM_DIER_UDE_Msk          (0x1UL << TIM_DIER_UDE_Pos)                  /*!< 0x00000100 */
#define TIM_DIER_UDE              TIM_DIER_UDE_Msk                             /*!<Update DMA request enable            */
#define TIM_DIER_CC1DE_Pos        (9U)
#define TIM_DIER_CC1DE_Msk        (0x1UL << TIM_DIER_CC1DE_Pos)                /*!< 0x00000200 */
#define TIM_DIER_CC1DE            TIM_DIER_CC1DE_Msk                           /*!<Capture/Compare 1 DMA request enable */
#define TIM_DIER_CC2DE_Pos        (10U)
#define TIM_DIER_CC2DE_Msk        (0x1UL << TIM_DIER_CC2DE_Pos)                /*!< 0x00000400 */
#define TIM_DIER_CC2DE            TIM_DIER_CC2DE_Msk                           /*!<Capture/Compare 2 DMA request enable */
#define TIM_DIER_CC3DE_Pos        (11U)
#define TIM_DIER_CC3DE_Msk        (0x1UL << TIM_DIER_CC3DE_Pos)                /*!< 0x00000800 */
#define TIM_DIER_CC3DE            TIM_DIER_CC3DE_Msk                           /*!<Capture/Compare 3 DMA request enable */
#define TIM_DIER_CC4DE_Pos        (12U)
#define TIM_DIER_CC4DE_Msk        (0x1UL << TIM_DIER_CC4DE_Pos)                /*!< 0x00001000 */
#define TIM_DIER_CC4DE            TIM_DIER_CC4DE_Msk                           /*!<Capture/Compare 4 DMA request enable */
#define TIM_DIER_COMDE_Pos        (13U)
#define TIM_DIER_COMDE_Msk        (0x1UL << TIM_DIER_COMDE_Pos)                /*!< 0x00002000 */
#define TIM_DIER_COMDE            TIM_DIER_COMDE_Msk                           /*!<COM DMA request enable               */
#define TIM_DIER_TDE_Pos          (14U)
#define TIM_DIER_TDE_Msk          (0x1UL << TIM_DIER_TDE_Pos)                  /*!< 0x00004000 */
#define TIM_DIER_TDE              TIM_DIER_TDE_Msk                             /*!<Trigger DMA request enable           */

/********************  Bit definition for TIM_SR register  ********************/
#define TIM_SR_UIF_Pos            (0U)
#define TIM_SR_UIF_Msk            (0x1UL << TIM_SR_UIF_Pos)                    /*!< 0x00000001 */
#define TIM_SR_UIF                TIM_SR_UIF_Msk                               /*!<Update interrupt Flag              */
#define TIM_SR_CC1IF_Pos          (1U)
#define TIM_SR_CC1IF_Msk          (0x1UL << TIM_SR_CC1IF_Pos)                  /*!< 0x00000002 */
#define TIM_SR_CC1IF              TIM_SR_CC1IF_Msk                             /*!<Capture/Compare 1 interrupt Flag   */
#define TIM_SR_CC2IF_Pos          (2U)
#define TIM_SR_CC2IF_Msk          (0x1UL << TIM_SR_CC2IF_Pos)                  /*!< 0x00000004 */
#define TIM_SR_CC2IF              TIM_SR_CC2IF_Msk                             /*!<Capture/Compare 2 interrupt Flag   */
#define TIM_SR_CC3IF_Pos          (3U)
#define TIM_SR_CC3IF_Msk          (0x1UL << TIM_SR_CC3IF_Pos)                  /*!< 0x00000008 */
#define TIM_SR_CC3IF              TIM_SR_CC3IF_Msk                             /*!<Capture/Compare 3 interrupt Flag   */
#define TIM_SR_CC4IF_Pos          (4U)
#define TIM_SR_CC4IF_Msk          (0x1UL << TIM_SR_CC4IF_Pos)                  /*!< 0x00000010 */
#define TIM_SR_CC4IF              TIM_SR_CC4IF_Msk                             /*!<Capture/Compare 4 interrupt Flag   */
#define TIM_SR_COMIF_Pos          (5U)
#define TIM_SR_COMIF_Msk          (0x1UL << TIM_SR_COMIF_Pos)                  /*!< 0x00000020 */
#define TIM_SR_COMIF              TIM_SR_COMIF_Msk                             /*!<COM interrupt Flag                 */
#define TIM_SR_TIF_Pos            (6U)
#define TIM_SR_TIF_Msk            (0x1UL << TIM_SR_TIF_Pos)                    /*!< 0x00000040 */
#define TIM_SR_TIF                TIM_SR_TIF_Msk                               /*!<Trigger interrupt Flag             */
#define TIM_SR_BIF_Pos            (7U)
#define TIM_SR_BIF_Msk            (0x1UL << TIM_SR_BIF_Pos)                    /*!< 0x00000080 */
#define TIM_SR_BIF                TIM_SR_BIF_Msk                               /*!<Break interrupt Flag               */
#define TIM_SR_CC1OF_Pos          (9U)
#define TIM_SR_CC1OF_Msk          (0x1UL << TIM_SR_CC1OF_Pos)                  /*!< 0x00000200 */
#define TIM_SR_CC1OF              TIM_SR_CC1OF_Msk                             /*!<Capture/Compare 1 Overcapture Flag */
#define TIM_SR_CC2OF_Pos          (10U)
#define TIM_SR_CC2OF_Msk          (0x1UL << TIM_SR_CC2OF_Pos)                  /*!< 0x00000400 */
#define TIM_SR_CC2OF              TIM_SR_CC2OF_Msk                             /*!<Capture/Compare 2 Overcapture Flag */
#define TIM_SR_CC3OF_Pos          (11U)
#define TIM_SR_CC3OF_Msk          (0x1UL << TIM_SR_CC3OF_Pos)                  /*!< 0x00000800 */
#define TIM_SR_CC3OF              TIM_SR_CC3OF_Msk                             /*!<Capture/Compare 3 Overcapture Flag */
#define TIM_SR_CC4OF_Pos          (12U)
#define TIM_SR_CC4OF_Msk          (0x1UL << TIM_SR_CC4OF_Pos)                  /*!< 0x00001000 */
#define TIM_SR_CC4OF              TIM_SR_CC4OF_Msk                             /*!<Capture/Compare 4 Overcapture Flag */

/*******************  Bit definition for TIM_EGR register  ********************/
#define TIM_EGR_UG_Pos            (0U)
#define TIM_EGR_UG_Msk            (0x1UL << TIM_EGR_UG_Pos)                    /*!< 0x00000001 */
#define TIM_EGR_UG                TIM_EGR_UG_Msk                               /*!<Update Generation                         */
#define TIM_EGR_CC1G_Pos          (1U)
#define TIM_EGR_CC1G_Msk          (0x1UL << TIM_EGR_CC1G_Pos)                  /*!< 0x00000002 */
#define TIM_EGR_CC1G              TIM_EGR_CC1G_Msk                             /*!<Capture/Compare 1 Generation              */
#define TIM_EGR_CC2G_Pos          (2U)
#define TIM_EGR_CC2G_Msk          (0x1UL << TIM_EGR_CC2G_Pos)                  /*!< 0x00000004 */
#define TIM_EGR_CC2G              TIM_EGR_CC2G_Msk                             /*!<Capture/Compare 2 Generation              */
#define TIM_EGR_CC3G_Pos          (3U)
#define TIM_EGR_CC3G_Msk          (0x1UL << TIM_EGR_CC3G_Pos)                  /*!< 0x00000008 */
#define TIM_EGR_CC3G              TIM_EGR_CC3G_Msk                             /*!<Capture/Compare 3 Generation              */
#define TIM_EGR_CC4G_Pos          (4U)
#define TIM_EGR_CC4G_Msk          (0x1UL << TIM_EGR_CC4G_Pos)                  /*!< 0x00000010 */
#define TIM_EGR_CC4G              TIM_EGR_CC4G_Msk                             /*!<Capture/Compare 4 Generation              */
#define TIM_EGR_COMG_Pos          (5U)
#define TIM_EGR_COMG_Msk          (0x1UL << TIM_EGR_COMG_Pos)                  /*!< 0x00000020 */
#define TIM_EGR_COMG              TIM_EGR_COMG_Msk                             /*!<Capture/Compare Control Update Generation */
#define TIM_EGR_TG_Pos            (6U)
#define TIM_EGR_TG_Msk            (0x1UL << TIM_EGR_TG_Pos)                    /*!< 0x00000040 */
#define TIM_EGR_TG                TIM_EGR_TG_Msk                               /*!<Trigger Generation                        */
#define TIM_EGR_BG_Pos            (7U)
#define TIM_EGR_BG_Msk            (0x1UL << TIM_EGR_BG_Pos)                    /*!< 0x00000080 */
#define TIM_EGR_BG                TIM_EGR_BG_Msk                               /*!<Break Generation                          */

/******************  Bit definition for TIM_CCMR1 register  *******************/
#define TIM_CCMR1_CC1S_Pos        (0U)
#define TIM_CCMR1_CC1S_Msk        (0x3UL << TIM_CCMR1_CC1S_Pos)                /*!< 0x00000003 */
#define TIM_CCMR1_CC1S            TIM_CCMR1_CC1S_Msk                           /*!<CC1S[1:0] bits (Capture/Compare 1 Selection) */
#define TIM_CCMR1_CC1S_0          (0x1UL << TIM_CCMR1_CC1S_Pos)                /*!< 0x0001 */
#define TIM_CCMR1_CC1S_1          (0x2UL << TIM_CCMR1_CC1S_Pos)                /*!< 0x0002 */

#define TIM_CCMR1_OC1FE_Pos       (2U)
#define TIM_CCMR1_OC1FE_Msk       (0x1UL << TIM_CCMR1_OC1FE_Pos)               /*!< 0x00000004 */
#define TIM_CCMR1_OC1FE           TIM_CCMR1_OC1FE_Msk                          /*!<Output Compare 1 Fast enable                 */
#define TIM_CCMR1_OC1PE_Pos       (3U)
#define TIM_CCMR1_OC1PE_Msk       (0x1UL << TIM_CCMR1_OC1PE_Pos)               /*!< 0x00000008 */
#define TIM_CCMR1_OC1PE           TIM_CCMR1_OC1PE_Msk                          /*!<Output Compare 1 Preload enable              */

#define TIM_CCMR1_OC1M_Pos        (4U)
#define TIM_CCMR1_OC1M_Msk        (0x7UL << TIM_CCMR1_OC1M_Pos)                /*!< 0x00000070 */
#define TIM_CCMR1_OC1M            TIM_CCMR1_OC1M_Msk                           /*!<OC1M[2:0] bits (Output Compare 1 Mode)       */
#define TIM_CCMR1_OC1M_0          (0x1UL << TIM_CCMR1_OC1M_Pos)                /*!< 0x0010 */
#define TIM_CCMR1_OC1M_1          (0x2UL << TIM_CCMR1_OC1M_Pos)                /*!< 0x0020 */
#define TIM_CCMR1_OC1M_2          (0x4UL << TIM_CCMR1_OC1M_Pos)                /*!< 0x0040 */

#define TIM_CCMR1_OC1CE_Pos       (7U)
#define TIM_CCMR1_OC1CE_Msk       (0x1UL << TIM_CCMR1_OC1CE_Pos)               /*!< 0x00000080 */
#define TIM_CCMR1_OC1CE           TIM_CCMR1_OC1CE_Msk                          /*!<Output Compare 1Clear Enable                 */

#define TIM_CCMR1_CC2S_Pos        (8U)
#define TIM_CCMR1_CC2S_Msk        (0x3UL << TIM_CCMR1_CC2S_Pos)                /*!< 0x00000300 */
#define TIM_CCMR1_CC2S            TIM_CCMR1_CC2S_Msk                           /*!<CC2S[1:0] bits (Capture/Compare 2 Selection) */
#define TIM_CCMR1_CC2S_0          (0x1UL << TIM_CCMR1_CC2S_Pos)                /*!< 0x0100 */
#define TIM_CCMR1_CC2S_1          (0x2UL << TIM_CCMR1_CC2S_Pos)                /*!< 0x0200 */

#define TIM_CCMR1_OC2FE_Pos       (10U)
#define TIM_CCMR1_OC2FE_Msk       (0x1UL << TIM_CCMR1_OC2FE_Pos)               /*!< 0x00000400 */
#define TIM_CCMR1_OC2FE           TIM_CCMR1_OC2FE_Msk                          /*!<Output Compare 2 Fast enable                 */
#define TIM_CCMR1_OC2PE_Pos       (11U)
#define TIM_CCMR1_OC2PE_Msk       (0x1UL << TIM_CCMR1_OC2PE_Pos)               /*!< 0x00000800 */
#define TIM_CCMR1_OC2PE           TIM_CCMR1_OC2PE_Msk                          /*!<Output Compare 2 Preload enable              */

#define TIM_CCMR1_OC2M_Pos        (12U)
#define TIM_CCMR1_OC2M_Msk        (0x7UL << TIM_CCMR1_OC2M_Pos)                /*!< 0x00007000 */
#define TIM_CCMR1_OC2M            TIM_CCMR1_OC2M_Msk                           /*!<OC2M[2:0] bits (Output Compare 2 Mode)       */
#define TIM_CCMR1_OC2M_0          (0x1UL << TIM_CCMR1_OC2M_Pos)                /*!< 0x1000 */
#define TIM_CCMR1_OC2M_1          (0x2UL << TIM_CCMR1_OC2M_Pos)                /*!< 0x2000 */
#define TIM_CCMR1_OC2M_2          (0x4UL << TIM_CCMR1_OC2M_Pos)                /*!< 0x4000 */

#define TIM_CCMR1_OC2CE_Pos       (15U)
#define TIM_CCMR1_OC2CE_Msk       (0x1UL << TIM_CCMR1_OC2CE_Pos)               /*!< 0x00008000 */
#define TIM_CCMR1_OC2CE           TIM_CCMR1_OC2CE_Msk                          /*!<Output Compare 2 Clear Enable */

/*----------------------------------------------------------------------------*/

#define TIM_CCMR1_IC1PSC_Pos      (2U)
#define TIM_CCMR1_IC1PSC_Msk      (0x3UL << TIM_CCMR1_IC1PSC_Pos)              /*!< 0x0000000C */
#define TIM_CCMR1_IC1PSC          TIM_CCMR1_IC1PSC_Msk                         /*!<IC1PSC[1:0] bits (Input Capture 1 Prescaler) */
#define TIM_CCMR1_IC1PSC_0        (0x1UL << TIM_CCMR1_IC1PSC_Pos)              /*!< 0x0004 */
#define TIM_CCMR1_IC1PSC_1        (0x2UL << TIM_CCMR1_IC1PSC_Pos)              /*!< 0x0008 */

#define TIM_CCMR1_IC1F_Pos        (4U)
#define TIM_CCMR1_IC1F_Msk        (0xFUL << TIM_CCMR1_IC1F_Pos)                /*!< 0x000000F0 */
#define TIM_CCMR1_IC1F            TIM_CCMR1_IC1F_Msk                           /*!<IC1F[3:0] bits (Input Capture 1 Filter)      */
#define TIM_CCMR1_IC1F_0          (0x1UL << TIM_CCMR1_IC1F_Pos)                /*!< 0x0010 */
#define TIM_CCMR1_IC1F_1          (0x2UL << TIM_CCMR1_IC1F_Pos)                /*!< 0x0020 */
#define TIM_CCMR1_IC1F_2          (0x4UL << TIM_CCMR1_IC1F_Pos)                /*!< 0x0040 */
#define TIM_CCMR1_IC1F_3          (0x8UL << TIM_CCMR1_IC1F_Pos)                /*!< 0x0080 */

#define TIM_CCMR1_IC2PSC_Pos      (10U)
#define TIM_CCMR1_IC2PSC_Msk      (0x3UL << TIM_CCMR1_IC2PSC_Pos)              /*!< 0x00000C00 */
#define TIM_CCMR1_IC2PSC          TIM_CCMR1_IC2PSC_Msk                         /*!<IC2PSC[1:0] bits (Input Capture 2 Prescaler)  */
#define TIM_CCMR1_IC2PSC_0        (0x1UL << TIM_CCMR1_IC2PSC_Pos)              /*!< 0x0400 */
#define TIM_CCMR1_IC2PSC_1        (0x2UL << TIM_CCMR1_IC2PSC_Pos)              /*!< 0x0800 */

#define TIM_CCMR1_IC2F_Pos        (12U)
#define TIM_CCMR1_IC2F_Msk        (0xFUL << TIM_CCMR1_IC2F_Pos)                /*!< 0x0000F000 */
#define TIM_CCMR1_IC2F            TIM_CCMR1_IC2F_Msk                           /*!<IC2F[3:0] bits (Input Capture 2 Filter)       */
#define TIM_CCMR1_IC2F_0          (0x1UL << TIM_CCMR1_IC2F_Pos)                /*!< 0x1000 */
#define TIM_CCMR1_IC2F_1          (0x2UL << TIM_CCMR1_IC2F_Pos)                /*!< 0x2000 */
#define TIM_CCMR1_IC2F_2          (0x4UL << TIM_CCMR1_IC2F_Pos)                /*!< 0x4000 */
#define TIM_CCMR1_IC2F_3          (0x8UL << TIM_CCMR1_IC2F_Pos)                /*!< 0x8000 */

/******************  Bit definition for TIM_CCMR2 register  *******************/
#define TIM_CCMR2_CC3S_Pos        (0U)
#define TIM_CCMR2_CC3S_Msk        (0x3UL << TIM_CCMR2_CC3S_Pos)                /*!< 0x00000003 */
#define TIM_CCMR2_CC3S            TIM_CCMR2_CC3S_Msk                           /*!<CC3S[1:0] bits (Capture/Compare 3 Selection)  */
#define TIM_CCMR2_CC3S_0          (0x1UL << TIM_CCMR2_CC3S_Pos)                /*!< 0x0001 */
#define TIM_CCMR2_CC3S_1          (0x2UL << TIM_CCMR2_CC3S_Pos)                /*!< 0x0002 */

#define TIM_CCMR2_OC3FE_Pos       (2U)
#define TIM_CCMR2_OC3FE_Msk       (0x1UL << TIM_CCMR2_OC3FE_Pos)               /*!< 0x00000004 */
#define TIM_CCMR2_OC3FE           TIM_CCMR2_OC3FE_Msk                          /*!<Output Compare 3 Fast enable           */
#define TIM_CCMR2_OC3PE_Pos       (3U)
#define TIM_CCMR2_OC3PE_Msk       (0x1UL << TIM_CCMR2_OC3PE_Pos)               /*!< 0x00000008 */
#define TIM_CCMR2_OC3PE           TIM_CCMR2_OC3PE_Msk                          /*!<Output Compare 3 Preload enable        */

#define TIM_CCMR2_OC3M_Pos        (4U)
#define TIM_CCMR2_OC3M_Msk        (0x7UL << TIM_CCMR2_OC3M_Pos)                /*!< 0x00000070 */
#define TIM_CCMR2_OC3M            TIM_CCMR2_OC3M_Msk                           /*!<OC3M[2:0] bits (Output Compare 3 Mode) */
#define TIM_CCMR2_OC3M_0          (0x1UL << TIM_CCMR2_OC3M_Pos)                /*!< 0x0010 */
#define TIM_CCMR2_OC3M_1          (0x2UL << TIM_CCMR2_OC3M_Pos)                /*!< 0x0020 */
#define TIM_CCMR2_OC3M_2          (0x4UL << TIM_CCMR2_OC3M_Pos)                /*!< 0x0040 */

#define TIM_CCMR2_OC3CE_Pos       (7U)
#define TIM_CCMR2_OC3CE_Msk       (0x1UL << TIM_CCMR2_OC3CE_Pos)               /*!< 0x00000080 */
#define TIM_CCMR2_OC3CE           TIM_CCMR2_OC3CE_Msk                          /*!<Output Compare 3 Clear Enable */

#define TIM_CCMR2_CC4S_Pos        (8U)
#define TIM_CCMR2_CC4S_Msk        (0x3UL << TIM_CCMR2_CC4S_Pos)                /*!< 0x00000300 */
#define TIM_CCMR2_CC4S            TIM_CCMR2_CC4S_Msk                           /*!<CC4S[1:0] bits (Capture/Compare 4 Selection) */
#define TIM_CCMR2_CC4S_0          (0x1UL << TIM_CCMR2_CC4S_Pos)                /*!< 0x0100 */
#define TIM_CCMR2_CC4S_1          (0x2UL << TIM_CCMR2_CC4S_Pos)                /*!< 0x0200 */

#define TIM_CCMR2_OC4FE_Pos       (10U)
#define TIM_CCMR2_OC4FE_Msk       (0x1UL << TIM_CCMR2_OC4FE_Pos)               /*!< 0x00000400 */
#define TIM_CCMR2_OC4FE           TIM_CCMR2_OC4FE_Msk                          /*!<Output Compare 4 Fast enable    */
#define TIM_CCMR2_OC4PE_Pos       (11U)
#define TIM_CCMR2_OC4PE_Msk       (0x1UL << TIM_CCMR2_OC4PE_Pos)               /*!< 0x00000800 */
#define TIM_CCMR2_OC4PE           TIM_CCMR2_OC4PE_Msk                          /*!<Output Compare 4 Preload enable */

#define TIM_CCMR2_OC4M_Pos        (12U)
#define TIM_CCMR2_OC4M_Msk        (0x7UL << TIM_CCMR2_OC4M_Pos)                /*!< 0x00007000 */
#define TIM_CCMR2_OC4M            TIM_CCMR2_OC4M_Msk                           /*!<OC4M[2:0] bits (Output Compare 4 Mode) */
#define TIM_CCMR2_OC4M_0          (0x1UL << TIM_CCMR2_OC4M_Pos)                /*!< 0x1000 */
#define TIM_CCMR2_OC4M_1          (0x2UL << TIM_CCMR2_OC4M_Pos)                /*!< 0x2000 */
#define TIM_CCMR2_OC4M_2          (0x4UL << TIM_CCMR2_OC4M_Pos)                /*!< 0x4000 */

#define TIM_CCMR2_OC4CE_Pos       (15U)
#define TIM_CCMR2_OC4CE_Msk       (0x1UL << TIM_CCMR2_OC4CE_Pos)               /*!< 0x00008000 */
#define TIM_CCMR2_OC4CE           TIM_CCMR2_OC4CE_Msk                          /*!<Output Compare 4 Clear Enable */

/*----------------------------------------------------------------------------*/

#define TIM_CCMR2_IC3PSC_Pos      (2U)
#define TIM_CCMR2_IC3PSC_Msk      (0x3UL << TIM_CCMR2_IC3PSC_Pos)              /*!< 0x0000000C */
#define TIM_CCMR2_IC3PSC          TIM_CCMR2_IC3PSC_Msk                         /*!<IC3PSC[1:0] bits (Input Capture 3 Prescaler) */
#define TIM_CCMR2_IC3PSC_0        (0x1UL << TIM_CCMR2_IC3PSC_Pos)              /*!< 0x0004 */
#define TIM_CCMR2_IC3PSC_1        (0x2UL << TIM_CCMR2_IC3PSC_Pos)              /*!< 0x0008 */

#define TIM_CCMR2_IC3F_Pos        (4U)
#define TIM_CCMR2_IC3F_Msk        (0xFUL << TIM_CCMR2_IC3F_Pos)                /*!< 0x000000F0 */
#define TIM_CCMR2_IC3F            TIM_CCMR2_IC3F_Msk                           /*!<IC3F[3:0] bits (Input Capture 3 Filter) */
#define TIM_CCMR2_IC3F_0          (0x1UL << TIM_CCMR2_IC3F_Pos)                /*!< 0x0010 */
#define TIM_CCMR2_IC3F_1          (0x2UL << TIM_CCMR2_IC3F_Pos)                /*!< 0x0020 */
#define TIM_CCMR2_IC3F_2          (0x4UL << TIM_CCMR2_IC3F_Pos)                /*!< 0x0040 */
#define TIM_CCMR2_IC3F_3          (0x8UL << TIM_CCMR2_IC3F_Pos)                /*!< 0x0080 */

#define TIM_CCMR2_IC4PSC_Pos      (10U)
#define TIM_CCMR2_IC4PSC_Msk      (0x3UL << TIM_CCMR2_IC4PSC_Pos)              /*!< 0x00000C00 */
#define TIM_CCMR2_IC4PSC          TIM_CCMR2_IC4PSC_Msk                         /*!<IC4PSC[1:0] bits (Input Capture 4 Prescaler) */
#define TIM_CCMR2_IC4PSC_0        (0x1UL << TIM_CCMR2_IC4PSC_Pos)              /*!< 0x0400 */
#define TIM_CCMR2_IC4PSC_1        (0x2UL << TIM_CCMR2_IC4PSC_Pos)              /*!< 0x0800 */

#define TIM_CCMR2_IC4F_Pos        (12U)
#define TIM_CCMR2_IC4F_Msk        (0xFUL << TIM_CCMR2_IC4F_Pos)                /*!< 0x0000F000 */
#define TIM_CCMR2_IC4F            TIM_CCMR2_IC4F_Msk                           /*!<IC4F[3:0] bits (Input Capture 4 Filter) */
#define TIM_CCMR2_IC4F_0          (0x1UL << TIM_CCMR2_IC4F_Pos)                /*!< 0x1000 */
#define TIM_CCMR2_IC4F_1          (0x2UL << TIM_CCMR2_IC4F_Pos)                /*!< 0x2000 */
#define TIM_CCMR2_IC4F_2          (0x4UL << TIM_CCMR2_IC4F_Pos)                /*!< 0x4000 */
#define TIM_CCMR2_IC4F_3          (0x8UL << TIM_CCMR2_IC4F_Pos)                /*!< 0x8000 */

/*******************  Bit definition for TIM_CCER register  *******************/
#define TIM_CCER_CC1E_Pos         (0U)
#define TIM_CCER_CC1E_Msk         (0x1UL << TIM_CCER_CC1E_Pos)                 /*!< 0x00000001 */
#define TIM_CCER_CC1E             TIM_CCER_CC1E_Msk                            /*!<Capture/Compare 1 output enable                 */
#define TIM_CCER_CC1P_Pos         (1U)
#define TIM_CCER_CC1P_Msk         (0x1UL << TIM_CCER_CC1P_Pos)                 /*!< 0x00000002 */
#define TIM_CCER_CC1P             TIM_CCER_CC1P_Msk                            /*!<Capture/Compare 1 output Polarity               */
#define TIM_CCER_CC1NE_Pos        (2U)
#define TIM_CCER_CC1NE_Msk        (0x1UL << TIM_CCER_CC1NE_Pos)                /*!< 0x00000004 */
#define TIM_CCER_CC1NE            TIM_CCER_CC1NE_Msk                           /*!<Capture/Compare 1 Complementary output enable   */
#define TIM_CCER_CC1NP_Pos        (3U)
#define TIM_CCER_CC1NP_Msk        (0x1UL << TIM_CCER_CC1NP_Pos)                /*!< 0x00000008 */
#define TIM_CCER_CC1NP            TIM_CCER_CC1NP_Msk                           /*!<Capture/Compare 1 Complementary output Polarity */
#define TIM_CCER_CC2E_Pos         (4U)
#define TIM_CCER_CC2E_Msk         (0x1UL << TIM_CCER_CC2E_Pos)                 /*!< 0x00000010 */
#define TIM_CCER_CC2E             TIM_CCER_CC2E_Msk                            /*!<Capture/Compare 2 output enable                 */
#define TIM_CCER_CC2P_Pos         (5U)
#define TIM_CCER_CC2P_Msk         (0x1UL << TIM_CCER_CC2P_Pos)                 /*!< 0x00000020 */
#define TIM_CCER_CC2P             TIM_CCER_CC2P_Msk                            /*!<Capture/Compare 2 output Polarity               */
#define TIM_CCER_CC2NE_Pos        (6U)
#define TIM_CCER_CC2NE_Msk        (0x1UL << TIM_CCER_CC2NE_Pos)                /*!< 0x00000040 */
#define TIM_CCER_CC2NE            TIM_CCER_CC2NE_Msk                           /*!<Capture/Compare 2 Complementary output enable   */
#define TIM_CCER_CC2NP_Pos        (7U)
#define TIM_CCER_CC2NP_Msk        (0x1UL << TIM_CCER_CC2NP_Pos)                /*!< 0x00000080 */
#define TIM_CCER_CC2NP            TIM_CCER_CC2NP_Msk                           /*!<Capture/Compare 2 Complementary output Polarity */
#define TIM_CCER_CC3E_Pos         (8U)
#define TIM_CCER_CC3E_Msk         (0x1UL << TIM_CCER_CC3E_Pos)                 /*!< 0x00000100 */
#define TIM_CCER_CC3E             TIM_CCER_CC3E_Msk                            /*!<Capture/Compare 3 output enable                 */
#define TIM_CCER_CC3P_Pos         (9U)
#define TIM_CCER_CC3P_Msk         (0x1UL << TIM_CCER_CC3P_Pos)                 /*!< 0x00000200 */
#define TIM_CCER_CC3P             TIM_CCER_CC3P_Msk                            /*!<Capture/Compare 3 output Polarity               */
#define TIM_CCER_CC3NE_Pos        (10U)
#define TIM_CCER_CC3NE_Msk        (0x1UL << TIM_CCER_CC3NE_Pos)                /*!< 0x00000400 */
#define TIM_CCER_CC3NE            TIM_CCER_CC3NE_Msk                           /*!<Capture/Compare 3 Complementary output enable   */
#define TIM_CCER_CC3NP_Pos        (11U)
#define TIM_CCER_CC3NP_Msk        (0x1UL << TIM_CCER_CC3NP_Pos)                /*!< 0x00000800 */
#define TIM_CCER_CC3NP            TIM_CCER_CC3NP_Msk                           /*!<Capture/Compare 3 Complementary output Polarity */
#define TIM_CCER_CC4E_Pos         (12U)
#define TIM_CCER_CC4E_Msk         (0x1UL << TIM_CCER_CC4E_Pos)                 /*!< 0x00001000 */
#define TIM_CCER_CC4E             TIM_CCER_CC4E_Msk                            /*!<Capture/Compare 4 output enable                 */
#define TIM_CCER_CC4P_Pos         (13U)
#define TIM_CCER_CC4P_Msk         (0x1UL << TIM_CCER_CC4P_Pos)                 /*!< 0x00002000 */
#define TIM_CCER_CC4P             TIM_CCER_CC4P_Msk                            /*!<Capture/Compare 4 output Polarity               */
#define TIM_CCER_CC4NP_Pos        (15U)
#define TIM_CCER_CC4NP_Msk        (0x1UL << TIM_CCER_CC4NP_Pos)                /*!< 0x00008000 */
#define TIM_CCER_CC4NP            TIM_CCER_CC4NP_Msk                           /*!<Capture/Compare 4 Complementary output Polarity */

/*******************  Bit definition for TIM_CNT register  ********************/
#define TIM_CNT_CNT_Pos           (0U)
#define TIM_CNT_CNT_Msk           (0xFFFFFFFFUL << TIM_CNT_CNT_Pos)            /*!< 0xFFFFFFFF */
#define TIM_CNT_CNT               TIM_CNT_CNT_Msk                              /*!<Counter Value            */

/*******************  Bit definition for TIM_PSC register  ********************/
#define TIM_PSC_PSC_Pos           (0U)
#define TIM_PSC_PSC_Msk           (0xFFFFUL << TIM_PSC_PSC_Pos)                /*!< 0x0000FFFF */
#define TIM_PSC_PSC               TIM_PSC_PSC_Msk                              /*!<Prescaler Value          */

/*******************  Bit definition for TIM_ARR register  ********************/
#define TIM_ARR_ARR_Pos           (0U)
#define TIM_ARR_ARR_Msk           (0xFFFFFFFFUL << TIM_ARR_ARR_Pos)            /*!< 0xFFFFFFFF */
#define TIM_ARR_ARR               TIM_ARR_ARR_Msk                              /*!<actual auto-reload Value */

/*******************  Bit definition for TIM_RCR register  ********************/
#define TIM_RCR_REP_Pos           (0U)
#define TIM_RCR_REP_Msk           (0xFFUL << TIM_RCR_REP_Pos)                  /*!< 0x000000FF */
#define TIM_RCR_REP               TIM_RCR_REP_Msk                              /*!<Repetition Counter Value */

/*******************  Bit definition for TIM_CCR1 register  *******************/
#define TIM_CCR1_CCR1_Pos         (0U)
#define TIM_CCR1_CCR1_Msk         (0xFFFFUL << TIM_CCR1_CCR1_Pos)              /*!< 0x0000FFFF */
#define TIM_CCR1_CCR1             TIM_CCR1_CCR1_Msk                            /*!<Capture/Compare 1 Value  */

/*******************  Bit definition for TIM_CCR2 register  *******************/
#define TIM_CCR2_CCR2_Pos         (0U)
#define TIM_CCR2_CCR2_Msk         (0xFFFFUL << TIM_CCR2_CCR2_Pos)              /*!< 0x0000FFFF */
#define TIM_CCR2_CCR2             TIM_CCR2_CCR2_Msk                            /*!<Capture/Compare 2 Value  */

/*******************  Bit definition for TIM_CCR3 register  *******************/
#define TIM_CCR3_CCR3_Pos         (0U)
#define TIM_CCR3_CCR3_Msk         (0xFFFFUL << TIM_CCR3_CCR3_Pos)              /*!< 0x0000FFFF */
#define TIM_CCR3_CCR3             TIM_CCR3_CCR3_Msk                            /*!<Capture/Compare 3 Value  */

/*******************  Bit definition for TIM_CCR4 register  *******************/
#define TIM_CCR4_CCR4_Pos         (0U)
#define TIM_CCR4_CCR4_Msk         (0xFFFFUL << TIM_CCR4_CCR4_Pos)              /*!< 0x0000FFFF */
#define TIM_CCR4_CCR4             TIM_CCR4_CCR4_Msk                            /*!<Capture/Compare 4 Value  */

/*******************  Bit definition for TIM_BDTR register  *******************/
#define TIM_BDTR_DTG_Pos          (0U)
#define TIM_BDTR_DTG_Msk          (0xFFUL << TIM_BDTR_DTG_Pos)                 /*!< 0x000000FF */
#define TIM_BDTR_DTG              TIM_BDTR_DTG_Msk                             /*!<DTG[0:7] bits (Dead-Time Generator set-up) */
#define TIM_BDTR_DTG_0            (0x01UL << TIM_BDTR_DTG_Pos)                 /*!< 0x0001 */
#define TIM_BDTR_DTG_1            (0x02UL << TIM_BDTR_DTG_Pos)                 /*!< 0x0002 */
#define TIM_BDTR_DTG_2            (0x04UL << TIM_BDTR_DTG_Pos)                 /*!< 0x0004 */
#define TIM_BDTR_DTG_3            (0x08UL << TIM_BDTR_DTG_Pos)                 /*!< 0x0008 */
#define TIM_BDTR_DTG_4            (0x10UL << TIM_BDTR_DTG_Pos)                 /*!< 0x0010 */
#define TIM_BDTR_DTG_5            (0x20UL << TIM_BDTR_DTG_Pos)                 /*!< 0x0020 */
#define TIM_BDTR_DTG_6            (0x40UL << TIM_BDTR_DTG_Pos)                 /*!< 0x0040 */
#define TIM_BDTR_DTG_7            (0x80UL << TIM_BDTR_DTG_Pos)                 /*!< 0x0080 */

#define TIM_BDTR_LOCK_Pos         (8U)
#define TIM_BDTR_LOCK_Msk         (0x3UL << TIM_BDTR_LOCK_Pos)                 /*!< 0x00000300 */
#define TIM_BDTR_LOCK             TIM_BDTR_LOCK_Msk                            /*!<LOCK[1:0] bits (Lock Configuration) */
#define TIM_BDTR_LOCK_0           (0x1UL << TIM_BDTR_LOCK_Pos)                 /*!< 0x0100 */
#define TIM_BDTR_LOCK_1           (0x2UL << TIM_BDTR_LOCK_Pos)                 /*!< 0x0200 */

#define TIM_BDTR_OSSI_Pos         (10U)
#define TIM_BDTR_OSSI_Msk         (0x1UL << TIM_BDTR_OSSI_Pos)                 /*!< 0x00000400 */
#define TIM_BDTR_OSSI             TIM_BDTR_OSSI_Msk                            /*!<Off-State Selection for Idle mode */
#define TIM_BDTR_OSSR_Pos         (11U)
#define TIM_BDTR_OSSR_Msk         (0x1UL << TIM_BDTR_OSSR_Pos)                 /*!< 0x00000800 */
#define TIM_BDTR_OSSR             TIM_BDTR_OSSR_Msk                            /*!<Off-State Selection for Run mode  */
#define TIM_BDTR_BKE_Pos          (12U)
#define TIM_BDTR_BKE_Msk          (0x1UL << TIM_BDTR_BKE_Pos)                  /*!< 0x00001000 */
#define TIM_BDTR_BKE              TIM_BDTR_BKE_Msk                             /*!<Break enable                      */
#define TIM_BDTR_BKP_Pos          (13U)
#define TIM_BDTR_BKP_Msk          (0x1UL << TIM_BDTR_BKP_Pos)                  /*!< 0x00002000 */
#define TIM_BDTR_BKP              TIM_BDTR_BKP_Msk                             /*!<Break Polarity                    */
#define TIM_BDTR_AOE_Pos          (14U)
#define TIM_BDTR_AOE_Msk          (0x1UL << TIM_BDTR_AOE_Pos)                  /*!< 0x00004000 */
#define TIM_BDTR_AOE              TIM_BDTR_AOE_Msk                             /*!<Automatic Output enable           */
#define TIM_BDTR_MOE_Pos          (15U)
#define TIM_BDTR_MOE_Msk          (0x1UL << TIM_BDTR_MOE_Pos)                  /*!< 0x00008000 */
#define TIM_BDTR_MOE              TIM_BDTR_MOE_Msk                             /*!<Main Output enable                */

/*******************  Bit definition for TIM_DCR register  ********************/
#define TIM_DCR_DBA_Pos           (0U)
#define TIM_DCR_DBA_Msk           (0x1FUL << TIM_DCR_DBA_Pos)                  /*!< 0x0000001F */
#define TIM_DCR_DBA               TIM_DCR_DBA_Msk                              /*!<DBA[4:0] bits (DMA Base Address) */
#define TIM_DCR_DBA_0             (0x01UL << TIM_DCR_DBA_Pos)                  /*!< 0x0001 */
#define TIM_DCR_DBA_1             (0x02UL << TIM_DCR_DBA_Pos)                  /*!< 0x0002 */
#define TIM_DCR_DBA_2             (0x04UL << TIM_DCR_DBA_Pos)                  /*!< 0x0004 */
#define TIM_DCR_DBA_3             (0x08UL << TIM_DCR_DBA_Pos)                  /*!< 0x0008 */
#define TIM_DCR_DBA_4             (0x10UL << TIM_DCR_DBA_Pos)                  /*!< 0x0010 */

#define TIM_DCR_DBL_Pos           (8U)
#define TIM_DCR_DBL_Msk           (0x1FUL << TIM_DCR_DBL_Pos)                  /*!< 0x00001F00 */
#define TIM_DCR_DBL               TIM_DCR_DBL_Msk                              /*!<DBL[4:0] bits (DMA Burst Length) */
#define TIM_DCR_DBL_0             (0x01UL << TIM_DCR_DBL_Pos)                  /*!< 0x0100 */
#define TIM_DCR_DBL_1             (0x02UL << TIM_DCR_DBL_Pos)                  /*!< 0x0200 */
#define TIM_DCR_DBL_2             (0x04UL << TIM_DCR_DBL_Pos)                  /*!< 0x0400 */
#define TIM_DCR_DBL_3             (0x08UL << TIM_DCR_DBL_Pos)                  /*!< 0x0800 */
#define TIM_DCR_DBL_4             (0x10UL << TIM_DCR_DBL_Pos)                  /*!< 0x1000 */

#define TIMER_DMAR_DMAB           ((uint16_t)0xFFFF)                           /*!< DMA register for burst accesses */

/****************** TIM Instances : All supported instances *******************/

#define IS_TIM_INSTANCE(INSTANCE)  (((INSTANCE) == TIM0) || \
                                    ((INSTANCE) == TIM1) || \
                                    ((INSTANCE) == TIM2) || \
                                    ((INSTANCE) == TIM3) || \
                                    ((INSTANCE) == TIM4) || \
                                    ((INSTANCE) == TIM5) || \
                                    ((INSTANCE) == TIM6) || \
                                    ((INSTANCE) == TIM10))

/****************** TIM Instances : supporting counting mode selection ********/
#define IS_TIM_COUNTER_MODE_SELECT_INSTANCE(INSTANCE)  (((INSTANCE) == TIM0) || \
                                                        ((INSTANCE) == TIM1) || \
                                                        ((INSTANCE) == TIM2) || \
                                                        ((INSTANCE) == TIM3) || \
                                                        ((INSTANCE) == TIM4) || \
                                                        ((INSTANCE) == TIM5) || \
                                                        ((INSTANCE) == TIM6) || \
                                                        ((INSTANCE) == TIM10))

/****************** TIM Instances : supporting clock division *****************/
#define IS_TIM_CLOCK_DIVISION_INSTANCE(INSTANCE) (((INSTANCE) == TIM0) || \
                                                  ((INSTANCE) == TIM1) || \
                                                  ((INSTANCE) == TIM2) || \
                                                  ((INSTANCE) == TIM3) || \
                                                  ((INSTANCE) == TIM4) || \
                                                  ((INSTANCE) == TIM5) || \
                                                  ((INSTANCE) == TIM6) || \
                                                  ((INSTANCE) == TIM10))

/****************** TIM Instances : supporting repetition counter *************/
#define IS_TIM_REPETITION_COUNTER_INSTANCE(INSTANCE)  (((INSTANCE) == TIM0) || \
                                                       ((INSTANCE) == TIM1) || \
                                                       ((INSTANCE) == TIM2) || \
                                                       ((INSTANCE) == TIM3) || \
                                                       ((INSTANCE) == TIM4) || \
                                                       ((INSTANCE) == TIM5) || \
                                                       ((INSTANCE) == TIM6) || \
                                                       ((INSTANCE) == TIM10))

/*********** TIM Instances : Slave mode available (TIMx_SMCR available )*******/
#define IS_TIM_MASTER_INSTANCE(INSTANCE) (((INSTANCE) == TIM0) || \
                                         ((INSTANCE) == TIM1) || \
                                         ((INSTANCE) == TIM2) || \
                                         ((INSTANCE) == TIM3) || \
                                         ((INSTANCE) == TIM4) || \
                                         ((INSTANCE) == TIM5) || \
                                         ((INSTANCE) == TIM6) || \
                                         ((INSTANCE) == TIM10))
/*********** TIM Instances : Slave mode available (TIMx_SMCR available )*******/
#define IS_TIM_SLAVE_INSTANCE(INSTANCE) (((INSTANCE) == TIM0) || \
                                         ((INSTANCE) == TIM1) || \
                                         ((INSTANCE) == TIM2) || \
                                         ((INSTANCE) == TIM3) || \
                                         ((INSTANCE) == TIM4) || \
                                         ((INSTANCE) == TIM5) || \
                                         ((INSTANCE) == TIM6) || \
                                         ((INSTANCE) == TIM10))

/****************** TIM Instances : supporting the break function *************/
#define IS_TIM_BREAK_INSTANCE(INSTANCE)  (((INSTANCE) == TIM0) || \
                                          ((INSTANCE) == TIM1) || \
                                          ((INSTANCE) == TIM2) || \
                                          ((INSTANCE) == TIM3) || \
                                          ((INSTANCE) == TIM4) || \
                                          ((INSTANCE) == TIM5) || \
                                          ((INSTANCE) == TIM6) || \
                                          ((INSTANCE) == TIM10))

/************ TIM Instances : complementary output(s) available ***************/
#define IS_TIM_CCXN_INSTANCE(INSTANCE, CHANNEL) \
   ((((INSTANCE) == TIM0) &&                    \
     (((CHANNEL) == TIM_CHANNEL_1) ||           \
      ((CHANNEL) == TIM_CHANNEL_2) ||           \
      ((CHANNEL) == TIM_CHANNEL_3)))            \
    ||                                          \
    (((INSTANCE) == TIM1) &&                    \
     (((CHANNEL) == TIM_CHANNEL_1) ||           \
      ((CHANNEL) == TIM_CHANNEL_2) ||           \
      ((CHANNEL) == TIM_CHANNEL_3)))            \
    ||                                          \
    (((INSTANCE) == TIM2) &&                    \
     (((CHANNEL) == TIM_CHANNEL_1) ||           \
      ((CHANNEL) == TIM_CHANNEL_2) ||           \
      ((CHANNEL) == TIM_CHANNEL_3)))            \
    ||                                          \
    (((INSTANCE) == TIM3) &&                    \
     (((CHANNEL) == TIM_CHANNEL_1) ||           \
      ((CHANNEL) == TIM_CHANNEL_2) ||           \
      ((CHANNEL) == TIM_CHANNEL_3)))            \
    ||                                          \
    (((INSTANCE) == TIM4) &&                    \
     (((CHANNEL) == TIM_CHANNEL_1) ||           \
      ((CHANNEL) == TIM_CHANNEL_2) ||           \
      ((CHANNEL) == TIM_CHANNEL_3)))            \
    ||                                          \
    (((INSTANCE) == TIM5) &&                    \
     (((CHANNEL) == TIM_CHANNEL_1) ||           \
      ((CHANNEL) == TIM_CHANNEL_2) ||           \
      ((CHANNEL) == TIM_CHANNEL_3)))            \
    ||                                          \
    (((INSTANCE) == TIM6) &&                    \
     (((CHANNEL) == TIM_CHANNEL_1) ||           \
      ((CHANNEL) == TIM_CHANNEL_2) ||           \
      ((CHANNEL) == TIM_CHANNEL_3)))            \
    ||                                          \
    (((INSTANCE) == TIM10) &&                    \
     (((CHANNEL) == TIM_CHANNEL_1) ||           \
      ((CHANNEL) == TIM_CHANNEL_2) ||           \
      ((CHANNEL) == TIM_CHANNEL_3))))
/************* TIM Instances : at least 1 capture/compare channel *************/
#define IS_TIM_CC1_INSTANCE(INSTANCE)   (((INSTANCE) == TIM0)  || \
                                         ((INSTANCE) == TIM1)  || \
                                         ((INSTANCE) == TIM2)  || \
                                         ((INSTANCE) == TIM3)  || \
                                         ((INSTANCE) == TIM4)  || \
                                         ((INSTANCE) == TIM5)  || \
                                         ((INSTANCE) == TIM6)  || \
                                         ((INSTANCE) == TIM10))

/************ TIM Instances : at least 2 capture/compare channels *************/
#define IS_TIM_CC2_INSTANCE(INSTANCE) (((INSTANCE) == TIM0) || \
                                       ((INSTANCE) == TIM1) || \
                                       ((INSTANCE) == TIM2) || \
                                       ((INSTANCE) == TIM3) || \
                                       ((INSTANCE) == TIM4) || \
                                       ((INSTANCE) == TIM5) || \
                                       ((INSTANCE) == TIM6) || \
                                       ((INSTANCE) == TIM10))

/************ TIM Instances : at least 3 capture/compare channels *************/
#define IS_TIM_CC3_INSTANCE(INSTANCE)   (((INSTANCE) == TIM0) || \
                                         ((INSTANCE) == TIM1) || \
                                         ((INSTANCE) == TIM2) || \
                                         ((INSTANCE) == TIM3) || \
                                         ((INSTANCE) == TIM4) || \
                                         ((INSTANCE) == TIM5) || \
                                         ((INSTANCE) == TIM6) || \
                                         ((INSTANCE) == TIM10))

/************ TIM Instances : at least 4 capture/compare channels *************/
#define IS_TIM_CC4_INSTANCE(INSTANCE) (((INSTANCE) == TIM0) || \
                                       ((INSTANCE) == TIM1) || \
                                       ((INSTANCE) == TIM2) || \
                                       ((INSTANCE) == TIM3) || \
                                       ((INSTANCE) == TIM4) || \
                                       ((INSTANCE) == TIM5) || \
                                       ((INSTANCE) == TIM6) || \
                                       ((INSTANCE) == TIM10))

/******************* TIM Instances : output(s) available **********************/
#define IS_TIM_CCX_INSTANCE(INSTANCE, CHANNEL) \
    ((((INSTANCE) == TIM0) &&                  \
     (((CHANNEL) == TIM_CHANNEL_1) ||          \
      ((CHANNEL) == TIM_CHANNEL_2) ||          \
      ((CHANNEL) == TIM_CHANNEL_3) ||          \
      ((CHANNEL) == TIM_CHANNEL_4)))           \
    ||                                         \
    (((INSTANCE) == TIM1) &&                   \
     (((CHANNEL) == TIM_CHANNEL_1) ||          \
      ((CHANNEL) == TIM_CHANNEL_2) ||          \
      ((CHANNEL) == TIM_CHANNEL_3) ||          \
      ((CHANNEL) == TIM_CHANNEL_4)))           \
    ||                                         \
    (((INSTANCE) == TIM2) &&                   \
     (((CHANNEL) == TIM_CHANNEL_1) ||          \
      ((CHANNEL) == TIM_CHANNEL_2) ||          \
      ((CHANNEL) == TIM_CHANNEL_3) ||          \
      ((CHANNEL) == TIM_CHANNEL_4)))           \
    ||                                         \
    (((INSTANCE) == TIM3) &&                   \
     (((CHANNEL) == TIM_CHANNEL_1) ||          \
      ((CHANNEL) == TIM_CHANNEL_2) ||          \
      ((CHANNEL) == TIM_CHANNEL_3) ||          \
      ((CHANNEL) == TIM_CHANNEL_4)))           \
    ||                                         \
    (((INSTANCE) == TIM4) &&                   \
     (((CHANNEL) == TIM_CHANNEL_1) ||          \
      ((CHANNEL) == TIM_CHANNEL_2) ||          \
      ((CHANNEL) == TIM_CHANNEL_3) ||          \
      ((CHANNEL) == TIM_CHANNEL_4)))           \
    ||                                         \
    (((INSTANCE) == TIM5) &&                   \
     (((CHANNEL) == TIM_CHANNEL_1) ||          \
      ((CHANNEL) == TIM_CHANNEL_2) ||          \
      ((CHANNEL) == TIM_CHANNEL_3) ||          \
      ((CHANNEL) == TIM_CHANNEL_4)))           \
    ||                                         \
    (((INSTANCE) == TIM6) &&                   \
     (((CHANNEL) == TIM_CHANNEL_1) ||          \
      ((CHANNEL) == TIM_CHANNEL_2) ||          \
      ((CHANNEL) == TIM_CHANNEL_3) ||          \
      ((CHANNEL) == TIM_CHANNEL_4)))           \
    ||                                         \
    (((INSTANCE) == TIM10) &&                  \
     (((CHANNEL) == TIM_CHANNEL_1) ||          \
      ((CHANNEL) == TIM_CHANNEL_2) ||          \
      ((CHANNEL) == TIM_CHANNEL_3) ||          \
      ((CHANNEL) == TIM_CHANNEL_4))))

/******************* TIM Instances : Timer input XOR function *****************/
#define IS_TIM_XOR_INSTANCE(INSTANCE)   (((INSTANCE) == TIM0) || \
                                         ((INSTANCE) == TIM1) || \
                                         ((INSTANCE) == TIM2) || \
                                         ((INSTANCE) == TIM3) || \
                                         ((INSTANCE) == TIM4) || \
                                         ((INSTANCE) == TIM5) || \
                                         ((INSTANCE) == TIM6) || \
                                         ((INSTANCE) == TIM10))
/****************** TIM Instances : supporting Hall sensor interface **********/
#define IS_TIM_COMMUTATION_EVENT_INSTANCE(INSTANCE)   (((INSTANCE) == TIM0) || \
                                                      ((INSTANCE) == TIM1) || \
                                                      ((INSTANCE) == TIM2) || \
                                                      ((INSTANCE) == TIM3) || \
                                                      ((INSTANCE) == TIM4) || \
                                                      ((INSTANCE) == TIM5) || \
                                                      ((INSTANCE) == TIM6) || \
                                                      ((INSTANCE) == TIM10))
/****************** TIM Instances : supporting Hall sensor interface **********/
#define IS_TIM_HALL_SENSOR_INTERFACE_INSTANCE(INSTANCE)   (((INSTANCE) == TIM0) || \
                                                          ((INSTANCE) == TIM1) || \
                                                          ((INSTANCE) == TIM2) || \
                                                          ((INSTANCE) == TIM3) || \
                                                          ((INSTANCE) == TIM4) || \
                                                          ((INSTANCE) == TIM5) || \
                                                          ((INSTANCE) == TIM6) || \
                                                          ((INSTANCE) == TIM10))

/****************** TIM Instances : supporting OCxREF clear *******************/
#define IS_TIM_OCXREF_CLEAR_INSTANCE(INSTANCE)  (((INSTANCE) == TIM0) || \
                                                 ((INSTANCE) == TIM1) || \
                                                 ((INSTANCE) == TIM2) || \
                                                 ((INSTANCE) == TIM3) || \
                                                 ((INSTANCE) == TIM4) || \
                                                 ((INSTANCE) == TIM5) || \
                                                 ((INSTANCE) == TIM6) || \
                                                 ((INSTANCE) == TIM10))

/****** TIM Instances : supporting external clock mode 1 for ETRF input *******/
#define IS_TIM_CLOCKSOURCE_ETRMODE1_INSTANCE(INSTANCE) (((INSTANCE) == TIM0) || \
                                                        ((INSTANCE) == TIM1) || \
                                                        ((INSTANCE) == TIM2) || \
                                                        ((INSTANCE) == TIM3) || \
                                                        ((INSTANCE) == TIM4) || \
                                                        ((INSTANCE) == TIM5) || \
                                                        ((INSTANCE) == TIM6) || \
                                                        ((INSTANCE) == TIM10))

/****** TIM Instances : supporting external clock mode 2 for ETRF input *******/
#define IS_TIM_CLOCKSOURCE_ETRMODE2_INSTANCE(INSTANCE) (((INSTANCE) == TIM0) || \
                                                        ((INSTANCE) == TIM1) || \
                                                        ((INSTANCE) == TIM2) || \
                                                        ((INSTANCE) == TIM3) || \
                                                        ((INSTANCE) == TIM4) || \
                                                        ((INSTANCE) == TIM5) || \
                                                        ((INSTANCE) == TIM6) || \
                                                        ((INSTANCE) == TIM10))

/****** TIM Instances : supporting external clock mode 1 for TIX inputs ******/
#define IS_TIM_CLOCKSOURCE_TIX_INSTANCE(INSTANCE)      (((INSTANCE) == TIM0) || \
                                                        ((INSTANCE) == TIM1) || \
                                                        ((INSTANCE) == TIM2) || \
                                                        ((INSTANCE) == TIM3) || \
                                                        ((INSTANCE) == TIM4) || \
                                                        ((INSTANCE) == TIM5) || \
                                                        ((INSTANCE) == TIM6) || \
                                                        ((INSTANCE) == TIM10))

/********** TIM Instances : supporting internal trigger inputs(ITRX) *********/
#define IS_TIM_CLOCKSOURCE_ITRX_INSTANCE(INSTANCE)     (((INSTANCE) == TIM0) || \
                                                        ((INSTANCE) == TIM1) || \
                                                        ((INSTANCE) == TIM2) || \
                                                        ((INSTANCE) == TIM3) || \
                                                        ((INSTANCE) == TIM4) || \
                                                        ((INSTANCE) == TIM5) || \
                                                        ((INSTANCE) == TIM6) || \
                                                        ((INSTANCE) == TIM10))

/****************** TIM Instances : supporting encoder interface **************/
#define IS_TIM_ENCODER_INTERFACE_INSTANCE(INSTANCE)  (((INSTANCE) == TIM0) || \
                                                      ((INSTANCE) == TIM1) || \
                                                      ((INSTANCE) == TIM2) || \
                                                      ((INSTANCE) == TIM3) || \
                                                      ((INSTANCE) == TIM4) || \
                                                      ((INSTANCE) == TIM5) || \
                                                      ((INSTANCE) == TIM6) || \
                                                      ((INSTANCE) == TIM10))

/******************************************************************************/
/*                                                                            */
/*                    Controller Area Network                                 */
/*                                                                            */
/******************************************************************************/
/******************  Bit definition for MOD register  ******************/
#define CAN_MOD_RESET_Pos         (0)
#define CAN_MOD_RESET_Msk         (0x1UL << CAN_MOD_RESET_Pos)       /*!< 0x00000001 */
#define CAN_MOD_RESET             CAN_MOD_RESET_Msk                  /*!< Reset Mode. */
#define CAN_MOD_LOM_Pos           (1)
#define CAN_MOD_LOM_Msk           (0x1UL << CAN_MOD_LOM_Pos)         /*!< 0x00000002 */
#define CAN_MOD_LOM               CAN_MOD_LOM_Msk                    /*!< Listen Only Mode. */
#define CAN_MOD_STM_Pos           (2)
#define CAN_MOD_STM_Msk           (0x1UL << CAN_MOD_STM_Pos)         /*!< 0x00000004 */
#define CAN_MOD_STM               CAN_MOD_STM_Msk                    /*!< Self Test Mode. */
#define CAN_MOD_AFM_Pos           (3)
#define CAN_MOD_AFM_Msk           (0x1UL << CAN_MOD_AFM_Pos)         /*!< 0x00000008 */
#define CAN_MOD_AFM               CAN_MOD_AFM_Msk                    /*!< Acceptance Filter Mode. */
#define CAN_MOD_SM_Pos            (4)
#define CAN_MOD_SM_Msk            (0x1UL << CAN_MOD_SM_Pos)          /*!< 0x00000010 */
#define CAN_MOD_SM                CAN_MOD_SM_Msk                     /*!< Sleep Mode. */
/******************  Bit definition for IR register  ******************/
#define CAN_IR_RI_Pos             (0)
#define CAN_IR_RI_Msk             (0x1UL << CAN_IR_RI_Pos)           /*!< 0x00000001 */
#define CAN_IR_RI                 CAN_IR_RI_Msk                      /*!< Receive Interrupt. */
#define CAN_IR_TI_Pos             (1)
#define CAN_IR_TI_Msk             (0x1UL << CAN_IR_TI_Pos)           /*!< 0x00000002 */
#define CAN_IR_TI                 CAN_IR_TI_Msk                      /*!< Transmit Interrupt. */
#define CAN_IR_EI_Pos             (2)
#define CAN_IR_EI_Msk             (0x1UL << CAN_IR_EI_Pos)           /*!< 0x00000004 */
#define CAN_IR_EI                 CAN_IR_EI_Msk                      /*!< Error Warning Interrupt. */
#define CAN_IR_DOI_Pos            (3)
#define CAN_IR_DOI_Msk            (0x1UL << CAN_IR_DOI_Pos)          /*!< 0x00000008 */
#define CAN_IR_DOI                CAN_IR_DOI_Msk                     /*!< Data Overrun Interrupt. */
#define CAN_IR_WUI_Pos            (4)
#define CAN_IR_WUI_Msk            (0x1UL << CAN_IR_WUI_Pos)          /*!< 0x00000010 */
#define CAN_IR_WUI                CAN_IR_WUI_Msk                     /*!< Wake-Up Interrupt. */
#define CAN_IR_EPI_Pos            (5)
#define CAN_IR_EPI_Msk            (0x1UL << CAN_IR_EPI_Pos)          /*!< 0x00000020 */
#define CAN_IR_EPI                CAN_IR_EPI_Msk                     /*!< Error Passive Interrupt. */
#define CAN_IR_ALI_Pos            (6)
#define CAN_IR_ALI_Msk            (0x1UL << CAN_IR_ALI_Pos)          /*!< 0x00000040 */
#define CAN_IR_ALI                CAN_IR_ALI_Msk                     /*!< Arbitration Lost Interrupt. */
#define CAN_IR_BEI_Pos            (7)
#define CAN_IR_BEI_Msk            (0x1UL << CAN_IR_BEI_Pos)          /*!< 0x00000080 */
#define CAN_IR_BEI                CAN_IR_BEI_Msk                     /*!< Bus Error Interrupt. */
/******************  Bit definition for SR register  ******************/
#define CAN_SR_RBS_Pos            (0)
#define CAN_SR_RBS_Msk            (0x1UL << CAN_SR_RBS_Pos)          /*!< 0x00000001 */
#define CAN_SR_RBS                CAN_SR_RBS_Msk                     /*!< Receive Buffer Full Status. */
#define CAN_SR_DOS_Pos            (1)
#define CAN_SR_DOS_Msk            (0x1UL << CAN_SR_DOS_Pos)          /*!< 0x00000002 */
#define CAN_SR_DOS                CAN_SR_DOS_Msk                     /*!< Data Overrun Status. */
#define CAN_SR_TBS_Pos            (2)
#define CAN_SR_TBS_Msk            (0x1UL << CAN_SR_TBS_Pos)          /*!< 0x00000004 */
#define CAN_SR_TBS                CAN_SR_TBS_Msk                     /*!< Transmit Buffer Released Status. */
#define CAN_SR_TCS_Pos            (3)
#define CAN_SR_TCS_Msk            (0x1UL << CAN_SR_TCS_Pos)          /*!< 0x00000008 */
#define CAN_SR_TCS                CAN_SR_TCS_Msk                     /*!< Transmit Complete Status. */
#define CAN_SR_RS_Pos             (4)
#define CAN_SR_RS_Msk             (0x1UL << CAN_SR_RS_Pos)           /*!< 0x00000010 */
#define CAN_SR_RS                 CAN_SR_RS_Msk                      /*!< The MCAN2 is in the process of receiving a message. */
#define CAN_SR_TS_Pos             (5)
#define CAN_SR_TS_Msk             (0x1UL << CAN_SR_TS_Pos)           /*!< 0x00000020 */
#define CAN_SR_TS                 CAN_SR_TS_Msk                      /*!< The MCAN2 is in the process of transmitting a message. */
#define CAN_SR_ES_Pos             (6)
#define CAN_SR_ES_Msk             (0x1UL << CAN_SR_ES_Pos)           /*!< 0x00000040 */
#define CAN_SR_ES                 CAN_SR_ES_Msk                      /*!< Error Status. */
#define CAN_SR_BS_Pos             (7)
#define CAN_SR_BS_Msk             (0x1UL << CAN_SR_BS_Pos)           /*!< 0x00000080 */
#define CAN_SR_BS                 CAN_SR_BS_Msk                      /*!< Bus Off Status. */
/******************  Bit definition for CMR register  ******************/
#define CAN_CMR_TR_Pos            (0)
#define CAN_CMR_TR_Msk            (0x1UL << CAN_CMR_TR_Pos)          /*!< 0x00000001 */
#define CAN_CMR_TR                CAN_CMR_TR_Msk                     /*!< Transmission Request. */
#define CAN_CMR_AT_Pos            (1)
#define CAN_CMR_AT_Msk            (0x1UL << CAN_CMR_AT_Pos)          /*!< 0x00000002 */
#define CAN_CMR_AT                CAN_CMR_AT_Msk                     /*!< Abort Transmission. */
#define CAN_CMR_RRB_Pos           (2)
#define CAN_CMR_RRB_Msk           (0x1UL << CAN_CMR_RRB_Pos)         /*!< 0x00000004 */
#define CAN_CMR_RRB               CAN_CMR_RRB_Msk                    /*!< Release Receive Buffer. */
#define CAN_CMR_CDO_Pos           (3)
#define CAN_CMR_CDO_Msk           (0x1UL << CAN_CMR_CDO_Pos)         /*!< 0x00000008 */
#define CAN_CMR_CDO               CAN_CMR_CDO_Msk                    /*!< Clear Data Overrun. */
#define CAN_CMR_SRR_Pos           (4)
#define CAN_CMR_SRR_Msk           (0x1UL << CAN_CMR_SRR_Pos)         /*!< 0x00000010 */
#define CAN_CMR_SRR               CAN_CMR_SRR_Msk                    /*!< Self Reception Request. */

/******************************************************************************/
/*                                                                            */
/*                         General Purpose Input/Output                       */
/*                                                                            */
/******************************************************************************/
#define GPIO_Px_OUT_Pos           (0U)
#define GPIO_Px_OUT_Msk           (0x1UL << GPIO_Px_OUT_Pos)         /*!< 0x000000001 */
#define GPIO_Px_OUT               GPIO_Px_OUT_Msk                    /*!<Output control   */
#define GPIO_Px_IN_Pos            (1U)
#define GPIO_Px_IN_Msk            (0x1UL << GPIO_Px_IN_Pos)          /*!< 0x00000002 */
#define GPIO_Px_IN                GPIO_Px_IN_Msk                     /*!<Input control    */
#define GPIO_Px_ISense_Pos        (8U)
#define GPIO_Px_ISense_Msk        (0x1UL << GPIO_Px_ISense_Pos)      /*!< 0x00000100 */
#define GPIO_Px_ISense            GPIO_Px_ISense_Msk                 /*!<ISense control   */
#define GPIO_Px_IEdge_Pos         (9U)
#define GPIO_Px_IEdge_Msk         (0x1UL << GPIO_Px_IEdge_Pos)       /*!< 0x00000200 */
#define GPIO_Px_IEdge             GPIO_Px_IEdge_Msk                  /*!<IEdge control    */
#define GPIO_Px_Ievent_Pos        (10U)
#define GPIO_Px_Ievent_Msk        (0x1UL << GPIO_Px_Ievent_Pos)      /*!< 0x00000400 */
#define GPIO_Px_Ievent            GPIO_Px_Ievent_Msk                 /*!<Ievent control   */
#define GPIO_Px_IEn_Pos           (11U)
#define GPIO_Px_IEn_Msk           (0x1UL << GPIO_Px_IEn_Pos)         /*!< 0x00000800 */
#define GPIO_Px_IEn               GPIO_Px_IEn_Msk                    /*!<IEn control      */
#define GPIO_Px_IClr_Pos          (12U)
#define GPIO_Px_IClr_Msk          (0x1UL << GPIO_Px_IClr_Pos)         /*!< 0x00001000 */
#define GPIO_Px_IClr              GPIO_Px_IClr_Msk                   /*!<IClr control     */
#define GPIO_Px_DIR_Pos           (16U)
#define GPIO_Px_DIR_Msk           (0x1UL << GPIO_Px_DIR_Pos)         /*!< 0x00010000 */
#define GPIO_Px_DIR               GPIO_Px_DIR_Msk                    /*!<Dir control      */
#define GPIO_Px_OD_Pos            (17U)
#define GPIO_Px_OD_Msk            (0x1UL << GPIO_Px_OD_Pos)          /*!< 0x00020000 */
#define GPIO_Px_OD                GPIO_Px_OD_Msk                     /*!<OD               */
#define GPIO_Px_PullDown_Pos      (18U)
#define GPIO_Px_PullDown_Msk      (0x1UL << GPIO_Px_PullDown_Pos)    /*!< 0x00040000 */
#define GPIO_Px_PullDown          GPIO_Px_PullDown_Msk               /*!<PullDown         */
#define GPIO_Px_PullUp_Pos        (18U)
#define GPIO_Px_PullUp_Msk        (0x1UL << GPIO_Px_PullUp_Pos)      /*!< 0x00080000 */
#define GPIO_Px_PullUp            GPIO_Px_PullUp_Msk                 /*!<PullUp           */
#define GPIO_Px_ALTF_Pos          (24U)
#define GPIO_Px_ALTF_Msk          (0x7UL << GPIO_Px_ALTF_Pos)        /*!< 0x07000000 */
#define GPIO_Px_ALTF              GPIO_Px_ALTF_Msk                   /*!<ALTF             */
#define GPIO_Px_ST_Pos            (28U)
#define GPIO_Px_ST_Msk            (0x1UL << GPIO_Px_ST_Pos)          /*!< 0x10000000 */
#define GPIO_Px_ST                GPIO_Px_ST_Msk                     /*!<Schmidt Trigger  */
#define GPIO_Px_SL_Pos            (29U)
#define GPIO_Px_SL_Msk            (0x1UL << GPIO_Px_SL_Pos)          /*!< 0x20000000 */
#define GPIO_Px_SL                GPIO_Px_SL_Msk                     /*!<Speed            */
#define GPIO_Px_DS_Pos            (30U)
#define GPIO_Px_DS_Msk            (0x3UL << GPIO_Px_DS_Pos)          /*!< 0xC0000000 */
#define GPIO_Px_DS                GPIO_Px_DS_Msk                     /*!<driver strength  */
#define GPIO_MODE_G0_TTL_Pos      (0U)
#define GPIO_MODE_G0_TTL_Msk      (0x1UL << GPIO_MODE_G0_TTL_Pos)    /*!< 0x00000001 */
#define GPIO_MODE_G0_TTL          GPIO_MODE_G0_TTL_Msk               /*!<MODE G0 TTL  */
#define GPIO_MODE_G1_TTL_Pos      (1U)
#define GPIO_MODE_G1_TTL_Msk      (0x1UL << GPIO_MODE_G1_TTL_Pos)    /*!< 0x00000002 */
#define GPIO_MODE_G1_TTL          GPIO_MODE_G1_TTL_Msk               /*!<MODE G1 TTL  */
#define GPIO_MODE_LVDS_Pos        (2U)
#define GPIO_MODE_LVDS_Msk        (0x1UL << GPIO_MODE_LVDS_Pos)      /*!< 0x00000004 */
#define GPIO_MODE_LVDS            GPIO_MODE_LVDS_Msk                 /*!<MODE LVDS  */
#define GPIO_MODE_CLK_SEL_Pos     (3U)
#define GPIO_MODE_CLK_SEL_Msk     (0x1UL << GPIO_MODE_CLK_SEL_Pos)   /*!< 0x00000008 */
#define GPIO_MODE_CLK_SEL         GPIO_MODE_CLK_SEL_Msk              /*!<MODE CLK SEL  */
#define GPIO_MODE_TURENDIS_Pos    (4U)
#define GPIO_MODE_TURENDIS_Msk    (0x1UL << GPIO_MODE_TURENDIS_Pos)  /*!< 0x00000010 */
#define GPIO_MODE_TURENDIS        GPIO_MODE_TURENDIS_Msk             /*!<MODE TURENDIS  */
#define GPIO_MODE_TXSTOP_Pos      (5U)
#define GPIO_MODE_TXSTOP_Msk      (0x1UL << GPIO_MODE_TXSTOP_Pos)    /*!< 0x00000020 */
#define GPIO_MODE_TXSTOP          GPIO_MODE_TXSTOP_Msk               /*!<MODE TXSTOP  */
#define GPIO_MODE_FORCERX_Pos     (6U)
#define GPIO_MODE_FORCERX_Msk     (0x1UL << GPIO_MODE_FORCERX_Pos)   /*!< 0x00000040 */
#define GPIO_MODE_FORCERX         GPIO_MODE_FORCERX_Msk              /*!<MODE FORCERX  */

/******************************************************************************/
/*                                                                            */
/*                Inter-Integrated Circuit                                    */
/*                                                                            */
/******************************************************************************/

#define IS_I2C_ALL_INSTANCE(INSTANCE) (((INSTANCE) == I2C0)  || \
                                       ((INSTANCE) == I2C1)  || \
                                       ((INSTANCE) == I2C2)  || \
                                       ((INSTANCE) == I2C3))

/******************  Bit definition for CR register  ******************/
#define I2C_CR_MASTER_MODE_Pos              (0)
#define I2C_CR_MASTER_MODE_Msk              (0x1UL << I2C_CR_MASTER_MODE_Pos)              /*!< 0x00000001 */
#define I2C_CR_MASTER_MODE                  I2C_CR_MASTER_MODE_Msk                         /*!< Enable Master mode. */
#define I2C_CR_SPEED_Pos                    (1)
#define I2C_CR_SPEED_Msk                    (0x3UL << I2C_CR_SPEED_Pos)                    /*!< 0x00000006 */
#define I2C_CR_SPEED                        I2C_CR_SPEED_Msk                               /*!< speed of the DW_apb_i2c operates. */
#define I2C_CR_10BITADDR_SLAVE_Pos          (3)
#define I2C_CR_10BITADDR_SLAVE_Msk          (0x1UL << I2C_CR_10BITADDR_SLAVE_Pos)          /*!< 0x00000008 */
#define I2C_CR_10BITADDR_SLAVE              I2C_CR_10BITADDR_SLAVE_Msk                     /*!< Enable 10-bit addresses on slave. */
#define I2C_CR_10BITADDR_MASTER_Pos         (4)
#define I2C_CR_10BITADDR_MASTER_Msk         (0x1UL << I2C_CR_10BITADDR_MASTER_Pos)         /*!< 0x00000010 */
#define I2C_CR_10BITADDR_MASTER             I2C_CR_10BITADDR_MASTER_Msk                    /*!< Enable 10-bit addresses on master. */
#define I2C_CR_RESTART_EN_Pos               (5)
#define I2C_CR_RESTART_EN_Msk               (0x1UL << I2C_CR_RESTART_EN_Pos)               /*!< 0x00000020 */
#define I2C_CR_RESTART_EN                   I2C_CR_RESTART_EN_Msk                          /*!< Determines whether RESTART conditions may be sent when acting as a master. */
#define I2C_CR_SLAVE_DISABLE_Pos            (6)
#define I2C_CR_SLAVE_DISABLE_Msk            (0x1UL << I2C_CR_SLAVE_DISABLE_Pos)            /*!< 0x00000040 */
#define I2C_CR_SLAVE_DISABLE                I2C_CR_SLAVE_DISABLE_Msk                       /*!< Disable Slave mode. */
#define I2C_CR_STOP_DET_IFADDRESSED_Pos     (7)
#define I2C_CR_STOP_DET_IFADDRESSED_Msk     (0x1UL << I2C_CR_STOP_DET_IFADDRESSED_Pos)     /*!< 0x00000080 */
#define I2C_CR_STOP_DET_IFADDRESSED         I2C_CR_STOP_DET_IFADDRESSED_Msk                /*!< Issues the STOP_DET interrrupt select. */
#define I2C_CR_TX_EMPTY_CTRL_Pos            (8)
#define I2C_CR_TX_EMPTY_CTRL_Msk            (0x1UL << I2C_CR_TX_EMPTY_CTRL_Pos)            /*!< 0x00000100 */
#define I2C_CR_TX_EMPTY_CTRL                I2C_CR_TX_EMPTY_CTRL_Msk                       /*!< Controlled generation of TX_EMPTY interrupt. */
#define I2C_CR_RX_FIFO_FULL_HLD_CTRL_Pos    (9)
#define I2C_CR_RX_FIFO_FULL_HLD_CTRL_Msk    (0x1UL << I2C_CR_RX_FIFO_FULL_HLD_CTRL_Pos)    /*!< 0x00000200 */
#define I2C_CR_RX_FIFO_FULL_HLD_CTRL        I2C_CR_RX_FIFO_FULL_HLD_CTRL_Msk               /*!< Hold bus or Overflow when RX_FIFO is full. */
#define I2C_CR_STOP_DET_IFMASTER_ACTIVE_Pos (10)
#define I2C_CR_STOP_DET_IFMASTER_ACTIVE_Msk (0x1UL << I2C_CR_STOP_DET_IFMASTER_ACTIVE_Pos) /*!< 0x00000400 */
#define I2C_CR_STOP_DET_IFMASTER_ACTIVE     I2C_CR_STOP_DET_IFMASTER_ACTIVE_Msk            /*!< Issues the STOP_DET interrrupt select whether master is active or not. */
#define I2C_CR_BUS_CLEAR_FEATURE_CTRL_Pos   (11)
#define I2C_CR_BUS_CLEAR_FEATURE_CTRL_Msk   (0x1UL << I2C_CR_BUS_CLEAR_FEATURE_CTRL_Pos)   /*!< 0x00000800 */
#define I2C_CR_BUS_CLEAR_FEATURE_CTRL       I2C_CR_BUS_CLEAR_FEATURE_CTRL_Msk              /*!< Enable Bus Clear Feature. */
#define I2C_CR_OPTIONAL_SAR_CTRL_Pos        (16)
#define I2C_CR_OPTIONAL_SAR_CTRL_Msk        (0x1UL << I2C_CR_OPTIONAL_SAR_CTRL_Pos)        /*!< 0x00010000 */
#define I2C_CR_OPTIONAL_SAR_CTRL            I2C_CR_OPTIONAL_SAR_CTRL_Msk                   /*!< Enable Optional SAR Address Register. */
#define I2C_CR_SMBUS_SLAVE_QUICK_EN_Pos     (17)
#define I2C_CR_SMBUS_SLAVE_QUICK_EN_Msk     (0x1UL << I2C_CR_SMBUS_SLAVE_QUICK_EN_Pos)     /*!< 0x00020000 */
#define I2C_CR_SMBUS_SLAVE_QUICK_EN         I2C_CR_SMBUS_SLAVE_QUICK_EN_Msk                /*!< Enable SMBus SLave in receive Quick command. */
#define I2C_CR_SMBUS_ARP_EN_Pos             (18)
#define I2C_CR_SMBUS_ARP_EN_Msk             (0x1UL << I2C_CR_SMBUS_ARP_EN_Pos)             /*!< 0x00040000 */
#define I2C_CR_SMBUS_ARP_EN                 I2C_CR_SMBUS_ARP_EN_Msk                        /*!< Enable SMBus ARP control . */
#define I2C_CR_SMBUS_PSADDR_EN_Pos          (19)
#define I2C_CR_SMBUS_PSADDR_EN_Msk          (0x1UL << I2C_CR_SMBUS_PSADDR_EN_Pos)          /*!< 0x00080000 */
#define I2C_CR_SMBUS_PSADDR_EN              I2C_CR_SMBUS_PSADDR_EN_Msk                     /*!< Enable SMBus Persistent Slave address control. */
/******************  Bit definition for TAR register  ******************/
#define I2C_TAR_Pos                         (0)
#define I2C_TAR_Msk                         (0x3FFUL << I2C_TAR_Pos)                       /*!< 0x000003FF */
#define I2C_TAR                             I2C_TAR_Msk                                    /*!< This is the target address for any master transaction. */
#define I2C_TAR_GC_OR_START_Pos             (10)
#define I2C_TAR_GC_OR_START_Msk             (0x1UL << I2C_TAR_GC_OR_START_Pos)             /*!< 0x00000400 */
#define I2C_TAR_GC_OR_START                 I2C_TAR_GC_OR_START_Msk                        /*!< General Call Address or START BYTE select. */
#define I2C_TAR_SPECIAL_Pos                 (11)
#define I2C_TAR_SPECIAL_Msk                 (0x1UL << I2C_TAR_SPECIAL_Pos)                 /*!< 0x00000800 */
#define I2C_TAR_SPECIAL                     I2C_TAR_SPECIAL_Msk                            /*!< Enables programming of GENERAL_CALL or START_BYTE transmission. */
#define I2C_TAR_10BITADDR_MASTER_Pos        (12)
#define I2C_TAR_10BITADDR_MASTER_Msk        (0x1UL << I2C_TAR_10BITADDR_MASTER_Pos)        /*!< 0x00001000 */
#define I2C_TAR_10BITADDR_MASTER            I2C_TAR_10BITADDR_MASTER_Msk                   /*!< Address 10Bit transmission format select. */
#define I2C_TAR_DEVICE_ID_Pos               (13)
#define I2C_TAR_DEVICE_ID_Msk               (0x1UL << I2C_TAR_DEVICE_ID_Pos)               /*!< 0x00002000 */
#define I2C_TAR_DEVICE_ID                   I2C_TAR_DEVICE_ID_Msk                          /*!< Enables programming of DEVICE-ID transmission. */
#define I2C_TAR_SMBUS_QUICK_CMD_Pos         (16)
#define I2C_TAR_SMBUS_QUICK_CMD_Msk         (0x1UL << I2C_TAR_SMBUS_QUICK_CMD_Pos)         /*!< 0x00004000 */
#define I2C_TAR_SMBUS_QUICK_CMD             I2C_TAR_SMBUS_QUICK_CMD_Msk                    /*!< Enables programming of QUICK-CMD transmission. */
/******************  Bit definition for SAR register  ******************/
#define I2C_SAR_Pos                         (0)
#define I2C_SAR_Msk                         (0x3FFUL << I2C_SAR_Pos)                       /*!< 0x000003FF */
#define I2C_SAR                             I2C_SAR_Msk                                    /*!< The IC_SAR holds the slave address when the I2C is operating as a slave. */
/******************  Bit definition for HS_MADDR register  ******************/
#define I2C_HS_MADDR_HS_MAR_Pos             (0)
#define I2C_HS_MADDR_HS_MAR_Msk             (0x7UL << I2C_HS_MADDR_HS_MAR_Pos)          /*!< 0x00000007 */
#define I2C_HS_MADDR_HS_MAR                 I2C_HS_MADDR_HS_MAR_Msk                     /*!< This bit field holds the value of the I2C HS mode master code. */
/******************  Bit definition for DATA_CMD register  ******************/
#define I2C_DATA_CMD_DAT_Pos                (0)
#define I2C_DATA_CMD_DAT_Msk                (0xFFUL << I2C_DATA_CMD_DAT_Pos)            /*!< 0x000000FF */
#define I2C_DATA_CMD_DAT                    I2C_DATA_CMD_DAT_Msk                        /*!< This register contains the data to be transmitted or received on the I2C bus. */
#define I2C_DATA_CMD_CMD_Pos                (8)
#define I2C_DATA_CMD_CMD_Msk                (0x1UL << I2C_DATA_CMD_CMD_Pos)             /*!< 0x00000100 */
#define I2C_DATA_CMD_CMD                    I2C_DATA_CMD_CMD_Msk                        /*!< This bit controls whether a read or a write is performed. */
#define I2C_DATA_CMD_STOP_Pos               (9)
#define I2C_DATA_CMD_STOP_Msk               (0x1UL << I2C_DATA_CMD_STOP_Pos)            /*!< 0x00000200 */
#define I2C_DATA_CMD_STOP                   I2C_DATA_CMD_STOP_Msk                       /*!< This bit controls whether a STOP is issued after the byte is sent or received. */
#define I2C_DATA_CMD_RESTART_Pos            (10)
#define I2C_DATA_CMD_RESTART_Msk            (0x1UL << I2C_DATA_CMD_RESTART_Pos)         /*!< 0x00000400 */
#define I2C_DATA_CMD_RESTART                I2C_DATA_CMD_RESTART_Msk                    /*!< This bit controls whether a RESTART is issued before the byte is sent or received. */
#define I2C_DATA_CMD_FIRST_DATA_BYTE_Pos    (11)
#define I2C_DATA_CMD_FIRST_DATA_BYTE_Msk    (0x1UL << I2C_DATA_CMD_FIRST_DATA_BYTE_Pos) /*!< 0x00000800 */
#define I2C_DATA_CMD_FIRST_DATA_BYTE        I2C_DATA_CMD_FIRST_DATA_BYTE_Msk            /*!< Indicates the first data byte received after the address phase for receive transfer in Master receiver or Slave receiver mode. */
/******************  Bit definition for SS_SCL_HCNT register  ******************/
#define I2C_SS_SCL_HCNT_Pos                 (0)
#define I2C_SS_SCL_HCNT_Msk                 (0xFFFFUL << I2C_SS_SCL_HCNT_Pos)           /*!< 0x0000FFFF */
#define I2C_SS_SCL_HCNT                     I2C_SS_SCL_HCNT_Msk                         /*!< This register sets the SCL clock high-period count for standard speed. */
/******************  Bit definition for UFM_SCL_HCNT register  ******************/
#define I2C_UFM_SCL_HCNT_Pos                (0)
#define I2C_UFM_SCL_HCNT_Msk                (0xFFFFUL << I2C_UFM_SCL_HCNT_Pos)          /*!< 0x0000FFFF */
#define I2C_UFM_SCL_HCNT                    I2C_UFM_SCL_HCNT_Msk                        /*!< This register sets the SCL clock high-period count for Ultra-Fast speed. */
/******************  Bit definition for SS_SCL_LCNT register  ******************/
#define I2C_SS_SCL_LCNT_Pos                 (0)
#define I2C_SS_SCL_LCNT_Msk                 (0xFFFFUL << I2C_SS_SCL_LCNT_Pos)           /*!< 0x0000FFFF */
#define I2C_SS_SCL_LCNT                     I2C_SS_SCL_LCNT_Msk                         /*!< This register sets the SCL clock low period count for standard speed. */
/******************  Bit definition for UFM_SCL_LCNT register  ******************/
#define I2C_UFM_SCL_LCNT_Pos                (0)
#define I2C_UFM_SCL_LCNT_Msk                (0xFFFFUL << I2C_UFM_SCL_LCNT_Pos)          /*!< 0x0000FFFF */
#define I2C_UFM_SCL_LCNT                    I2C_UFM_SCL_LCNT_Msk                        /*!< This register sets the SCL clock low period count for Ultra-Fast speed. */
/******************  Bit definition for FS_SCL_HCNT register  ******************/
#define I2C_FS_SCL_HCNT_Pos                 (0)
#define I2C_FS_SCL_HCNT_Msk                 (0xFFFFUL << I2C_FS_SCL_HCNT_Pos)           /*!< 0x0000FFFF */
#define I2C_FS_SCL_HCNT                     I2C_FS_SCL_HCNT_Msk                         /*!< This register sets the SCL clock high-period count for fast mode or fast mode plus. */
/******************  Bit definition for UFM_TBUF_CNT register  ******************/
#define I2C_UFM_TBUF_CNT_Pos                (0)
#define I2C_UFM_TBUF_CNT_Msk                (0xFFFFUL << I2C_UFM_TBUF_CNT_Pos)          /*!< 0x0000FFFF */
#define I2C_UFM_TBUF_CNT                    I2C_UFM_TBUF_CNT_Msk                        /*!< This register sets the Bus-Free time between a STOP and STOP condition count for Ultra-Fast speed. */
/******************  Bit definition for FS_SCL_LCNT register  ******************/
#define I2C_FS_SCL_LCNT_Pos                 (0)
#define I2C_FS_SCL_LCNT_Msk                 (0xFFFFUL << I2C_FS_SCL_LCNT_Pos)           /*!< 0x0000FFFF */
#define I2C_FS_SCL_LCNT                     I2C_FS_SCL_LCNT_Msk                         /*!< This register sets the SCL clock low period count for fast speed. */
/******************  Bit definition for HS_SCL_HCNT register  ******************/
#define I2C_HS_SCL_HCNT_Pos                 (0)
#define I2C_HS_SCL_HCNT_Msk                 (0xFFFFUL << I2C_HS_SCL_HCNT_Pos)           /*!< 0x0000FFFF */
#define I2C_HS_SCL_HCNT                     I2C_HS_SCL_HCNT_Msk                         /*!< This register sets the SCL clock high period count for high speed. */
/******************  Bit definition for HS_SCL_LCNT register  ******************/
#define I2C_HS_SCL_LCNT_Pos                 (0)
#define I2C_HS_SCL_LCNT_Msk                 (0xFFFFUL << I2C_HS_SCL_LCNT_Pos)           /*!< 0x0000FFFF */
#define I2C_HS_SCL_LCNT                     I2C_HS_SCL_LCNT_Msk                         /*!< This register sets the SCL clock low period count for high speed. */
/******************  Bit definition for ISR register  ******************/
#define I2C_ISR_RX_UNDER_Pos                (0)
#define I2C_ISR_RX_UNDER_Msk                (0x1UL << I2C_ISR_RX_UNDER_Pos)             /*!< 0x00000001 */
#define I2C_ISR_RX_UNDER                    I2C_ISR_RX_UNDER_Msk                        /*!< Receive buffer underflow interrupt. */
#define I2C_ISR_RX_OVER_Pos                 (1)
#define I2C_ISR_RX_OVER_Msk                 (0x1UL << I2C_ISR_RX_OVER_Pos)              /*!< 0x00000002 */
#define I2C_ISR_RX_OVER                     I2C_ISR_RX_OVER_Msk                         /*!< Receive buffer overflow interrupt state. */
#define I2C_ISR_RX_FULL_Pos                 (2)
#define I2C_ISR_RX_FULL_Msk                 (0x1UL << I2C_ISR_RX_FULL_Pos)              /*!< 0x00000004 */
#define I2C_ISR_RX_FULL                     I2C_ISR_RX_FULL_Msk                         /*!< Receive buffer full interrupt state. */
#define I2C_ISR_TX_OVER_Pos                 (3)
#define I2C_ISR_TX_OVER_Msk                 (0x1UL << I2C_ISR_TX_OVER_Pos)              /*!< 0x00000008 */
#define I2C_ISR_TX_OVER                     I2C_ISR_TX_OVER_Msk                         /*!< Transmit buffer overflow interrupt state. */
#define I2C_ISR_TX_EMPTY_Pos                (4)
#define I2C_ISR_TX_EMPTY_Msk                (0x1UL << I2C_ISR_TX_EMPTY_Pos)             /*!< 0x00000010 */
#define I2C_ISR_TX_EMPTY                    I2C_ISR_TX_EMPTY_Msk                        /*!< Transmit buffer empty interrupt state. */
#define I2C_ISR_RD_REQ_Pos                  (5)
#define I2C_ISR_RD_REQ_Msk                  (0x1UL << I2C_ISR_RD_REQ_Pos)               /*!< 0x00000020 */
#define I2C_ISR_RD_REQ                      I2C_ISR_RD_REQ_Msk                          /*!< Slave read request interrupt state. */
#define I2C_ISR_TX_ABRT_Pos                 (6)
#define I2C_ISR_TX_ABRT_Msk                 (0x1UL << I2C_ISR_TX_ABRT_Pos)              /*!< 0x00000040 */
#define I2C_ISR_TX_ABRT                     I2C_ISR_TX_ABRT_Msk                         /*!< Transmit abort interrupt. state. */
#define I2C_ISR_RX_DONE_Pos                 (7)
#define I2C_ISR_RX_DONE_Msk                 (0x1UL << I2C_ISR_RX_DONE_Pos)              /*!< 0x00000080 */
#define I2C_ISR_RX_DONE                     I2C_ISR_RX_DONE_Msk                         /*!< Receive done interrupt state. */
#define I2C_ISR_ACTIVITY_Pos                (8)
#define I2C_ISR_ACTIVITY_Msk                (0x1UL << I2C_ISR_ACTIVITY_Pos)             /*!< 0x00000100 */
#define I2C_ISR_ACTIVITY                    I2C_ISR_ACTIVITY_Msk                        /*!< I2C activity interrupt state. */
#define I2C_ISR_STOP_DET_Pos                (9)
#define I2C_ISR_STOP_DET_Msk                (0x1UL << I2C_ISR_STOP_DET_Pos)             /*!< 0x00000200 */
#define I2C_ISR_STOP_DET                    I2C_ISR_STOP_DET_Msk                        /*!< Stop condition detect on I2C interrupt state. */
#define I2C_ISR_START_DET_Pos               (10)
#define I2C_ISR_START_DET_Msk               (0x1UL << I2C_ISR_START_DET_Pos)            /*!< 0x00000400 */
#define I2C_ISR_START_DET                   I2C_ISR_START_DET_Msk                       /*!< Start condition detect on I2C interrupt state. */
#define I2C_ISR_GEN_CALL_Pos                (11)
#define I2C_ISR_GEN_CALL_Msk                (0x1UL << I2C_ISR_GEN_CALL_Pos)             /*!< 0x00000800 */
#define I2C_ISR_GEN_CALL                    I2C_ISR_GEN_CALL_Msk                        /*!< General Call received interrupt state. */
#define I2C_ISR_RESTART_DET_Pos             (12)
#define I2C_ISR_RESTART_DET_Msk             (0x1UL << I2C_ISR_RESTART_DET_Pos)          /*!< 0x00001000 */
#define I2C_ISR_RESTART_DET                 I2C_ISR_RESTART_DET_Msk                     /*!< Restart condition detect on I2C interrupt state. */
#define I2C_ISR_MASTER_ON_HOLD_Pos          (13)
#define I2C_ISR_MASTER_ON_HOLD_Msk          (0x1UL << I2C_ISR_MASTER_ON_HOLD_Pos)       /*!< 0x00002000 */
#define I2C_ISR_MASTER_ON_HOLD              I2C_ISR_MASTER_ON_HOLD_Msk                  /*!< Master on hold I2C interrupt state. */
#define I2C_ISR_SCL_STUCK_AT_LOW_Pos        (14)
#define I2C_ISR_SCL_STUCK_AT_LOW_Msk        (0x1UL << I2C_ISR_SCL_STUCK_AT_LOW_Pos)     /*!< 0x00004000 */
#define I2C_ISR_SCL_STUCK_AT_LOW            I2C_ISR_SCL_STUCK_AT_LOW_Msk                /*!< SCL Stuck condition detect on I2C interrupt state. */
/******************  Bit definition for IMR register  ******************/
#define I2C_IMR_RX_UNDER_Pos                (0)
#define I2C_IMR_RX_UNDER_Msk                (0x1UL << I2C_IMR_RX_UNDER_Pos)             /*!< 0x00000001 */
#define I2C_IMR_RX_UNDER                    I2C_IMR_RX_UNDER_Msk                        /*!< Receive buffer underflow interrupt state mask. */
#define I2C_IMR_RX_OVER_Pos                 (1)
#define I2C_IMR_RX_OVER_Msk                 (0x1UL << I2C_IMR_RX_OVER_Pos)              /*!< 0x00000002 */
#define I2C_IMR_RX_OVER                     I2C_IMR_RX_OVER_Msk                         /*!< Receive buffer overflow interrupt state mask. */
#define I2C_IMR_RX_FULL_Pos                 (2)
#define I2C_IMR_RX_FULL_Msk                 (0x1UL << I2C_IMR_RX_FULL_Pos)              /*!< 0x00000004 */
#define I2C_IMR_RX_FULL                     I2C_IMR_RX_FULL_Msk                         /*!< Receive buffer full interrupt state mask. */
#define I2C_IMR_TX_OVER_Pos                 (3)
#define I2C_IMR_TX_OVER_Msk                 (0x1UL << I2C_IMR_TX_OVER_Pos)              /*!< 0x00000008 */
#define I2C_IMR_TX_OVER                     I2C_IMR_TX_OVER_Msk                         /*!< Transmit buffer overflow interrupt state mask. */
#define I2C_IMR_TX_EMPTY_Pos                (4)
#define I2C_IMR_TX_EMPTY_Msk                (0x1UL << I2C_IMR_TX_EMPTY_Pos)             /*!< 0x00000010 */
#define I2C_IMR_TX_EMPTY                    I2C_IMR_TX_EMPTY_Msk                        /*!< Transmit buffer empty interrupt state mask. */
#define I2C_IMR_RD_REQ_Pos                  (5)
#define I2C_IMR_RD_REQ_Msk                  (0x1UL << I2C_IMR_RD_REQ_Pos)               /*!< 0x00000020 */
#define I2C_IMR_RD_REQ                      I2C_IMR_RD_REQ_Msk                          /*!< Slave read request interrupt state mask. */
#define I2C_IMR_TX_ABRT_Pos                 (6)
#define I2C_IMR_TX_ABRT_Msk                 (0x1UL << I2C_IMR_TX_ABRT_Pos)              /*!< 0x00000040 */
#define I2C_IMR_TX_ABRT                     I2C_IMR_TX_ABRT_Msk                         /*!< Transmit abort interrupt. state mask. */
#define I2C_IMR_RX_DONE_Pos                 (7)
#define I2C_IMR_RX_DONE_Msk                 (0x1UL << I2C_IMR_RX_DONE_Pos)              /*!< 0x00000080 */
#define I2C_IMR_RX_DONE                     I2C_IMR_RX_DONE_Msk                         /*!< Receive done interrupt state mask. */
#define I2C_IMR_ACTIVITY_Pos                (8)
#define I2C_IMR_ACTIVITY_Msk                (0x1UL << I2C_IMR_ACTIVITY_Pos)             /*!< 0x00000100 */
#define I2C_IMR_ACTIVITY                    I2C_IMR_ACTIVITY_Msk                        /*!< I2C activity interrupt state mask. */
#define I2C_IMR_STOP_DET_Pos                (9)
#define I2C_IMR_STOP_DET_Msk                (0x1UL << I2C_IMR_STOP_DET_Pos)             /*!< 0x00000200 */
#define I2C_IMR_STOP_DET                    I2C_IMR_STOP_DET_Msk                        /*!< Stop condition detect on I2C interrupt state mask. */
#define I2C_IMR_START_DET_Pos               (10)
#define I2C_IMR_START_DET_Msk               (0x1UL << I2C_IMR_START_DET_Pos)            /*!< 0x00000400 */
#define I2C_IMR_START_DET                   I2C_IMR_START_DET_Msk                       /*!< Start condition detect on I2C interrupt state mask. */
#define I2C_IMR_GEN_CALL_Pos                (11)
#define I2C_IMR_GEN_CALL_Msk                (0x1UL << I2C_IMR_GEN_CALL_Pos)             /*!< 0x00000800 */
#define I2C_IMR_GEN_CALL                    I2C_IMR_GEN_CALL_Msk                        /*!< General Call received interrupt state mask. */
#define I2C_IMR_RESTART_DET_Pos             (12)
#define I2C_IMR_RESTART_DET_Msk             (0x1UL << I2C_IMR_RESTART_DET_Pos)          /*!< 0x00001000 */
#define I2C_IMR_RESTART_DET                 I2C_IMR_RESTART_DET_Msk                     /*!< Restart condition detect on I2C interrupt state mask. */
#define I2C_IMR_MASTER_ON_HOLD_Pos          (13)
#define I2C_IMR_MASTER_ON_HOLD_Msk          (0x1UL << I2C_IMR_MASTER_ON_HOLD_Pos)       /*!< 0x00002000 */
#define I2C_IMR_MASTER_ON_HOLD              I2C_IMR_MASTER_ON_HOLD_Msk                  /*!< Master on hold I2C interrupt state mask. */
#define I2C_IMR_SCL_STUCK_AT_LOW_Pos        (14)
#define I2C_IMR_SCL_STUCK_AT_LOW_Msk        (0x1UL << I2C_IMR_SCL_STUCK_AT_LOW_Pos)     /*!< 0x00004000 */
#define I2C_IMR_SCL_STUCK_AT_LOW            I2C_IMR_SCL_STUCK_AT_LOW_Msk                /*!< SCL Stuck condition detect on I2C interrupt state mask. */
/******************  Bit definition for RISR register  ******************/
#define I2C_RISR_RX_UNDER_Pos                (0)
#define I2C_RISR_RX_UNDER_Msk                (0x1UL << I2C_RISR_RX_UNDER_Pos)           /*!< 0x00000001 */
#define I2C_RISR_RX_UNDER                    I2C_RISR_RX_UNDER_Msk                      /*!< Receive buffer underflow raw interrupt state. */
#define I2C_RISR_RX_OVER_Pos                 (1)
#define I2C_RISR_RX_OVER_Msk                 (0x1UL << I2C_RISR_RX_OVER_Pos)            /*!< 0x00000002 */
#define I2C_RISR_RX_OVER                     I2C_RISR_RX_OVER_Msk                       /*!< Receive buffer overflow raw interrupt state. */
#define I2C_RISR_RX_FULL_Pos                 (2)
#define I2C_RISR_RX_FULL_Msk                 (0x1UL << I2C_RISR_RX_FULL_Pos)            /*!< 0x00000004 */
#define I2C_RISR_RX_FULL                     I2C_RISR_RX_FULL_Msk                       /*!< Receive buffer full raw interrupt state. */
#define I2C_RISR_TX_OVER_Pos                 (3)
#define I2C_RISR_TX_OVER_Msk                 (0x1UL << I2C_RISR_TX_OVER_Pos)            /*!< 0x00000008 */
#define I2C_RISR_TX_OVER                     I2C_RISR_TX_OVER_Msk                       /*!< Transmit buffer overflow raw interrupt state. */
#define I2C_RISR_TX_EMPTY_Pos                (4)
#define I2C_RISR_TX_EMPTY_Msk                (0x1UL << I2C_RISR_TX_EMPTY_Pos)           /*!< 0x00000010 */
#define I2C_RISR_TX_EMPTY                    I2C_RISR_TX_EMPTY_Msk                      /*!< Transmit buffer empty raw interrupt state. */
#define I2C_RISR_RD_REQ_Pos                  (5)
#define I2C_RISR_RD_REQ_Msk                  (0x1UL << I2C_RISR_RD_REQ_Pos)             /*!< 0x00000020 */
#define I2C_RISR_RD_REQ                      I2C_RISR_RD_REQ_Msk                        /*!< Slave read request raw interrupt state. */
#define I2C_RISR_TX_ABRT_Pos                 (6)
#define I2C_RISR_TX_ABRT_Msk                 (0x1UL << I2C_RISR_TX_ABRT_Pos)            /*!< 0x00000040 */
#define I2C_RISR_TX_ABRT                     I2C_RISR_TX_ABRT_Msk                       /*!< Transmit abort raw interrupt. state. */
#define I2C_RISR_RX_DONE_Pos                 (7)
#define I2C_RISR_RX_DONE_Msk                 (0x1UL << I2C_RISR_RX_DONE_Pos)            /*!< 0x00000080 */
#define I2C_RISR_RX_DONE                     I2C_RISR_RX_DONE_Msk                       /*!< Receive done raw interrupt state. */
#define I2C_RISR_ACTIVITY_Pos                (8)
#define I2C_RISR_ACTIVITY_Msk                (0x1UL << I2C_RISR_ACTIVITY_Pos)           /*!< 0x00000100 */
#define I2C_RISR_ACTIVITY                    I2C_RISR_ACTIVITY_Msk                      /*!< I2C activity raw interrupt state. */
#define I2C_RISR_STOP_DET_Pos                (9)
#define I2C_RISR_STOP_DET_Msk                (0x1UL << I2C_RISR_STOP_DET_Pos)           /*!< 0x00000200 */
#define I2C_RISR_STOP_DET                    I2C_RISR_STOP_DET_Msk                      /*!< Stop condition detect on I2C raw interrupt state. */
#define I2C_RISR_START_DET_Pos               (10)
#define I2C_RISR_START_DET_Msk               (0x1UL << I2C_RISR_START_DET_Pos)          /*!< 0x00000400 */
#define I2C_RISR_START_DET                   I2C_RISR_START_DET_Msk                     /*!< Start condition detect on I2C raw interrupt state. */
#define I2C_RISR_GEN_CALL_Pos                (11)
#define I2C_RISR_GEN_CALL_Msk                (0x1UL << I2C_RISR_GEN_CALL_Pos)           /*!< 0x00000800 */
#define I2C_RISR_GEN_CALL                    I2C_RISR_GEN_CALL_Msk                      /*!< General Call received raw interrupt state. */
#define I2C_RISR_RESTART_DET_Pos             (12)
#define I2C_RISR_RESTART_DET_Msk             (0x1UL << I2C_RISR_RESTART_DET_Pos)        /*!< 0x00001000 */
#define I2C_RISR_RESTART_DET                 I2C_RISR_RESTART_DET_Msk                   /*!< Restart condition detect on I2C raw interrupt state. */
#define I2C_RISR_MASTER_ON_HOLD_Pos          (13)
#define I2C_RISR_MASTER_ON_HOLD_Msk          (0x1UL << I2C_RISR_MASTER_ON_HOLD_Pos)     /*!< 0x00002000 */
#define I2C_RISR_MASTER_ON_HOLD              I2C_RISR_MASTER_ON_HOLD_Msk                /*!< Master on hold I2C raw interrupt state. */
#define I2C_RISR_SCL_STUCK_AT_LOW_Pos        (14)
#define I2C_RISR_SCL_STUCK_AT_LOW_Msk        (0x1UL << I2C_RISR_SCL_STUCK_AT_LOW_Pos)   /*!< 0x00004000 */
#define I2C_RISR_SCL_STUCK_AT_LOW            I2C_RISR_SCL_STUCK_AT_LOW_Msk              /*!< SCL Stuck condition detect on I2C raw interrupt state. */
/******************  Bit definition for RX_TL register  ******************/
#define I2C_RX_TL_Pos                       (0)
#define I2C_RX_TL_Msk                       (0xFFUL << I2C_RX_TL_Pos)                   /*!< 0x000000FF */
#define I2C_RX_TL                           I2C_RX_TL_Msk                               /*!< Receive FIFO Threshold Level. */
/******************  Bit definition for TX_TL register  ******************/
#define I2C_TX_TL_Pos                       (0)
#define I2C_TX_TL_Msk                       (0xFFUL << I2C_TX_TL_Pos)                   /*!< 0x000000FF */
#define I2C_TX_TL                           I2C_TX_TL_Msk                               /*!< Transmit FIFO Threshold Level. */
/******************  Bit definition for CLR_INTR register  ******************/
#define I2C_CLR_INTR_Pos                    (0)
#define I2C_CLR_INTR_Msk                    (0x1UL << I2C_CLR_INTR_Pos)                 /*!< 0x00000001 */
#define I2C_CLR_INTR                        I2C_CLR_INTR_Msk                            /*!< Read this register to clear the combined interrupt */
/******************  Bit definition for CLR_RX_UNDER register  ******************/
#define I2C_CLR_RX_UNDER_Pos                (0)
#define I2C_CLR_RX_UNDER_Msk                (0x1UL << I2C_CLR_RX_UNDER_Pos)             /*!< 0x00000001 */
#define I2C_CLR_RX_UNDER                    I2C_CLR_RX_UNDER_Msk                        /*!< Read this register to clear the RX_UNDER interrupt */
/******************  Bit definition for CLR_RX_OVER register  ******************/
#define I2C_CLR_RX_OVER_Pos                 (0)
#define I2C_CLR_RX_OVER_Msk                 (0x1UL << I2C_CLR_RX_OVER_Pos)              /*!< 0x00000001 */
#define I2C_CLR_RX_OVER                     I2C_CLR_RX_OVER_Msk                         /*!< Read this register to clear the RX_OVER interrupt */
/******************  Bit definition for CLR_TX_OVER register  ******************/
#define I2C_CLR_TX_OVER_Pos                 (0)
#define I2C_CLR_TX_OVER_Msk                 (0x1UL << I2C_CLR_TX_OVER_Pos)              /*!< 0x00000001 */
#define I2C_CLR_TX_OVER                     I2C_CLR_TX_OVER_Msk                         /*!< Read this register to clear the TX_OVER interrupt */
/******************  Bit definition for CLR_RD_REQ register  ******************/
#define I2C_CLR_RD_REQ_Pos                  (0)
#define I2C_CLR_RD_REQ_Msk                  (0x1UL << I2C_CLR_RD_REQ_Pos)               /*!< 0x00000001 */
#define I2C_CLR_RD_REQ                      I2C_CLR_RD_REQ_Msk                          /*!< Read this register to clear the RD_REQ interrupt */
/******************  Bit definition for CLR_TX_ABRT register  ******************/
#define I2C_CLR_TX_ABRT_Pos                 (0)
#define I2C_CLR_TX_ABRT_Msk                 (0x1UL << I2C_CLR_TX_ABRT_Pos)              /*!< 0x00000001 */
#define I2C_CLR_TX_ABRT                     I2C_CLR_TX_ABRT_Msk                         /*!< Read this register to clear the TX_ABRT interrupt */
/******************  Bit definition for CLR_RX_DONE register  ******************/
#define I2C_CLR_RX_DONE_Pos                 (0)
#define I2C_CLR_RX_DONE_Msk                 (0x1UL << I2C_CLR_RX_DONE_Pos)              /*!< 0x00000001 */
#define I2C_CLR_RX_DONE                     I2C_CLR_RX_DONE_Msk                         /*!< Read this register to clear the RX_DONE interrupt */
/******************  Bit definition for CLR_ACTIVITY register  ******************/
#define I2C_CLR_ACTIVITY_Pos                (0)
#define I2C_CLR_ACTIVITY_Msk                (0x1UL << I2C_CLR_ACTIVITY_Pos)             /*!< 0x00000001 */
#define I2C_CLR_ACTIVITY                    I2C_CLR_ACTIVITY_Msk                        /*!< Read this register to clear the ACTIVITY interrupt */
/******************  Bit definition for CLR_STOP_DET register  ******************/
#define I2C_CLR_STOP_DET_Pos                (0)
#define I2C_CLR_STOP_DET_Msk                (0x1UL << I2C_CLR_STOP_DET_Pos)             /*!< 0x00000001 */
#define I2C_CLR_STOP_DET                    I2C_CLR_STOP_DET_Msk                        /*!< Read this register to clear the STOP_DET interrupt */
/******************  Bit definition for CLR_START_DET register  ******************/
#define I2C_CLR_START_DET_Pos               (0)
#define I2C_CLR_START_DET_Msk               (0x1UL << I2C_CLR_START_DET_Pos)            /*!< 0x00000001 */
#define I2C_CLR_START_DET                   I2C_CLR_START_DET_Msk                       /*!< Read this register to clear the START_DET interrupt */
/******************  Bit definition for CLR_GEN_CALL register  ******************/
#define I2C_CLR_GEN_CALL_Pos                (0)
#define I2C_CLR_GEN_CALL_Msk                (0x1UL << I2C_CLR_GEN_CALL_Pos)             /*!< 0x00000001 */
#define I2C_CLR_GEN_CALL                    I2C_CLR_GEN_CALL_Msk                        /*!< Read this register to clear the GEN_CALL interrupt */
/******************  Bit definition for ENR register  ******************/
#define I2C_ENR_ENABLE_Pos                 (0)
#define I2C_ENR_ENABLE_Msk                 (0x1UL << I2C_ENR_ENABLE_Pos)                /*!< 0x00000001 */
#define I2C_ENR_ENABLE                     I2C_ENR_ENABLE_Msk                           /*!< Controls whether the DW_apb_i2c is enabled. */
#define I2C_ENR_ABORT_Pos                  (1)
#define I2C_ENR_ABORT_Msk                  (0x1UL << I2C_ENR_ABORT_Pos)                 /*!< 0x00000002 */
#define I2C_ENR_ABORT                      I2C_ENR_ABORT_Msk                            /*!< the controller initiates the transfer abort. */
#define I2C_ENR_TX_CMD_BLOCK_Pos           (2)
#define I2C_ENR_TX_CMD_BLOCK_Msk           (0x1UL << I2C_ENR_TX_CMD_BLOCK_Pos)          /*!< 0x00000004 */
#define I2C_ENR_TX_CMD_BLOCK               I2C_ENR_TX_CMD_BLOCK_Msk                     /*!< Blocks the transmission of data on I2C bus even if Tx FIFO has data to transmit. */
#define I2C_ENR_SDA_STUCK_RECOVERY_Pos     (3)
#define I2C_ENR_SDA_STUCK_RECOVERY_Msk     (0x1UL << I2C_ENR_SDA_STUCK_RECOVERY_Pos)    /*!< 0x00000008 */
#define I2C_ENR_SDA_STUCK_RECOVERY         I2C_ENR_SDA_STUCK_RECOVERY_Msk               /*!< Enable SDA stuck recovery. */
#define I2C_ENR_SMBUS_CLK_RESET_Pos        (16)
#define I2C_ENR_SMBUS_CLK_RESET_Msk        (0x1UL << I2C_ENR_SMBUS_CLK_RESET_Pos)       /*!< 0x00010000 */
#define I2C_ENR_SMBUS_CLK_RESET            I2C_ENR_SMBUS_CLK_RESET_Msk                  /*!< SMBus Master Clock Reset. */
#define I2C_ENR_SMBUS_SUSPEND_EN_Pos       (17)
#define I2C_ENR_SMBUS_SUSPEND_EN_Msk       (0x1UL << I2C_ENR_SMBUS_SUSPEND_EN_Pos)      /*!< 0x00020000 */
#define I2C_ENR_SMBUS_SUSPEND_EN           I2C_ENR_SMBUS_SUSPEND_EN_Msk                 /*!< Enable assertion of SMBSUS signal. */
#define I2C_ENR_SMBUS_ALERT_EN_Pos         (18)
#define I2C_ENR_SMBUS_ALERT_EN_Msk         (0x1UL << I2C_ENR_SMBUS_ALERT_EN_Pos)        /*!< 0x00040000 */
#define I2C_ENR_SMBUS_ALERT_EN             I2C_ENR_SMBUS_ALERT_EN_Msk                   /*!< Enable assertion of SMBSUS ALERT signal. */
/******************  Bit definition for SR register  ******************/
#define I2C_SR_ACTIVITY_Pos                 (0)
#define I2C_SR_ACTIVITY_Msk                 (0x1UL << I2C_SR_ACTIVITY_Pos)              /*!< 0x00000001 */
#define I2C_SR_ACTIVITY                     I2C_SR_ACTIVITY_Msk                         /*!< I2C Activity Status. */
#define I2C_SR_TFNF_Pos                     (1)
#define I2C_SR_TFNF_Msk                     (0x1UL << I2C_SR_TFNF_Pos)                  /*!< 0x00000002 */
#define I2C_SR_TFNF                         I2C_SR_TFNF_Msk                             /*!< Transmit FIFO Not Full. */
#define I2C_SR_TFE_Pos                      (2)
#define I2C_SR_TFE_Msk                      (0x1UL << I2C_SR_TFE_Pos)                   /*!< 0x00000004 */
#define I2C_SR_TFE                          I2C_SR_TFE_Msk                              /*!< Transmit FIFO Completely Empty. */
#define I2C_SR_RFNE_Pos                     (3)
#define I2C_SR_RFNE_Msk                     (0x1UL << I2C_SR_RFNE_Pos)                  /*!< 0x00000008 */
#define I2C_SR_RFNE                         I2C_SR_RFNE_Msk                             /*!< Receive FIFO Not Empty. */
#define I2C_SR_RFF_Pos                      (4)
#define I2C_SR_RFF_Msk                      (0x1UL << I2C_SR_RFF_Pos)                   /*!< 0x00000010 */
#define I2C_SR_RFF                          I2C_SR_RFF_Msk                              /*!< Receive FIFO Completely Full. */
#define I2C_SR_MST_ACTIVITY_Pos             (5)
#define I2C_SR_MST_ACTIVITY_Msk             (0x1UL << I2C_SR_MST_ACTIVITY_Pos)          /*!< 0x00000020 */
#define I2C_SR_MST_ACTIVITY                 I2C_SR_MST_ACTIVITY_Msk                     /*!< Master FSM Activity Status. */
#define I2C_SR_SLV_ACTIVITY_Pos             (6)
#define I2C_SR_SLV_ACTIVITY_Msk             (0x1UL << I2C_SR_SLV_ACTIVITY_Pos)          /*!< 0x00000040 */
#define I2C_SR_SLV_ACTIVITY                 I2C_SR_SLV_ACTIVITY_Msk                     /*!< Slave FSM Activity Status. */
#define I2C_SR_MST_HOLD_TX_FIFO_EMPTY_Pos   (7)
#define I2C_SR_MST_HOLD_TX_FIFO_EMPTY_Msk   (0x1UL << I2C_SR_MST_HOLD_TX_FIFO_EMPTY_Pos)/*!< 0x00000080 */
#define I2C_SR_MST_HOLD_TX_FIFO_EMPTY       I2C_SR_MST_HOLD_TX_FIFO_EMPTY_Msk           /*!< Master holds the bus due to Tx FIFO is empty. */
#define I2C_SR_MST_HOLD_RX_FIFO_FULL_Pos    (8)
#define I2C_SR_MST_HOLD_RX_FIFO_FULL_Msk    (0x1UL << I2C_SR_MST_HOLD_RX_FIFO_FULL_Pos) /*!< 0x00000100 */
#define I2C_SR_MST_HOLD_RX_FIFO_FULL        I2C_SR_MST_HOLD_RX_FIFO_FULL_Msk            /*!< Master holds the bus due to Rx FIFO is full. */
#define I2C_SR_SLV_HOLD_TX_FIFO_EMPTY_Pos   (9)
#define I2C_SR_SLV_HOLD_TX_FIFO_EMPTY_Msk   (0x1UL << I2C_SR_SLV_HOLD_TX_FIFO_EMPTY_Pos)/*!< 0x00000200 */
#define I2C_SR_SLV_HOLD_TX_FIFO_EMPTY       I2C_SR_SLV_HOLD_TX_FIFO_EMPTY_Msk           /*!< Slave holds the bus due to Tx FIFO is empty. */
#define I2C_SR_SLV_HOLD_RX_FIFO_FULL_Pos    (10)
#define I2C_SR_SLV_HOLD_RX_FIFO_FULL_Msk    (0x1UL << I2C_SR_SLV_HOLD_RX_FIFO_FULL_Pos) /*!< 0x00000400 */
#define I2C_SR_SLV_HOLD_RX_FIFO_FULL        I2C_SR_SLV_HOLD_RX_FIFO_FULL_Msk            /*!< Slave holds the bus due to Rx FIFO is full. */
#define I2C_SR_SDA_STUCK_NOT_RECOVERED_Pos  (11)
#define I2C_SR_SDA_STUCK_NOT_RECOVERED_Msk  (0x1UL << I2C_SR_SDA_STUCK_NOT_RECOVERED_Pos)/*!< 0x00000800 */
#define I2C_SR_SDA_STUCK_NOT_RECOVERED      I2C_SR_SDA_STUCK_NOT_RECOVERED_Msk           /*!< SDA Stuck at low is recovered after recovery mechanism. */
#define I2C_SR_SMBUS_QUICK_CMD_BIT_Pos          (16)
#define I2C_SR_SMBUS_QUICK_CMD_BIT_Msk          (0x1UL << I2C_SR_SMBUS_QUICK_CMD_BIT_Pos)       /*!< 0x00010000 */
#define I2C_SR_SMBUS_QUICK_CMD_BIT              I2C_SR_SMBUS_QUICK_CMD_BIT_Msk                  /*!< This bit indicates the R/W bit of the Quick command received. */
#define I2C_SR_SMBUS_SLAVE_ADDR_VALID_Pos       (17)
#define I2C_SR_SMBUS_SLAVE_ADDR_VALID_Msk       (0x1UL << I2C_SR_SMBUS_SLAVE_ADDR_VALID_Pos)    /*!< 0x00020000 */
#define I2C_SR_SMBUS_SLAVE_ADDR_VALID           I2C_SR_SMBUS_SLAVE_ADDR_VALID_Msk               /*!< This bit indicates whether the slave address (ic_sar) is valid or not. */
#define I2C_SR_SMBUS_SLAVE_ADDR_RESOLVED_Pos    (18)
#define I2C_SR_SMBUS_SLAVE_ADDR_RESOLVED_Msk    (0x1UL << I2C_SR_SMBUS_SLAVE_ADDR_RESOLVED_Pos) /*!< 0x00040000 */
#define I2C_SR_SMBUS_SLAVE_ADDR_RESOLVED        I2C_SR_SMBUS_SLAVE_ADDR_RESOLVED_Msk            /*!< This bit indicates whether the slave address (ic_sar) is resolved by the ARP Master. */
#define I2C_SR_SMBUS_SUSPEND_STATUS_Pos         (19)
#define I2C_SR_SMBUS_SUSPEND_STATUS_Msk         (0x1UL << I2C_SR_SMBUS_SUSPEND_STATUS_Pos)      /*!< 0x00080000 */
#define I2C_SR_SMBUS_SUSPEND_STATUS             I2C_SR_SMBUS_SUSPEND_STATUS_Msk                 /*!< This bit indicates the status of the SMBus Suspend signal. */
#define I2C_SR_SMBUS_ALERT_STATUS_Pos           (20)
#define I2C_SR_SMBUS_ALERT_STATUS_Msk           (0x1UL << I2C_SR_SMBUS_ALERT_STATUS_Pos)        /*!< 0x00100000 */
#define I2C_SR_SMBUS_ALERT_STATUS               I2C_SR_SMBUS_ALERT_STATUS_Msk                   /*!< This bit indicates the status of the SMBus Alert signal. */
/******************  Bit definition for SDA_HOLD register  ******************/
#define I2C_SDA_HOLD_TX_Pos                 (0)
#define I2C_SDA_HOLD_TX_Msk                 (0xFFFFUL << I2C_SDA_HOLD_TX_Pos)           /*!< 0x0000FFFF */
#define I2C_SDA_HOLD_TX                     I2C_SDA_HOLD_TX_Msk                         /*!< Sets the required SDA hold time in units of ic_clk period, when DW_apb_i2c acts as a transmitter. */
#define I2C_SDA_HOLD_RX_Pos                 (16)
#define I2C_SDA_HOLD_RX_Msk                 (0xFFUL << I2C_SDA_HOLD_RX_Pos)             /*!< 0x00FF0000 */
#define I2C_SDA_HOLD_RX                     I2C_SDA_HOLD_RX_Msk                         /*!< Sets the required SDA hold time in units of ic_clk period, when DW_apb_i2c acts as a receiver. */
/******************  Bit definition for TX_ABRT_SOURCE register  ******************/
#define I2C_TX_ABRT_SOURCE_7B_ADDR_NOACK_Pos        (0)
#define I2C_TX_ABRT_SOURCE_7B_ADDR_NOACK_Msk        (0x1UL << I2C_TX_ABRT_SOURCE_7B_ADDR_NOACK_Pos)     /*!< 0x00000001 */
#define I2C_TX_ABRT_SOURCE_7B_ADDR_NOACK            I2C_TX_ABRT_SOURCE_7B_ADDR_NOACK_Msk                /*!< This abort is generated because of NOACK for 7-bit address. */
#define I2C_TX_ABRT_SOURCE_10ADDR1_NOACK_Pos        (1)
#define I2C_TX_ABRT_SOURCE_10ADDR1_NOACK_Msk        (0x1UL << I2C_TX_ABRT_SOURCE_10ADDR1_NOACK_Pos)     /*!< 0x00000002 */
#define I2C_TX_ABRT_SOURCE_10ADDR1_NOACK            I2C_TX_ABRT_SOURCE_10ADDR1_NOACK_Msk                /*!< Byte 1 of 10Bit Address not ACKed by any slave. */
#define I2C_TX_ABRT_SOURCE_10ADDR2_NOACK_Pos        (2)
#define I2C_TX_ABRT_SOURCE_10ADDR2_NOACK_Msk        (0x1UL << I2C_TX_ABRT_SOURCE_10ADDR2_NOACK_Pos)     /*!< 0x00000004 */
#define I2C_TX_ABRT_SOURCE_10ADDR2_NOACK            I2C_TX_ABRT_SOURCE_10ADDR2_NOACK_Msk                /*!< Byte 2 of 10Bit Address not ACKed by any slave. */
#define I2C_TX_ABRT_SOURCE_TXDATA_NOACK_Pos         (3)
#define I2C_TX_ABRT_SOURCE_TXDATA_NOACK_Msk         (0x1UL << I2C_TX_ABRT_SOURCE_TXDATA_NOACK_Pos)      /*!< 0x00000008 */
#define I2C_TX_ABRT_SOURCE_TXDATA_NOACK             I2C_TX_ABRT_SOURCE_TXDATA_NOACK_Msk                 /*!< Transmitted data not ACKed by addressed slave. */
#define I2C_TX_ABRT_SOURCE_GCALL_NOACK_Pos          (4)
#define I2C_TX_ABRT_SOURCE_GCALL_NOACK_Msk          (0x1UL << I2C_TX_ABRT_SOURCE_GCALL_NOACK_Pos)       /*!< 0x00000010 */
#define I2C_TX_ABRT_SOURCE_GCALL_NOACK              I2C_TX_ABRT_SOURCE_GCALL_NOACK_Msk                  /*!< GCALL not ACKed by any slave. */
#define I2C_TX_ABRT_SOURCE_GCALL_READ_Pos           (5)
#define I2C_TX_ABRT_SOURCE_GCALL_READ_Msk           (0x1UL << I2C_TX_ABRT_SOURCE_GCALL_READ_Pos)        /*!< 0x00000020 */
#define I2C_TX_ABRT_SOURCE_GCALL_READ               I2C_TX_ABRT_SOURCE_GCALL_READ_Msk                   /*!< GCALL is followed by read from bus. */
#define I2C_TX_ABRT_SOURCE_HS_ACKDET_Pos            (6)
#define I2C_TX_ABRT_SOURCE_HS_ACKDET_Msk            (0x1UL << I2C_TX_ABRT_SOURCE_HS_ACKDET_Pos)         /*!< 0x00000040 */
#define I2C_TX_ABRT_SOURCE_HS_ACKDET                I2C_TX_ABRT_SOURCE_HS_ACKDET_Msk                    /*!< HS Master code ACKed in HS Mode. */
#define I2C_TX_ABRT_SOURCE_SBYTE_ACKDET_Pos         (7)
#define I2C_TX_ABRT_SOURCE_SBYTE_ACKDET_Msk         (0x1UL << I2C_TX_ABRT_SOURCE_SBYTE_ACKDET_Pos)      /*!< 0x00000080 */
#define I2C_TX_ABRT_SOURCE_SBYTE_ACKDET             I2C_TX_ABRT_SOURCE_SBYTE_ACKDET_Msk                 /*!< ACK detected for START byte. */
#define I2C_TX_ABRT_SOURCE_HS_NORSTRT_Pos           (8)
#define I2C_TX_ABRT_SOURCE_HS_NORSTRT_Msk           (0x1UL << I2C_TX_ABRT_SOURCE_HS_NORSTRT_Pos)        /*!< 0x00000100 */
#define I2C_TX_ABRT_SOURCE_HS_NORSTRT               I2C_TX_ABRT_SOURCE_HS_NORSTRT_Msk                   /*!< User trying to switch Master to HS mode when RESTART disabled. */
#define I2C_TX_ABRT_SOURCE_SBYTE_NORSTRT_Pos        (9)
#define I2C_TX_ABRT_SOURCE_SBYTE_NORSTRT_Msk        (0x1UL << I2C_TX_ABRT_SOURCE_SBYTE_NORSTRT_Pos)     /*!< 0x00000200 */
#define I2C_TX_ABRT_SOURCE_SBYTE_NORSTRT            I2C_TX_ABRT_SOURCE_SBYTE_NORSTRT_Msk                /*!< User trying to send START byte when RESTART disabled. */
#define I2C_TX_ABRT_SOURCE_10B_RD_NORSTRT_Pos       (10)
#define I2C_TX_ABRT_SOURCE_10B_RD_NORSTRT_Msk       (0x1UL << I2C_TX_ABRT_SOURCE_10B_RD_NORSTRT_Pos)    /*!< 0x00000400 */
#define I2C_TX_ABRT_SOURCE_10B_RD_NORSTRT           I2C_TX_ABRT_SOURCE_10B_RD_NORSTRT_Msk               /*!< Master trying to read in 10Bit addressing mode when RESTART disabled. */
#define I2C_TX_ABRT_SOURCE_MASTER_DIS_Pos           (11)
#define I2C_TX_ABRT_SOURCE_MASTER_DIS_Msk           (0x1UL << I2C_TX_ABRT_SOURCE_MASTER_DIS_Pos)        /*!< 0x00000800 */
#define I2C_TX_ABRT_SOURCE_MASTER_DIS               I2C_TX_ABRT_SOURCE_MASTER_DIS_Msk                   /*!< User intitating master operation when MASTER disabled. */
#define I2C_TX_ABRT_SOURCE_LOST_Pos                 (12)
#define I2C_TX_ABRT_SOURCE_LOST_Msk                 (0x1UL << I2C_TX_ABRT_SOURCE_LOST_Pos)              /*!< 0x00001000 */
#define I2C_TX_ABRT_SOURCE_LOST                     I2C_TX_ABRT_SOURCE_LOST_Msk                         /*!< Master or SlaveTransmitter lost arbitration. */
#define I2C_TX_ABRT_SOURCE_SLVFLUSH_TXFIFO_Pos      (13)
#define I2C_TX_ABRT_SOURCE_SLVFLUSH_TXFIFO_Msk      (0x1UL << I2C_TX_ABRT_SOURCE_SLVFLUSH_TXFIFO_Pos)   /*!< 0x00002000 */
#define I2C_TX_ABRT_SOURCE_SLVFLUSH_TXFIFO          I2C_TX_ABRT_SOURCE_SLVFLUSH_TXFIFO_Msk              /*!< Slave flushes existing data in TX-FIFO upon getting read command. */
#define I2C_TX_ABRT_SOURCE_SLV_ARBLOST_Pos          (14)
#define I2C_TX_ABRT_SOURCE_SLV_ARBLOST_Msk          (0x1UL << I2C_TX_ABRT_SOURCE_SLV_ARBLOST_Pos)       /*!< 0x00004000 */
#define I2C_TX_ABRT_SOURCE_SLV_ARBLOST              I2C_TX_ABRT_SOURCE_SLV_ARBLOST_Msk                  /*!< Slave lost arbitration to remote master. */
#define I2C_TX_ABRT_SOURCE_SLVRD_INTX_Pos           (15)
#define I2C_TX_ABRT_SOURCE_SLVRD_INTX_Msk           (0x1UL << I2C_TX_ABRT_SOURCE_SLVRD_INTX_Pos)        /*!< 0x00008000 */
#define I2C_TX_ABRT_SOURCE_SLVRD_INTX               I2C_TX_ABRT_SOURCE_SLVRD_INTX_Msk                   /*!< Slave trying to transmit to remote master in read mode. */
#define I2C_TX_ABRT_SOURCE_USER_ABRT_Pos            (16)
#define I2C_TX_ABRT_SOURCE_USER_ABRT_Msk            (0x1UL << I2C_TX_ABRT_SOURCE_USER_ABRT_Pos)         /*!< 0x00010000 */
#define I2C_TX_ABRT_SOURCE_USER_ABRT                I2C_TX_ABRT_SOURCE_USER_ABRT_Msk                    /*!< Transfer abort detected by master. */
#define I2C_TX_ABRT_SOURCE_SDA_STUCK_AT_LOW_Pos     (17)
#define I2C_TX_ABRT_SOURCE_SDA_STUCK_AT_LOW_Msk     (0x1UL << I2C_TX_ABRT_SOURCE_SDA_STUCK_AT_LOW_Pos)  /*!< 0x00020000 */
#define I2C_TX_ABRT_SOURCE_SDA_STUCK_AT_LOW         I2C_TX_ABRT_SOURCE_SDA_STUCK_AT_LOW_Msk             /*!< This abort is generated because of Sda stuck at low for IC_SDA_STUCK_AT_LOW_TIMEOUT value of ic_clks. */
#define I2C_TX_ABRT_SOURCE_DEVICE_NOACK_Pos         (18)
#define I2C_TX_ABRT_SOURCE_DEVICE_NOACK_Msk         (0x1UL << I2C_TX_ABRT_SOURCE_DEVICE_NOACK_Pos)      /*!< 0x00040000 */
#define I2C_TX_ABRT_SOURCE_DEVICE_NOACK             I2C_TX_ABRT_SOURCE_DEVICE_NOACK_Msk                 /*!< This abort is generated because of NOACK for DEVICE-ID. */
#define I2C_TX_ABRT_SOURCE_DEVICE_SLVADDR_NOACK_Pos (19)
#define I2C_TX_ABRT_SOURCE_DEVICE_SLVADDR_NOACK_Msk (0x1UL << I2C_TX_ABRT_SOURCE_DEVICE_SLVADDR_NOACK_Pos)  /*!< 0x00080000 */
#define I2C_TX_ABRT_SOURCE_DEVICE_SLVADDR_NOACK     I2C_TX_ABRT_SOURCE_DEVICE_SLVADDR_NOACK_Msk             /*!< This abort is generated because of NOACK for Slave address. */
#define I2C_TX_ABRT_SOURCE_DEVICE_WRITE_Pos         (20)
#define I2C_TX_ABRT_SOURCE_DEVICE_WRITE_Msk         (0x1UL << I2C_TX_ABRT_SOURCE_DEVICE_WRITE_Pos)      /*!< 0x00100000 */
#define I2C_TX_ABRT_SOURCE_DEVICE_WRITE             I2C_TX_ABRT_SOURCE_DEVICE_WRITE_Msk                 /*!< This abort is generated because of NOACK for Slave address. */
#define I2C_TX_ABRT_SOURCE_TX_FLUSH_CNT_Pos         (23)
#define I2C_TX_ABRT_SOURCE_TX_FLUSH_CNT_Msk         (0x1FFUL << I2C_TX_ABRT_SOURCE_TX_FLUSH_CNT_Pos)    /*!< 0xFF800000 */
#define I2C_TX_ABRT_SOURCE_TX_FLUSH_CNT             I2C_TX_ABRT_SOURCE_TX_FLUSH_CNT_Msk                 /*!< This field indicates the number of Tx FIFO Data Commands which are flushed due to TX_ABRT interrupt. */
/******************  Bit definition for DMA_CR register  ******************/
#define I2C_DMA_CR_RDMAE_Pos        (0)
#define I2C_DMA_CR_RDMAE_Msk        (0x1UL << I2C_DMA_CR_RDMAE_Pos)     /*!< 0x00000001 */
#define I2C_DMA_CR_RDMAE            I2C_DMA_CR_RDMAE_Msk                /*!< Receive DMA Enable. */
#define I2C_DMA_CR_TDMAE_Pos        (1)
#define I2C_DMA_CR_TDMAE_Msk        (0x1UL << I2C_DMA_CR_TDMAE_Pos)     /*!< 0x00000002 */
#define I2C_DMA_CR_TDMAE            I2C_DMA_CR_TDMAE_Msk                /*!< Transmit DMA Enable. */
/******************  Bit definition for SDA_SETUP register  ******************/
#define I2C_SDA_SETUP_Pos           (0)
#define I2C_SDA_SETUP_Msk           (0xFFUL << I2C_SDA_SETUP_Pos)       /*!< 0x000000FF */
#define I2C_SDA_SETUP               I2C_SDA_SETUP_Msk                   /*!< SDA Setup. */
/******************  Bit definition for ACK_GENERAL_CALL register  ******************/
#define I2C_ACK_GENERAL_CALL_Pos    (0)
#define I2C_ACK_GENERAL_CALL_Msk    (0x1UL << I2C_ACK_GENERAL_CALL_Pos) /*!< 0x00000001 */
#define I2C_ACK_GENERAL_CALL        I2C_ACK_GENERAL_CALL_Msk            /*!< ACK General Call. */
/******************  Bit definition for ENSR register  ******************/
#define I2C_ENSR_IC_EN_Pos                      (0)
#define I2C_ENSR_IC_EN_Msk                      (0x1UL << I2C_ENSR_IC_EN_Pos)                   /*!< 0x00000001 */
#define I2C_ENSR_IC_EN                          I2C_ENSR_IC_EN_Msk                              /*!< DW_apb_i2c is deemed to be in an enabled state. */
#define I2C_ENSR_SLV_DISABLED_WHILE_BUSY_Pos    (1)
#define I2C_ENSR_SLV_DISABLED_WHILE_BUSY_Msk    (0x1UL << I2C_ENSR_SLV_DISABLED_WHILE_BUSY_Pos) /*!< 0x00000002 */
#define I2C_ENSR_SLV_DISABLED_WHILE_BUSY        I2C_ENSR_SLV_DISABLED_WHILE_BUSY_Msk            /*!< Slave Disabled While Busy(Transmit, Receive). */
#define I2C_ENSR_SLV_RX_DATA_LOST_Pos           (2)
#define I2C_ENSR_SLV_RX_DATA_LOST_Msk           (0x1UL << I2C_ENSR_SLV_RX_DATA_LOST_Pos)        /*!< 0x00000004 */
#define I2C_ENSR_SLV_RX_DATA_LOST               I2C_ENSR_SLV_RX_DATA_LOST_Msk                   /*!< Slave Received Data Lost. */
/******************  Bit definition for FS_SPKLEN register  ******************/
#define I2C_FS_SPKLEN_Pos                       (0)
#define I2C_FS_SPKLEN_Msk                       (0xFFUL << I2C_FS_SPKLEN_Pos)                   /*!< 0x000000FF */
#define I2C_FS_SPKLEN                           I2C_FS_SPKLEN_Msk                               /*!< This register sets the duration, measured in ic_clk cycles. */
/******************  Bit definition for UFM_SPKLEN register  ******************/
#define I2C_UFM_SPKLEN_Pos                      (0)
#define I2C_UFM_SPKLEN_Msk                      (0xFFUL << I2C_UFM_SPKLEN_Pos)                  /*!< 0x000000FF */
#define I2C_UFM_SPKLEN                          I2C_UFM_SPKLEN_Msk                              /*!< This register sets the duration, measured in ic_clk cycles. */
/******************  Bit definition for HS_SPKLEN register  ******************/
#define I2C_HS_SPKLEN_Pos                       (0)
#define I2C_HS_SPKLEN_Msk                       (0xFFUL << I2C_HS_SPKLEN_Pos)                   /*!< 0x000000FF */
#define I2C_HS_SPKLEN                           I2C_HS_SPKLEN_Msk                               /*!< This register sets the duration, measured in ic_clk cycles. */
/******************  Bit definition for CLR_RESTART_DET register  ******************/
#define I2C_CLR_RESTART_DET_Pos                 (0)
#define I2C_CLR_RESTART_DET_Msk                 (0x1UL << I2C_CLR_RESTART_DET_Pos)              /*!< 0x00000001 */
#define I2C_CLR_RESTART_DET                     I2C_CLR_RESTART_DET_Msk                         /*!< Read this register to clear the RESTART_DET interrupt. */
/******************  Bit definition for CLR_SCL_STUCK_DET register  ******************/
#define I2C_CLR_SCL_STUCK_DET_Pos               (0)
#define I2C_CLR_SCL_STUCK_DET_Msk               (0x1UL << I2C_CLR_SCL_STUCK_DET_Pos)            /*!< 0x00000001 */
#define I2C_CLR_SCL_STUCK_DET                   I2C_CLR_SCL_STUCK_DET_Msk                       /*!< Read this register to clear the SCL_STUCT_AT_LOW interrupt. */
/******************  Bit definition for DEVICE_ID register  ******************/
#define I2C_DEVICE_ID_Pos                       (0)
#define I2C_DEVICE_ID_Msk                       (0xFFFFFFUL << I2C_DEVICE_ID_Pos)               /*!< 0x00FFFFFF */
#define I2C_DEVICE_ID                           I2C_DEVICE_ID_Msk                               /*!< Device-ID. */
/******************  Bit definition for OPTIONAL_SAR register  ******************/
#define I2C_OPTIONAL_SAR_Pos                    (0)
#define I2C_OPTIONAL_SAR_Msk                    (0x7FUL << I2C_OPTIONAL_SAR_Pos)                /*!< 0x0000007F */
#define I2C_OPTIONAL_SAR                        I2C_OPTIONAL_SAR_Msk                            /*!< Optional Slave address  when operating as a slave in SMBus Mode. */
/******************  Bit definition for COMP_PARAM_1 register  ******************/
#define I2C_COMP_PARAM_APB_DATA_WIDTH_Pos       (0)
#define I2C_COMP_PARAM_APB_DATA_WIDTH_Msk       (0x3UL << I2C_COMP_PARAM_APB_DATA_WIDTH_Pos)    /*!< 0x00000003 */
#define I2C_COMP_PARAM_APB_DATA_WIDTH           I2C_COMP_PARAM_APB_DATA_WIDTH_Msk               /*!< The value of this register is derived from the APB_DATA_WIDTH coreConsultant parameter. */
#define I2C_COMP_PARAM_MAX_SPEED_MODE_Pos       (2)
#define I2C_COMP_PARAM_MAX_SPEED_MODE_Msk       (0x3UL << I2C_COMP_PARAM_MAX_SPEED_MODE_Pos)    /*!< 0x0000000C */
#define I2C_COMP_PARAM_MAX_SPEED_MODE           I2C_COMP_PARAM_MAX_SPEED_MODE_Msk               /*!< The value of this register is derived from the MAX_SPEED_MODE coreConsultant parameter. */
#define I2C_COMP_PARAM_HC_COUNT_VALUES_Pos      (4)
#define I2C_COMP_PARAM_HC_COUNT_VALUES_Msk      (0x1UL << I2C_COMP_PARAM_HC_COUNT_VALUES_Pos)   /*!< 0x00000010 */
#define I2C_COMP_PARAM_HC_COUNT_VALUES          I2C_COMP_PARAM_HC_COUNT_VALUES_Msk              /*!< The value of this register is derived from the HC_COUNT_VALUES coreConsultant parameter. */
#define I2C_COMP_PARAM_INTR_IO_Pos              (5)
#define I2C_COMP_PARAM_INTR_IO_Msk              (0x1UL << I2C_COMP_PARAM_INTR_IO_Pos)           /*!< 0x00000020 */
#define I2C_COMP_PARAM_INTR_IO                  I2C_COMP_PARAM_INTR_IO_Msk                      /*!< The value of this register is derived from the INTR_IO coreConsultant parameter. */
#define I2C_COMP_PARAM_HAS_DMA_Pos              (6)
#define I2C_COMP_PARAM_HAS_DMA_Msk              (0x1UL << I2C_COMP_PARAM_HAS_DMA_Pos)           /*!< 0x00000040 */
#define I2C_COMP_PARAM_HAS_DMA                  I2C_COMP_PARAM_HAS_DMA_Msk                      /*!< The value of this register is derived from the HAS_DMA coreConsultant parameter. */
#define I2C_COMP_PARAM_ADD_ENCODED_PARAMS_Pos   (7)
#define I2C_COMP_PARAM_ADD_ENCODED_PARAMS_Msk   (0x1UL << I2C_COMP_PARAM_ADD_ENCODED_PARAMS_Pos)/*!< 0x00000080 */
#define I2C_COMP_PARAM_ADD_ENCODED_PARAMS       I2C_COMP_PARAM_ADD_ENCODED_PARAMS_Msk           /*!< The value of this register is derived from the ADD_ENCODED_PARAMS coreConsultant parameter. */
#define I2C_COMP_PARAM_RX_BUFFER_DEPTH_Pos      (8)
#define I2C_COMP_PARAM_RX_BUFFER_DEPTH_Msk      (0xFFUL << I2C_COMP_PARAM_RX_BUFFER_DEPTH_Pos)  /*!< 0x0000FF00 */
#define I2C_COMP_PARAM_RX_BUFFER_DEPTH          I2C_COMP_PARAM_RX_BUFFER_DEPTH_Msk              /*!< The value of this register is derived from the IC_RX_BUFFER_DEPTH coreConsultant parameter. */
#define I2C_COMP_PARAM_TX_BUFFER_DEPTH_Pos      (16)
#define I2C_COMP_PARAM_TX_BUFFER_DEPTH_Msk      (0xFFUL << I2C_COMP_PARAM_TX_BUFFER_DEPTH_Pos)  /*!< 0x00FF0000 */
#define I2C_COMP_PARAM_TX_BUFFER_DEPTH          I2C_COMP_PARAM_TX_BUFFER_DEPTH_Msk              /*!< The value of this register is derived from the IC_TX_BUFFER_DEPTH coreConsultant parameter. */

/******************************************************************************/
/*                                                                            */
/*         Universal Synchronous Asynchronous Receiver Transmitter            */
/*                                                                            */
/******************************************************************************/
/*******************  Bit definition for UART_SR register  *******************/
#define UART_SR_PE_Pos               (0U)
#define UART_SR_PE_Msk               (0x1UL << UART_SR_PE_Pos)               /*!< 0x00000001 */
#define UART_SR_PE                   UART_SR_PE_Msk                          /*!<Parity Error                 */
#define UART_SR_FE_Pos               (1U)
#define UART_SR_FE_Msk               (0x1UL << UART_SR_FE_Pos)               /*!< 0x00000002 */
#define UART_SR_FE                   UART_SR_FE_Msk                          /*!<Framing Error                */
#define UART_SR_NE_Pos               (2U)
#define UART_SR_NE_Msk               (0x1UL << UART_SR_NE_Pos)               /*!< 0x00000004 */
#define UART_SR_NE                   UART_SR_NE_Msk                          /*!<Noise Error Flag             */
#define UART_SR_ORE_Pos              (3U)
#define UART_SR_ORE_Msk              (0x1UL << UART_SR_ORE_Pos)              /*!< 0x00000008 */
#define UART_SR_ORE                  UART_SR_ORE_Msk                         /*!<OverRun Error                */
#define UART_SR_IDLE_Pos             (4U)
#define UART_SR_IDLE_Msk             (0x1UL << UART_SR_IDLE_Pos)             /*!< 0x00000010 */
#define UART_SR_IDLE                 UART_SR_IDLE_Msk                        /*!<IDLE line detected           */
#define UART_SR_RXNE_Pos             (5U)
#define UART_SR_RXNE_Msk             (0x1UL << UART_SR_RXNE_Pos)             /*!< 0x00000020 */
#define UART_SR_RXNE                 UART_SR_RXNE_Msk                        /*!<Read Data Register Not Empty */
#define UART_SR_TC_Pos               (6U)
#define UART_SR_TC_Msk               (0x1UL << UART_SR_TC_Pos)               /*!< 0x00000040 */
#define UART_SR_TC                   UART_SR_TC_Msk                          /*!<Transmission Complete        */
#define UART_SR_TXE_Pos              (7U)
#define UART_SR_TXE_Msk              (0x1UL << UART_SR_TXE_Pos)              /*!< 0x00000080 */
#define UART_SR_TXE                  UART_SR_TXE_Msk                         /*!<Transmit Data Register Empty */
#define UART_SR_LBD_Pos              (8U)
#define UART_SR_LBD_Msk              (0x1UL << UART_SR_LBD_Pos)              /*!< 0x00000100 */
#define UART_SR_LBD                  UART_SR_LBD_Msk                         /*!<LIN Break Detection Flag     */
#define UART_SR_CTS_Pos              (9U)
#define UART_SR_CTS_Msk              (0x1UL << UART_SR_CTS_Pos)              /*!< 0x00000200 */
#define UART_SR_CTS                  UART_SR_CTS_Msk                         /*!<CTS Flag                     */
/*******************  Bit definition for UART_DR register  *******************/
#define UART_DR_DR_Pos               (0U)
#define UART_DR_DR_Msk               (0xFFUL << UART_DR_DR_Pos)              /*!< 0x000000FF */
#define UART_DR_DR                   UART_DR_DR_Msk                          /*!<Data value */
/******************  Bit definition for UART_BRR register  *******************/
#define UART_BRR_DIV_Fraction_Pos    (0U)
#define UART_BRR_DIV_Fraction_Msk    (0xFUL << UART_BRR_DIV_Fraction_Pos)    /*!< 0x0000000F */
#define UART_BRR_DIV_Fraction        UART_BRR_DIV_Fraction_Msk               /*!<Fraction of UARTDIV */
#define UART_BRR_DIV_Mantissa_Pos    (4U)
#define UART_BRR_DIV_Mantissa_Msk    (0xFFFUL << UART_BRR_DIV_Mantissa_Pos)  /*!< 0x0000FFF0 */
#define UART_BRR_DIV_Mantissa        UART_BRR_DIV_Mantissa_Msk               /*!<Mantissa of UARTDIV */
/******************  Bit definition for UART_CR1 register  *******************/
#define UART_CR1_SBK_Pos             (0U)
#define UART_CR1_SBK_Msk             (0x1UL << UART_CR1_SBK_Pos)             /*!< 0x00000001 */
#define UART_CR1_SBK                 UART_CR1_SBK_Msk                        /*!<Send Break                             */
#define UART_CR1_RWU_Pos             (1U)
#define UART_CR1_RWU_Msk             (0x1UL << UART_CR1_RWU_Pos)             /*!< 0x00000002 */
#define UART_CR1_RWU                 UART_CR1_RWU_Msk                        /*!<Receiver wakeup                        */
#define UART_CR1_RE_Pos              (2U)
#define UART_CR1_RE_Msk              (0x1UL << UART_CR1_RE_Pos)              /*!< 0x00000004 */
#define UART_CR1_RE                  UART_CR1_RE_Msk                         /*!<Receiver Enable                        */
#define UART_CR1_TE_Pos              (3U)
#define UART_CR1_TE_Msk              (0x1UL << UART_CR1_TE_Pos)              /*!< 0x00000008 */
#define UART_CR1_TE                  UART_CR1_TE_Msk                         /*!<Transmitter Enable                     */
#define UART_CR1_IDLEIE_Pos          (4U)
#define UART_CR1_IDLEIE_Msk          (0x1UL << UART_CR1_IDLEIE_Pos)          /*!< 0x00000010 */
#define UART_CR1_IDLEIE              UART_CR1_IDLEIE_Msk                     /*!<IDLE Interrupt Enable                  */
#define UART_CR1_RXNEIE_Pos          (5U)
#define UART_CR1_RXNEIE_Msk          (0x1UL << UART_CR1_RXNEIE_Pos)          /*!< 0x00000020 */
#define UART_CR1_RXNEIE              UART_CR1_RXNEIE_Msk                     /*!<RXNE Interrupt Enable                  */
#define UART_CR1_TCIE_Pos            (6U)
#define UART_CR1_TCIE_Msk            (0x1UL << UART_CR1_TCIE_Pos)            /*!< 0x00000040 */
#define UART_CR1_TCIE                UART_CR1_TCIE_Msk                       /*!<Transmission Complete Interrupt Enable */
#define UART_CR1_TXEIE_Pos           (7U)
#define UART_CR1_TXEIE_Msk           (0x1UL << UART_CR1_TXEIE_Pos)           /*!< 0x00000080 */
#define UART_CR1_TXEIE               UART_CR1_TXEIE_Msk                      /*!<TXE Interrupt Enable                   */
#define UART_CR1_PEIE_Pos            (8U)
#define UART_CR1_PEIE_Msk            (0x1UL << UART_CR1_PEIE_Pos)            /*!< 0x00000100 */
#define UART_CR1_PEIE                UART_CR1_PEIE_Msk                       /*!<PE Interrupt Enable                    */
#define UART_CR1_PS_Pos              (9U)
#define UART_CR1_PS_Msk              (0x1UL << UART_CR1_PS_Pos)              /*!< 0x00000200 */
#define UART_CR1_PS                  UART_CR1_PS_Msk                         /*!<Parity Selection                       */
#define UART_CR1_PCE_Pos             (10U)
#define UART_CR1_PCE_Msk             (0x1UL << UART_CR1_PCE_Pos)             /*!< 0x00000400 */
#define UART_CR1_PCE                 UART_CR1_PCE_Msk                        /*!<Parity Control Enable                  */
#define UART_CR1_WAKE_Pos            (11U)
#define UART_CR1_WAKE_Msk            (0x1UL << UART_CR1_WAKE_Pos)            /*!< 0x00000800 */
#define UART_CR1_WAKE                UART_CR1_WAKE_Msk                       /*!<Wakeup method                          */
#define UART_CR1_M_Pos               (12U)
#define UART_CR1_M_Msk               (0x1UL << UART_CR1_M_Pos)               /*!< 0x00001000 */
#define UART_CR1_M                   UART_CR1_M_Msk                          /*!<Word length                            */
#define UART_CR1_UE_Pos              (13U)
#define UART_CR1_UE_Msk              (0x1UL << UART_CR1_UE_Pos)              /*!< 0x00002000 */
#define UART_CR1_UE                  UART_CR1_UE_Msk                         /*!<UART Enable                           */
//gc9005不支持过采样，没有该位
//#define UART_CR1_OVER8_Pos           (15U)
//#define UART_CR1_OVER8_Msk           (0x1UL << UART_CR1_OVER8_Pos)           /*!< 0x00008000 */
//#define UART_CR1_OVER8               UART_CR1_OVER8_Msk                      /*!<UART Oversampling by 8 enable

/******************  Bit definition for UART_CR2 register  *******************/
#define UART_CR2_ADD_Pos             (0U)
#define UART_CR2_ADD_Msk             (0xFUL << UART_CR2_ADD_Pos)             /*!< 0x0000000F */
#define UART_CR2_ADD                 UART_CR2_ADD_Msk                        /*!<Address of the UART node            */
#define UART_CR2_LBDL_Pos            (5U)
#define UART_CR2_LBDL_Msk            (0x1UL << UART_CR2_LBDL_Pos)            /*!< 0x00000020 */
#define UART_CR2_LBDL                UART_CR2_LBDL_Msk                       /*!<LIN Break Detection Length           */
#define UART_CR2_LBDIE_Pos           (6U)
#define UART_CR2_LBDIE_Msk           (0x1UL << UART_CR2_LBDIE_Pos)           /*!< 0x00000040 */
#define UART_CR2_LBDIE               UART_CR2_LBDIE_Msk                      /*!<LIN Break Detection Interrupt Enable */
#define UART_CR2_LBCL_Pos            (8U)
#define UART_CR2_LBCL_Msk            (0x1UL << UART_CR2_LBCL_Pos)            /*!< 0x00000100 */
#define UART_CR2_LBCL                UART_CR2_LBCL_Msk                       /*!<Last Bit Clock pulse                 */
#define UART_CR2_CPHA_Pos            (9U)
#define UART_CR2_CPHA_Msk            (0x1UL << UART_CR2_CPHA_Pos)            /*!< 0x00000200 */
#define UART_CR2_CPHA                UART_CR2_CPHA_Msk                       /*!<Clock Phase                          */
#define UART_CR2_CPOL_Pos            (10U)
#define UART_CR2_CPOL_Msk            (0x1UL << UART_CR2_CPOL_Pos)            /*!< 0x00000400 */
#define UART_CR2_CPOL                UART_CR2_CPOL_Msk                       /*!<Clock Polarity                       */
#define UART_CR2_CLKEN_Pos           (11U)
#define UART_CR2_CLKEN_Msk           (0x1UL << UART_CR2_CLKEN_Pos)           /*!< 0x00000800 */
#define UART_CR2_CLKEN               UART_CR2_CLKEN_Msk                      /*!<Clock Enable                         */

#define UART_CR2_STOP_Pos            (12U)
#define UART_CR2_STOP_Msk            (0x3UL << UART_CR2_STOP_Pos)            /*!< 0x00003000 */
#define UART_CR2_STOP                UART_CR2_STOP_Msk                       /*!<STOP[1:0] bits (STOP bits) */
#define UART_CR2_STOP_1              (0x0UL << UART_CR2_STOP_Pos)            /*!< 0x0000 */
#define UART_CR2_STOP_0_5            (0x1UL << UART_CR2_STOP_Pos)            /*!< 0x1000 */
#define UART_CR2_STOP_2              (0x2UL << UART_CR2_STOP_Pos)            /*!< 0x200 */
#define UART_CR2_STOP_1_5            (0x3UL << UART_CR2_STOP_Pos)            /*!< 0x3000 */

#define UART_CR2_LINEN_Pos           (14U)
#define UART_CR2_LINEN_Msk           (0x1UL << UART_CR2_LINEN_Pos)           /*!< 0x00004000 */
#define UART_CR2_LINEN               UART_CR2_LINEN_Msk                      /*!<LIN mode enable */

/******************  Bit definition for UART_CR3 register  *******************/
#define UART_CR3_EIE_Pos             (0U)
#define UART_CR3_EIE_Msk             (0x1UL << UART_CR3_EIE_Pos)             /*!< 0x00000001 */
#define UART_CR3_EIE                 UART_CR3_EIE_Msk                        /*!<Error Interrupt Enable      */
#define UART_CR3_IREN_Pos            (1U)
#define UART_CR3_IREN_Msk            (0x1UL << UART_CR3_IREN_Pos)            /*!< 0x00000002 */
#define UART_CR3_IREN                UART_CR3_IREN_Msk                       /*!<IrDA mode Enable            */
#define UART_CR3_IRLP_Pos            (2U)
#define UART_CR3_IRLP_Msk            (0x1UL << UART_CR3_IRLP_Pos)            /*!< 0x00000004 */
#define UART_CR3_IRLP                UART_CR3_IRLP_Msk                       /*!<IrDA Low-Power              */
#define UART_CR3_HDSEL_Pos           (3U)
#define UART_CR3_HDSEL_Msk           (0x1UL << UART_CR3_HDSEL_Pos)           /*!< 0x00000008 */
#define UART_CR3_HDSEL               UART_CR3_HDSEL_Msk                      /*!<Half-Duplex Selection       */
#define UART_CR3_NACK_Pos            (4U)
#define UART_CR3_NACK_Msk            (0x1UL << UART_CR3_NACK_Pos)            /*!< 0x00000010 */
#define UART_CR3_NACK                UART_CR3_NACK_Msk                       /*!<Smartcard NACK enable       */
#define UART_CR3_SCEN_Pos            (5U)
#define UART_CR3_SCEN_Msk            (0x1UL << UART_CR3_SCEN_Pos)            /*!< 0x00000020 */
#define UART_CR3_SCEN                UART_CR3_SCEN_Msk                       /*!<Smartcard mode enable       */
#define UART_CR3_DMAR_Pos            (6U)
#define UART_CR3_DMAR_Msk            (0x1UL << UART_CR3_DMAR_Pos)            /*!< 0x00000040 */
#define UART_CR3_DMAR                UART_CR3_DMAR_Msk                       /*!<DMA Enable Receiver         */
#define UART_CR3_DMAT_Pos            (7U)
#define UART_CR3_DMAT_Msk            (0x1UL << UART_CR3_DMAT_Pos)            /*!< 0x00000080 */
#define UART_CR3_DMAT                UART_CR3_DMAT_Msk                       /*!<DMA Enable Transmitter      */
#define UART_CR3_RTSE_Pos            (8U)
#define UART_CR3_RTSE_Msk            (0x1UL << UART_CR3_RTSE_Pos)            /*!< 0x00000100 */
#define UART_CR3_RTSE                UART_CR3_RTSE_Msk                       /*!<RTS Enable                  */
#define UART_CR3_CTSE_Pos            (9U)
#define UART_CR3_CTSE_Msk            (0x1UL << UART_CR3_CTSE_Pos)            /*!< 0x00000200 */
#define UART_CR3_CTSE                UART_CR3_CTSE_Msk                       /*!<CTS Enable                  */
#define UART_CR3_CTSIE_Pos           (10U)
#define UART_CR3_CTSIE_Msk           (0x1UL << UART_CR3_CTSIE_Pos)           /*!< 0x00000400 */
#define UART_CR3_CTSIE               UART_CR3_CTSIE_Msk                      /*!<CTS Interrupt Enable        */
//#define UART_CR3_ONEBIT_Pos          (11U)
//#define UART_CR3_ONEBIT_Msk          (0x1UL << UART_CR3_ONEBIT_Pos)          /*!< 0x00000800 */
//#define UART_CR3_ONEBIT              UART_CR3_ONEBIT_Msk                     /*!<UART One bit method enable */

/******************  Bit definition for UART_GTPR register  ******************/
#define UART_GTPR_PSC_Pos            (0U)
#define UART_GTPR_PSC_Msk            (0xFFUL << UART_GTPR_PSC_Pos)           /*!< 0x000000FF */
#define UART_GTPR_PSC                UART_GTPR_PSC_Msk                       /*!<PSC[7:0] bits (Prescaler value) */
#define UART_GTPR_PSC_0              (0x01UL << UART_GTPR_PSC_Pos)           /*!< 0x0001 */
#define UART_GTPR_PSC_1              (0x02UL << UART_GTPR_PSC_Pos)           /*!< 0x0002 */
#define UART_GTPR_PSC_2              (0x04UL << UART_GTPR_PSC_Pos)           /*!< 0x0004 */
#define UART_GTPR_PSC_3              (0x08UL << UART_GTPR_PSC_Pos)           /*!< 0x0008 */
#define UART_GTPR_PSC_4              (0x10UL << UART_GTPR_PSC_Pos)           /*!< 0x0010 */
#define UART_GTPR_PSC_5              (0x20UL << UART_GTPR_PSC_Pos)           /*!< 0x0020 */
#define UART_GTPR_PSC_6              (0x40UL << UART_GTPR_PSC_Pos)           /*!< 0x0040 */
#define UART_GTPR_PSC_7              (0x80UL << UART_GTPR_PSC_Pos)           /*!< 0x0080 */

#define UART_GTPR_GT_Pos             (8U)
#define UART_GTPR_GT_Msk             (0xFFUL << UART_GTPR_GT_Pos)            /*!< 0x0000FF00 */
#define UART_GTPR_GT                 UART_GTPR_GT_Msk                        /*!<Guard time value */
/******************************************************************************/
/*                                                                            */
/*                           Independent SPI                                  */
/*                                                                            */
/******************************************************************************/

#define IS_SPI_ALL_INSTANCE(INSTANCE) (((INSTANCE) == SPI0)  || \
                                       ((INSTANCE) == SPI1)  || \
                                       ((INSTANCE) == SPI2)  || \
                                       ((INSTANCE) == SPI3)  || \
                                       ((INSTANCE) == SPI4))

/******************************************************************************/
/*                                                                            */
/*                        Serial Peripheral Interface                         */
/*                                                                            */
/******************************************************************************/
/*******************  Bit definition for SPI_CR0 register  ********************/
#define SPI_CR0_DSS_Pos                (0U)
#define SPI_CR0_DSS_Msk                (0xFUL << SPI_CR0_DSS_Pos)              /*!< 0x00000030 */
#define SPI_CR0_DSS                    SPI_CR0_DSS_Msk                         /*!<DSS[3:0] bits (Data Frame Size)     */
#define SPI_CR0_DSS_0                  (0x1UL << SPI_CR0_DSS_Pos)              /*!< 0x00000001 */
#define SPI_CR0_DSS_1                  (0x2UL << SPI_CR0_DSS_Pos)              /*!< 0x00000002 */
#define SPI_CR0_DSS_2                  (0x4UL << SPI_CR0_DSS_Pos)              /*!< 0x00000004 */
#define SPI_CR0_DSS_3                  (0x8UL << SPI_CR0_DSS_Pos)              /*!< 0x00000008 */
#define SPI_CR0_FRF_Pos                (4U)
#define SPI_CR0_FRF_Msk                (0x3UL << SPI_CR0_FRF_Pos)              /*!< 0x00000030 */
#define SPI_CR0_FRF                    SPI_CR0_FRF_Msk                         /*!<FRF[1:0] bits (Frame Format)        */
#define SPI_CR0_FRF_0                  (0x1UL << SPI_CR0_FRF_Pos)              /*!< 0x00000010 */
#define SPI_CR0_FRF_1                  (0x2UL << SPI_CR0_FRF_Pos)              /*!< 0x00000020 */
#define SPI_CR0_SPO_Pos                (6U)
#define SPI_CR0_SPO_Msk                (0x1UL << SPI_CR0_SPO_Pos)              /*!< 0x00000040 */
#define SPI_CR0_SPO                    SPI_CR0_SPO_Msk                         /*!<SPICLKOUT Polarity                  */
#define SPI_CR0_SPH_Pos                (7U)
#define SPI_CR0_SPH_Msk                (0x1UL << SPI_CR0_SPH_Pos)              /*!< 0x00000080 */
#define SPI_CR0_SPH                    SPI_CR0_SPH_Msk                         /*!<SPICLKOUT Phase                     */
#define SPI_CR0_SCR_Pos                (8U)
#define SPI_CR0_SCR_Msk                (0xFFUL << SPI_CR0_SCR_Pos)             /*!< 0x0000FF00 */
/*******************  Bit definition for SPI_CR1 register  ********************/
#define SPI_CR1_LOOPBACK_Pos           (0U)
#define SPI_CR1_LOOPBACK_Msk           (0x1UL << SPI_CR1_LOOPBACK_Pos)         /*!< 0x00000001 */
#define SPI_CR1_LOOPBACK               SPI_CR1_LOOPBACK_Msk                    /*!<SPI Loop Back Mode                  */
#define SPI_CR1_SPE_Pos                (1U)
#define SPI_CR1_SPE_Msk                (0x1UL << SPI_CR1_SPE_Pos)              /*!< 0x00000002 */
#define SPI_CR1_SPE                    SPI_CR1_SPE_Msk                         /*!<SPI Enable                          */
#define SPI_CR1_SLAVE_Pos              (2U)
#define SPI_CR1_SLAVE_Msk              (0x1UL << SPI_CR1_SLAVE_Pos)            /*!< 0x00000004 */
#define SPI_CR1_SLAVE                  SPI_CR1_SLAVE_Msk                       /*!<SPI Slave Mode                      */
#define SPI_CR1_SLAVEMODE_TXDIS_Pos    (3U)
#define SPI_CR1_SLAVEMODE_TXDIS_Msk    (0x1UL << SPI_CR1_SLAVEMODE_TXDIS_Pos)  /*!< 0x00000008 */
#define SPI_CR1_SLAVEMODE_TXDIS        SPI_CR1_SLAVEMODE_TXDIS_Msk             /*!<SPI Slave Mode Ouput Disable        */

/********************  Bit definition for SPI_SR register  ********************/
#define SPI_SR_TXFE_Pos                (0U)
#define SPI_SR_TXFE_Msk                (0x1UL << SPI_SR_TXFE_Pos)              /*!< 0x00000001 */
#define SPI_SR_TXFE                    SPI_SR_TXFE_Msk                         /*!<Transmit FIFO Empty                 */
#define SPI_SR_TXNF_Pos                (1U)
#define SPI_SR_TXNF_Msk                (0x1UL << SPI_SR_TXNF_Pos)              /*!< 0x00000002 */
#define SPI_SR_TXNF                    SPI_SR_TXNF_Msk                         /*!<Transmit FIFO Not Full              */
#define SPI_SR_RXNE_Pos                (2U)
#define SPI_SR_RXNE_Msk                (0x1UL << SPI_SR_RXNE_Pos)              /*!< 0x00000004 */
#define SPI_SR_RXNE                    SPI_SR_RXNE_Msk                         /*!<Receive FIFO Not Empty              */
#define SPI_SR_RXFF_Pos                (3U)
#define SPI_SR_RXFF_Msk                (0x1UL << SPI_SR_RXFF_Pos)              /*!< 0x00000008 */
#define SPI_SR_RXFF                    SPI_SR_RXFF_Msk                         /*!<Receive FIFO Full                   */
#define SPI_SR_BSY_Pos                 (4U)
#define SPI_SR_BSY_Msk                 (0x1UL << SPI_SR_BSY_Pos)               /*!< 0x00000010 */
#define SPI_SR_BSY                     SPI_SR_BSY_Msk                          /*!<Busy flag                           */

/*******************  Bit definition for SPI_IMSC register  ******************/
#define SPI_IMSC_RORIM_Pos             (0U)
#define SPI_IMSC_RORIM_Msk             (0x1UL << SPI_IMSC_RORIM_Pos)           /*!< 0x00000001 */
#define SPI_IMSC_RORIM                 SPI_IMSC_RORIM_Msk                      /*!<Receive Overrun Interrutp register  */
#define SPI_IMSC_RTIM_Pos              (1U)
#define SPI_IMSC_RTIM_Msk              (0x1UL << SPI_IMSC_RTIM_Pos)            /*!< 0x00000002 */
#define SPI_IMSC_RTIM                  SPI_IMSC_RTIM_Msk                       /*!<Receive Timeout Interrutp register  */
#define SPI_IMSC_RXIM_Pos              (2U)
#define SPI_IMSC_RXIM_Msk              (0x1UL << SPI_IMSC_RXIM_Pos)            /*!< 0x00000004 */
#define SPI_IMSC_RXIM                  SPI_IMSC_RXIM_Msk                       /*!<Receive FIFO Interrutp register     */
#define SPI_IMSC_TXIM_Pos              (3U)
#define SPI_IMSC_TXIM_Msk              (0x1UL << SPI_IMSC_TXIM_Pos)            /*!< 0x00000008 */
#define SPI_IMSC_TXIM                  SPI_IMSC_TXIM_Msk                       /*!<Transmit FIFO Interrutp register    */

/*******************  Bit definition for SPI_RIS register  ******************/
#define SPI_RIS_RORRIS_Pos             (0U)
#define SPI_RIS_RORRIS_Msk             (0x1UL << SPI_RIS_RORRIS_Pos)           /*!< 0x00000001 */
#define SPI_RIS_RORRIS                 SPI_RIS_RORRIS_Msk                      /*!<Receive Overrun Interrutp flag      */
#define SPI_RIS_RTRIS_Pos              (1U)
#define SPI_RIS_RTRIS_Msk              (0x1UL << SPI_RIS_RTRIS_Pos)            /*!< 0x00000002 */
#define SPI_RIS_RTRIS                  SPI_RIS_RTRIS_Msk                       /*!<Receive Timeout Interrutp flag      */
#define SPI_RIS_RXRIS_Pos              (2U)
#define SPI_RIS_RXRIS_Msk              (0x1UL << SPI_RIS_RXRIS_Pos)            /*!< 0x00000004 */
#define SPI_RIS_RXRIS                  SPI_RIS_RXRIS_Msk                       /*!<Receive FIFO Interrutp flag         */
#define SPI_RIS_TXRIS_Pos              (3U)
#define SPI_RIS_TXRIS_Msk              (0x1UL << SPI_RIS_TXRIS_Pos)            /*!< 0x00000008 */
#define SPI_RIS_TXRIS                  SPI_RIS_TXRIS_Msk                       /*!<Transmit FIFO Interrutp flag        */

/*******************  Bit definition for SPI_MIS register  ******************/
#define SPI_MIS_RORMIS_Pos             (0U)
#define SPI_MIS_RORMIS_Msk             (0x1UL << SPI_MIS_RORMIS_Pos)           /*!< 0x00000001 */
#define SPI_MIS_RORMIS                 SPI_MIS_RORMIS_Msk                      /*!<Receive Overrun Interrutp flag      */
#define SPI_MIS_RTMIS_Pos              (1U)
#define SPI_MIS_RTMIS_Msk              (0x1UL << SPI_MIS_RTMIS_Pos)            /*!< 0x00000002 */
#define SPI_MIS_RTMIS                  SPI_MIS_RTMIS_Msk                       /*!<Receive Timeout Interrutp flag      */
#define SPI_MIS_RXMIS_Pos              (2U)
#define SPI_MIS_RXMIS_Msk              (0x1UL << SPI_MIS_RXMIS_Pos)            /*!< 0x00000004 */
#define SPI_MIS_RXMIS                  SPI_MIS_RXMIS_Msk                       /*!<Receive FIFO Interrutp flag         */
#define SPI_MIS_TXMIS_Pos              (3U)
#define SPI_MIS_TXMIS_Msk              (0x1UL << SPI_MIS_TXMIS_Pos)            /*!< 0x00000008 */
#define SPI_MIS_TXMIS                  SPI_MIS_TXMIS_Msk                       /*!<Transmit FIFO Interrutp flag        */

/*******************  Bit definition for SPI_ICR register  ******************/
#define SPI_ICR_RORICR_Pos             (0U)
#define SPI_ICR_RORICR_Msk             (0x1UL << SPI_ICR_RORICR_Pos)           /*!< 0x00000001 */
#define SPI_ICR_RORICR                 SPI_ICR_RORICR_Msk                      /*!<Receive Overrun Interrutp clear flag*/
#define SPI_ICR_RTICR_Pos              (1U)
#define SPI_ICR_RTICR_Msk              (0x1UL << SPI_ICR_RTICR_Pos)            /*!< 0x00000002 */
#define SPI_ICR_RTICR                  SPI_ICR_RTICR_Msk                       /*!<Receive Timeout Interrutp clear flag*/

/*******************  Bit definition for SPI_DMACR register  ******************/
#define SPI_DMACR_RXEDMACR_Pos         (0U)
#define SPI_DMACR_RXEDMACR_Msk         (0x1UL << SPI_DMACR_RXEDMACR_Pos)       /*!< 0x00000001 */
#define SPI_DMACR_RXEDMACR             SPI_DMACR_RXEDMACR_Msk                  /*!<Receive DMA Enable                  */
#define SPI_DMACR_TXEDMACR_Pos         (1U)
#define SPI_DMACR_TXEDMACR_Msk         (0x1UL << SPI_DMACR_TXEDMACR_Pos)       /*!< 0x00000002 */
#define SPI_DMACR_TXEDMACR             SPI_DMACR_TXEDMACR_Msk                  /*!<Transmit DMA Enable                 */

/******************************************************************************/
/*                                                                            */
/*                Integrated Interchip Sound                                  */
/*                                                                            */
/******************************************************************************/
/******************  Bit definition for IER register  ******************/
#define I2S_IER_IEN_Pos                (0)
#define I2S_IER_IEN_Msk                (0x1UL << I2S_IER_IEN_Pos)              /*!< 0x00000001 */
#define I2S_IER_IEN                    I2S_IER_IEN_Msk                         /*!< DW_apb_i2s enable. */
/******************  Bit definition for IRER register  ******************/
#define I2S_IRER_RXEN_Pos              (0)
#define I2S_IRER_RXEN_Msk              (0x1UL << I2S_IRER_RXEN_Pos)            /*!< 0x00000001 */
#define I2S_IRER_RXEN                  I2S_IRER_RXEN_Msk                       /*!< Receiver block enable. */
/******************  Bit definition for ITER register  ******************/
#define I2S_ITER_TXEN_Pos              (0)
#define I2S_ITER_TXEN_Msk              (0x1UL << I2S_ITER_TXEN_Pos)            /*!< 0x00000001 */
#define I2S_ITER_TXEN                  I2S_ITER_TXEN_Msk                       /*!< Transmitter block enable. */
/******************  Bit definition for CER register  ******************/
#define I2S_CER_CLKEN_Pos              (0)
#define I2S_CER_CLKEN_Msk              (0x1UL << I2S_CER_CLKEN_Pos)            /*!< 0x00000001 */
#define I2S_CER_CLKEN                  I2S_CER_CLKEN_Msk                       /*!< Clock generation enable/disable. */
/******************  Bit definition for CCR register  ******************/
#define I2S_CCR_SCLKG_Pos              (0)
#define I2S_CCR_SCLKG_Msk              (0x7UL << I2S_CCR_SCLKG_Pos)            /*!< 0x00000007 */
#define I2S_CCR_SCLKG                  I2S_CCR_SCLKG_Msk                       /*!< the gating of sclk. */
#define I2S_CCR_WSS_Pos                (3)
#define I2S_CCR_WSS_Msk                (0x3UL << I2S_CCR_WSS_Pos)              /*!< 0x00000018 */
#define I2S_CCR_WSS                    I2S_CCR_WSS_Msk                         /*!< sclk cycles.  */
/******************  Bit definition for RXFFR register  ******************/
#define I2S_RXFFR_RXFFR_Pos            (0)
#define I2S_RXFFR_RXFFR_Msk            (0x1UL << I2S_RXFFR_RXFFR_Pos)          /*!< 0x00000001 */
#define I2S_RXFFR_RXFFR                I2S_RXFFR_RXFFR_Msk                     /*!< Receiver FIFO Reset. */
/******************  Bit definition for TXFFR register  ******************/
#define I2S_TXFFR_TXFFR_Pos            (0)
#define I2S_TXFFR_TXFFR_Msk            (0x1UL << I2S_TXFFR_TXFFR_Pos)          /*!< 0x00000001 */
#define I2S_TXFFR_TXFFR                I2S_TXFFR_TXFFR_Msk                     /*!< Transmitter FIFO Reset. */
/******************  Bit definition for RERx register  ******************/
#define I2S_RER_RXCHEN_Pos             (0)
#define I2S_RER_RXCHEN_Msk             (0x1UL << I2S_RER_RXCHEN_Pos)           /*!< 0x00000001 */
#define I2S_RER_RXCHEN                 I2S_RER_RXCHEN_Msk                      /*!< Receive channel enable. */
/******************  Bit definition for TERx register  ******************/
#define I2S_TER_TXCHEN_Pos             (0)
#define I2S_TER_TXCHEN_Msk             (0x1UL << I2S_TER_TXCHEN_Pos)           /*!< 0x00000001 */
#define I2S_TER_TXCHEN                 I2S_TER_TXCHEN_Msk                      /*!< Transmitter channel enable. */
/******************  Bit definition for RCRx register  ******************/
#define I2S_RCR_WLEN_Pos               (0)
#define I2S_RCR_WLEN_Msk               (0x7UL << I2S_RCR_WLEN_Pos)             /*!< 0x00000007 */
#define I2S_RCR_WLEN                   I2S_RCR_WLEN_Msk                        /*!< Programmed data resolution. */
/******************  Bit definition for TCRx register  ******************/
#define I2S_TCR_WLEN_Pos               (0)
#define I2S_TCR_WLEN_Msk               (0x7UL << I2S_TCR_WLEN_Pos)             /*!< 0x00000007 */
#define I2S_TCR_WLEN                   I2S_TCR_WLEN_Msk                        /*!< Programmed data resolution. */
/******************  Bit definition for ISRx register  ******************/
#define I2S_ISR_RXDA_Pos               (0)
#define I2S_ISR_RXDA_Msk               (0x1UL << I2S_ISR_RXDA_Pos)             /*!< 0x00000001 */
#define I2S_ISR_RXDA                   I2S_ISR_RXDA_Msk                        /*!< Status of Receive Data Available interrupt. */
#define I2S_ISR_RXFO_Pos               (1)
#define I2S_ISR_RXFO_Msk               (0x1UL << I2S_ISR_RXFO_Pos)             /*!< 0x00000002 */
#define I2S_ISR_RXFO                   I2S_ISR_RXFO_Msk                        /*!< Status of Data Overrun interrupt for the RX channel. */
#define I2S_ISR_TXFE_Pos               (4)
#define I2S_ISR_TXFE_Msk               (0x1UL << I2S_ISR_TXFE_Pos)             /*!< 0x00000010 */
#define I2S_ISR_TXFE                   I2S_ISR_TXFE_Msk                        /*!< Status of Transmit Empty Trigger interrupt. */
#define I2S_ISR_TXFO_Pos               (5)
#define I2S_ISR_TXFO_Msk               (0x1UL << I2S_ISR_TXFO_Pos)             /*!< 0x00000010 */
#define I2S_ISR_TXFO                   I2S_ISR_TXFO_Msk                        /*!< Status of Data Overrun interrupt for the TX channel. */
/******************  Bit definition for IMRx register  ******************/
#define I2S_IMR_RXDAM_Pos              (0)
#define I2S_IMR_RXDAM_Msk              (0x1UL << I2S_IMR_RXDAM_Pos)            /*!< 0x00000001 */
#define I2S_IMR_RXDAM                  I2S_IMR_RXDAM_Msk                       /*!< Mask RX FIFO Data Available interrupt. */
#define I2S_IMR_RXFOM_Pos              (1)
#define I2S_IMR_RXFOM_Msk              (0x1UL << I2S_IMR_RXFOM_Pos)            /*!< 0x00000002 */
#define I2S_IMR_RXFOM                  I2S_IMR_RXFOM_Msk                       /*!< Mask RX FIFO Overrun interrupt. */
#define I2S_IMR_TXFEM_Pos              (4)
#define I2S_IMR_TXFEM_Msk              (0x1UL << I2S_IMR_TXFEM_Pos)            /*!< 0x00000010 */
#define I2S_IMR_TXFEM                  I2S_IMR_TXFEM_Msk                       /*!< Mask TX FIFO Empty interrupt. */
#define I2S_IMR_TXFOM_Pos              (5)
#define I2S_IMR_TXFOM_Msk              (0x1UL << I2S_IMR_TXFOM_Pos)            /*!< 0x00000010 */
#define I2S_IMR_TXFOM                  I2S_IMR_TXFOM_Msk                       /*!< Mask TX FIFO Overrun interrupt. */
/******************  Bit definition for RORx register  ******************/
#define I2S_ROR_RXCHO_Pos              (0)
#define I2S_ROR_RXCHO_Msk              (0x1UL << I2S_ROR_RXCHO_Pos)            /*!< 0x00000001 */
#define I2S_ROR_RXCHO                  I2S_ROR_RXCHO_Msk                       /*!< Read this bit to clear the RX FIFO Data Overrun interrupt. */
/******************  Bit definition for TORx register  ******************/
#define I2S_TOR_TXCHO_Pos              (0)
#define I2S_TOR_TXCHO_Msk              (0x1UL << I2S_TOR_TXCHO_Pos)            /*!< 0x00000001 */
#define I2S_TOR_TXCHO                  I2S_TOR_TXCHO_Msk                       /*!< Read this bit to clear the TX FIFO Data Overrun interrupt. */
/******************  Bit definition for RFCRx register  ******************/
#define I2S_RFCR_RXCHDT_Pos            (0)
#define I2S_RFCR_RXCHDT_Msk            (0xFUL << I2S_RFCR_RXCHDT_Pos)          /*!< 0x0000000F */
#define I2S_RFCR_RXCHDT                I2S_RFCR_RXCHDT_Msk                     /*!< Received Data Available interrupt trigger level. */
/******************  Bit definition for TFCRx register  ******************/
#define I2S_TFCR_TXCHET_Pos            (0)
#define I2S_TFCR_TXCHET_Msk            (0xFUL << I2S_TFCR_TXCHET_Pos)          /*!< 0x0000000F */
#define I2S_TFCR_TXCHET                I2S_TFCR_TXCHET_Msk                     /*!< Empty Threshold Reached Interrupt trigger level. */
/******************  Bit definition for RFFx register  ******************/
#define I2S_RFF_RXCHFR_Pos             (0)
#define I2S_RFF_RXCHFR_Msk             (0x1UL << I2S_RFF_RXCHFR_Pos)           /*!< 0x00000001 */
#define I2S_RFF_RXCHFR                 I2S_RFF_RXCHFR_Msk                      /*!< Receive Channel FIFO Reset. */
/******************  Bit definition for TFFx register  ******************/
#define I2S_TFF_TXCHFR_Pos             (0)
#define I2S_TFF_TXCHFR_Msk             (0x1UL << I2S_TFF_TXCHFR_Pos)           /*!< 0x00000001 */
#define I2S_TFF_TXCHFR                 I2S_TFF_TXCHFR_Msk                      /*!< Transmit Channel FIFO Reset. */
/******************  Bit definition for RRXDMA register  ******************/
#define I2S_RRXDMA_RRXDMA_Pos          (0)
#define I2S_RRXDMA_RRXDMA_Msk          (0x1UL << I2S_RRXDMA_RRXDMA_Pos)        /*!< 0x00000001 */
#define I2S_RRXDMA_RRXDMA              I2S_RRXDMA_RRXDMA_Msk                   /*!< Reset Receiver Block DMA Register. */
/******************  Bit definition for RTXDMA register  ******************/
#define I2S_RTXDMA_RTXDMA_Pos          (0)
#define I2S_RTXDMA_RTXDMA_Msk          (0x1UL << I2S_RTXDMA_RTXDMA_Pos)        /*!< 0x00000001 */
#define I2S_RTXDMA_RTXDMA              I2S_RTXDMA_RTXDMA_Msk                   /*!< Reset Transmitter Block DMA Register. */
/******************  Bit definition for I2S_COMP_PARAM_2 register  ******************/
#define I2S_COMP_PARAM_2_RX_WORDSIZE_0_Pos      (0)
#define I2S_COMP_PARAM_2_RX_WORDSIZE_0_Msk      (0x7UL << I2S_COMP_PARAM_2_RX_WORDSIZE_0_Pos)   /*!< 0x00000007 */
#define I2S_COMP_PARAM_2_RX_WORDSIZE_0          I2S_COMP_PARAM_2_RX_WORDSIZE_0_Msk              /*!< These bits specify the RX resolution for WORDSIZE_0. */
#define I2S_COMP_PARAM_2_RX_WORDSIZE_1_Pos      (3)
#define I2S_COMP_PARAM_2_RX_WORDSIZE_1_Msk      (0x7UL << I2S_COMP_PARAM_2_RX_WORDSIZE_1_Pos)   /*!< 0x00000038 */
#define I2S_COMP_PARAM_2_RX_WORDSIZE_1          I2S_COMP_PARAM_2_RX_WORDSIZE_1_Msk              /*!< These bits specify the RX resolution for WORDSIZE_1. */
#define I2S_COMP_PARAM_2_RX_WORDSIZE_2_Pos      (7)
#define I2S_COMP_PARAM_2_RX_WORDSIZE_2_Msk      (0x7UL << I2S_COMP_PARAM_2_RX_WORDSIZE_2_Pos)   /*!< 0x00000380 */
#define I2S_COMP_PARAM_2_RX_WORDSIZE_2          I2S_COMP_PARAM_2_RX_WORDSIZE_2_Msk              /*!< These bits specify the RX resolution for WORDSIZE_2. */
#define I2S_COMP_PARAM_2_RX_WORDSIZE_3_Pos      (10)
#define I2S_COMP_PARAM_2_RX_WORDSIZE_3_Msk      (0x7UL << I2S_COMP_PARAM_2_RX_WORDSIZE_3_Pos)   /*!< 0x00001C00 */
#define I2S_COMP_PARAM_2_RX_WORDSIZE_3          I2S_COMP_PARAM_2_RX_WORDSIZE_3_Msk              /*!< These bits specify the RX resolution for WORDSIZE_3. */
/******************  Bit definition for I2S_COMP_PARAM_1 register  ******************/
#define I2S_COMP_PARAM_1_APB_DATA_WIDTH_Pos     (0)
#define I2S_COMP_PARAM_1_APB_DATA_WIDTH_Msk     (0x3UL << I2S_COMP_PARAM_1_APB_DATA_WIDTH_Pos)      /*!< 0x00000003 */
#define I2S_COMP_PARAM_1_APB_DATA_WIDTH         I2S_COMP_PARAM_1_APB_DATA_WIDTH_Msk                 /*!< These bits specify the APB data width. */
#define I2S_COMP_PARAM_1_FIFO_DEPTH_GLOBAL_Pos  (2)
#define I2S_COMP_PARAM_1_FIFO_DEPTH_GLOBAL_Msk  (0x3UL << I2S_COMP_PARAM_1_FIFO_DEPTH_GLOBAL_Pos)   /*!< 0x0000000C */
#define I2S_COMP_PARAM_1_FIFO_DEPTH_GLOBAL      I2S_COMP_PARAM_1_FIFO_DEPTH_GLOBAL_Msk              /*!< These bits specify the FIFO depth for TX and RX channels. */
#define I2S_COMP_PARAM_1_MODE_EN_Pos            (4)
#define I2S_COMP_PARAM_1_MODE_EN_Msk            (0x1UL << I2S_COMP_PARAM_1_MODE_EN_Pos)             /*!< 0x00000010 */
#define I2S_COMP_PARAM_1_MODE_EN                I2S_COMP_PARAM_1_MODE_EN_Msk                        /*!< This bit specifies whether the master mode is enabled or not. */
#define I2S_COMP_PARAM_1_TRANSMITTER_BLOCK_Pos  (5)
#define I2S_COMP_PARAM_1_TRANSMITTER_BLOCK_Msk  (0x1UL << I2S_COMP_PARAM_1_TRANSMITTER_BLOCK_Pos)   /*!< 0x00000020 */
#define I2S_COMP_PARAM_1_TRANSMITTER_BLOCK      I2S_COMP_PARAM_1_TRANSMITTER_BLOCK_Msk              /*!< This bit specifies whether the transmitter block is enabled or not. */
#define I2S_COMP_PARAM_1_RECEIVER_BLOCK_Pos     (6)
#define I2S_COMP_PARAM_1_RECEIVER_BLOCK_Msk     (0x1UL << I2S_COMP_PARAM_1_RECEIVER_BLOCK_Pos)      /*!< 0x00000040 */
#define I2S_COMP_PARAM_1_RECEIVER_BLOCK         I2S_COMP_PARAM_1_RECEIVER_BLOCK_Msk                 /*!< This bit specifies whether the receiver block is enabled or not. */
#define I2S_COMP_PARAM_1_RX_CHANNELS_Pos        (7)
#define I2S_COMP_PARAM_1_RX_CHANNELS_Msk        (0x3UL << I2S_COMP_PARAM_1_RX_CHANNELS_Pos)         /*!< 0x00000180 */
#define I2S_COMP_PARAM_1_RX_CHANNELS            I2S_COMP_PARAM_1_RX_CHANNELS_Msk                    /*!< These bits specify the number of RX channels. */
#define I2S_COMP_PARAM_1_TX_CHANNELS_Pos        (9)
#define I2S_COMP_PARAM_1_TX_CHANNELS_Msk        (0x3UL << I2S_COMP_PARAM_1_TX_CHANNELS_Pos)         /*!< 0x00000600 */
#define I2S_COMP_PARAM_1_TX_CHANNELS            I2S_COMP_PARAM_1_TX_CHANNELS_Msk                    /*!< These bits specify the number of TX channels. */
#define I2S_COMP_PARAM_1_TX_WORDSIZE_0_Pos      (16)
#define I2S_COMP_PARAM_1_TX_WORDSIZE_0_Msk      (0x7UL << I2S_COMP_PARAM_1_TX_WORDSIZE_0_Pos)       /*!< 0x00070000 */
#define I2S_COMP_PARAM_1_TX_WORDSIZE_0          I2S_COMP_PARAM_1_TX_WORDSIZE_0_Msk                  /*!< These bits specify the TX resolution for WORDSIZE_0. */
#define I2S_COMP_PARAM_1_TX_WORDSIZE_1_Pos      (19)
#define I2S_COMP_PARAM_1_TX_WORDSIZE_1_Msk      (0x7UL << I2S_COMP_PARAM_1_TX_WORDSIZE_1_Pos)       /*!< 0x00380000 */
#define I2S_COMP_PARAM_1_TX_WORDSIZE_1          I2S_COMP_PARAM_1_TX_WORDSIZE_1_Msk                  /*!< These bits specify the TX resolution for WORDSIZE_1. */
#define I2S_COMP_PARAM_1_TX_WORDSIZE_2_Pos      (22)
#define I2S_COMP_PARAM_1_TX_WORDSIZE_2_Msk      (0x7UL << I2S_COMP_PARAM_1_TX_WORDSIZE_2_Pos)       /*!< 0x01C00000 */
#define I2S_COMP_PARAM_1_TX_WORDSIZE_2          I2S_COMP_PARAM_1_TX_WORDSIZE_2_Msk                  /*!< These bits specify the TX resolution for WORDSIZE_2. */
#define I2S_COMP_PARAM_1_TX_WORDSIZE_3_Pos      (25)
#define I2S_COMP_PARAM_1_TX_WORDSIZE_3_Msk      (0x7UL << I2S_COMP_PARAM_1_TX_WORDSIZE_3_Pos)       /*!< 0x07000000 */
#define I2S_COMP_PARAM_1_TX_WORDSIZE_3          I2S_COMP_PARAM_1_TX_WORDSIZE_3_Msk                  /*!< These bits specify the TX resolution for WORDSIZE_3. */
/******************  Bit definition for DMACR register  ******************/
#define I2S_DMACR_DMAEN_RXCH_0_Pos      (0)
#define I2S_DMACR_DMAEN_RXCH_0_Msk      (0x1UL << I2S_DMACR_DMAEN_RXCH_0_Pos)       /*!< 0x00000001 */
#define I2S_DMACR_DMAEN_RXCH_0          I2S_DMACR_DMAEN_RXCH_0_Msk                  /*!< DMA Enable for receive channel 0. */
#define I2S_DMACR_DMAEN_RXCH_1_Pos      (1)
#define I2S_DMACR_DMAEN_RXCH_1_Msk      (0x1UL << I2S_DMACR_DMAEN_RXCH_1_Pos)       /*!< 0x00000002 */
#define I2S_DMACR_DMAEN_RXCH_1          I2S_DMACR_DMAEN_RXCH_1_Msk                  /*!< DMA Enable for receive channel 1. */
#define I2S_DMACR_DMAEN_RXCH_2_Pos      (2)
#define I2S_DMACR_DMAEN_RXCH_2_Msk      (0x1UL << I2S_DMACR_DMAEN_RXCH_2_Pos)       /*!< 0x00000004 */
#define I2S_DMACR_DMAEN_RXCH_2          I2S_DMACR_DMAEN_RXCH_2_Msk                  /*!< DMA Enable for receive channel 2. */
#define I2S_DMACR_DMAEN_RXCH_3_Pos      (3)
#define I2S_DMACR_DMAEN_RXCH_3_Msk      (0x1UL << I2S_DMACR_DMAEN_RXCH_3_Pos)       /*!< 0x00000008 */
#define I2S_DMACR_DMAEN_RXCH_3          I2S_DMACR_DMAEN_RXCH_3_Msk                  /*!< DMA Enable for receive channel 3. */
#define I2S_DMACR_DMAEN_TXCH_0_Pos      (8)
#define I2S_DMACR_DMAEN_TXCH_0_Msk      (0x1UL << I2S_DMACR_DMAEN_TXCH_0_Pos)       /*!< 0x00000100 */
#define I2S_DMACR_DMAEN_TXCH_0          I2S_DMACR_DMAEN_TXCH_0_Msk                  /*!< DMA Enable for transmit channel 0. */
#define I2S_DMACR_DMAEN_TXCH_1_Pos      (9)
#define I2S_DMACR_DMAEN_TXCH_1_Msk      (0x1UL << I2S_DMACR_DMAEN_TXCH_1_Pos)       /*!< 0x00000200 */
#define I2S_DMACR_DMAEN_TXCH_1          I2S_DMACR_DMAEN_TXCH_1_Msk                  /*!< DMA Enable for transmit channel 1. */
#define I2S_DMACR_DMAEN_TXCH_2_Pos      (10)
#define I2S_DMACR_DMAEN_TXCH_2_Msk      (0x1UL << I2S_DMACR_DMAEN_TXCH_2_Pos)       /*!< 0x00000400 */
#define I2S_DMACR_DMAEN_TXCH_2          I2S_DMACR_DMAEN_TXCH_2_Msk                  /*!< DMA Enable for transmit channel 2. */
#define I2S_DMACR_DMAEN_TXCH_3_Pos      (11)
#define I2S_DMACR_DMAEN_TXCH_3_Msk      (0x1UL << I2S_DMACR_DMAEN_TXCH_3_Pos)       /*!< 0x00000800 */
#define I2S_DMACR_DMAEN_TXCH_3          I2S_DMACR_DMAEN_TXCH_3_Msk                  /*!< DMA Enable for transmit channel 3. */
#define I2S_DMACR_DMAEN_RXBLOCK_Pos     (16)
#define I2S_DMACR_DMAEN_RXBLOCK_Msk     (0x1UL << I2S_DMACR_DMAEN_RXBLOCK_Pos)      /*!< 0x00010000 */
#define I2S_DMACR_DMAEN_RXBLOCK         I2S_DMACR_DMAEN_RXBLOCK_Msk                 /*!< DMA Enable for receive block. */
#define I2S_DMACR_DMAEN_TXBLOCK_Pos     (17)
#define I2S_DMACR_DMAEN_TXBLOCK_Msk     (0x1UL << I2S_DMACR_DMAEN_TXBLOCK_Pos)      /*!< 0x00020000 */
#define I2S_DMACR_DMAEN_TXBLOCK         I2S_DMACR_DMAEN_TXBLOCK_Msk                 /*!< DMA Enable for transmit block. */

/******************************************************************************/
/*                                                                            */
/*                    Codec                                             */
/*                                                                            */
/******************************************************************************/
/******************  Bit definition for POWER register  ******************/
#define CODEC_POWER_SUSPEND_Pos        (0)
#define CODEC_POWER_SUSPEND_Msk        (0x1UL << CODEC_POWER_SUSPEND_Pos)      /*!< 0x00000001 */
#define CODEC_POWER_SUSPEND            CODEC_POWER_SUSPEND_Msk                 /*!< Power down control, CODEC draw minimal power when SUSPEND is high. */
#define CODEC_POWER_PD_BIAS_Pos        (1)
#define CODEC_POWER_PD_BIAS_Msk        (0x1UL << CODEC_POWER_PD_BIAS_Pos)      /*!< 0x00000002 */
#define CODEC_POWER_PD_BIAS            CODEC_POWER_PD_BIAS_Msk                 /*!< Power down current bias of CODEC. */
#define CODEC_POWER_PD_BUFFER_Pos      (2)
#define CODEC_POWER_PD_BUFFER_Msk      (0x1UL << CODEC_POWER_PD_BUFFER_Pos)    /*!< 0x00000004 */
#define CODEC_POWER_PD_BUFFER          CODEC_POWER_PD_BUFFER_Msk               /*!< Power down driver module of CODEC. */
#define CODEC_POWER_PD_ADC1_Pos        (8)
#define CODEC_POWER_PD_ADC1_Msk        (0x1UL << CODEC_POWER_PD_ADC1_Pos)      /*!< 0x00000100 */
#define CODEC_POWER_PD_ADC1            CODEC_POWER_PD_ADC1_Msk                 /*!< Power down ADC1 & MIC_PGA1. */
#define CODEC_POWER_PD_ADC2_Pos        (9)
#define CODEC_POWER_PD_ADC2_Msk        (0x1UL << CODEC_POWER_PD_ADC2_Pos)      /*!< 0x00000200 */
#define CODEC_POWER_PD_ADC2            CODEC_POWER_PD_ADC2_Msk                 /*!< Power down ADC2 & MIC_PGA2. */
#define CODEC_POWER_PD_ADC3_Pos        (10)
#define CODEC_POWER_PD_ADC3_Msk        (0x1UL << CODEC_POWER_PD_ADC3_Pos)      /*!< 0x00000400 */
#define CODEC_POWER_PD_ADC3            CODEC_POWER_PD_ADC3_Msk                 /*!< Power down ADC3 & MIC_PGA3. */
#define CODEC_POWER_PD_CHOP_Pos        (11)
#define CODEC_POWER_PD_CHOP_Msk        (0x1UL << CODEC_POWER_PD_CHOP_Pos)      /*!< 0x00000800 */
#define CODEC_POWER_PD_CHOP            CODEC_POWER_PD_CHOP_Msk                 /*!< Power down Chopper. */
#define CODEC_POWER_PM_ADC_Pos         (12)
#define CODEC_POWER_PM_ADC_Msk         (0x3UL << CODEC_POWER_PM_ADC_Pos)       /*!< 0x00003000 */
#define CODEC_POWER_PM_ADC             CODEC_POWER_PM_ADC_Msk                  /*!< Input pin for setting different dissipation power of ADC1/2/3 and MIC_PGA1/2/3.
                                                                               00-100% Power consumption, 01-125%, 10-150%, 11-175% */
#define CODEC_POWER_PD_DAC_Pos         (16)
#define CODEC_POWER_PD_DAC_Msk         (0x1UL << CODEC_POWER_PD_DAC_Pos)       /*!< 0x00010000 */
#define CODEC_POWER_PD_DAC             CODEC_POWER_PD_DAC_Msk                  /*!< Power down DAC &LINEOUT. */
#define CODEC_POWER_PM_DAC_Pos         (18)
#define CODEC_POWER_PM_DAC_Msk         (0x3UL << CODEC_POWER_PM_DAC_Pos)       /*!< 0x000C0000 */
#define CODEC_POWER_PM_DAC             CODEC_POWER_PM_DAC_Msk                  /*!< Input pin for setting different dissipation power of DAC filter and LINEOUT.
                                                                                    00-100% Power consumption, 01-125%, 10-150%, 11-175% */
/******************  Bit definition for ADC register  ******************/
#define CODEC_ADC_ADC_MUTE_EN_Pos      (0)
#define CODEC_ADC_ADC_MUTE_EN_Msk      (0x1UL << CODEC_ADC_ADC_MUTE_EN_Pos)           /*!< 0x00000001 */
#define CODEC_ADC_ADC_MUTE_EN          CODEC_ADC_ADC_MUTE_EN_Msk                      /*!< ADC mute enable. */
#define CODEC_ADC_ADC_MUTE_SEL_Pos     (2)
#define CODEC_ADC_ADC_MUTE_SEL_Msk     (0x3UL << CODEC_ADC_ADC_MUTE_SEL_Pos)          /*!< 0x0000000C */
#define CODEC_ADC_ADC_MUTE_SEL         CODEC_ADC_ADC_MUTE_SEL_Msk                     /*!< ADC mute data amplitude select, 00-ignore low 1 bits, 01-2 bits, 10-3 bits, 11-4 bits */
#define CODEC_ADC_CHOP_CLK_Pos         (4)
#define CODEC_ADC_CHOP_CLK_Msk         (0x3UL << CODEC_ADC_CHOP_CLK_Pos)              /*!< 0x00000030 */
#define CODEC_ADC_CHOP_CLK             CODEC_ADC_CHOP_CLK_Msk                         /*!< Chopper circuit clock select, 00-Fmclk/64, 01-Fmclk/32 (default), 10-Fmclk/16, 11-Fmclk/8 */
#define CODEC_ADC_HP_PREV_EN_Pos       (8)
#define CODEC_ADC_HP_PREV_EN_Msk       (0x3UL << CODEC_ADC_HP_PREV_EN_Pos)            /*!< 0x00000300 */
#define CODEC_ADC_HP_PREV_EN           CODEC_ADC_HP_PREV_EN_Msk                       /*!< ADC accelerates starting Enable */
#define CODEC_ADC_HP_TIME_SET_Pos      (10)
#define CODEC_ADC_HP_TIME_SET_Msk      (0x3UL << CODEC_ADC_HP_TIME_SET_Pos)           /*!< 0x00000C00 */
#define CODEC_ADC_HP_TIME_SET          CODEC_ADC_HP_TIME_SET_Msk                      /*!< ADC delay time selects, 00-85ms, 01-170ms, 10-340ms, 11-680ms */
#define CODEC_ADC_CIC_MUX_EN_Pos       (12)
#define CODEC_ADC_CIC_MUX_EN_Msk       (0x1UL << CODEC_ADC_CIC_MUX_EN_Pos)            /*!< 0x00001000 */
#define CODEC_ADC_CIC_MUX_EN           CODEC_ADC_CIC_MUX_EN_Msk                       /*!< ---------- */
#define CODEC_ADC_CIC_DOWN_MUX_Pos     (13)
#define CODEC_ADC_CIC_DOWN_MUX_Msk     (0x1UL << CODEC_ADC_CIC_DOWN_MUX_Pos)          /*!< 0x00002000 */
#define CODEC_ADC_CIC_DOWN_MUX         CODEC_ADC_CIC_DOWN_MUX_Msk                     /*!< ---------- */
#define CODEC_ADC_HPF_MUX_EN_Pos       (14)
#define CODEC_ADC_HPF_MUX_EN_Msk       (0x1UL << CODEC_ADC_HPF_MUX_EN_Pos)            /*!< 0x00004000 */
#define CODEC_ADC_HPF_MUX_EN           CODEC_ADC_HPF_MUX_EN_Msk                       /*!< Digital HPF bypass enable. */
#define CODEC_ADC_MICBIAS_EN_Pos       (15)
#define CODEC_ADC_MICBIAS_EN_Msk       (0x1UL << CODEC_ADC_MICBIAS_EN_Pos)            /*!< 0x00008000 */
#define CODEC_ADC_MICBIAS_EN           CODEC_ADC_MICBIAS_EN_Msk                       /*!< Internal MICBIAS enable. */
/******************  Bit definition for ADC_CHx register(x=1,2,3)  ******************/
#define CODEC_ADC_CHX_LINE1_EN_Pos          (0)
#define CODEC_ADC_CHX_LINE1_EN_Msk          (0x1UL << CODEC_ADC_CHX_LINE1_EN_Pos)          /*!< 0x00000001 */
#define CODEC_ADC_CHX_LINE1_EN              CODEC_ADC_CHX_LINE1_EN_Msk                     /*!< ADCx Line input1 enable. */
#define CODEC_ADC_CHX_LINE2_EN_Pos          (1)
#define CODEC_ADC_CHX_LINE2_EN_Msk          (0x1UL << CODEC_ADC_CHX_LINE2_EN_Pos)          /*!< 0x00000002 */
#define CODEC_ADC_CHX_LINE2_EN              CODEC_ADC_CHX_LINE2_EN_Msk                     /*!< ADCx Line input2 enable. */
#define CODEC_ADC_CHX_MIC_N_EN_Pos          (2)
#define CODEC_ADC_CHX_MIC_N_EN_Msk          (0x1UL << CODEC_ADC_CHX_MIC_N_EN_Pos)          /*!< 0x00000004 */
#define CODEC_ADC_CHX_MIC_N_EN              CODEC_ADC_CHX_MIC_N_EN_Msk                     /*!< ADCx Microphone negative input enable. */
#define CODEC_ADC_CHX_MIC_P_EN_Pos          (3)
#define CODEC_ADC_CHX_MIC_P_EN_Msk          (0x1UL << CODEC_ADC_CHX_MIC_P_EN_Pos)          /*!< 0x00000008 */
#define CODEC_ADC_CHX_MIC_P_EN              CODEC_ADC_CHX_MIC_P_EN_Msk                     /*!< ADCx Microphone positive input enable. */
#define CODEC_ADC_CHX_VMIDx_EN_Pos          (4)
#define CODEC_ADC_CHX_VMIDx_EN_Msk          (0x1UL << CODEC_ADC_CHX_VMIDx_EN_Pos)          /*!< 0x00000010 */
#define CODEC_ADC_CHX_VMIDx_EN              CODEC_ADC_CHX_VMIDx_EN_Msk                     /*!< VMID reference enable for PGAx. */
#define CODEC_ADC_CHX_MIC_PGAx_RIN_Pos      (6)
#define CODEC_ADC_CHX_MIC_PGAx_RIN_Msk      (0x3UL << CODEC_ADC_CHX_MIC_PGAx_RIN_Pos)      /*!< 0x000000C0 */
#define CODEC_ADC_CHX_MIC_PGAx_RIN          CODEC_ADC_CHX_MIC_PGAx_RIN_Msk                 /*!< Control of input impedance of MIC_PGAx, 00-7.5K, 01-15K, 10/11-30K(default) */
#define CODEC_ADC_CHX_VMIDx_RIN_Pos         (8)
#define CODEC_ADC_CHX_VMIDx_RIN_Msk         (0x3UL << CODEC_ADC_CHX_VMIDx_RIN_Pos)         /*!< 0x00000300 */
#define CODEC_ADC_CHX_VMIDx_RIN             CODEC_ADC_CHX_VMIDx_RIN_Msk                    /*!< Control of input impedance of VMID reference for MIC_PGAx, 00-7.5K, 01-15K, 10/11-30K(default) */
#define CODEC_ADC_CHX_MIC_PGAx_RF_Pos       (12)
#define CODEC_ADC_CHX_MIC_PGAx_RF_Msk       (0xFUL << CODEC_ADC_CHX_MIC_PGAx_RF_Pos)       /*!< 0x0000F000 */
#define CODEC_ADC_CHX_MIC_PGAx_RF           CODEC_ADC_CHX_MIC_PGAx_RF_Msk                  /*!< MIC_PGAx feedback impedance, 0000-7.5K, 0001-10.6K, 0010-15K, 0011-21.2K, 0100-30K(default),
                                                                                             0101-42.4K, 0110-60K, 0111-85K, 1000-120K, 1001-170K, 1010-230K, 1011-335K, 1100~1111-475K */
/******************  Bit definition for DAC register  ******************/
#define CODEC_DAC_DATA_MUTE_Pos             (0)
#define CODEC_DAC_DATA_MUTE_Msk             (0x1UL << CODEC_DAC_DATA_MUTE_Pos)             /*!< 0x00000001 */
#define CODEC_DAC_DATA_MUTE                 CODEC_DAC_DATA_MUTE_Msk                        /*!< Digital mute enable. 0-Normal output, 1-DWA output data zero. */
#define CODEC_DAC_DATA_CLEAR_Pos            (1)
#define CODEC_DAC_DATA_CLEAR_Msk            (0x1UL << CODEC_DAC_DATA_CLEAR_Pos)            /*!< 0x00000002 */
#define CODEC_DAC_DATA_CLEAR                CODEC_DAC_DATA_CLEAR_Msk                       /*!< Auto reset DAC when data overflow. */
#define CODEC_DAC_RAM_CLEAR_Pos             (2)
#define CODEC_DAC_RAM_CLEAR_Msk             (0x1UL << CODEC_DAC_RAM_CLEAR_Pos)             /*!< 0x00000004 */
#define CODEC_DAC_RAM_CLEAR                 CODEC_DAC_RAM_CLEAR_Msk                        /*!< Clear data in RAM. */
#define CODEC_DAC_LINE_MUTE_Pos             (3)
#define CODEC_DAC_LINE_MUTE_Msk             (0x1UL << CODEC_DAC_LINE_MUTE_Pos)             /*!< 0x00000008 */
#define CODEC_DAC_LINE_MUTE                 CODEC_DAC_LINE_MUTE_Msk                        /*!< LINEOUT mute control. */
#define CODEC_DAC_DWA_EN_Pos                (4)
#define CODEC_DAC_DWA_EN_Msk                (0x1UL << CODEC_DAC_DWA_EN_Pos)                /*!< 0x00000010 */
#define CODEC_DAC_DWA_EN                    CODEC_DAC_DWA_EN_Msk                           /*!< DWA coder enable. */
#define CODEC_DAC_SDM_FPS_Pos               (5)
#define CODEC_DAC_SDM_FPS_Msk               (0x1UL << CODEC_DAC_SDM_FPS_Pos)               /*!< 0x00000020 */
#define CODEC_DAC_SDM_FPS                   CODEC_DAC_SDM_FPS_Msk                          /*!< SDM feedback parameter select, 0-67, 1-65 */
#define CODEC_DAC_SDM_GAIN_Pos              (6)
#define CODEC_DAC_SDM_GAIN_Msk              (0x3UL << CODEC_DAC_SDM_GAIN_Pos)              /*!< 0x000000C0 */
#define CODEC_DAC_SDM_GAIN                  CODEC_DAC_SDM_GAIN_Msk                         /*!< DAC digital SDM gain set, 00-0.75, 01-1, 10-1.25, 11-1.5(default) */
#define CODEC_DAC_LINEOUT_GAIN_Pos          (8)
#define CODEC_DAC_LINEOUT_GAIN_Msk          (0x1FUL << CODEC_DAC_LINEOUT_GAIN_Pos)         /*!< 0x00001F00 */
#define CODEC_DAC_LINEOUT_GAIN              CODEC_DAC_LINEOUT_GAIN_Msk                     /*!< LINEOUT output volume control.
                                                                                             11111-> 0 dB, 11110-> -0.5 dB, ... */
/******************  Bit definition for IIS register  ******************/
#define CODEC_IIS_CHANNEL_SET_Pos           (0)
#define CODEC_IIS_CHANNEL_SET_Msk           (0x3UL << CODEC_IIS_CHANNEL_SET_Pos)           /*!< 0x00000003 */
#define CODEC_IIS_CHANNEL_SET               CODEC_IIS_CHANNEL_SET_Msk                      /*!< I2S data transfer set of CODEC. */
#define CODEC_IIS_ADC_MODE_Pos              (2)
#define CODEC_IIS_ADC_MODE_Msk              (0x1UL << CODEC_IIS_ADC_MODE_Pos)              /*!< 0x00000004 */
#define CODEC_IIS_ADC_MODE                  CODEC_IIS_ADC_MODE_Msk                         /*!< ADC mode select, 0: master 1:slave */
#define CODEC_IIS_DAC_MODE_Pos              (3)
#define CODEC_IIS_DAC_MODE_Msk              (0x1UL << CODEC_IIS_DAC_MODE_Pos)              /*!< 0x00000008 */
#define CODEC_IIS_DAC_MODE                  CODEC_IIS_DAC_MODE_Msk                         /*!< DAC mode select, 0: master 1:slave */

/******************************************************************************/
/*                                                                            */
/*                           Independent WATCHDOG                             */
/*                                                                            */
/******************************************************************************/
/*******************  Bit definition for IWDG_CR register  ********************/
#define IWDG_CR_RPL_Pos       (2U)
#define IWDG_CR_RPL_Msk       (0x7UL << IWDG_CR_RPL_Pos)                       /*!< 0x00000001 */
#define IWDG_CR_RPL           IWDG_CR_RPL_Msk                                  /*!<CR[2:4] (Watchdog reset pulse len)  */
#define IWDG_CR_RPL_2_PCLK    (0UL << IWDG_CR_RPL_Pos)
#define IWDG_CR_RPL_4_PCLK    (1UL << IWDG_CR_RPL_Pos)
#define IWDG_CR_RPL_8_PCLK    (2UL << IWDG_CR_RPL_Pos)
#define IWDG_CR_RPL_16_PCLK   (3UL << IWDG_CR_RPL_Pos)
#define IWDG_CR_RPL_32_PCLK   (4UL << IWDG_CR_RPL_Pos)
#define IWDG_CR_RPL_64_PCLK   (5UL << IWDG_CR_RPL_Pos)
#define IWDG_CR_RPL_128_PCLK  (6UL << IWDG_CR_RPL_Pos)
#define IWDG_CR_RPL_256_PCLK  (7UL << IWDG_CR_RPL_Pos)
#define IWDG_CR_RMOD_Pos      (1U)
#define IWDG_CR_RMOD_Msk      (0x1UL << IWDG_CR_RMOD_Pos)                      /*!< 0x00000002 */
#define IWDG_CR_RMOD          IWDG_CR_RMOD_Msk                                 /*!<CR[1] (Watchdog response mode)      */
#define IWDG_CR_EN_Pos        (0U)
#define IWDG_CR_EN_Msk        (0x1UL << IWDG_CR_EN_Pos)                        /*!< 0x00000001 */
#define IWDG_CR_EN            IWDG_CR_EN_Msk                                   /*!<CR[0] (Watchdog enable)             */

/*******************  Bit definition for IWDG_TORR register  *******************/
#define IWDG_TORR_TOP_INIT_Pos  (4U)
#define IWDG_TORR_TOP_INIT_Msk  (0xFUL << IWDG_TORR_TOP_INIT_Pos)              /*!< 0x000000F0 */
#define IWDG_TORR_TOP_INIT      IWDG_TORR_TOP_INIT_Msk                         /*!<Watchdog timeout period for init    */
#define IWDG_TORR_TOP_Pos       (0U)
#define IWDG_TORR_TOP_Msk       (0xFUL << IWDG_TORR_TOP_Pos)                   /*!< 0x0000000F */
#define IWDG_TORR_TOP           IWDG_TORR_TOP_Msk                              /*!<Watchdog timeout period             */

/*******************  Bit definition for IWDG_STAT register  *******************/
#define IWDG_STAT_STAT_Pos      (0U)
#define IWDG_STAT_STAT_Msk      (0x1UL << IWDG_STAT_STAT_Pos)                  /*!< 0x00000001 */
#define IWDG_STAT_STAT          IWDG_STAT_STAT_Msk                             /*!<Watchdog interrupt status           */

/****************************** IWDG Instances ********************************/
#define IS_IWDG_ALL_INSTANCE(INSTANCE)  (((INSTANCE) == IWDG_CPU0) || \
                                         ((INSTANCE) == IWDG_CPU1))

#define IS_IWDG_RMOD(__RMOD__)          ((__RMOD__) <= IWDG_CR_RMOD)

/**
  * @brief  Check IWDG reset pulse length value.
  * @param  __PULSE_LEN__  IWDG pulse length value
  * @retval None
  */
#define IS_IWDG_PULSE_LEN(__PULSE_LEN__)      (((__PULSE_LEN__) == IWDG_CR_RPL_2_PCLK)   || \
                                               ((__PULSE_LEN__) == IWDG_CR_RPL_4_PCLK)   || \
                                               ((__PULSE_LEN__) == IWDG_CR_RPL_8_PCLK)   || \
                                               ((__PULSE_LEN__) == IWDG_CR_RPL_16_PCLK)  || \
                                               ((__PULSE_LEN__) == IWDG_CR_RPL_32_PCLK)  || \
                                               ((__PULSE_LEN__) == IWDG_CR_RPL_64_PCLK)  || \
                                               ((__PULSE_LEN__) == IWDG_CR_RPL_128_PCLK) || \
                                               ((__PULSE_LEN__) == IWDG_CR_RPL_256_PCLK))

/**
  * @brief  Check IWDG timeout period value.
  * @param  __RELOAD__  IWDG timeout period value
  * @retval None
  */
#define IS_IWDG_COUNTER(__COUNTER__)           ((__COUNTER__) <= 0xFUL)

/******************************************************************************/
/*                                                                            */
/*                    Power Management Unit                                   */
/*                                                                            */
/******************************************************************************/
/******************  Bit definition for PWR_DELAY register  ******************/
#define PMU_PWR_DELAY_TIME_Pos              (0)
#define PMU_PWR_DELAY_TIME_Msk              (0xFFFFUL << PMU_PWR_DELAY_TIME_Pos)            /*!< 0x0000FFFF */
#define PMU_PWR_DELAY_TIME                  PMU_PWR_DELAY_TIME_Msk                          /*!< . */
/******************  Bit definition for WKUPMASK register  ******************/
#define PMU_WKUPMASK_WKUPIOMSK_Pos          (0)
#define PMU_WKUPMASK_WKUPIOMSK_Msk          (0x1UL << PMU_WKUPMASK_WKUPIOMSK_Pos)           /*!< 0x00000001 */
#define PMU_WKUPMASK_WKUPIOMSK              PMU_WKUPMASK_WKUPIOMSK_Msk                      /*!< . */
#define PMU_WKUPMASK_RTCMSK_Pos             (1)
#define PMU_WKUPMASK_RTCMSK_Msk             (0x1UL << PMU_WKUPMASK_RTCMSK_Pos)              /*!< 0x00000002 */
#define PMU_WKUPMASK_RTCMSK                 PMU_WKUPMASK_RTCMSK_Msk                         /*!< . */
/******************  Bit definition for RSTSTATUS register  ******************/
#define PMU_RSTSTATUS_GPIO_Pos              (0)
#define PMU_RSTSTATUS_GPIO_Msk              (0x1UL << PMU_RSTSTATUS_GPIO_Pos)               /*!< 0x00000001 */
#define PMU_RSTSTATUS_GPIO                  PMU_RSTSTATUS_GPIO_Msk                          /*!< . */
#define PMU_RSTSTATUS_RTC_Pos               (1)
#define PMU_RSTSTATUS_RTC_Msk               (0x1UL << PMU_RSTSTATUS_RTC_Pos)                /*!< 0x00000002 */
#define PMU_RSTSTATUS_RTC                   PMU_RSTSTATUS_RTC_Msk                           /*!< . */
#define PMU_RSTSTATUS_EXT_PWR_Pos           (2)
#define PMU_RSTSTATUS_EXT_PWR_Msk           (0x1UL << PMU_RSTSTATUS_EXT_PWR_Pos)            /*!< 0x00000004 */
#define PMU_RSTSTATUS_EXT_PWR               PMU_RSTSTATUS_EXT_PWR_Msk                       /*!< . */
#define PMU_RSTSTATUS_SOC_WDG_Pos           (3)
#define PMU_RSTSTATUS_SOC_WDG_Msk           (0x1UL << PMU_RSTSTATUS_SOC_WDG_Pos)            /*!< 0x00000008 */
#define PMU_RSTSTATUS_SOC_WDG               PMU_RSTSTATUS_SOC_WDG_Msk                       /*!< . */
#define PMU_RSTSTATUS_GPU_WDG_Pos           (4)
#define PMU_RSTSTATUS_GPU_WDG_Msk           (0x1UL << PMU_RSTSTATUS_GPU_WDG_Pos)            /*!< 0x00000010 */
#define PMU_RSTSTATUS_GPU_WDG               PMU_RSTSTATUS_GPU_WDG_Msk                       /*!< . */
#define PMU_RSTSTATUS_SOFT_RST_Pos          (6)
#define PMU_RSTSTATUS_SOFT_RST_Msk          (0x1UL << PMU_RSTSTATUS_SOFT_RST_Pos)           /*!< 0x00000040 */
#define PMU_RSTSTATUS_SOFT_RST              PMU_RSTSTATUS_SOFT_RST_Msk                      /*!< . */
/******************  Bit definition for ADJ_32K register  ******************/
#define PMU_ADJ_32K_Pos                     (0)
#define PMU_ADJ_32K_Msk                     (0x1UL << PMU_ADJ_32K_Pos)                      /*!< 0x00000001 */
#define PMU_ADJ_32K                         PMU_ADJ_32K_Msk                                 /*!< . */
/******************  Bit definition for POWER register  ******************/
#define PMU_POWER_OFF_Pos                   (0)
#define PMU_POWER_OFF_Msk                   (0x1UL << PMU_POWER_OFF_Pos)                    /*!< 0x00000001 */
#define PMU_POWER_OFF                       PMU_POWER_OFF_Msk                               /*!< . */
/******************  Bit definition for ADJ_OTHER register  ******************/
#define PMU_ADJ_OTHER_ADJ_BOD_Pos           (0)
#define PMU_ADJ_OTHER_ADJ_BOD_Msk           (0xFUL << PMU_ADJ_OTHER_ADJ_BOD_Pos)            /*!< 0x0000000F */
#define PMU_ADJ_OTHER_ADJ_BOD               PMU_ADJ_OTHER_ADJ_BOD_Msk                       /*!< . */
#define PMU_ADJ_OTHER_TRT_OSC_Pos           (4)
#define PMU_ADJ_OTHER_TRT_OSC_Msk           (0xFUL << PMU_ADJ_OTHER_TRT_OSC_Pos)            /*!< 0x000000F0 */
#define PMU_ADJ_OTHER_TRT_OSC               PMU_ADJ_OTHER_TRT_OSC_Msk                       /*!< . */
#define PMU_ADJ_OTHER_ADJ_TEMP_Pos          (8)
#define PMU_ADJ_OTHER_ADJ_TEMP_Msk          (0x7UL << PMU_ADJ_OTHER_ADJ_TEMP_Pos)           /*!< 0x00000700 */
#define PMU_ADJ_OTHER_ADJ_TEMP              PMU_ADJ_OTHER_ADJ_TEMP_Msk                      /*!< . */
#define PMU_ADJ_OTHER_PM_OSC_Pos            (12)
#define PMU_ADJ_OTHER_PM_OSC_Msk            (0x3UL << PMU_ADJ_OTHER_PM_OSC_Pos)             /*!< 0x00003000 */
#define PMU_ADJ_OTHER_PM_OSC                PMU_ADJ_OTHER_PM_OSC_Msk                        /*!< . */
/******************  Bit definition for ADJ_LDO register  ******************/
#define PMU_ADJ_LDO_Pos                     (0)
#define PMU_ADJ_LDO_Msk                     (0xFUL << PMU_ADJ_LDO_Pos)                      /*!< 0x0000000F */
#define PMU_ADJ_LDO                         PMU_ADJ_LDO_Msk                                 /*!< . */
/******************  Bit definition for PWR_SEL register  ******************/
#define PMU_PWR_SEL_Pos                     (0)
#define PMU_PWR_SEL_Msk                     (0x1UL << PMU_PWR_SEL_Pos)                      /*!< 0x00000001 */
#define PMU_PWR_SEL                         PMU_PWR_SEL_Msk                                 /*!< . */

/******************************************************************************/
/*                                                                            */
/*                Ethernet MAC Registers bits definitions                     */
/*                                                                            */
/******************************************************************************/
/* Bit definition for Ethernet MAC Control Register register */
#define ETH_MACCR_WD_Pos                              (23U)
#define ETH_MACCR_WD_Msk                              (0x1UL << ETH_MACCR_WD_Pos) /*!< 0x00800000 */
#define ETH_MACCR_WD                                  ETH_MACCR_WD_Msk         /* Watchdog disable */
#define ETH_MACCR_JD_Pos                              (22U)
#define ETH_MACCR_JD_Msk                              (0x1UL << ETH_MACCR_JD_Pos) /*!< 0x00400000 */
#define ETH_MACCR_JD                                  ETH_MACCR_JD_Msk         /* Jabber disable */
#define ETH_MACCR_IFG_Pos                             (17U)
#define ETH_MACCR_IFG_Msk                             (0x7UL << ETH_MACCR_IFG_Pos) /*!< 0x000E0000 */
#define ETH_MACCR_IFG                                 ETH_MACCR_IFG_Msk        /* Inter-frame gap */
#define ETH_MACCR_IFG_96Bit                           0x00000000U              /* Minimum IFG between frames during transmission is 96Bit */
#define ETH_MACCR_IFG_88Bit                           0x00020000U              /* Minimum IFG between frames during transmission is 88Bit */
#define ETH_MACCR_IFG_80Bit                           0x00040000U              /* Minimum IFG between frames during transmission is 80Bit */
#define ETH_MACCR_IFG_72Bit                           0x00060000U              /* Minimum IFG between frames during transmission is 72Bit */
#define ETH_MACCR_IFG_64Bit                           0x00080000U              /* Minimum IFG between frames during transmission is 64Bit */
#define ETH_MACCR_IFG_56Bit                           0x000A0000U              /* Minimum IFG between frames during transmission is 56Bit */
#define ETH_MACCR_IFG_48Bit                           0x000C0000U              /* Minimum IFG between frames during transmission is 48Bit */
#define ETH_MACCR_IFG_40Bit                           0x000E0000U              /* Minimum IFG between frames during transmission is 40Bit */
#define ETH_MACCR_CSD_Pos                             (16U)
#define ETH_MACCR_CSD_Msk                             (0x1UL << ETH_MACCR_CSD_Pos) /*!< 0x00010000 */
#define ETH_MACCR_CSD                                 ETH_MACCR_CSD_Msk        /* Carrier sense disable (during transmission) */
#define ETH_MACCR_FES_Pos                             (14U)
#define ETH_MACCR_FES_Msk                             (0x1UL << ETH_MACCR_FES_Pos) /*!< 0x00004000 */
#define ETH_MACCR_FES                                 ETH_MACCR_FES_Msk        /* Fast ethernet speed */
#define ETH_MACCR_ROD_Pos                             (13U)
#define ETH_MACCR_ROD_Msk                             (0x1UL << ETH_MACCR_ROD_Pos) /*!< 0x00002000 */
#define ETH_MACCR_ROD                                 ETH_MACCR_ROD_Msk        /* Receive own disable */
#define ETH_MACCR_LM_Pos                              (12U)
#define ETH_MACCR_LM_Msk                              (0x1UL << ETH_MACCR_LM_Pos) /*!< 0x00001000 */
#define ETH_MACCR_LM                                  ETH_MACCR_LM_Msk         /* loopback mode */
#define ETH_MACCR_DM_Pos                              (11U)
#define ETH_MACCR_DM_Msk                              (0x1UL << ETH_MACCR_DM_Pos) /*!< 0x00000800 */
#define ETH_MACCR_DM                                  ETH_MACCR_DM_Msk         /* Duplex mode */
#define ETH_MACCR_IPCO_Pos                            (10U)
#define ETH_MACCR_IPCO_Msk                            (0x1UL << ETH_MACCR_IPCO_Pos) /*!< 0x00000400 */
#define ETH_MACCR_IPCO                                ETH_MACCR_IPCO_Msk       /* IP Checksum offload */
#define ETH_MACCR_RD_Pos                              (9U)
#define ETH_MACCR_RD_Msk                              (0x1UL << ETH_MACCR_RD_Pos) /*!< 0x00000200 */
#define ETH_MACCR_RD                                  ETH_MACCR_RD_Msk         /* Retry disable */
#define ETH_MACCR_APCS_Pos                            (7U)
#define ETH_MACCR_APCS_Msk                            (0x1UL << ETH_MACCR_APCS_Pos) /*!< 0x00000080 */
#define ETH_MACCR_APCS                                ETH_MACCR_APCS_Msk       /* Automatic Pad/CRC stripping */
#define ETH_MACCR_BL_Pos                              (5U)
#define ETH_MACCR_BL_Msk                              (0x3UL << ETH_MACCR_BL_Pos) /*!< 0x00000060 */
#define ETH_MACCR_BL                                  ETH_MACCR_BL_Msk         /* Back-off limit: random integer number (r) of slot time delays before rescheduling
                                                       a transmission attempt during retries after a collision: 0 =< r <2^k */
#define ETH_MACCR_BL_10                               0x00000000U              /* k = min (n, 10) */
#define ETH_MACCR_BL_8                                0x00000020U              /* k = min (n, 8) */
#define ETH_MACCR_BL_4                                0x00000040U              /* k = min (n, 4) */
#define ETH_MACCR_BL_1                                0x00000060U              /* k = min (n, 1) */
#define ETH_MACCR_DC_Pos                              (4U)
#define ETH_MACCR_DC_Msk                              (0x1UL << ETH_MACCR_DC_Pos) /*!< 0x00000010 */
#define ETH_MACCR_DC                                  ETH_MACCR_DC_Msk         /* Defferal check */
#define ETH_MACCR_TE_Pos                              (3U)
#define ETH_MACCR_TE_Msk                              (0x1UL << ETH_MACCR_TE_Pos) /*!< 0x00000008 */
#define ETH_MACCR_TE                                  ETH_MACCR_TE_Msk         /* Transmitter enable */
#define ETH_MACCR_RE_Pos                              (2U)
#define ETH_MACCR_RE_Msk                              (0x1UL << ETH_MACCR_RE_Pos) /*!< 0x00000004 */
#define ETH_MACCR_RE                                  ETH_MACCR_RE_Msk         /* Receiver enable */

/* Bit definition for Ethernet MAC Frame Filter Register */
#define ETH_MACFFR_RA_Pos                             (31U)
#define ETH_MACFFR_RA_Msk                             (0x1UL << ETH_MACFFR_RA_Pos) /*!< 0x80000000 */
#define ETH_MACFFR_RA                                 ETH_MACFFR_RA_Msk        /* Receive all */
#define ETH_MACFFR_HPF_Pos                            (10U)
#define ETH_MACFFR_HPF_Msk                            (0x1UL << ETH_MACFFR_HPF_Pos) /*!< 0x00000400 */
#define ETH_MACFFR_HPF                                ETH_MACFFR_HPF_Msk       /* Hash or perfect filter */
#define ETH_MACFFR_SAF_Pos                            (9U)
#define ETH_MACFFR_SAF_Msk                            (0x1UL << ETH_MACFFR_SAF_Pos) /*!< 0x00000200 */
#define ETH_MACFFR_SAF                                ETH_MACFFR_SAF_Msk       /* Source address filter enable */
#define ETH_MACFFR_SAIF_Pos                           (8U)
#define ETH_MACFFR_SAIF_Msk                           (0x1UL << ETH_MACFFR_SAIF_Pos) /*!< 0x00000100 */
#define ETH_MACFFR_SAIF                               ETH_MACFFR_SAIF_Msk      /* SA inverse filtering */
#define ETH_MACFFR_PCF_Pos                            (6U)
#define ETH_MACFFR_PCF_Msk                            (0x3UL << ETH_MACFFR_PCF_Pos) /*!< 0x000000C0 */
#define ETH_MACFFR_PCF                                ETH_MACFFR_PCF_Msk       /* Pass control frames: 3 cases */
#define ETH_MACFFR_PCF_BlockAll_Pos                   (6U)
#define ETH_MACFFR_PCF_BlockAll_Msk                   (0x1UL << ETH_MACFFR_PCF_BlockAll_Pos) /*!< 0x00000040 */
#define ETH_MACFFR_PCF_BlockAll                       ETH_MACFFR_PCF_BlockAll_Msk /* MAC filters all control frames from reaching the application */
#define ETH_MACFFR_PCF_ForwardAll_Pos                 (7U)
#define ETH_MACFFR_PCF_ForwardAll_Msk                 (0x1UL << ETH_MACFFR_PCF_ForwardAll_Pos) /*!< 0x00000080 */
#define ETH_MACFFR_PCF_ForwardAll                     ETH_MACFFR_PCF_ForwardAll_Msk /* MAC forwards all control frames to application even if they fail the Address Filter */
#define ETH_MACFFR_PCF_ForwardPassedAddrFilter_Pos    (6U)
#define ETH_MACFFR_PCF_ForwardPassedAddrFilter_Msk    (0x3UL << ETH_MACFFR_PCF_ForwardPassedAddrFilter_Pos) /*!< 0x000000C0 */
#define ETH_MACFFR_PCF_ForwardPassedAddrFilter        ETH_MACFFR_PCF_ForwardPassedAddrFilter_Msk /* MAC forwards control frames that pass the Address Filter. */
#define ETH_MACFFR_BFD_Pos                            (5U)
#define ETH_MACFFR_BFD_Msk                            (0x1UL << ETH_MACFFR_BFD_Pos) /*!< 0x00000020 */
#define ETH_MACFFR_BFD                                ETH_MACFFR_BFD_Msk       /* Broadcast frame disable */
#define ETH_MACFFR_PAM_Pos                            (4U)
#define ETH_MACFFR_PAM_Msk                            (0x1UL << ETH_MACFFR_PAM_Pos) /*!< 0x00000010 */
#define ETH_MACFFR_PAM                                ETH_MACFFR_PAM_Msk       /* Pass all mutlicast */
#define ETH_MACFFR_DAIF_Pos                           (3U)
#define ETH_MACFFR_DAIF_Msk                           (0x1UL << ETH_MACFFR_DAIF_Pos) /*!< 0x00000008 */
#define ETH_MACFFR_DAIF                               ETH_MACFFR_DAIF_Msk      /* DA Inverse filtering */
#define ETH_MACFFR_HM_Pos                             (2U)
#define ETH_MACFFR_HM_Msk                             (0x1UL << ETH_MACFFR_HM_Pos) /*!< 0x00000004 */
#define ETH_MACFFR_HM                                 ETH_MACFFR_HM_Msk        /* Hash multicast */
#define ETH_MACFFR_HU_Pos                             (1U)
#define ETH_MACFFR_HU_Msk                             (0x1UL << ETH_MACFFR_HU_Pos) /*!< 0x00000002 */
#define ETH_MACFFR_HU                                 ETH_MACFFR_HU_Msk        /* Hash unicast */
#define ETH_MACFFR_PM_Pos                             (0U)
#define ETH_MACFFR_PM_Msk                             (0x1UL << ETH_MACFFR_PM_Pos) /*!< 0x00000001 */
#define ETH_MACFFR_PM                                 ETH_MACFFR_PM_Msk        /* Promiscuous mode */

/* Bit definition for Ethernet MAC Hash Table High Register */
#define ETH_MACHTHR_HTH_Pos                           (0U)
#define ETH_MACHTHR_HTH_Msk                           (0xFFFFFFFFUL << ETH_MACHTHR_HTH_Pos) /*!< 0xFFFFFFFF */
#define ETH_MACHTHR_HTH                               ETH_MACHTHR_HTH_Msk      /* Hash table high */

/* Bit definition for Ethernet MAC Hash Table Low Register */
#define ETH_MACHTLR_HTL_Pos                           (0U)
#define ETH_MACHTLR_HTL_Msk                           (0xFFFFFFFFUL << ETH_MACHTLR_HTL_Pos) /*!< 0xFFFFFFFF */
#define ETH_MACHTLR_HTL                               ETH_MACHTLR_HTL_Msk      /* Hash table low */

/* Bit definition for Ethernet MAC MII Address Register */
#define ETH_MACMIIAR_PA_Pos                           (11U)
#define ETH_MACMIIAR_PA_Msk                           (0x1FUL << ETH_MACMIIAR_PA_Pos) /*!< 0x0000F800 */
#define ETH_MACMIIAR_PA                               ETH_MACMIIAR_PA_Msk      /* Physical layer address */
#define ETH_MACMIIAR_MR_Pos                           (6U)
#define ETH_MACMIIAR_MR_Msk                           (0x1FUL << ETH_MACMIIAR_MR_Pos) /*!< 0x000007C0 */
#define ETH_MACMIIAR_MR                               ETH_MACMIIAR_MR_Msk      /* MII register in the selected PHY */
#define ETH_MACMIIAR_CR_Pos                           (2U)
#define ETH_MACMIIAR_CR_Msk                           (0x7UL << ETH_MACMIIAR_CR_Pos) /*!< 0x0000001C */
#define ETH_MACMIIAR_CR                               ETH_MACMIIAR_CR_Msk      /* CR clock range: 6 cases */
#define ETH_MACMIIAR_CR_Div42                         0x00000000U              /* HCLK:60-100 MHz; MDC clock= HCLK/42   */
#define ETH_MACMIIAR_CR_Div62_Pos                     (2U)
#define ETH_MACMIIAR_CR_Div62_Msk                     (0x1UL << ETH_MACMIIAR_CR_Div62_Pos) /*!< 0x00000004 */
#define ETH_MACMIIAR_CR_Div62                         ETH_MACMIIAR_CR_Div62_Msk /* HCLK:100-150 MHz; MDC clock= HCLK/62  */
#define ETH_MACMIIAR_CR_Div16_Pos                     (3U)
#define ETH_MACMIIAR_CR_Div16_Msk                     (0x1UL << ETH_MACMIIAR_CR_Div16_Pos) /*!< 0x00000008 */
#define ETH_MACMIIAR_CR_Div16                         ETH_MACMIIAR_CR_Div16_Msk /* HCLK:20-35 MHz; MDC clock= HCLK/16    */
#define ETH_MACMIIAR_CR_Div26_Pos                     (2U)
#define ETH_MACMIIAR_CR_Div26_Msk                     (0x3UL << ETH_MACMIIAR_CR_Div26_Pos) /*!< 0x0000000C */
#define ETH_MACMIIAR_CR_Div26                         ETH_MACMIIAR_CR_Div26_Msk /* HCLK:35-60 MHz; MDC clock= HCLK/26    */
#define ETH_MACMIIAR_CR_Div102_Pos                    (4U)
#define ETH_MACMIIAR_CR_Div102_Msk                    (0x1UL << ETH_MACMIIAR_CR_Div102_Pos) /*!< 0x00000010 */
#define ETH_MACMIIAR_CR_Div102                        ETH_MACMIIAR_CR_Div102_Msk /* HCLK:150-168 MHz; MDC clock= HCLK/102 */
#define ETH_MACMIIAR_MW_Pos                           (1U)
#define ETH_MACMIIAR_MW_Msk                           (0x1UL << ETH_MACMIIAR_MW_Pos) /*!< 0x00000002 */
#define ETH_MACMIIAR_MW                               ETH_MACMIIAR_MW_Msk      /* MII write */
#define ETH_MACMIIAR_MB_Pos                           (0U)
#define ETH_MACMIIAR_MB_Msk                           (0x1UL << ETH_MACMIIAR_MB_Pos) /*!< 0x00000001 */
#define ETH_MACMIIAR_MB                               ETH_MACMIIAR_MB_Msk      /* MII busy  */

/* Bit definition for Ethernet MAC MII Data Register */
#define ETH_MACMIIDR_MD_Pos                           (0U)
#define ETH_MACMIIDR_MD_Msk                           (0xFFFFUL << ETH_MACMIIDR_MD_Pos) /*!< 0x0000FFFF */
#define ETH_MACMIIDR_MD                               ETH_MACMIIDR_MD_Msk      /* MII data: read/write data from/to PHY */

/* Bit definition for Ethernet MAC Flow Control Register */
#define ETH_MACFCR_PT_Pos                             (16U)
#define ETH_MACFCR_PT_Msk                             (0xFFFFUL << ETH_MACFCR_PT_Pos) /*!< 0xFFFF0000 */
#define ETH_MACFCR_PT                                 ETH_MACFCR_PT_Msk        /* Pause time */
#define ETH_MACFCR_ZQPD_Pos                           (7U)
#define ETH_MACFCR_ZQPD_Msk                           (0x1UL << ETH_MACFCR_ZQPD_Pos) /*!< 0x00000080 */
#define ETH_MACFCR_ZQPD                               ETH_MACFCR_ZQPD_Msk      /* Zero-quanta pause disable */
#define ETH_MACFCR_PLT_Pos                            (4U)
#define ETH_MACFCR_PLT_Msk                            (0x3UL << ETH_MACFCR_PLT_Pos) /*!< 0x00000030 */
#define ETH_MACFCR_PLT                                ETH_MACFCR_PLT_Msk       /* Pause low threshold: 4 cases */
#define ETH_MACFCR_PLT_Minus4                         0x00000000U              /* Pause time minus 4 slot times   */
#define ETH_MACFCR_PLT_Minus28_Pos                    (4U)
#define ETH_MACFCR_PLT_Minus28_Msk                    (0x1UL << ETH_MACFCR_PLT_Minus28_Pos) /*!< 0x00000010 */
#define ETH_MACFCR_PLT_Minus28                        ETH_MACFCR_PLT_Minus28_Msk /* Pause time minus 28 slot times  */
#define ETH_MACFCR_PLT_Minus144_Pos                   (5U)
#define ETH_MACFCR_PLT_Minus144_Msk                   (0x1UL << ETH_MACFCR_PLT_Minus144_Pos) /*!< 0x00000020 */
#define ETH_MACFCR_PLT_Minus144                       ETH_MACFCR_PLT_Minus144_Msk /* Pause time minus 144 slot times */
#define ETH_MACFCR_PLT_Minus256_Pos                   (4U)
#define ETH_MACFCR_PLT_Minus256_Msk                   (0x3UL << ETH_MACFCR_PLT_Minus256_Pos) /*!< 0x00000030 */
#define ETH_MACFCR_PLT_Minus256                       ETH_MACFCR_PLT_Minus256_Msk /* Pause time minus 256 slot times */
#define ETH_MACFCR_UPFD_Pos                           (3U)
#define ETH_MACFCR_UPFD_Msk                           (0x1UL << ETH_MACFCR_UPFD_Pos) /*!< 0x00000008 */
#define ETH_MACFCR_UPFD                               ETH_MACFCR_UPFD_Msk      /* Unicast pause frame detect */
#define ETH_MACFCR_RFCE_Pos                           (2U)
#define ETH_MACFCR_RFCE_Msk                           (0x1UL << ETH_MACFCR_RFCE_Pos) /*!< 0x00000004 */
#define ETH_MACFCR_RFCE                               ETH_MACFCR_RFCE_Msk      /* Receive flow control enable */
#define ETH_MACFCR_TFCE_Pos                           (1U)
#define ETH_MACFCR_TFCE_Msk                           (0x1UL << ETH_MACFCR_TFCE_Pos) /*!< 0x00000002 */
#define ETH_MACFCR_TFCE                               ETH_MACFCR_TFCE_Msk      /* Transmit flow control enable */
#define ETH_MACFCR_FCBBPA_Pos                         (0U)
#define ETH_MACFCR_FCBBPA_Msk                         (0x1UL << ETH_MACFCR_FCBBPA_Pos) /*!< 0x00000001 */
#define ETH_MACFCR_FCBBPA                             ETH_MACFCR_FCBBPA_Msk    /* Flow control busy/backpressure activate */

/* Bit definition for Ethernet MAC VLAN Tag Register */
#define ETH_MACVLANTR_VLANTC_Pos                      (16U)
#define ETH_MACVLANTR_VLANTC_Msk                      (0x1UL << ETH_MACVLANTR_VLANTC_Pos) /*!< 0x00010000 */
#define ETH_MACVLANTR_VLANTC                          ETH_MACVLANTR_VLANTC_Msk /* 12-bit VLAN tag comparison */
#define ETH_MACVLANTR_VLANTI_Pos                      (0U)
#define ETH_MACVLANTR_VLANTI_Msk                      (0xFFFFUL << ETH_MACVLANTR_VLANTI_Pos) /*!< 0x0000FFFF */
#define ETH_MACVLANTR_VLANTI                          ETH_MACVLANTR_VLANTI_Msk /* VLAN tag identifier (for receive frames) */

/* Bit definition for Ethernet MAC Remote Wake-UpFrame Filter Register */
#define ETH_MACRWUFFR_D_Pos                           (0U)
#define ETH_MACRWUFFR_D_Msk                           (0xFFFFFFFFUL << ETH_MACRWUFFR_D_Pos) /*!< 0xFFFFFFFF */
#define ETH_MACRWUFFR_D                               ETH_MACRWUFFR_D_Msk      /* Wake-up frame filter register data */
/* Eight sequential Writes to this address (offset 0x28) will write all Wake-UpFrame Filter Registers.
   Eight sequential Reads from this address (offset 0x28) will read all Wake-UpFrame Filter Registers. */
/* Wake-UpFrame Filter Reg0 : Filter 0 Byte Mask
   Wake-UpFrame Filter Reg1 : Filter 1 Byte Mask
   Wake-UpFrame Filter Reg2 : Filter 2 Byte Mask
   Wake-UpFrame Filter Reg3 : Filter 3 Byte Mask
   Wake-UpFrame Filter Reg4 : RSVD - Filter3 Command - RSVD - Filter2 Command -
                              RSVD - Filter1 Command - RSVD - Filter0 Command
   Wake-UpFrame Filter Re5 : Filter3 Offset - Filter2 Offset - Filter1 Offset - Filter0 Offset
   Wake-UpFrame Filter Re6 : Filter1 CRC16 - Filter0 CRC16
   Wake-UpFrame Filter Re7 : Filter3 CRC16 - Filter2 CRC16 */

/* Bit definition for Ethernet MAC PMT Control and Status Register */
#define ETH_MACPMTCSR_WFFRPR_Pos                      (31U)
#define ETH_MACPMTCSR_WFFRPR_Msk                      (0x1UL << ETH_MACPMTCSR_WFFRPR_Pos) /*!< 0x80000000 */
#define ETH_MACPMTCSR_WFFRPR                          ETH_MACPMTCSR_WFFRPR_Msk /* Wake-Up Frame Filter Register Pointer Reset */
#define ETH_MACPMTCSR_GU_Pos                          (9U)
#define ETH_MACPMTCSR_GU_Msk                          (0x1UL << ETH_MACPMTCSR_GU_Pos) /*!< 0x00000200 */
#define ETH_MACPMTCSR_GU                              ETH_MACPMTCSR_GU_Msk     /* Global Unicast                              */
#define ETH_MACPMTCSR_WFR_Pos                         (6U)
#define ETH_MACPMTCSR_WFR_Msk                         (0x1UL << ETH_MACPMTCSR_WFR_Pos) /*!< 0x00000040 */
#define ETH_MACPMTCSR_WFR                             ETH_MACPMTCSR_WFR_Msk    /* Wake-Up Frame Received                      */
#define ETH_MACPMTCSR_MPR_Pos                         (5U)
#define ETH_MACPMTCSR_MPR_Msk                         (0x1UL << ETH_MACPMTCSR_MPR_Pos) /*!< 0x00000020 */
#define ETH_MACPMTCSR_MPR                             ETH_MACPMTCSR_MPR_Msk    /* Magic Packet Received                       */
#define ETH_MACPMTCSR_WFE_Pos                         (2U)
#define ETH_MACPMTCSR_WFE_Msk                         (0x1UL << ETH_MACPMTCSR_WFE_Pos) /*!< 0x00000004 */
#define ETH_MACPMTCSR_WFE                             ETH_MACPMTCSR_WFE_Msk    /* Wake-Up Frame Enable                        */
#define ETH_MACPMTCSR_MPE_Pos                         (1U)
#define ETH_MACPMTCSR_MPE_Msk                         (0x1UL << ETH_MACPMTCSR_MPE_Pos) /*!< 0x00000002 */
#define ETH_MACPMTCSR_MPE                             ETH_MACPMTCSR_MPE_Msk    /* Magic Packet Enable                         */
#define ETH_MACPMTCSR_PD_Pos                          (0U)
#define ETH_MACPMTCSR_PD_Msk                          (0x1UL << ETH_MACPMTCSR_PD_Pos) /*!< 0x00000001 */
#define ETH_MACPMTCSR_PD                              ETH_MACPMTCSR_PD_Msk     /* Power Down                                  */

/* Bit definition for Ethernet MAC debug Register */
#define ETH_MACDBGR_TFF_Pos                           (25U)
#define ETH_MACDBGR_TFF_Msk                           (0x1UL << ETH_MACDBGR_TFF_Pos) /*!< 0x02000000 */
#define ETH_MACDBGR_TFF                               ETH_MACDBGR_TFF_Msk      /* Tx FIFO full                                                            */
#define ETH_MACDBGR_TFNE_Pos                          (24U)
#define ETH_MACDBGR_TFNE_Msk                          (0x1UL << ETH_MACDBGR_TFNE_Pos) /*!< 0x01000000 */
#define ETH_MACDBGR_TFNE                              ETH_MACDBGR_TFNE_Msk     /* Tx FIFO not empty                                                       */
#define ETH_MACDBGR_TFWA_Pos                          (22U)
#define ETH_MACDBGR_TFWA_Msk                          (0x1UL << ETH_MACDBGR_TFWA_Pos) /*!< 0x00400000 */
#define ETH_MACDBGR_TFWA                              ETH_MACDBGR_TFWA_Msk     /* Tx FIFO write active                                                    */
#define ETH_MACDBGR_TFRS_Pos                          (20U)
#define ETH_MACDBGR_TFRS_Msk                          (0x3UL << ETH_MACDBGR_TFRS_Pos) /*!< 0x00300000 */
#define ETH_MACDBGR_TFRS                              ETH_MACDBGR_TFRS_Msk     /* Tx FIFO read status mask                                                */
#define ETH_MACDBGR_TFRS_WRITING_Pos                  (20U)
#define ETH_MACDBGR_TFRS_WRITING_Msk                  (0x3UL << ETH_MACDBGR_TFRS_WRITING_Pos) /*!< 0x00300000 */
#define ETH_MACDBGR_TFRS_WRITING                      ETH_MACDBGR_TFRS_WRITING_Msk /* Writing the received TxStatus or flushing the TxFIFO                    */
#define ETH_MACDBGR_TFRS_WAITING_Pos                  (21U)
#define ETH_MACDBGR_TFRS_WAITING_Msk                  (0x1UL << ETH_MACDBGR_TFRS_WAITING_Pos) /*!< 0x00200000 */
#define ETH_MACDBGR_TFRS_WAITING                      ETH_MACDBGR_TFRS_WAITING_Msk /* Waiting for TxStatus from MAC transmitter                               */
#define ETH_MACDBGR_TFRS_READ_Pos                     (20U)
#define ETH_MACDBGR_TFRS_READ_Msk                     (0x1UL << ETH_MACDBGR_TFRS_READ_Pos) /*!< 0x00100000 */
#define ETH_MACDBGR_TFRS_READ                         ETH_MACDBGR_TFRS_READ_Msk /* Read state (transferring data to the MAC transmitter)                   */
#define ETH_MACDBGR_TFRS_IDLE                         0x00000000U              /* Idle state                                                              */
#define ETH_MACDBGR_MTP_Pos                           (19U)
#define ETH_MACDBGR_MTP_Msk                           (0x1UL << ETH_MACDBGR_MTP_Pos) /*!< 0x00080000 */
#define ETH_MACDBGR_MTP                               ETH_MACDBGR_MTP_Msk      /* MAC transmitter in pause                                                */
#define ETH_MACDBGR_MTFCS_Pos                         (17U)
#define ETH_MACDBGR_MTFCS_Msk                         (0x3UL << ETH_MACDBGR_MTFCS_Pos) /*!< 0x00060000 */
#define ETH_MACDBGR_MTFCS                             ETH_MACDBGR_MTFCS_Msk    /* MAC transmit frame controller status mask                               */
#define ETH_MACDBGR_MTFCS_TRANSFERRING_Pos            (17U)
#define ETH_MACDBGR_MTFCS_TRANSFERRING_Msk            (0x3UL << ETH_MACDBGR_MTFCS_TRANSFERRING_Pos) /*!< 0x00060000 */
#define ETH_MACDBGR_MTFCS_TRANSFERRING                ETH_MACDBGR_MTFCS_TRANSFERRING_Msk /* Transferring input frame for transmission                               */
#define ETH_MACDBGR_MTFCS_GENERATINGPCF_Pos           (18U)
#define ETH_MACDBGR_MTFCS_GENERATINGPCF_Msk           (0x1UL << ETH_MACDBGR_MTFCS_GENERATINGPCF_Pos) /*!< 0x00040000 */
#define ETH_MACDBGR_MTFCS_GENERATINGPCF               ETH_MACDBGR_MTFCS_GENERATINGPCF_Msk /* Generating and transmitting a Pause control frame (in full duplex mode) */
#define ETH_MACDBGR_MTFCS_WAITING_Pos                 (17U)
#define ETH_MACDBGR_MTFCS_WAITING_Msk                 (0x1UL << ETH_MACDBGR_MTFCS_WAITING_Pos) /*!< 0x00020000 */
#define ETH_MACDBGR_MTFCS_WAITING                     ETH_MACDBGR_MTFCS_WAITING_Msk /* Waiting for Status of previous frame or IFG/backoff period to be over   */
#define ETH_MACDBGR_MTFCS_IDLE                        0x00000000U              /* Idle                                                                    */
#define ETH_MACDBGR_MMTEA_Pos                         (16U)
#define ETH_MACDBGR_MMTEA_Msk                         (0x1UL << ETH_MACDBGR_MMTEA_Pos) /*!< 0x00010000 */
#define ETH_MACDBGR_MMTEA                             ETH_MACDBGR_MMTEA_Msk    /* MAC MII transmit engine active                                          */
#define ETH_MACDBGR_RFFL_Pos                          (8U)
#define ETH_MACDBGR_RFFL_Msk                          (0x3UL << ETH_MACDBGR_RFFL_Pos) /*!< 0x00000300 */
#define ETH_MACDBGR_RFFL                              ETH_MACDBGR_RFFL_Msk     /* Rx FIFO fill level mask                                                 */
#define ETH_MACDBGR_RFFL_FULL_Pos                     (8U)
#define ETH_MACDBGR_RFFL_FULL_Msk                     (0x3UL << ETH_MACDBGR_RFFL_FULL_Pos) /*!< 0x00000300 */
#define ETH_MACDBGR_RFFL_FULL                         ETH_MACDBGR_RFFL_FULL_Msk /* RxFIFO full                                                             */
#define ETH_MACDBGR_RFFL_ABOVEFCT_Pos                 (9U)
#define ETH_MACDBGR_RFFL_ABOVEFCT_Msk                 (0x1UL << ETH_MACDBGR_RFFL_ABOVEFCT_Pos) /*!< 0x00000200 */
#define ETH_MACDBGR_RFFL_ABOVEFCT                     ETH_MACDBGR_RFFL_ABOVEFCT_Msk /* RxFIFO fill-level above flow-control activate threshold                 */
#define ETH_MACDBGR_RFFL_BELOWFCT_Pos                 (8U)
#define ETH_MACDBGR_RFFL_BELOWFCT_Msk                 (0x1UL << ETH_MACDBGR_RFFL_BELOWFCT_Pos) /*!< 0x00000100 */
#define ETH_MACDBGR_RFFL_BELOWFCT                     ETH_MACDBGR_RFFL_BELOWFCT_Msk /* RxFIFO fill-level below flow-control de-activate threshold              */
#define ETH_MACDBGR_RFFL_EMPTY                        0x00000000U              /* RxFIFO empty                                                            */
#define ETH_MACDBGR_RFRCS_Pos                         (5U)
#define ETH_MACDBGR_RFRCS_Msk                         (0x3UL << ETH_MACDBGR_RFRCS_Pos) /*!< 0x00000060 */
#define ETH_MACDBGR_RFRCS                             ETH_MACDBGR_RFRCS_Msk    /* Rx FIFO read controller status mask                                     */
#define ETH_MACDBGR_RFRCS_FLUSHING_Pos                (5U)
#define ETH_MACDBGR_RFRCS_FLUSHING_Msk                (0x3UL << ETH_MACDBGR_RFRCS_FLUSHING_Pos) /*!< 0x00000060 */
#define ETH_MACDBGR_RFRCS_FLUSHING                    ETH_MACDBGR_RFRCS_FLUSHING_Msk /* Flushing the frame data and status                                      */
#define ETH_MACDBGR_RFRCS_STATUSREADING_Pos           (6U)
#define ETH_MACDBGR_RFRCS_STATUSREADING_Msk           (0x1UL << ETH_MACDBGR_RFRCS_STATUSREADING_Pos) /*!< 0x00000040 */
#define ETH_MACDBGR_RFRCS_STATUSREADING               ETH_MACDBGR_RFRCS_STATUSREADING_Msk /* Reading frame status (or time-stamp)                                    */
#define ETH_MACDBGR_RFRCS_DATAREADING_Pos             (5U)
#define ETH_MACDBGR_RFRCS_DATAREADING_Msk             (0x1UL << ETH_MACDBGR_RFRCS_DATAREADING_Pos) /*!< 0x00000020 */
#define ETH_MACDBGR_RFRCS_DATAREADING                 ETH_MACDBGR_RFRCS_DATAREADING_Msk /* Reading frame data                                                      */
#define ETH_MACDBGR_RFRCS_IDLE                        0x00000000U              /* IDLE state                                                              */
#define ETH_MACDBGR_RFWRA_Pos                         (4U)
#define ETH_MACDBGR_RFWRA_Msk                         (0x1UL << ETH_MACDBGR_RFWRA_Pos) /*!< 0x00000010 */
#define ETH_MACDBGR_RFWRA                             ETH_MACDBGR_RFWRA_Msk    /* Rx FIFO write controller active                                         */
#define ETH_MACDBGR_MSFRWCS_Pos                       (1U)
#define ETH_MACDBGR_MSFRWCS_Msk                       (0x3UL << ETH_MACDBGR_MSFRWCS_Pos) /*!< 0x00000006 */
#define ETH_MACDBGR_MSFRWCS                           ETH_MACDBGR_MSFRWCS_Msk  /* MAC small FIFO read / write controllers status  mask                    */
#define ETH_MACDBGR_MSFRWCS_1                         (0x2UL << ETH_MACDBGR_MSFRWCS_Pos) /*!< 0x00000004 */
#define ETH_MACDBGR_MSFRWCS_0                         (0x1UL << ETH_MACDBGR_MSFRWCS_Pos) /*!< 0x00000002 */
#define ETH_MACDBGR_MMRPEA_Pos                        (0U)
#define ETH_MACDBGR_MMRPEA_Msk                        (0x1UL << ETH_MACDBGR_MMRPEA_Pos) /*!< 0x00000001 */
#define ETH_MACDBGR_MMRPEA                            ETH_MACDBGR_MMRPEA_Msk   /* MAC MII receive protocol engine active                                  */

/* Bit definition for Ethernet MAC Status Register */
#define ETH_MACSR_TSTS_Pos                            (9U)
#define ETH_MACSR_TSTS_Msk                            (0x1UL << ETH_MACSR_TSTS_Pos) /*!< 0x00000200 */
#define ETH_MACSR_TSTS                                ETH_MACSR_TSTS_Msk       /* Time stamp trigger status */
#define ETH_MACSR_MMCTS_Pos                           (6U)
#define ETH_MACSR_MMCTS_Msk                           (0x1UL << ETH_MACSR_MMCTS_Pos) /*!< 0x00000040 */
#define ETH_MACSR_MMCTS                               ETH_MACSR_MMCTS_Msk      /* MMC transmit status       */
#define ETH_MACSR_MMMCRS_Pos                          (5U)
#define ETH_MACSR_MMMCRS_Msk                          (0x1UL << ETH_MACSR_MMMCRS_Pos) /*!< 0x00000020 */
#define ETH_MACSR_MMMCRS                              ETH_MACSR_MMMCRS_Msk     /* MMC receive status        */
#define ETH_MACSR_MMCS_Pos                            (4U)
#define ETH_MACSR_MMCS_Msk                            (0x1UL << ETH_MACSR_MMCS_Pos) /*!< 0x00000010 */
#define ETH_MACSR_MMCS                                ETH_MACSR_MMCS_Msk       /* MMC status                */
#define ETH_MACSR_PMTS_Pos                            (3U)
#define ETH_MACSR_PMTS_Msk                            (0x1UL << ETH_MACSR_PMTS_Pos) /*!< 0x00000008 */
#define ETH_MACSR_PMTS                                ETH_MACSR_PMTS_Msk       /* PMT status                */

/* Bit definition for Ethernet MAC Interrupt Mask Register */
#define ETH_MACIMR_TSTIM_Pos                          (9U)
#define ETH_MACIMR_TSTIM_Msk                          (0x1UL << ETH_MACIMR_TSTIM_Pos) /*!< 0x00000200 */
#define ETH_MACIMR_TSTIM                              ETH_MACIMR_TSTIM_Msk     /* Time stamp trigger interrupt mask */
#define ETH_MACIMR_PMTIM_Pos                          (3U)
#define ETH_MACIMR_PMTIM_Msk                          (0x1UL << ETH_MACIMR_PMTIM_Pos) /*!< 0x00000008 */
#define ETH_MACIMR_PMTIM                              ETH_MACIMR_PMTIM_Msk     /* PMT interrupt mask                */

/* Bit definition for Ethernet MAC Address0 High Register */
#define ETH_MACA0HR_MACA0H_Pos                        (0U)
#define ETH_MACA0HR_MACA0H_Msk                        (0xFFFFUL << ETH_MACA0HR_MACA0H_Pos) /*!< 0x0000FFFF */
#define ETH_MACA0HR_MACA0H                            ETH_MACA0HR_MACA0H_Msk   /* MAC address0 high */

/* Bit definition for Ethernet MAC Address0 Low Register */
#define ETH_MACA0LR_MACA0L_Pos                        (0U)
#define ETH_MACA0LR_MACA0L_Msk                        (0xFFFFFFFFUL << ETH_MACA0LR_MACA0L_Pos) /*!< 0xFFFFFFFF */
#define ETH_MACA0LR_MACA0L                            ETH_MACA0LR_MACA0L_Msk   /* MAC address0 low */

/* Bit definition for Ethernet MAC Address1 High Register */
#define ETH_MACA1HR_AE_Pos                            (31U)
#define ETH_MACA1HR_AE_Msk                            (0x1UL << ETH_MACA1HR_AE_Pos) /*!< 0x80000000 */
#define ETH_MACA1HR_AE                                ETH_MACA1HR_AE_Msk       /* Address enable */
#define ETH_MACA1HR_SA_Pos                            (30U)
#define ETH_MACA1HR_SA_Msk                            (0x1UL << ETH_MACA1HR_SA_Pos) /*!< 0x40000000 */
#define ETH_MACA1HR_SA                                ETH_MACA1HR_SA_Msk       /* Source address */
#define ETH_MACA1HR_MBC_Pos                           (24U)
#define ETH_MACA1HR_MBC_Msk                           (0x3FUL << ETH_MACA1HR_MBC_Pos) /*!< 0x3F000000 */
#define ETH_MACA1HR_MBC                               ETH_MACA1HR_MBC_Msk      /* Mask byte control: bits to mask for comparison of the MAC Address bytes */
#define ETH_MACA1HR_MBC_HBits15_8                     0x20000000U              /* Mask MAC Address high reg bits [15:8] */
#define ETH_MACA1HR_MBC_HBits7_0                      0x10000000U              /* Mask MAC Address high reg bits [7:0]  */
#define ETH_MACA1HR_MBC_LBits31_24                    0x08000000U              /* Mask MAC Address low reg bits [31:24] */
#define ETH_MACA1HR_MBC_LBits23_16                    0x04000000U              /* Mask MAC Address low reg bits [23:16] */
#define ETH_MACA1HR_MBC_LBits15_8                     0x02000000U              /* Mask MAC Address low reg bits [15:8]  */
#define ETH_MACA1HR_MBC_LBits7_0                      0x01000000U              /* Mask MAC Address low reg bits [7:0]   */
#define ETH_MACA1HR_MACA1H_Pos                        (0U)
#define ETH_MACA1HR_MACA1H_Msk                        (0xFFFFUL << ETH_MACA1HR_MACA1H_Pos) /*!< 0x0000FFFF */
#define ETH_MACA1HR_MACA1H                            ETH_MACA1HR_MACA1H_Msk   /* MAC address1 high */

/* Bit definition for Ethernet MAC Address1 Low Register */
#define ETH_MACA1LR_MACA1L_Pos                        (0U)
#define ETH_MACA1LR_MACA1L_Msk                        (0xFFFFFFFFUL << ETH_MACA1LR_MACA1L_Pos) /*!< 0xFFFFFFFF */
#define ETH_MACA1LR_MACA1L                            ETH_MACA1LR_MACA1L_Msk   /* MAC address1 low */

/* Bit definition for Ethernet MAC Address2 High Register */
#define ETH_MACA2HR_AE_Pos                            (31U)
#define ETH_MACA2HR_AE_Msk                            (0x1UL << ETH_MACA2HR_AE_Pos) /*!< 0x80000000 */
#define ETH_MACA2HR_AE                                ETH_MACA2HR_AE_Msk       /* Address enable */
#define ETH_MACA2HR_SA_Pos                            (30U)
#define ETH_MACA2HR_SA_Msk                            (0x1UL << ETH_MACA2HR_SA_Pos) /*!< 0x40000000 */
#define ETH_MACA2HR_SA                                ETH_MACA2HR_SA_Msk       /* Source address */
#define ETH_MACA2HR_MBC_Pos                           (24U)
#define ETH_MACA2HR_MBC_Msk                           (0x3FUL << ETH_MACA2HR_MBC_Pos) /*!< 0x3F000000 */
#define ETH_MACA2HR_MBC                               ETH_MACA2HR_MBC_Msk      /* Mask byte control */
#define ETH_MACA2HR_MBC_HBits15_8                     0x20000000U              /* Mask MAC Address high reg bits [15:8] */
#define ETH_MACA2HR_MBC_HBits7_0                      0x10000000U              /* Mask MAC Address high reg bits [7:0]  */
#define ETH_MACA2HR_MBC_LBits31_24                    0x08000000U              /* Mask MAC Address low reg bits [31:24] */
#define ETH_MACA2HR_MBC_LBits23_16                    0x04000000U              /* Mask MAC Address low reg bits [23:16] */
#define ETH_MACA2HR_MBC_LBits15_8                     0x02000000U              /* Mask MAC Address low reg bits [15:8]  */
#define ETH_MACA2HR_MBC_LBits7_0                      0x01000000U              /* Mask MAC Address low reg bits [70]    */
#define ETH_MACA2HR_MACA2H_Pos                        (0U)
#define ETH_MACA2HR_MACA2H_Msk                        (0xFFFFUL << ETH_MACA2HR_MACA2H_Pos) /*!< 0x0000FFFF */
#define ETH_MACA2HR_MACA2H                            ETH_MACA2HR_MACA2H_Msk   /* MAC address1 high */

/* Bit definition for Ethernet MAC Address2 Low Register */
#define ETH_MACA2LR_MACA2L_Pos                        (0U)
#define ETH_MACA2LR_MACA2L_Msk                        (0xFFFFFFFFUL << ETH_MACA2LR_MACA2L_Pos) /*!< 0xFFFFFFFF */
#define ETH_MACA2LR_MACA2L                            ETH_MACA2LR_MACA2L_Msk   /* MAC address2 low */

/* Bit definition for Ethernet MAC Address3 High Register */
#define ETH_MACA3HR_AE_Pos                            (31U)
#define ETH_MACA3HR_AE_Msk                            (0x1UL << ETH_MACA3HR_AE_Pos) /*!< 0x80000000 */
#define ETH_MACA3HR_AE                                ETH_MACA3HR_AE_Msk       /* Address enable */
#define ETH_MACA3HR_SA_Pos                            (30U)
#define ETH_MACA3HR_SA_Msk                            (0x1UL << ETH_MACA3HR_SA_Pos) /*!< 0x40000000 */
#define ETH_MACA3HR_SA                                ETH_MACA3HR_SA_Msk       /* Source address */
#define ETH_MACA3HR_MBC_Pos                           (24U)
#define ETH_MACA3HR_MBC_Msk                           (0x3FUL << ETH_MACA3HR_MBC_Pos) /*!< 0x3F000000 */
#define ETH_MACA3HR_MBC                               ETH_MACA3HR_MBC_Msk      /* Mask byte control */
#define ETH_MACA3HR_MBC_HBits15_8                     0x20000000U              /* Mask MAC Address high reg bits [15:8] */
#define ETH_MACA3HR_MBC_HBits7_0                      0x10000000U              /* Mask MAC Address high reg bits [7:0]  */
#define ETH_MACA3HR_MBC_LBits31_24                    0x08000000U              /* Mask MAC Address low reg bits [31:24] */
#define ETH_MACA3HR_MBC_LBits23_16                    0x04000000U              /* Mask MAC Address low reg bits [23:16] */
#define ETH_MACA3HR_MBC_LBits15_8                     0x02000000U              /* Mask MAC Address low reg bits [15:8]  */
#define ETH_MACA3HR_MBC_LBits7_0                      0x01000000U              /* Mask MAC Address low reg bits [70]    */
#define ETH_MACA3HR_MACA3H_Pos                        (0U)
#define ETH_MACA3HR_MACA3H_Msk                        (0xFFFFUL << ETH_MACA3HR_MACA3H_Pos) /*!< 0x0000FFFF */
#define ETH_MACA3HR_MACA3H                            ETH_MACA3HR_MACA3H_Msk   /* MAC address3 high */

/* Bit definition for Ethernet MAC Address3 Low Register */
#define ETH_MACA3LR_MACA3L_Pos                        (0U)
#define ETH_MACA3LR_MACA3L_Msk                        (0xFFFFFFFFUL << ETH_MACA3LR_MACA3L_Pos) /*!< 0xFFFFFFFF */
#define ETH_MACA3LR_MACA3L                            ETH_MACA3LR_MACA3L_Msk   /* MAC address3 low */

/******************************************************************************/
/*                Ethernet MMC Registers bits definition                      */
/******************************************************************************/

/* Bit definition for Ethernet MMC Contol Register */
#define ETH_MMCCR_MCFHP_Pos                           (5U)
#define ETH_MMCCR_MCFHP_Msk                           (0x1UL << ETH_MMCCR_MCFHP_Pos) /*!< 0x00000020 */
#define ETH_MMCCR_MCFHP                               ETH_MMCCR_MCFHP_Msk      /* MMC counter Full-Half preset */
#define ETH_MMCCR_MCP_Pos                             (4U)
#define ETH_MMCCR_MCP_Msk                             (0x1UL << ETH_MMCCR_MCP_Pos) /*!< 0x00000010 */
#define ETH_MMCCR_MCP                                 ETH_MMCCR_MCP_Msk        /* MMC counter preset           */
#define ETH_MMCCR_MCF_Pos                             (3U)
#define ETH_MMCCR_MCF_Msk                             (0x1UL << ETH_MMCCR_MCF_Pos) /*!< 0x00000008 */
#define ETH_MMCCR_MCF                                 ETH_MMCCR_MCF_Msk        /* MMC Counter Freeze           */
#define ETH_MMCCR_ROR_Pos                             (2U)
#define ETH_MMCCR_ROR_Msk                             (0x1UL << ETH_MMCCR_ROR_Pos) /*!< 0x00000004 */
#define ETH_MMCCR_ROR                                 ETH_MMCCR_ROR_Msk        /* Reset on Read                */
#define ETH_MMCCR_CSR_Pos                             (1U)
#define ETH_MMCCR_CSR_Msk                             (0x1UL << ETH_MMCCR_CSR_Pos) /*!< 0x00000002 */
#define ETH_MMCCR_CSR                                 ETH_MMCCR_CSR_Msk        /* Counter Stop Rollover        */
#define ETH_MMCCR_CR_Pos                              (0U)
#define ETH_MMCCR_CR_Msk                              (0x1UL << ETH_MMCCR_CR_Pos) /*!< 0x00000001 */
#define ETH_MMCCR_CR                                  ETH_MMCCR_CR_Msk         /* Counters Reset               */

/* Bit definition for Ethernet MMC Receive Interrupt Register */
#define ETH_MMCRIR_RGUFS_Pos                          (17U)
#define ETH_MMCRIR_RGUFS_Msk                          (0x1UL << ETH_MMCRIR_RGUFS_Pos) /*!< 0x00020000 */
#define ETH_MMCRIR_RGUFS                              ETH_MMCRIR_RGUFS_Msk     /* Set when Rx good unicast frames counter reaches half the maximum value */
#define ETH_MMCRIR_RFAES_Pos                          (6U)
#define ETH_MMCRIR_RFAES_Msk                          (0x1UL << ETH_MMCRIR_RFAES_Pos) /*!< 0x00000040 */
#define ETH_MMCRIR_RFAES                              ETH_MMCRIR_RFAES_Msk     /* Set when Rx alignment error counter reaches half the maximum value */
#define ETH_MMCRIR_RFCES_Pos                          (5U)
#define ETH_MMCRIR_RFCES_Msk                          (0x1UL << ETH_MMCRIR_RFCES_Pos) /*!< 0x00000020 */
#define ETH_MMCRIR_RFCES                              ETH_MMCRIR_RFCES_Msk     /* Set when Rx crc error counter reaches half the maximum value */

/* Bit definition for Ethernet MMC Transmit Interrupt Register */
#define ETH_MMCTIR_TGFS_Pos                           (21U)
#define ETH_MMCTIR_TGFS_Msk                           (0x1UL << ETH_MMCTIR_TGFS_Pos) /*!< 0x00200000 */
#define ETH_MMCTIR_TGFS                               ETH_MMCTIR_TGFS_Msk      /* Set when Tx good frame count counter reaches half the maximum value */
#define ETH_MMCTIR_TGFMSCS_Pos                        (15U)
#define ETH_MMCTIR_TGFMSCS_Msk                        (0x1UL << ETH_MMCTIR_TGFMSCS_Pos) /*!< 0x00008000 */
#define ETH_MMCTIR_TGFMSCS                            ETH_MMCTIR_TGFMSCS_Msk   /* Set when Tx good multi col counter reaches half the maximum value */
#define ETH_MMCTIR_TGFSCS_Pos                         (14U)
#define ETH_MMCTIR_TGFSCS_Msk                         (0x1UL << ETH_MMCTIR_TGFSCS_Pos) /*!< 0x00004000 */
#define ETH_MMCTIR_TGFSCS                             ETH_MMCTIR_TGFSCS_Msk    /* Set when Tx good single col counter reaches half the maximum value */

/* Bit definition for Ethernet MMC Receive Interrupt Mask Register */
#define ETH_MMCRIMR_RGUFM_Pos                         (17U)
#define ETH_MMCRIMR_RGUFM_Msk                         (0x1UL << ETH_MMCRIMR_RGUFM_Pos) /*!< 0x00020000 */
#define ETH_MMCRIMR_RGUFM                             ETH_MMCRIMR_RGUFM_Msk    /* Mask the interrupt when Rx good unicast frames counter reaches half the maximum value */
#define ETH_MMCRIMR_RFAEM_Pos                         (6U)
#define ETH_MMCRIMR_RFAEM_Msk                         (0x1UL << ETH_MMCRIMR_RFAEM_Pos) /*!< 0x00000040 */
#define ETH_MMCRIMR_RFAEM                             ETH_MMCRIMR_RFAEM_Msk    /* Mask the interrupt when when Rx alignment error counter reaches half the maximum value */
#define ETH_MMCRIMR_RFCEM_Pos                         (5U)
#define ETH_MMCRIMR_RFCEM_Msk                         (0x1UL << ETH_MMCRIMR_RFCEM_Pos) /*!< 0x00000020 */
#define ETH_MMCRIMR_RFCEM                             ETH_MMCRIMR_RFCEM_Msk    /* Mask the interrupt when Rx crc error counter reaches half the maximum value */

/* Bit definition for Ethernet MMC Transmit Interrupt Mask Register */
#define ETH_MMCTIMR_TGFM_Pos                          (21U)
#define ETH_MMCTIMR_TGFM_Msk                          (0x1UL << ETH_MMCTIMR_TGFM_Pos) /*!< 0x00200000 */
#define ETH_MMCTIMR_TGFM                              ETH_MMCTIMR_TGFM_Msk     /* Mask the interrupt when Tx good frame count counter reaches half the maximum value */
#define ETH_MMCTIMR_TGFMSCM_Pos                       (15U)
#define ETH_MMCTIMR_TGFMSCM_Msk                       (0x1UL << ETH_MMCTIMR_TGFMSCM_Pos) /*!< 0x00008000 */
#define ETH_MMCTIMR_TGFMSCM                           ETH_MMCTIMR_TGFMSCM_Msk  /* Mask the interrupt when Tx good multi col counter reaches half the maximum value */
#define ETH_MMCTIMR_TGFSCM_Pos                        (14U)
#define ETH_MMCTIMR_TGFSCM_Msk                        (0x1UL << ETH_MMCTIMR_TGFSCM_Pos) /*!< 0x00004000 */
#define ETH_MMCTIMR_TGFSCM                            ETH_MMCTIMR_TGFSCM_Msk   /* Mask the interrupt when Tx good single col counter reaches half the maximum value */

/* Bit definition for Ethernet MMC Transmitted Good Frames after Single Collision Counter Register */
#define ETH_MMCTGFSCCR_TGFSCC_Pos                     (0U)
#define ETH_MMCTGFSCCR_TGFSCC_Msk                     (0xFFFFFFFFUL << ETH_MMCTGFSCCR_TGFSCC_Pos) /*!< 0xFFFFFFFF */
#define ETH_MMCTGFSCCR_TGFSCC                         ETH_MMCTGFSCCR_TGFSCC_Msk /* Number of successfully transmitted frames after a single collision in Half-duplex mode. */

/* Bit definition for Ethernet MMC Transmitted Good Frames after More than a Single Collision Counter Register */
#define ETH_MMCTGFMSCCR_TGFMSCC_Pos                   (0U)
#define ETH_MMCTGFMSCCR_TGFMSCC_Msk                   (0xFFFFFFFFUL << ETH_MMCTGFMSCCR_TGFMSCC_Pos) /*!< 0xFFFFFFFF */
#define ETH_MMCTGFMSCCR_TGFMSCC                       ETH_MMCTGFMSCCR_TGFMSCC_Msk /* Number of successfully transmitted frames after more than a single collision in Half-duplex mode. */

/* Bit definition for Ethernet MMC Transmitted Good Frames Counter Register */
#define ETH_MMCTGFCR_TGFC_Pos                         (0U)
#define ETH_MMCTGFCR_TGFC_Msk                         (0xFFFFFFFFUL << ETH_MMCTGFCR_TGFC_Pos) /*!< 0xFFFFFFFF */
#define ETH_MMCTGFCR_TGFC                             ETH_MMCTGFCR_TGFC_Msk    /* Number of good frames transmitted. */

/* Bit definition for Ethernet MMC Received Frames with CRC Error Counter Register */
#define ETH_MMCRFCECR_RFCEC_Pos                       (0U)
#define ETH_MMCRFCECR_RFCEC_Msk                       (0xFFFFFFFFUL << ETH_MMCRFCECR_RFCEC_Pos) /*!< 0xFFFFFFFF */
#define ETH_MMCRFCECR_RFCEC                           ETH_MMCRFCECR_RFCEC_Msk  /* Number of frames received with CRC error. */

/* Bit definition for Ethernet MMC Received Frames with Alignement Error Counter Register */
#define ETH_MMCRFAECR_RFAEC_Pos                       (0U)
#define ETH_MMCRFAECR_RFAEC_Msk                       (0xFFFFFFFFUL << ETH_MMCRFAECR_RFAEC_Pos) /*!< 0xFFFFFFFF */
#define ETH_MMCRFAECR_RFAEC                           ETH_MMCRFAECR_RFAEC_Msk  /* Number of frames received with alignment (dribble) error */

/* Bit definition for Ethernet MMC Received Good Unicast Frames Counter Register */
#define ETH_MMCRGUFCR_RGUFC_Pos                       (0U)
#define ETH_MMCRGUFCR_RGUFC_Msk                       (0xFFFFFFFFUL << ETH_MMCRGUFCR_RGUFC_Pos) /*!< 0xFFFFFFFF */
#define ETH_MMCRGUFCR_RGUFC                           ETH_MMCRGUFCR_RGUFC_Msk  /* Number of good unicast frames received. */

/******************************************************************************/
/*               Ethernet PTP Registers bits definition                       */
/******************************************************************************/

/* Bit definition for Ethernet PTP Time Stamp Contol Register */
#define ETH_PTPTSCR_TSCNT_Pos                         (16U)
#define ETH_PTPTSCR_TSCNT_Msk                         (0x3UL << ETH_PTPTSCR_TSCNT_Pos) /*!< 0x00030000 */
#define ETH_PTPTSCR_TSCNT                             ETH_PTPTSCR_TSCNT_Msk    /* Time stamp clock node type */
#define ETH_PTPTSSR_TSSMRME_Pos                       (15U)
#define ETH_PTPTSSR_TSSMRME_Msk                       (0x1UL << ETH_PTPTSSR_TSSMRME_Pos) /*!< 0x00008000 */
#define ETH_PTPTSSR_TSSMRME                           ETH_PTPTSSR_TSSMRME_Msk  /* Time stamp snapshot for message relevant to master enable */
#define ETH_PTPTSSR_TSSEME_Pos                        (14U)
#define ETH_PTPTSSR_TSSEME_Msk                        (0x1UL << ETH_PTPTSSR_TSSEME_Pos) /*!< 0x00004000 */
#define ETH_PTPTSSR_TSSEME                            ETH_PTPTSSR_TSSEME_Msk   /* Time stamp snapshot for event message enable */
#define ETH_PTPTSSR_TSSIPV4FE_Pos                     (13U)
#define ETH_PTPTSSR_TSSIPV4FE_Msk                     (0x1UL << ETH_PTPTSSR_TSSIPV4FE_Pos) /*!< 0x00002000 */
#define ETH_PTPTSSR_TSSIPV4FE                         ETH_PTPTSSR_TSSIPV4FE_Msk /* Time stamp snapshot for IPv4 frames enable */
#define ETH_PTPTSSR_TSSIPV6FE_Pos                     (12U)
#define ETH_PTPTSSR_TSSIPV6FE_Msk                     (0x1UL << ETH_PTPTSSR_TSSIPV6FE_Pos) /*!< 0x00001000 */
#define ETH_PTPTSSR_TSSIPV6FE                         ETH_PTPTSSR_TSSIPV6FE_Msk /* Time stamp snapshot for IPv6 frames enable */
#define ETH_PTPTSSR_TSSPTPOEFE_Pos                    (11U)
#define ETH_PTPTSSR_TSSPTPOEFE_Msk                    (0x1UL << ETH_PTPTSSR_TSSPTPOEFE_Pos) /*!< 0x00000800 */
#define ETH_PTPTSSR_TSSPTPOEFE                        ETH_PTPTSSR_TSSPTPOEFE_Msk /* Time stamp snapshot for PTP over ethernet frames enable */
#define ETH_PTPTSSR_TSPTPPSV2E_Pos                    (10U)
#define ETH_PTPTSSR_TSPTPPSV2E_Msk                    (0x1UL << ETH_PTPTSSR_TSPTPPSV2E_Pos) /*!< 0x00000400 */
#define ETH_PTPTSSR_TSPTPPSV2E                        ETH_PTPTSSR_TSPTPPSV2E_Msk /* Time stamp PTP packet snooping for version2 format enable */
#define ETH_PTPTSSR_TSSSR_Pos                         (9U)
#define ETH_PTPTSSR_TSSSR_Msk                         (0x1UL << ETH_PTPTSSR_TSSSR_Pos) /*!< 0x00000200 */
#define ETH_PTPTSSR_TSSSR                             ETH_PTPTSSR_TSSSR_Msk    /* Time stamp Sub-seconds rollover */
#define ETH_PTPTSSR_TSSARFE_Pos                       (8U)
#define ETH_PTPTSSR_TSSARFE_Msk                       (0x1UL << ETH_PTPTSSR_TSSARFE_Pos) /*!< 0x00000100 */
#define ETH_PTPTSSR_TSSARFE                           ETH_PTPTSSR_TSSARFE_Msk  /* Time stamp snapshot for all received frames enable */

#define ETH_PTPTSCR_TSARU_Pos                         (5U)
#define ETH_PTPTSCR_TSARU_Msk                         (0x1UL << ETH_PTPTSCR_TSARU_Pos) /*!< 0x00000020 */
#define ETH_PTPTSCR_TSARU                             ETH_PTPTSCR_TSARU_Msk    /* Addend register update */
#define ETH_PTPTSCR_TSITE_Pos                         (4U)
#define ETH_PTPTSCR_TSITE_Msk                         (0x1UL << ETH_PTPTSCR_TSITE_Pos) /*!< 0x00000010 */
#define ETH_PTPTSCR_TSITE                             ETH_PTPTSCR_TSITE_Msk    /* Time stamp interrupt trigger enable */
#define ETH_PTPTSCR_TSSTU_Pos                         (3U)
#define ETH_PTPTSCR_TSSTU_Msk                         (0x1UL << ETH_PTPTSCR_TSSTU_Pos) /*!< 0x00000008 */
#define ETH_PTPTSCR_TSSTU                             ETH_PTPTSCR_TSSTU_Msk    /* Time stamp update */
#define ETH_PTPTSCR_TSSTI_Pos                         (2U)
#define ETH_PTPTSCR_TSSTI_Msk                         (0x1UL << ETH_PTPTSCR_TSSTI_Pos) /*!< 0x00000004 */
#define ETH_PTPTSCR_TSSTI                             ETH_PTPTSCR_TSSTI_Msk    /* Time stamp initialize */
#define ETH_PTPTSCR_TSFCU_Pos                         (1U)
#define ETH_PTPTSCR_TSFCU_Msk                         (0x1UL << ETH_PTPTSCR_TSFCU_Pos) /*!< 0x00000002 */
#define ETH_PTPTSCR_TSFCU                             ETH_PTPTSCR_TSFCU_Msk    /* Time stamp fine or coarse update */
#define ETH_PTPTSCR_TSE_Pos                           (0U)
#define ETH_PTPTSCR_TSE_Msk                           (0x1UL << ETH_PTPTSCR_TSE_Pos) /*!< 0x00000001 */
#define ETH_PTPTSCR_TSE                               ETH_PTPTSCR_TSE_Msk      /* Time stamp enable */

/* Bit definition for Ethernet PTP Sub-Second Increment Register */
#define ETH_PTPSSIR_STSSI_Pos                         (0U)
#define ETH_PTPSSIR_STSSI_Msk                         (0xFFUL << ETH_PTPSSIR_STSSI_Pos) /*!< 0x000000FF */
#define ETH_PTPSSIR_STSSI                             ETH_PTPSSIR_STSSI_Msk    /* System time Sub-second increment value */

/* Bit definition for Ethernet PTP Time Stamp High Register */
#define ETH_PTPTSHR_STS_Pos                           (0U)
#define ETH_PTPTSHR_STS_Msk                           (0xFFFFFFFFUL << ETH_PTPTSHR_STS_Pos) /*!< 0xFFFFFFFF */
#define ETH_PTPTSHR_STS                               ETH_PTPTSHR_STS_Msk      /* System Time second */

/* Bit definition for Ethernet PTP Time Stamp Low Register */
#define ETH_PTPTSLR_STPNS_Pos                         (31U)
#define ETH_PTPTSLR_STPNS_Msk                         (0x1UL << ETH_PTPTSLR_STPNS_Pos) /*!< 0x80000000 */
#define ETH_PTPTSLR_STPNS                             ETH_PTPTSLR_STPNS_Msk    /* System Time Positive or negative time */
#define ETH_PTPTSLR_STSS_Pos                          (0U)
#define ETH_PTPTSLR_STSS_Msk                          (0x7FFFFFFFUL << ETH_PTPTSLR_STSS_Pos) /*!< 0x7FFFFFFF */
#define ETH_PTPTSLR_STSS                              ETH_PTPTSLR_STSS_Msk     /* System Time sub-seconds */

/* Bit definition for Ethernet PTP Time Stamp High Update Register */
#define ETH_PTPTSHUR_TSUS_Pos                         (0U)
#define ETH_PTPTSHUR_TSUS_Msk                         (0xFFFFFFFFUL << ETH_PTPTSHUR_TSUS_Pos) /*!< 0xFFFFFFFF */
#define ETH_PTPTSHUR_TSUS                             ETH_PTPTSHUR_TSUS_Msk    /* Time stamp update seconds */

/* Bit definition for Ethernet PTP Time Stamp Low Update Register */
#define ETH_PTPTSLUR_TSUPNS_Pos                       (31U)
#define ETH_PTPTSLUR_TSUPNS_Msk                       (0x1UL << ETH_PTPTSLUR_TSUPNS_Pos) /*!< 0x80000000 */
#define ETH_PTPTSLUR_TSUPNS                           ETH_PTPTSLUR_TSUPNS_Msk  /* Time stamp update Positive or negative time */
#define ETH_PTPTSLUR_TSUSS_Pos                        (0U)
#define ETH_PTPTSLUR_TSUSS_Msk                        (0x7FFFFFFFUL << ETH_PTPTSLUR_TSUSS_Pos) /*!< 0x7FFFFFFF */
#define ETH_PTPTSLUR_TSUSS                            ETH_PTPTSLUR_TSUSS_Msk   /* Time stamp update sub-seconds */

/* Bit definition for Ethernet PTP Time Stamp Addend Register */
#define ETH_PTPTSAR_TSA_Pos                           (0U)
#define ETH_PTPTSAR_TSA_Msk                           (0xFFFFFFFFUL << ETH_PTPTSAR_TSA_Pos) /*!< 0xFFFFFFFF */
#define ETH_PTPTSAR_TSA                               ETH_PTPTSAR_TSA_Msk      /* Time stamp addend */

/* Bit definition for Ethernet PTP Target Time High Register */
#define ETH_PTPTTHR_TTSH_Pos                          (0U)
#define ETH_PTPTTHR_TTSH_Msk                          (0xFFFFFFFFUL << ETH_PTPTTHR_TTSH_Pos) /*!< 0xFFFFFFFF */
#define ETH_PTPTTHR_TTSH                              ETH_PTPTTHR_TTSH_Msk     /* Target time stamp high */

/* Bit definition for Ethernet PTP Target Time Low Register */
#define ETH_PTPTTLR_TTSL_Pos                          (0U)
#define ETH_PTPTTLR_TTSL_Msk                          (0xFFFFFFFFUL << ETH_PTPTTLR_TTSL_Pos) /*!< 0xFFFFFFFF */
#define ETH_PTPTTLR_TTSL                              ETH_PTPTTLR_TTSL_Msk     /* Target time stamp low */

/* Bit definition for Ethernet PTP Time Stamp Status Register */
#define ETH_PTPTSSR_TSTTR_Pos                         (5U)
#define ETH_PTPTSSR_TSTTR_Msk                         (0x1UL << ETH_PTPTSSR_TSTTR_Pos) /*!< 0x00000020 */
#define ETH_PTPTSSR_TSTTR                             ETH_PTPTSSR_TSTTR_Msk    /* Time stamp target time reached */
#define ETH_PTPTSSR_TSSO_Pos                          (4U)
#define ETH_PTPTSSR_TSSO_Msk                          (0x1UL << ETH_PTPTSSR_TSSO_Pos) /*!< 0x00000010 */
#define ETH_PTPTSSR_TSSO                              ETH_PTPTSSR_TSSO_Msk     /* Time stamp seconds overflow */

/******************************************************************************/
/*                 Ethernet DMA Registers bits definition                     */
/******************************************************************************/

/* Bit definition for Ethernet DMA Bus Mode Register */
#define ETH_DMABMR_AAB_Pos                            (25U)
#define ETH_DMABMR_AAB_Msk                            (0x1UL << ETH_DMABMR_AAB_Pos) /*!< 0x02000000 */
#define ETH_DMABMR_AAB                                ETH_DMABMR_AAB_Msk       /* Address-Aligned beats */
#define ETH_DMABMR_FPM_Pos                            (24U)
#define ETH_DMABMR_FPM_Msk                            (0x1UL << ETH_DMABMR_FPM_Pos) /*!< 0x01000000 */
#define ETH_DMABMR_FPM                                ETH_DMABMR_FPM_Msk       /* 4xPBL mode */
#define ETH_DMABMR_USP_Pos                            (23U)
#define ETH_DMABMR_USP_Msk                            (0x1UL << ETH_DMABMR_USP_Pos) /*!< 0x00800000 */
#define ETH_DMABMR_USP                                ETH_DMABMR_USP_Msk       /* Use separate PBL */
#define ETH_DMABMR_RDP_Pos                            (17U)
#define ETH_DMABMR_RDP_Msk                            (0x3FUL << ETH_DMABMR_RDP_Pos) /*!< 0x007E0000 */
#define ETH_DMABMR_RDP                                ETH_DMABMR_RDP_Msk       /* RxDMA PBL */
#define ETH_DMABMR_RDP_1Beat                          0x00020000U              /* maximum number of beats to be transferred in one RxDMA transaction is 1 */
#define ETH_DMABMR_RDP_2Beat                          0x00040000U              /* maximum number of beats to be transferred in one RxDMA transaction is 2 */
#define ETH_DMABMR_RDP_4Beat                          0x00080000U              /* maximum number of beats to be transferred in one RxDMA transaction is 4 */
#define ETH_DMABMR_RDP_8Beat                          0x00100000U              /* maximum number of beats to be transferred in one RxDMA transaction is 8 */
#define ETH_DMABMR_RDP_16Beat                         0x00200000U              /* maximum number of beats to be transferred in one RxDMA transaction is 16 */
#define ETH_DMABMR_RDP_32Beat                         0x00400000U              /* maximum number of beats to be transferred in one RxDMA transaction is 32 */
#define ETH_DMABMR_RDP_4xPBL_4Beat                    0x01020000U              /* maximum number of beats to be transferred in one RxDMA transaction is 4 */
#define ETH_DMABMR_RDP_4xPBL_8Beat                    0x01040000U              /* maximum number of beats to be transferred in one RxDMA transaction is 8 */
#define ETH_DMABMR_RDP_4xPBL_16Beat                   0x01080000U              /* maximum number of beats to be transferred in one RxDMA transaction is 16 */
#define ETH_DMABMR_RDP_4xPBL_32Beat                   0x01100000U              /* maximum number of beats to be transferred in one RxDMA transaction is 32 */
#define ETH_DMABMR_RDP_4xPBL_64Beat                   0x01200000U              /* maximum number of beats to be transferred in one RxDMA transaction is 64 */
#define ETH_DMABMR_RDP_4xPBL_128Beat                  0x01400000U              /* maximum number of beats to be transferred in one RxDMA transaction is 128 */
#define ETH_DMABMR_FB_Pos                             (16U)
#define ETH_DMABMR_FB_Msk                             (0x1UL << ETH_DMABMR_FB_Pos) /*!< 0x00010000 */
#define ETH_DMABMR_FB                                 ETH_DMABMR_FB_Msk        /* Fixed Burst */
#define ETH_DMABMR_RTPR_Pos                           (14U)
#define ETH_DMABMR_RTPR_Msk                           (0x3UL << ETH_DMABMR_RTPR_Pos) /*!< 0x0000C000 */
#define ETH_DMABMR_RTPR                               ETH_DMABMR_RTPR_Msk      /* Rx Tx priority ratio */
#define ETH_DMABMR_RTPR_1_1                           0x00000000U              /* Rx Tx priority ratio */
#define ETH_DMABMR_RTPR_2_1                           0x00004000U              /* Rx Tx priority ratio */
#define ETH_DMABMR_RTPR_3_1                           0x00008000U              /* Rx Tx priority ratio */
#define ETH_DMABMR_RTPR_4_1                           0x0000C000U              /* Rx Tx priority ratio */
#define ETH_DMABMR_PBL_Pos                            (8U)
#define ETH_DMABMR_PBL_Msk                            (0x3FUL << ETH_DMABMR_PBL_Pos) /*!< 0x00003F00 */
#define ETH_DMABMR_PBL                                ETH_DMABMR_PBL_Msk       /* Programmable burst length */
#define ETH_DMABMR_PBL_1Beat                          0x00000100U              /* maximum number of beats to be transferred in one TxDMA (or both) transaction is 1 */
#define ETH_DMABMR_PBL_2Beat                          0x00000200U              /* maximum number of beats to be transferred in one TxDMA (or both) transaction is 2 */
#define ETH_DMABMR_PBL_4Beat                          0x00000400U              /* maximum number of beats to be transferred in one TxDMA (or both) transaction is 4 */
#define ETH_DMABMR_PBL_8Beat                          0x00000800U              /* maximum number of beats to be transferred in one TxDMA (or both) transaction is 8 */
#define ETH_DMABMR_PBL_16Beat                         0x00001000U              /* maximum number of beats to be transferred in one TxDMA (or both) transaction is 16 */
#define ETH_DMABMR_PBL_32Beat                         0x00002000U              /* maximum number of beats to be transferred in one TxDMA (or both) transaction is 32 */
#define ETH_DMABMR_PBL_4xPBL_4Beat                    0x01000100U              /* maximum number of beats to be transferred in one TxDMA (or both) transaction is 4 */
#define ETH_DMABMR_PBL_4xPBL_8Beat                    0x01000200U              /* maximum number of beats to be transferred in one TxDMA (or both) transaction is 8 */
#define ETH_DMABMR_PBL_4xPBL_16Beat                   0x01000400U              /* maximum number of beats to be transferred in one TxDMA (or both) transaction is 16 */
#define ETH_DMABMR_PBL_4xPBL_32Beat                   0x01000800U              /* maximum number of beats to be transferred in one TxDMA (or both) transaction is 32 */
#define ETH_DMABMR_PBL_4xPBL_64Beat                   0x01001000U              /* maximum number of beats to be transferred in one TxDMA (or both) transaction is 64 */
#define ETH_DMABMR_PBL_4xPBL_128Beat                  0x01002000U              /* maximum number of beats to be transferred in one TxDMA (or both) transaction is 128 */
#define ETH_DMABMR_EDE_Pos                            (7U)
#define ETH_DMABMR_EDE_Msk                            (0x1UL << ETH_DMABMR_EDE_Pos) /*!< 0x00000080 */
#define ETH_DMABMR_EDE                                ETH_DMABMR_EDE_Msk       /* Enhanced Descriptor Enable */
#define ETH_DMABMR_DSL_Pos                            (2U)
#define ETH_DMABMR_DSL_Msk                            (0x1FUL << ETH_DMABMR_DSL_Pos) /*!< 0x0000007C */
#define ETH_DMABMR_DSL                                ETH_DMABMR_DSL_Msk       /* Descriptor Skip Length */
#define ETH_DMABMR_DA_Pos                             (1U)
#define ETH_DMABMR_DA_Msk                             (0x1UL << ETH_DMABMR_DA_Pos) /*!< 0x00000002 */
#define ETH_DMABMR_DA                                 ETH_DMABMR_DA_Msk        /* DMA arbitration scheme */
#define ETH_DMABMR_SR_Pos                             (0U)
#define ETH_DMABMR_SR_Msk                             (0x1UL << ETH_DMABMR_SR_Pos) /*!< 0x00000001 */
#define ETH_DMABMR_SR                                 ETH_DMABMR_SR_Msk        /* Software reset */

/* Bit definition for Ethernet DMA Transmit Poll Demand Register */
#define ETH_DMATPDR_TPD_Pos                           (0U)
#define ETH_DMATPDR_TPD_Msk                           (0xFFFFFFFFUL << ETH_DMATPDR_TPD_Pos) /*!< 0xFFFFFFFF */
#define ETH_DMATPDR_TPD                               ETH_DMATPDR_TPD_Msk      /* Transmit poll demand */

/* Bit definition for Ethernet DMA Receive Poll Demand Register */
#define ETH_DMARPDR_RPD_Pos                           (0U)
#define ETH_DMARPDR_RPD_Msk                           (0xFFFFFFFFUL << ETH_DMARPDR_RPD_Pos) /*!< 0xFFFFFFFF */
#define ETH_DMARPDR_RPD                               ETH_DMARPDR_RPD_Msk      /* Receive poll demand  */

/* Bit definition for Ethernet DMA Receive Descriptor List Address Register */
#define ETH_DMARDLAR_SRL_Pos                          (0U)
#define ETH_DMARDLAR_SRL_Msk                          (0xFFFFFFFFUL << ETH_DMARDLAR_SRL_Pos) /*!< 0xFFFFFFFF */
#define ETH_DMARDLAR_SRL                              ETH_DMARDLAR_SRL_Msk     /* Start of receive list */

/* Bit definition for Ethernet DMA Transmit Descriptor List Address Register */
#define ETH_DMATDLAR_STL_Pos                          (0U)
#define ETH_DMATDLAR_STL_Msk                          (0xFFFFFFFFUL << ETH_DMATDLAR_STL_Pos) /*!< 0xFFFFFFFF */
#define ETH_DMATDLAR_STL                              ETH_DMATDLAR_STL_Msk     /* Start of transmit list */

/* Bit definition for Ethernet DMA Status Register */
#define ETH_DMASR_TSTS_Pos                            (29U)
#define ETH_DMASR_TSTS_Msk                            (0x1UL << ETH_DMASR_TSTS_Pos) /*!< 0x20000000 */
#define ETH_DMASR_TSTS                                ETH_DMASR_TSTS_Msk       /* Time-stamp trigger status */
#define ETH_DMASR_PMTS_Pos                            (28U)
#define ETH_DMASR_PMTS_Msk                            (0x1UL << ETH_DMASR_PMTS_Pos) /*!< 0x10000000 */
#define ETH_DMASR_PMTS                                ETH_DMASR_PMTS_Msk       /* PMT status */
#define ETH_DMASR_MMCS_Pos                            (27U)
#define ETH_DMASR_MMCS_Msk                            (0x1UL << ETH_DMASR_MMCS_Pos) /*!< 0x08000000 */
#define ETH_DMASR_MMCS                                ETH_DMASR_MMCS_Msk       /* MMC status */
#define ETH_DMASR_EBS_Pos                             (23U)
#define ETH_DMASR_EBS_Msk                             (0x7UL << ETH_DMASR_EBS_Pos) /*!< 0x03800000 */
#define ETH_DMASR_EBS                                 ETH_DMASR_EBS_Msk        /* Error bits status */
  /* combination with EBS[2:0] for GetFlagStatus function */
#define ETH_DMASR_EBS_DescAccess_Pos                  (25U)
#define ETH_DMASR_EBS_DescAccess_Msk                  (0x1UL << ETH_DMASR_EBS_DescAccess_Pos) /*!< 0x02000000 */
#define ETH_DMASR_EBS_DescAccess                      ETH_DMASR_EBS_DescAccess_Msk /* Error bits 0-data buffer, 1-desc. access */
#define ETH_DMASR_EBS_ReadTransf_Pos                  (24U)
#define ETH_DMASR_EBS_ReadTransf_Msk                  (0x1UL << ETH_DMASR_EBS_ReadTransf_Pos) /*!< 0x01000000 */
#define ETH_DMASR_EBS_ReadTransf                      ETH_DMASR_EBS_ReadTransf_Msk /* Error bits 0-write trnsf, 1-read transfr */
#define ETH_DMASR_EBS_DataTransfTx_Pos                (23U)
#define ETH_DMASR_EBS_DataTransfTx_Msk                (0x1UL << ETH_DMASR_EBS_DataTransfTx_Pos) /*!< 0x00800000 */
#define ETH_DMASR_EBS_DataTransfTx                    ETH_DMASR_EBS_DataTransfTx_Msk /* Error bits 0-Rx DMA, 1-Tx DMA */
#define ETH_DMASR_TPS_Pos                             (20U)
#define ETH_DMASR_TPS_Msk                             (0x7UL << ETH_DMASR_TPS_Pos) /*!< 0x00700000 */
#define ETH_DMASR_TPS                                 ETH_DMASR_TPS_Msk        /* Transmit process state */
#define ETH_DMASR_TPS_Stopped                         0x00000000U              /* Stopped - Reset or Stop Tx Command issued  */
#define ETH_DMASR_TPS_Fetching_Pos                    (20U)
#define ETH_DMASR_TPS_Fetching_Msk                    (0x1UL << ETH_DMASR_TPS_Fetching_Pos) /*!< 0x00100000 */
#define ETH_DMASR_TPS_Fetching                        ETH_DMASR_TPS_Fetching_Msk /* Running - fetching the Tx descriptor */
#define ETH_DMASR_TPS_Waiting_Pos                     (21U)
#define ETH_DMASR_TPS_Waiting_Msk                     (0x1UL << ETH_DMASR_TPS_Waiting_Pos) /*!< 0x00200000 */
#define ETH_DMASR_TPS_Waiting                         ETH_DMASR_TPS_Waiting_Msk /* Running - waiting for status */
#define ETH_DMASR_TPS_Reading_Pos                     (20U)
#define ETH_DMASR_TPS_Reading_Msk                     (0x3UL << ETH_DMASR_TPS_Reading_Pos) /*!< 0x00300000 */
#define ETH_DMASR_TPS_Reading                         ETH_DMASR_TPS_Reading_Msk /* Running - reading the data from host memory */
#define ETH_DMASR_TPS_Suspended_Pos                   (21U)
#define ETH_DMASR_TPS_Suspended_Msk                   (0x3UL << ETH_DMASR_TPS_Suspended_Pos) /*!< 0x00600000 */
#define ETH_DMASR_TPS_Suspended                       ETH_DMASR_TPS_Suspended_Msk /* Suspended - Tx Descriptor unavailabe */
#define ETH_DMASR_TPS_Closing_Pos                     (20U)
#define ETH_DMASR_TPS_Closing_Msk                     (0x7UL << ETH_DMASR_TPS_Closing_Pos) /*!< 0x00700000 */
#define ETH_DMASR_TPS_Closing                         ETH_DMASR_TPS_Closing_Msk /* Running - closing Rx descriptor */
#define ETH_DMASR_RPS_Pos                             (17U)
#define ETH_DMASR_RPS_Msk                             (0x7UL << ETH_DMASR_RPS_Pos) /*!< 0x000E0000 */
#define ETH_DMASR_RPS                                 ETH_DMASR_RPS_Msk        /* Receive process state */
#define ETH_DMASR_RPS_Stopped                         0x00000000U              /* Stopped - Reset or Stop Rx Command issued */
#define ETH_DMASR_RPS_Fetching_Pos                    (17U)
#define ETH_DMASR_RPS_Fetching_Msk                    (0x1UL << ETH_DMASR_RPS_Fetching_Pos) /*!< 0x00020000 */
#define ETH_DMASR_RPS_Fetching                        ETH_DMASR_RPS_Fetching_Msk /* Running - fetching the Rx descriptor */
#define ETH_DMASR_RPS_Waiting_Pos                     (17U)
#define ETH_DMASR_RPS_Waiting_Msk                     (0x3UL << ETH_DMASR_RPS_Waiting_Pos) /*!< 0x00060000 */
#define ETH_DMASR_RPS_Waiting                         ETH_DMASR_RPS_Waiting_Msk /* Running - waiting for packet */
#define ETH_DMASR_RPS_Suspended_Pos                   (19U)
#define ETH_DMASR_RPS_Suspended_Msk                   (0x1UL << ETH_DMASR_RPS_Suspended_Pos) /*!< 0x00080000 */
#define ETH_DMASR_RPS_Suspended                       ETH_DMASR_RPS_Suspended_Msk /* Suspended - Rx Descriptor unavailable */
#define ETH_DMASR_RPS_Closing_Pos                     (17U)
#define ETH_DMASR_RPS_Closing_Msk                     (0x5UL << ETH_DMASR_RPS_Closing_Pos) /*!< 0x000A0000 */
#define ETH_DMASR_RPS_Closing                         ETH_DMASR_RPS_Closing_Msk /* Running - closing descriptor */
#define ETH_DMASR_RPS_Queuing_Pos                     (17U)
#define ETH_DMASR_RPS_Queuing_Msk                     (0x7UL << ETH_DMASR_RPS_Queuing_Pos) /*!< 0x000E0000 */
#define ETH_DMASR_RPS_Queuing                         ETH_DMASR_RPS_Queuing_Msk /* Running - queuing the recieve frame into host memory */
#define ETH_DMASR_NIS_Pos                             (16U)
#define ETH_DMASR_NIS_Msk                             (0x1UL << ETH_DMASR_NIS_Pos) /*!< 0x00010000 */
#define ETH_DMASR_NIS                                 ETH_DMASR_NIS_Msk        /* Normal interrupt summary */
#define ETH_DMASR_AIS_Pos                             (15U)
#define ETH_DMASR_AIS_Msk                             (0x1UL << ETH_DMASR_AIS_Pos) /*!< 0x00008000 */
#define ETH_DMASR_AIS                                 ETH_DMASR_AIS_Msk        /* Abnormal interrupt summary */
#define ETH_DMASR_ERS_Pos                             (14U)
#define ETH_DMASR_ERS_Msk                             (0x1UL << ETH_DMASR_ERS_Pos) /*!< 0x00004000 */
#define ETH_DMASR_ERS                                 ETH_DMASR_ERS_Msk        /* Early receive status */
#define ETH_DMASR_FBES_Pos                            (13U)
#define ETH_DMASR_FBES_Msk                            (0x1UL << ETH_DMASR_FBES_Pos) /*!< 0x00002000 */
#define ETH_DMASR_FBES                                ETH_DMASR_FBES_Msk       /* Fatal bus error status */
#define ETH_DMASR_ETS_Pos                             (10U)
#define ETH_DMASR_ETS_Msk                             (0x1UL << ETH_DMASR_ETS_Pos) /*!< 0x00000400 */
#define ETH_DMASR_ETS                                 ETH_DMASR_ETS_Msk        /* Early transmit status */
#define ETH_DMASR_RWTS_Pos                            (9U)
#define ETH_DMASR_RWTS_Msk                            (0x1UL << ETH_DMASR_RWTS_Pos) /*!< 0x00000200 */
#define ETH_DMASR_RWTS                                ETH_DMASR_RWTS_Msk       /* Receive watchdog timeout status */
#define ETH_DMASR_RPSS_Pos                            (8U)
#define ETH_DMASR_RPSS_Msk                            (0x1UL << ETH_DMASR_RPSS_Pos) /*!< 0x00000100 */
#define ETH_DMASR_RPSS                                ETH_DMASR_RPSS_Msk       /* Receive process stopped status */
#define ETH_DMASR_RBUS_Pos                            (7U)
#define ETH_DMASR_RBUS_Msk                            (0x1UL << ETH_DMASR_RBUS_Pos) /*!< 0x00000080 */
#define ETH_DMASR_RBUS                                ETH_DMASR_RBUS_Msk       /* Receive buffer unavailable status */
#define ETH_DMASR_RS_Pos                              (6U)
#define ETH_DMASR_RS_Msk                              (0x1UL << ETH_DMASR_RS_Pos) /*!< 0x00000040 */
#define ETH_DMASR_RS                                  ETH_DMASR_RS_Msk         /* Receive status */
#define ETH_DMASR_TUS_Pos                             (5U)
#define ETH_DMASR_TUS_Msk                             (0x1UL << ETH_DMASR_TUS_Pos) /*!< 0x00000020 */
#define ETH_DMASR_TUS                                 ETH_DMASR_TUS_Msk        /* Transmit underflow status */
#define ETH_DMASR_ROS_Pos                             (4U)
#define ETH_DMASR_ROS_Msk                             (0x1UL << ETH_DMASR_ROS_Pos) /*!< 0x00000010 */
#define ETH_DMASR_ROS                                 ETH_DMASR_ROS_Msk        /* Receive overflow status */
#define ETH_DMASR_TJTS_Pos                            (3U)
#define ETH_DMASR_TJTS_Msk                            (0x1UL << ETH_DMASR_TJTS_Pos) /*!< 0x00000008 */
#define ETH_DMASR_TJTS                                ETH_DMASR_TJTS_Msk       /* Transmit jabber timeout status */
#define ETH_DMASR_TBUS_Pos                            (2U)
#define ETH_DMASR_TBUS_Msk                            (0x1UL << ETH_DMASR_TBUS_Pos) /*!< 0x00000004 */
#define ETH_DMASR_TBUS                                ETH_DMASR_TBUS_Msk       /* Transmit buffer unavailable status */
#define ETH_DMASR_TPSS_Pos                            (1U)
#define ETH_DMASR_TPSS_Msk                            (0x1UL << ETH_DMASR_TPSS_Pos) /*!< 0x00000002 */
#define ETH_DMASR_TPSS                                ETH_DMASR_TPSS_Msk       /* Transmit process stopped status */
#define ETH_DMASR_TS_Pos                              (0U)
#define ETH_DMASR_TS_Msk                              (0x1UL << ETH_DMASR_TS_Pos) /*!< 0x00000001 */
#define ETH_DMASR_TS                                  ETH_DMASR_TS_Msk         /* Transmit status */

/* Bit definition for Ethernet DMA Operation Mode Register */
#define ETH_DMAOMR_DTCEFD_Pos                         (26U)
#define ETH_DMAOMR_DTCEFD_Msk                         (0x1UL << ETH_DMAOMR_DTCEFD_Pos) /*!< 0x04000000 */
#define ETH_DMAOMR_DTCEFD                             ETH_DMAOMR_DTCEFD_Msk    /* Disable Dropping of TCP/IP checksum error frames */
#define ETH_DMAOMR_RSF_Pos                            (25U)
#define ETH_DMAOMR_RSF_Msk                            (0x1UL << ETH_DMAOMR_RSF_Pos) /*!< 0x02000000 */
#define ETH_DMAOMR_RSF                                ETH_DMAOMR_RSF_Msk       /* Receive store and forward */
#define ETH_DMAOMR_DFRF_Pos                           (24U)
#define ETH_DMAOMR_DFRF_Msk                           (0x1UL << ETH_DMAOMR_DFRF_Pos) /*!< 0x01000000 */
#define ETH_DMAOMR_DFRF                               ETH_DMAOMR_DFRF_Msk      /* Disable flushing of received frames */
#define ETH_DMAOMR_TSF_Pos                            (21U)
#define ETH_DMAOMR_TSF_Msk                            (0x1UL << ETH_DMAOMR_TSF_Pos) /*!< 0x00200000 */
#define ETH_DMAOMR_TSF                                ETH_DMAOMR_TSF_Msk       /* Transmit store and forward */
#define ETH_DMAOMR_FTF_Pos                            (20U)
#define ETH_DMAOMR_FTF_Msk                            (0x1UL << ETH_DMAOMR_FTF_Pos) /*!< 0x00100000 */
#define ETH_DMAOMR_FTF                                ETH_DMAOMR_FTF_Msk       /* Flush transmit FIFO */
#define ETH_DMAOMR_TTC_Pos                            (14U)
#define ETH_DMAOMR_TTC_Msk                            (0x7UL << ETH_DMAOMR_TTC_Pos) /*!< 0x0001C000 */
#define ETH_DMAOMR_TTC                                ETH_DMAOMR_TTC_Msk       /* Transmit threshold control */
#define ETH_DMAOMR_TTC_64Bytes                        0x00000000U              /* threshold level of the MTL Transmit FIFO is 64 Bytes */
#define ETH_DMAOMR_TTC_128Bytes                       0x00004000U              /* threshold level of the MTL Transmit FIFO is 128 Bytes */
#define ETH_DMAOMR_TTC_192Bytes                       0x00008000U              /* threshold level of the MTL Transmit FIFO is 192 Bytes */
#define ETH_DMAOMR_TTC_256Bytes                       0x0000C000U              /* threshold level of the MTL Transmit FIFO is 256 Bytes */
#define ETH_DMAOMR_TTC_40Bytes                        0x00010000U              /* threshold level of the MTL Transmit FIFO is 40 Bytes */
#define ETH_DMAOMR_TTC_32Bytes                        0x00014000U              /* threshold level of the MTL Transmit FIFO is 32 Bytes */
#define ETH_DMAOMR_TTC_24Bytes                        0x00018000U              /* threshold level of the MTL Transmit FIFO is 24 Bytes */
#define ETH_DMAOMR_TTC_16Bytes                        0x0001C000U              /* threshold level of the MTL Transmit FIFO is 16 Bytes */
#define ETH_DMAOMR_ST_Pos                             (13U)
#define ETH_DMAOMR_ST_Msk                             (0x1UL << ETH_DMAOMR_ST_Pos) /*!< 0x00002000 */
#define ETH_DMAOMR_ST                                 ETH_DMAOMR_ST_Msk        /* Start/stop transmission command */
#define ETH_DMAOMR_FEF_Pos                            (7U)
#define ETH_DMAOMR_FEF_Msk                            (0x1UL << ETH_DMAOMR_FEF_Pos) /*!< 0x00000080 */
#define ETH_DMAOMR_FEF                                ETH_DMAOMR_FEF_Msk       /* Forward error frames */
#define ETH_DMAOMR_FUGF_Pos                           (6U)
#define ETH_DMAOMR_FUGF_Msk                           (0x1UL << ETH_DMAOMR_FUGF_Pos) /*!< 0x00000040 */
#define ETH_DMAOMR_FUGF                               ETH_DMAOMR_FUGF_Msk      /* Forward undersized good frames */
#define ETH_DMAOMR_RTC_Pos                            (3U)
#define ETH_DMAOMR_RTC_Msk                            (0x3UL << ETH_DMAOMR_RTC_Pos) /*!< 0x00000018 */
#define ETH_DMAOMR_RTC                                ETH_DMAOMR_RTC_Msk       /* receive threshold control */
#define ETH_DMAOMR_RTC_64Bytes                        0x00000000U              /* threshold level of the MTL Receive FIFO is 64 Bytes */
#define ETH_DMAOMR_RTC_32Bytes                        0x00000008U              /* threshold level of the MTL Receive FIFO is 32 Bytes */
#define ETH_DMAOMR_RTC_96Bytes                        0x00000010U              /* threshold level of the MTL Receive FIFO is 96 Bytes */
#define ETH_DMAOMR_RTC_128Bytes                       0x00000018U              /* threshold level of the MTL Receive FIFO is 128 Bytes */
#define ETH_DMAOMR_OSF_Pos                            (2U)
#define ETH_DMAOMR_OSF_Msk                            (0x1UL << ETH_DMAOMR_OSF_Pos) /*!< 0x00000004 */
#define ETH_DMAOMR_OSF                                ETH_DMAOMR_OSF_Msk       /* operate on second frame */
#define ETH_DMAOMR_SR_Pos                             (1U)
#define ETH_DMAOMR_SR_Msk                             (0x1UL << ETH_DMAOMR_SR_Pos) /*!< 0x00000002 */
#define ETH_DMAOMR_SR                                 ETH_DMAOMR_SR_Msk        /* Start/stop receive */

/* Bit definition for Ethernet DMA Interrupt Enable Register */
#define ETH_DMAIER_NISE_Pos                           (16U)
#define ETH_DMAIER_NISE_Msk                           (0x1UL << ETH_DMAIER_NISE_Pos) /*!< 0x00010000 */
#define ETH_DMAIER_NISE                               ETH_DMAIER_NISE_Msk      /* Normal interrupt summary enable */
#define ETH_DMAIER_AISE_Pos                           (15U)
#define ETH_DMAIER_AISE_Msk                           (0x1UL << ETH_DMAIER_AISE_Pos) /*!< 0x00008000 */
#define ETH_DMAIER_AISE                               ETH_DMAIER_AISE_Msk      /* Abnormal interrupt summary enable */
#define ETH_DMAIER_ERIE_Pos                           (14U)
#define ETH_DMAIER_ERIE_Msk                           (0x1UL << ETH_DMAIER_ERIE_Pos) /*!< 0x00004000 */
#define ETH_DMAIER_ERIE                               ETH_DMAIER_ERIE_Msk      /* Early receive interrupt enable */
#define ETH_DMAIER_FBEIE_Pos                          (13U)
#define ETH_DMAIER_FBEIE_Msk                          (0x1UL << ETH_DMAIER_FBEIE_Pos) /*!< 0x00002000 */
#define ETH_DMAIER_FBEIE                              ETH_DMAIER_FBEIE_Msk     /* Fatal bus error interrupt enable */
#define ETH_DMAIER_ETIE_Pos                           (10U)
#define ETH_DMAIER_ETIE_Msk                           (0x1UL << ETH_DMAIER_ETIE_Pos) /*!< 0x00000400 */
#define ETH_DMAIER_ETIE                               ETH_DMAIER_ETIE_Msk      /* Early transmit interrupt enable */
#define ETH_DMAIER_RWTIE_Pos                          (9U)
#define ETH_DMAIER_RWTIE_Msk                          (0x1UL << ETH_DMAIER_RWTIE_Pos) /*!< 0x00000200 */
#define ETH_DMAIER_RWTIE                              ETH_DMAIER_RWTIE_Msk     /* Receive watchdog timeout interrupt enable */
#define ETH_DMAIER_RPSIE_Pos                          (8U)
#define ETH_DMAIER_RPSIE_Msk                          (0x1UL << ETH_DMAIER_RPSIE_Pos) /*!< 0x00000100 */
#define ETH_DMAIER_RPSIE                              ETH_DMAIER_RPSIE_Msk     /* Receive process stopped interrupt enable */
#define ETH_DMAIER_RBUIE_Pos                          (7U)
#define ETH_DMAIER_RBUIE_Msk                          (0x1UL << ETH_DMAIER_RBUIE_Pos) /*!< 0x00000080 */
#define ETH_DMAIER_RBUIE                              ETH_DMAIER_RBUIE_Msk     /* Receive buffer unavailable interrupt enable */
#define ETH_DMAIER_RIE_Pos                            (6U)
#define ETH_DMAIER_RIE_Msk                            (0x1UL << ETH_DMAIER_RIE_Pos) /*!< 0x00000040 */
#define ETH_DMAIER_RIE                                ETH_DMAIER_RIE_Msk       /* Receive interrupt enable */
#define ETH_DMAIER_TUIE_Pos                           (5U)
#define ETH_DMAIER_TUIE_Msk                           (0x1UL << ETH_DMAIER_TUIE_Pos) /*!< 0x00000020 */
#define ETH_DMAIER_TUIE                               ETH_DMAIER_TUIE_Msk      /* Transmit Underflow interrupt enable */
#define ETH_DMAIER_ROIE_Pos                           (4U)
#define ETH_DMAIER_ROIE_Msk                           (0x1UL << ETH_DMAIER_ROIE_Pos) /*!< 0x00000010 */
#define ETH_DMAIER_ROIE                               ETH_DMAIER_ROIE_Msk      /* Receive Overflow interrupt enable */
#define ETH_DMAIER_TJTIE_Pos                          (3U)
#define ETH_DMAIER_TJTIE_Msk                          (0x1UL << ETH_DMAIER_TJTIE_Pos) /*!< 0x00000008 */
#define ETH_DMAIER_TJTIE                              ETH_DMAIER_TJTIE_Msk     /* Transmit jabber timeout interrupt enable */
#define ETH_DMAIER_TBUIE_Pos                          (2U)
#define ETH_DMAIER_TBUIE_Msk                          (0x1UL << ETH_DMAIER_TBUIE_Pos) /*!< 0x00000004 */
#define ETH_DMAIER_TBUIE                              ETH_DMAIER_TBUIE_Msk     /* Transmit buffer unavailable interrupt enable */
#define ETH_DMAIER_TPSIE_Pos                          (1U)
#define ETH_DMAIER_TPSIE_Msk                          (0x1UL << ETH_DMAIER_TPSIE_Pos) /*!< 0x00000002 */
#define ETH_DMAIER_TPSIE                              ETH_DMAIER_TPSIE_Msk     /* Transmit process stopped interrupt enable */
#define ETH_DMAIER_TIE_Pos                            (0U)
#define ETH_DMAIER_TIE_Msk                            (0x1UL << ETH_DMAIER_TIE_Pos) /*!< 0x00000001 */
#define ETH_DMAIER_TIE                                ETH_DMAIER_TIE_Msk       /* Transmit interrupt enable */

/* Bit definition for Ethernet DMA Missed Frame and Buffer Overflow Counter Register */
#define ETH_DMAMFBOCR_OFOC_Pos                        (28U)
#define ETH_DMAMFBOCR_OFOC_Msk                        (0x1UL << ETH_DMAMFBOCR_OFOC_Pos) /*!< 0x10000000 */
#define ETH_DMAMFBOCR_OFOC                            ETH_DMAMFBOCR_OFOC_Msk   /* Overflow bit for FIFO overflow counter */
#define ETH_DMAMFBOCR_MFA_Pos                         (17U)
#define ETH_DMAMFBOCR_MFA_Msk                         (0x7FFUL << ETH_DMAMFBOCR_MFA_Pos) /*!< 0x0FFE0000 */
#define ETH_DMAMFBOCR_MFA                             ETH_DMAMFBOCR_MFA_Msk    /* Number of frames missed by the application */
#define ETH_DMAMFBOCR_OMFC_Pos                        (16U)
#define ETH_DMAMFBOCR_OMFC_Msk                        (0x1UL << ETH_DMAMFBOCR_OMFC_Pos) /*!< 0x00010000 */
#define ETH_DMAMFBOCR_OMFC                            ETH_DMAMFBOCR_OMFC_Msk   /* Overflow bit for missed frame counter */
#define ETH_DMAMFBOCR_MFC_Pos                         (0U)
#define ETH_DMAMFBOCR_MFC_Msk                         (0xFFFFUL << ETH_DMAMFBOCR_MFC_Pos) /*!< 0x0000FFFF */
#define ETH_DMAMFBOCR_MFC                             ETH_DMAMFBOCR_MFC_Msk    /* Number of frames missed by the controller */

/* Bit definition for Ethernet DMA Current Host Transmit Descriptor Register */
#define ETH_DMACHTDR_HTDAP_Pos                        (0U)
#define ETH_DMACHTDR_HTDAP_Msk                        (0xFFFFFFFFUL << ETH_DMACHTDR_HTDAP_Pos) /*!< 0xFFFFFFFF */
#define ETH_DMACHTDR_HTDAP                            ETH_DMACHTDR_HTDAP_Msk   /* Host transmit descriptor address pointer */

/* Bit definition for Ethernet DMA Current Host Receive Descriptor Register */
#define ETH_DMACHRDR_HRDAP_Pos                        (0U)
#define ETH_DMACHRDR_HRDAP_Msk                        (0xFFFFFFFFUL << ETH_DMACHRDR_HRDAP_Pos) /*!< 0xFFFFFFFF */
#define ETH_DMACHRDR_HRDAP                            ETH_DMACHRDR_HRDAP_Msk   /* Host receive descriptor address pointer */

/* Bit definition for Ethernet DMA Current Host Transmit Buffer Address Register */
#define ETH_DMACHTBAR_HTBAP_Pos                       (0U)
#define ETH_DMACHTBAR_HTBAP_Msk                       (0xFFFFFFFFUL << ETH_DMACHTBAR_HTBAP_Pos) /*!< 0xFFFFFFFF */
#define ETH_DMACHTBAR_HTBAP                           ETH_DMACHTBAR_HTBAP_Msk  /* Host transmit buffer address pointer */

/* Bit definition for Ethernet DMA Current Host Receive Buffer Address Register */
#define ETH_DMACHRBAR_HRBAP_Pos                       (0U)
#define ETH_DMACHRBAR_HRBAP_Msk                       (0xFFFFFFFFUL << ETH_DMACHRBAR_HRBAP_Pos) /*!< 0xFFFFFFFF */
#define ETH_DMACHRBAR_HRBAP                           ETH_DMACHRBAR_HRBAP_Msk  /* Host receive buffer address pointer */

/******************************************************************************/
/*                                                                            */
/*                         Reset and Clock Control                            */
/*                                                                            */
/******************************************************************************/
#define RCC_DISP_PLL_CTRL_PLL_M_Pos        (0U)
#define RCC_DISP_PLL_CTRL_PLL_M_Msk        (0xFFUL << RCC_DISP_PLL_CTRL_PLL_M_Pos)       /*!< 0x000000FF */
#define RCC_DISP_PLL_CTRL_PLL_M            RCC_DISP_PLL_CTRL_PLL_M_Msk                   /*!<DISP PLL PLL_M control   */
#define RCC_DISP_PLL_CTRL_PLL_N_Pos        (8U)
#define RCC_DISP_PLL_CTRL_PLL_N_Msk        (0xFUL << RCC_DISP_PLL_CTRL_PLL_N_Pos)        /*!< 0x00000F00 */
#define RCC_DISP_PLL_CTRL_PLL_N            RCC_DISP_PLL_CTRL_PLL_N_Msk                   /*!<DISP PLL PLL_N control   */
#define RCC_DISP_PLL_CTRL_PLL_OD_Pos      (12U)
#define RCC_DISP_PLL_CTRL_PLL_OD_Msk      (0x3UL << RCC_DISP_PLL_CTRL_PLL_OD_Pos)        /*!< 0x00003000 */
#define RCC_DISP_PLL_CTRL_PLL_OD          RCC_DISP_PLL_CTRL_PLL_OD_Msk                   /*!<DISP PLL PLL OD control   */
#define RCC_DISP_PLL_CTRL_PLL_BP_Pos      (14U)
#define RCC_DISP_PLL_CTRL_PLL_BP_Msk      (0x1UL << RCC_DISP_PLL_CTRL_PLL_BP_Pos)        /*!< 0x00004000 */
#define RCC_DISP_PLL_CTRL_PLL_BP          RCC_DISP_PLL_CTRL_PLL_BP_Msk                   /*!<DISP PLL PLL BP control   */
#define RCC_DISP_PLL_CTRL_PLL_PDRST_Pos   (15U)
#define RCC_DISP_PLL_CTRL_PLL_PDRST_Msk   (0x1UL << RCC_DISP_PLL_CTRL_PLL_PDRST_Pos)     /*!< 0x00008000 */
#define RCC_DISP_PLL_CTRL_PLL_PDRST       RCC_DISP_PLL_CTRL_PLL_PDRST_Msk                /*!<DISP PLL PLL PDRST control   */
#define RCC_DISP_PLL_CTRL_PLL_LOCKOUT_Pos (16U)
#define RCC_DISP_PLL_CTRL_PLL_LOCKOUT_Msk (0x1UL << RCC_DISP_PLL_CTRL_PLL_LOCKOUT_Pos)   /*!< 0x00010000 */
#define RCC_DISP_PLL_CTRL_PLL_LOCKOUT     RCC_DISP_PLL_CTRL_PLL_LOCKOUT_Msk              /*!<DISP PLL PLL LOCKOUT control   */

#define RCC_DDR_PLL_CTRL_PLL_M_Pos        (0U)
#define RCC_DDR_PLL_CTRL_PLL_M_Msk        (0xFFUL << RCC_DDR_PLL_CTRL_PLL_M_Pos)         /*!< 0x000000FF */
#define RCC_DDR_PLL_CTRL_PLL_M            RCC_DDR_PLL_CTRL_PLL_M_Msk                     /*!<DDR PLL PLL_M control   */
#define RCC_DDR_PLL_CTRL_PLL_N_Pos        (8U)
#define RCC_DDR_PLL_CTRL_PLL_N_Msk        (0xFUL << RCC_DDR_PLL_CTRL_PLL_N_Pos)          /*!< 0x00000F00 */
#define RCC_DDR_PLL_CTRL_PLL_N            RCC_DDR_PLL_CTRL_PLL_N_Msk                     /*!<DDR PLL PLL_N control   */
#define RCC_DDR_PLL_CTRL_PLL_OD_Pos      (12U)
#define RCC_DDR_PLL_CTRL_PLL_OD_Msk      (0x3UL << RCC_DDR_PLL_CTRL_PLL_OD_Pos)          /*!< 0x00003000 */
#define RCC_DDR_PLL_CTRL_PLL_OD          RCC_DDR_PLL_CTRL_PLL_OD_Msk                     /*!<DDR PLL PLL OD control   */
#define RCC_DDR_PLL_CTRL_PLL_BP_Pos      (14U)
#define RCC_DDR_PLL_CTRL_PLL_BP_Msk      (0x1UL << RCC_DDR_PLL_CTRL_PLL_BP_Pos)          /*!< 0x00004000 */
#define RCC_DDR_PLL_CTRL_PLL_BP          RCC_DDR_PLL_CTRL_PLL_BP_Msk                     /*!<DDR PLL PLL BP control   */
#define RCC_DDR_PLL_CTRL_PLL_PDRST_Pos   (15U)
#define RCC_DDR_PLL_CTRL_PLL_PDRST_Msk   (0x1UL << RCC_DDR_PLL_CTRL_PLL_PDRST_Pos)       /*!< 0x00008000 */
#define RCC_DDR_PLL_CTRL_PLL_PDRST       RCC_DDR_PLL_CTRL_PLL_PDRST_Msk                  /*!<DDR PLL PLL PDRST control   */
#define RCC_DDR_PLL_CTRL_PLL_LOCKOUT_Pos (16U)
#define RCC_DDR_PLL_CTRL_PLL_LOCKOUT_Msk (0x1UL << RCC_DDR_PLL_CTRL_PLL_LOCKOUT_Pos)     /*!< 0x00010000 */
#define RCC_DDR_PLL_CTRL_PLL_LOCKOUT     RCC_DDR_PLL_CTRL_PLL_LOCKOUT_Msk                /*!<DDR PLL PLL LOCKOUT control   */

#define RCC_AUD_PLL_CTRL_PLL_M_Pos        (0U)
#define RCC_AUD_PLL_CTRL_PLL_M_Msk        (0xFFUL << RCC_AUD_PLL_CTRL_PLL_M_Pos)         /*!< 0x000000FF */
#define RCC_AUD_PLL_CTRL_PLL_M            RCC_AUD_PLL_CTRL_PLL_M_Msk                     /*!<AUD PLL PLL_M control   */
#define RCC_AUD_PLL_CTRL_PLL_N_Pos        (8U)
#define RCC_AUD_PLL_CTRL_PLL_N_Msk        (0xFUL << RCC_AUD_PLL_CTRL_PLL_N_Pos)          /*!< 0x00000F00 */
#define RCC_AUD_PLL_CTRL_PLL_N            RCC_AUD_PLL_CTRL_PLL_N_Msk                     /*!<AUD PLL PLL_N control   */
#define RCC_AUD_PLL_CTRL_PLL_OD_Pos      (12U)
#define RCC_AUD_PLL_CTRL_PLL_OD_Msk      (0x3UL << RCC_AUD_PLL_CTRL_PLL_OD_Pos)          /*!< 0x00003000 */
#define RCC_AUD_PLL_CTRL_PLL_OD          RCC_AUD_PLL_CTRL_PLL_OD_Msk                     /*!<AUD PLL PLL OD control   */
#define RCC_AUD_PLL_CTRL_PLL_BP_Pos      (14U)
#define RCC_AUD_PLL_CTRL_PLL_BP_Msk      (0x1UL << RCC_AUD_PLL_CTRL_PLL_BP_Pos)          /*!< 0x00004000 */
#define RCC_AUD_PLL_CTRL_PLL_BP          RCC_AUD_PLL_CTRL_PLL_BP_Msk                     /*!<AUD PLL PLL BP control   */
#define RCC_AUD_PLL_CTRL_PLL_PDRST_Pos   (15U)
#define RCC_AUD_PLL_CTRL_PLL_PDRST_Msk   (0x1UL << RCC_AUD_PLL_CTRL_PLL_PDRST_Pos)       /*!< 0x00008000 */
#define RCC_AUD_PLL_CTRL_PLL_PDRST       RCC_AUD_PLL_CTRL_PLL_PDRST_Msk                  /*!<AUD PLL PLL PDRST control   */
#define RCC_AUD_PLL_CTRL_PLL_LOCKOUT_Pos (16U)
#define RCC_AUD_PLL_CTRL_PLL_LOCKOUT_Msk (0x1UL << RCC_AUD_PLL_CTRL_PLL_LOCKOUT_Pos)     /*!< 0x00010000 */
#define RCC_AUD_PLL_CTRL_PLL_LOCKOUT     RCC_AUD_PLL_CTRL_PLL_LOCKOUT_Msk                /*!<AUD PLL PLL LOCKOUT control   */

#define RCC_SYS_PLL_CTRL_PLL_M_Pos        (0U)
#define RCC_SYS_PLL_CTRL_PLL_M_Msk        (0xFFUL << RCC_SYS_PLL_CTRL_PLL_M_Pos)         /*!< 0x000000FF */
#define RCC_SYS_PLL_CTRL_PLL_M            RCC_SYS_PLL_CTRL_PLL_M_Msk                     /*!<SYS PLL PLL_M control   */
#define RCC_SYS_PLL_CTRL_PLL_N_Pos        (8U)
#define RCC_SYS_PLL_CTRL_PLL_N_Msk        (0xFUL << RCC_SYS_PLL_CTRL_PLL_N_Pos)          /*!< 0x00000F00 */
#define RCC_SYS_PLL_CTRL_PLL_N            RCC_SYS_PLL_CTRL_PLL_N_Msk                     /*!<SYS PLL PLL_N control   */
#define RCC_SYS_PLL_CTRL_PLL_OD_Pos      (12U)
#define RCC_SYS_PLL_CTRL_PLL_OD_Msk      (0x3UL << RCC_SYS_PLL_CTRL_PLL_OD_Pos)          /*!< 0x00003000 */
#define RCC_SYS_PLL_CTRL_PLL_OD          RCC_SYS_PLL_CTRL_PLL_OD_Msk                     /*!<SYS PLL PLL OD control   */
#define RCC_SYS_PLL_CTRL_PLL_BP_Pos      (14U)
#define RCC_SYS_PLL_CTRL_PLL_BP_Msk      (0x1UL << RCC_SYS_PLL_CTRL_PLL_BP_Pos)          /*!< 0x00004000 */
#define RCC_SYS_PLL_CTRL_PLL_BP          RCC_SYS_PLL_CTRL_PLL_BP_Msk                     /*!<SYS PLL PLL BP control   */
#define RCC_SYS_PLL_CTRL_PLL_PDRST_Pos   (15U)
#define RCC_SYS_PLL_CTRL_PLL_PDRST_Msk   (0x1UL << RCC_SYS_PLL_CTRL_PLL_PDRST_Pos)       /*!< 0x00008000 */
#define RCC_SYS_PLL_CTRL_PLL_PDRST       RCC_SYS_PLL_CTRL_PLL_PDRST_Msk                  /*!<SYS PLL PLL PDRST control   */
#define RCC_SYS_PLL_CTRL_PLL_LOCKOUT_Pos (16U)
#define RCC_SYS_PLL_CTRL_PLL_LOCKOUT_Msk (0x1UL << RCC_SYS_PLL_CTRL_PLL_LOCKOUT_Pos)     /*!< 0x00010000 */
#define RCC_SYS_PLL_CTRL_PLL_LOCKOUT     RCC_SYS_PLL_CTRL_PLL_LOCKOUT_Msk                /*!<SYS PLL PLL LOCKOUT control   */

#define RCC_DDR_CTRL_CLK_EN_Pos          (0U)
#define RCC_DDR_CTRL_CLK_EN_Msk          (0x1UL << RCC_DDR_CTRL_CLK_EN_Pos)              /*!< 0x00000001 */
#define RCC_DDR_CTRL_CLK_EN              RCC_DDR_CTRL_CLK_EN_Msk                         /*!<DDR clk enable control   */
#define RCC_AUD_CTRL_CLK_EN_Pos          (0U)
#define RCC_AUD_CTRL_CLK_EN_Msk          (0x1UL << RCC_AUD_CTRL_CLK_EN_Pos)              /*!< 0x00000001 */
#define RCC_AUD_CTRL_CLK_EN              RCC_AUD_CTRL_CLK_EN_Msk                         /*!<AUD clk enable control   */

#define RCC_DISP_CTRL_PRES0_Pos          (0U)
#define RCC_DISP_CTRL_PRES0_Msk          (0x07UL << RCC_DISP_CTRL_PRES0_Pos)             /*!< 0x000000007 */
#define RCC_DISP_CTRL_PRES0              RCC_DISP_CTRL_PRES0_Msk                         /*!<DISP pres0 control   */
#define RCC_DISP_CTRL_PRES1_Pos          (3U)
#define RCC_DISP_CTRL_PRES1_Msk          (0x01UL << RCC_DISP_CTRL_PRES1_Pos)             /*!< 0x00000008 */
#define RCC_DISP_CTRL_PRES1              RCC_DISP_CTRL_PRES1_Msk                         /*!<DISP pres1 control   */

#define RCC_I2S_CTRL_DIV0_Pos            (0U)
#define RCC_I2S_CTRL_DIV0_Msk            (0x03UL << RCC_I2S_CTRL_DIV0_Pos)               /*!< 0x00000003 */
#define RCC_I2S_CTRL_DIV0                RCC_I2S_CTRL_DIV0_Msk                           /*!<I2S DIV0 control   */
#define RCC_I2S_CTRL_DIV1_Pos            (2U)
#define RCC_I2S_CTRL_DIV1_Msk            (0x07UL << RCC_I2S_CTRL_DIV1_Pos)               /*!< 0x0000001C */
#define RCC_I2S_CTRL_DIV1                RCC_I2S_CTRL_DIV1_Msk                           /*!<I2S DIV1 control   */
#define RCC_I2S_CTRL_DIV2_Pos            (5U)
#define RCC_I2S_CTRL_DIV2_Msk            (0x07UL << RCC_I2S_CTRL_DIV2_Pos)               /*!< 0x000000E0 */
#define RCC_I2S_CTRL_DIV2                RCC_I2S_CTRL_DIV2_Msk                           /*!<I2S DIV2 control   */

#define RCC_SYS_CTRL_CLK_SEL_Pos         (0U)
#define RCC_SYS_CTRL_CLK_SEL_Msk         (0x01UL << RCC_SYS_CTRL_CLK_SEL_Pos)            /*!< 0x00000001 */
#define RCC_SYS_CTRL_CLK_SEL             RCC_SYS_CTRL_CLK_SEL_Msk                        /*!<SYS CLK_SEL control   */
#define RCC_SYS_CTRL_CLK_EN_Pos          (4U)
#define RCC_SYS_CTRL_CLK_EN_Msk          (0x01UL << RCC_SYS_CTRL_CLK_EN_Pos)             /*!< 0x00000010 */
#define RCC_SYS_CTRL_CLK_EN              RCC_SYS_CTRL_CLK_EN_Msk                         /*!<SYS CLK_EN control   */

#define RCC_FD_CAN0_CTRL_CLK_EN_Pos      (0U)
#define RCC_FD_CAN0_CTRL_CLK_EN_Msk      (0x01UL << RCC_FD_CAN0_CTRL_CLK_EN_Pos)         /*!< 0x00000001 */
#define RCC_FD_CAN0_CTRL_CLK_EN          RCC_FD_CAN0_CTRL_CLK_EN_Msk                     /*!<FD_CAN0 CLK_EN control   */
#define RCC_FD_CAN0_CTRL_PRES_Pos        (1U)
#define RCC_FD_CAN0_CTRL_PRES_Msk        (0x03UL << RCC_FD_CAN0_CTRL_PRES_Pos)           /*!< 0x00000006 */
#define RCC_FD_CAN0_CTRL_PRES            RCC_FD_CAN0_CTRL_PRES_Msk                       /*!<FD_CAN0 PRES control   */
#define RCC_FD_CAN0_CTRL_FD_EN_Pos       (4U)
#define RCC_FD_CAN0_CTRL_FD_EN_Msk       (0x01UL << RCC_FD_CAN0_CTRL_FD_EN_Pos)          /*!< 0x00000010 */
#define RCC_FD_CAN0_CTRL_FD_EN           RCC_FD_CAN0_CTRL_FD_EN_Msk                      /*!<FD_CAN0 FD_EN control   */
#define RCC_FD_CAN1_CTRL_CLK_EN_Pos      (0U)
#define RCC_FD_CAN1_CTRL_CLK_EN_Msk      (0x01UL << RCC_FD_CAN1_CTRL_CLK_EN_Pos)         /*!< 0x00000001 */
#define RCC_FD_CAN1_CTRL_CLK_EN          RCC_FD_CAN1_CTRL_CLK_EN_Msk                     /*!<FD_CAN1 CLK_EN control   */
#define RCC_FD_CAN1_CTRL_PRES_Pos        (1U)
#define RCC_FD_CAN1_CTRL_PRES_Msk        (0x03UL << RCC_FD_CAN1_CTRL_PRES_Pos)           /*!< 0x00000006 */
#define RCC_FD_CAN1_CTRL_PRES            RCC_FD_CAN1_CTRL_PRES_Msk                       /*!<FD_CAN1 PRES control   */
#define RCC_FD_CAN1_CTRL_FD_EN_Pos       (4U)
#define RCC_FD_CAN1_CTRL_FD_EN_Msk       (0x01UL << RCC_FD_CAN1_CTRL_FD_EN_Pos)          /*!< 0x00000010 */
#define RCC_FD_CAN1_CTRL_FD_EN           RCC_FD_CAN1_CTRL_FD_EN_Msk                      /*!<FD_CAN1 FD_EN control   */

#define RCC_H264_CTRL_CLK_EN_Pos         (0U)
#define RCC_H264_CTRL_CLK_EN_Msk         (0x01UL << RCC_H264_CTRL_CLK_EN_Pos)            /*!< 0x00000001 */
#define RCC_H264_CTRL_CLK_EN             RCC_H264_CTRL_CLK_EN_Msk                        /*!<H264 CLK_EN control   */
#define RCC_H264_CTRL_PRES_Pos           (1U)
#define RCC_H264_CTRL_PRES_Msk           (0x03UL << RCC_H264_CTRL_PRES_Pos)              /*!< 0x00000006 */
#define RCC_H264_CTRL_PRES               RCC_H264_CTRL_PRES_Msk                          /*!<H264 PRES control   */

#define RCC_GPU_CTRL_PRES_Pos            (0U)
#define RCC_GPU_CTRL_PRES_Msk            (0x03UL << RCC_GPU_CTRL_PRES_Pos)               /*!< 0x00000003 */
#define RCC_GPU_CTRL_PRES                RCC_GPU_CTRL_PRES_Msk                           /*!<GPU PRES control   */
#define RCC_CPU0_CTRL_PRES_Pos           (0U)
#define RCC_CPU0_CTRL_PRES_Msk           (0x03UL << RCC_CPU0_CTRL_PRES_Pos)              /*!< 0x00000003 */
#define RCC_CPU0_CTRL_PRES               RCC_CPU0_CTRL_PRES_Msk                          /*!<CPU0 PRES control   */
#define RCC_CPU0_CTRL_DBG_CLK_EN_Pos     (2U)
#define RCC_CPU0_CTRL_DBG_CLK_EN_Msk     (0x01UL << RCC_CPU0_CTRL_DBG_CLK_EN_Pos)        /*!< 0x00000004 */
#define RCC_CPU0_CTRL_DBG_CLK_EN         RCC_CPU0_CTRL_DBG_CLK_EN_Msk                    /*!<CPU0 DBG_CLK_EN control   */

#define RCC_CPU1_CTRL_CLK_EN_Pos         (0U)
#define RCC_CPU1_CTRL_CLK_EN_Msk         (0x01UL << RCC_CPU1_CTRL_CLK_EN_Pos)            /*!< 0x00000001 */
#define RCC_CPU1_CTRL_CLK_EN             RCC_CPU1_CTRL_CLK_EN_Msk                        /*!<CPU1 CLK_EN control   */

#define RCC_QSPI_CTRL_CLK_EN_Pos         (0U)
#define RCC_QSPI_CTRL_CLK_EN_Msk         (0x01UL << RCC_QSPI_CTRL_CLK_EN_Pos)            /*!< 0x00000001 */
#define RCC_QSPI_CTRL_CLK_EN             RCC_QSPI_CTRL_CLK_EN_Msk                        /*!<CPU1 CLK_EN control   */
#define RCC_QSPI_CTRL_PRES_Pos           (1U)
#define RCC_QSPI_CTRL_PRES_Msk           (0x03UL << RCC_QSPI_CTRL_PRES_Pos)              /*!< 0x00000006 */
#define RCC_QSPI_CTRL_PRES               RCC_QSPI_CTRL_PRES_Msk                          /*!<CPU1 PRES control   */

#define RCC_CLK48_CTRL_PRES_Pos          (0U)
#define RCC_CLK48_CTRL_PRES_Msk          (0x03UL << RCC_CLK48_CTRL_PRES_Pos)             /*!< 0x00000003 */
#define RCC_CLK48_CTRL_PRES              RCC_CLK48_CTRL_PRES_Msk                         /*!<CLK48 PRES control   */

#define RCC_SD_CTRL_CMD_S0_DELAY_Pos     (0U)
#define RCC_SD_CTRL_CMD_S0_DELAY_Msk     (0x01UL << RCC_SD_CTRL_CMD_S0_DELAY_Pos)        /*!< 0x00000001 */
#define RCC_SD_CTRL_CMD_S0_DELAY         RCC_SD_CTRL_CMD_S0_DELAY_Msk                    /*!<SD CMD_S0_DELAY control   */
#define RCC_SD_CTRL_DAT_S0_DELAY_Pos     (1U)
#define RCC_SD_CTRL_DAT_S0_DELAY_Msk     (0x01UL << RCC_SD_CTRL_DAT_S0_DELAY_Pos)        /*!< 0x00000002 */
#define RCC_SD_CTRL_DAT_S0_DELAY         RCC_SD_CTRL_DAT_S0_DELAY_Msk                    /*!<SD DAT_S0_DELAY control   */
#define RCC_SD_CTRL_CMD_S1_DELAY_Pos     (2U)
#define RCC_SD_CTRL_CMD_S1_DELAY_Msk     (0x01UL << RCC_SD_CTRL_CMD_S1_DELAY_Pos)        /*!< 0x00000004 */
#define RCC_SD_CTRL_CMD_S1_DELAY         RCC_SD_CTRL_CMD_S1_DELAY_Msk                    /*!<SD CMD_S1_DELAY control   */
#define RCC_SD_CTRL_DAT_S1_DELAY_Pos     (3U)
#define RCC_SD_CTRL_DAT_S1_DELAY_Msk     (0x01UL << RCC_SD_CTRL_DAT_S1_DELAY_Pos)        /*!< 0x00000008 */
#define RCC_SD_CTRL_DAT_S1_DELAY         RCC_SD_CTRL_DAT_S1_DELAY_Msk                    /*!<SD DAT_S1_DELAY control   */

#define RCC_USB_CTRL_CLK_EN_Pos          (0U)
#define RCC_USB_CTRL_CLK_EN_Msk          (0x01UL << RCC_USB_CTRL_CLK_EN_Pos)             /*!< 0x00000001 */
#define RCC_USB_CTRL_CLK_EN              RCC_USB_CTRL_CLK_EN_Msk                         /*!<USB CLK_EN control   */
#define RCC_USB_CTRL_DMPULLDN_Pos        (1U)
#define RCC_USB_CTRL_DMPULLDN_Msk        (0x01UL << RCC_USB_CTRL_DMPULLDN_Pos)           /*!< 0x00000002 */
#define RCC_USB_CTRL_DMPULLDN            RCC_USB_CTRL_DMPULLDN_Msk                       /*!<USB DMPULLDN control   */
#define RCC_USB_CTRL_DMPU_LO_Pos         (2U)
#define RCC_USB_CTRL_DMPU_LO_Msk         (0x01UL << RCC_USB_CTRL_DMPU_LO_Pos)            /*!< 0x00000004 */
#define RCC_USB_CTRL_DMPU_LO             RCC_USB_CTRL_DMPU_LO_Msk                        /*!<USB DMPU_LO control   */
#define RCC_USB_CTRL_DMPU_Pos            (3U)
#define RCC_USB_CTRL_DMPU_Msk            (0x01UL << RCC_USB_CTRL_DMPU_Pos)               /*!< 0x00000008 */
#define RCC_USB_CTRL_DMPU                RCC_USB_CTRL_DMPU_Msk                           /*!<USB DMPU control   */
#define RCC_USB_CTRL_CID_Pos             (4U)
#define RCC_USB_CTRL_CID_Msk             (0x01UL << RCC_USB_CTRL_CID_Pos)                /*!< 0x00000010 */
#define RCC_USB_CTRL_CID                 RCC_USB_CTRL_CID_Msk                            /*!<USB CID control   */
#define RCC_USB_CTRL_VBUSLO_Pos          (5U)
#define RCC_USB_CTRL_VBUSLO_Msk          (0x01UL << RCC_USB_CTRL_VBUSLO_Pos)             /*!< 0x00000020 */
#define RCC_USB_CTRL_VBUSLO              RCC_USB_CTRL_VBUSLO_Msk                         /*!<USB VBUSLO control   */
#define RCC_USB_CTRL_VBUSSES_Pos         (6U)
#define RCC_USB_CTRL_VBUSSES_Msk         (0x01UL << RCC_USB_CTRL_VBUSSES_Pos)            /*!< 0x00000040 */
#define RCC_USB_CTRL_VBUSSES             RCC_USB_CTRL_VBUSSES_Msk                        /*!<USB VBUSSES control   */
#define RCC_USB_CTRL_VBUSVAL_Pos         (7U)
#define RCC_USB_CTRL_VBUSVAL_Msk         (0x01UL << RCC_USB_CTRL_VBUSVAL_Pos)            /*!< 0x00000080 */
#define RCC_USB_CTRL_VBUSVAL             RCC_USB_CTRL_VBUSVAL_Msk                        /*!<USB VBUSVAL control   */
#define RCC_USB_CTRL_PHY_MATCH_RES_Pos   (12U)
#define RCC_USB_CTRL_PHY_MATCH_RES_Msk   (0x07UL << RCC_USB_CTRL_PHY_MATCH_RES_Pos)      /*!< 0x00007000 */
#define RCC_USB_CTRL_PHY_MATCH_RES       RCC_USB_CTRL_PHY_MATCH_RES_Msk                  /*!<USB PHY_MATCH_RES control   */
#define RCC_USB_CTRL_FORCE_USB20_ID_LOW_Pos         (15U)
#define RCC_USB_CTRL_FORCE_USB20_ID_LOW_Msk         (0x01UL << RCC_USB_CTRL_FORCE_USB20_ID_LOW_Pos)             /*!< 0x00008000 */
#define RCC_USB_CTRL_FORCE_USB20_ID_LOW             RCC_USB_CTRL_FORCE_USB20_ID_LOW_Msk                         /*!<USB FORCE_USB20_ID_LOW control   */
#define RCC_USB_CTRL_12_CLK_EN_Pos       (16U)
#define RCC_USB_CTRL_12_CLK_EN_Msk       (0x01UL << RCC_USB_CTRL_12_CLK_EN_Pos)          /*!< 0x00010000 */
#define RCC_USB_CTRL_12_CLK_EN           RCC_USB_CTRL_12_CLK_EN_Msk                      /*!<USB 12_CLK_EN control   */
#define RCC_USB_CTRL_PHY_CLK_MODE_Pos    (17U)
#define RCC_USB_CTRL_PHY_CLK_MODE_Msk    (0x03UL << RCC_USB_CTRL_PHY_CLK_MODE_Pos)       /*!< 0x00060000 */
#define RCC_USB_CTRL_PHY_CLK_MODE        RCC_USB_CTRL_PHY_CLK_MODE_Msk                   /*!<USB PHY_CLK_MODE control   */
#define RCC_USB_CTRL_PHY_SQ_MODE_Pos     (19U)
#define RCC_USB_CTRL_PHY_SQ_MODE_Msk     (0x07UL << RCC_USB_CTRL_PHY_SQ_MODE_Pos)        /*!< 0x00380000 */
#define RCC_USB_CTRL_PHY_SQ_MODE         RCC_USB_CTRL_PHY_SQ_MODE_Msk                    /*!<USB PHY_SQ_MODE control   */
#define RCC_USB_CTRL_PHY_RREF_Pos        (22U)
#define RCC_USB_CTRL_PHY_RREF_Msk        (0x0FUL << RCC_USB_CTRL_PHY_RREF_Pos)           /*!< 0x03C00000 */
#define RCC_USB_CTRL_PHY_RREF            RCC_USB_CTRL_PHY_RREF_Msk                       /*!<USB PHY_RREF control   */
#define RCC_USB_CTRL_PHY_TF_SEL_Pos      (26U)
#define RCC_USB_CTRL_PHY_TF_SEL_Msk      (0x03UL << RCC_USB_CTRL_PHY_TF_SEL_Pos)         /*!< 0x0C000000 */
#define RCC_USB_CTRL_PHY_TF_SEL          RCC_USB_CTRL_PHY_TF_SEL_Msk                     /*!<USB PHY_TF_SEL control   */
#define RCC_USB_CTRL_PHY_IBIAS_SEL_Pos   (28U)
#define RCC_USB_CTRL_PHY_IBIAS_SEL_Msk   (0x03UL << RCC_USB_CTRL_PHY_IBIAS_SEL_Pos)      /*!< 0x30000000 */
#define RCC_USB_CTRL_PHY_IBIAS_SEL       RCC_USB_CTRL_PHY_IBIAS_SEL_Msk                  /*!<USB PHY_IBIAS_SEL control   */
#define RCC_USB_CTRL_OTG_SUSPENDM_Pos    (30U)
#define RCC_USB_CTRL_OTG_SUSPENDM_Msk    (0x01UL << RCC_USB_CTRL_OTG_SUSPENDM_Pos)       /*!< 0x40000000 */
#define RCC_USB_CTRL_OTG_SUSPENDM        RCC_USB_CTRL_OTG_SUSPENDM_Msk                   /*!<USB OTG_SUSPENDM control   */
#define RCC_USB_CTRL_FORCE_USB20_ID_HIGH_Pos    (31U)
#define RCC_USB_CTRL_FORCE_USB20_ID_HIGH_Msk    (0x01UL << RCC_USB_CTRL_FORCE_USB20_ID_HIGH_Pos)       /*!< 0x80000000 */
#define RCC_USB_CTRL_FORCE_USB20_ID_HIGH        RCC_USB_CTRL_FORCE_USB20_ID_HIGH_Msk                   /*!<USB FORCE_USB20_ID_HIGH control   */

#define RCC_GMAC_CTRL_INTF_SEL_Pos       (0U)
#define RCC_GMAC_CTRL_INTF_SEL_Msk       (0x01UL << RCC_GMAC_CTRL_INTF_SEL_Pos)          /*!< 0x00000001 */
#define RCC_GMAC_CTRL_INTF_SEL           RCC_GMAC_CTRL_INTF_SEL_Msk                      /*!<GMAC INTF_SEL control   */
#define RCC_GMAC_CTRL_FORCE_TCLK_Pos     (1U)
#define RCC_GMAC_CTRL_FORCE_TCLK_Msk     (0x01UL << RCC_GMAC_CTRL_FORCE_TCLK_Pos)        /*!< 0x00000002 */
#define RCC_GMAC_CTRL_FORCE_TCLK         RCC_GMAC_CTRL_FORCE_TCLK_Msk                    /*!<GMAC FORCE_TCLK control   */
#define RCC_GMAC_CTRL_TX_FORCE_NO_DELAY_Pos     (2U)
#define RCC_GMAC_CTRL_TX_FORCE_NO_DELAY_Msk     (0x01UL << RCC_GMAC_CTRL_TX_FORCE_NO_DELAY_Pos)        /*!< 0x00000004 */
#define RCC_GMAC_CTRL_TX_FORCE_NO_DELAY         RCC_GMAC_CTRL_TX_FORCE_NO_DELAY_Msk                    /*!<GMAC TX_FORCE_NO_DELAY control   */
#define RCC_GMAC_CTRL_TX_FORCE_DELAY_Pos        (3U)
#define RCC_GMAC_CTRL_TX_FORCE_DELAY_Msk        (0x01UL << RCC_GMAC_CTRL_TX_FORCE_DELAY_Pos)           /*!< 0x00000008 */
#define RCC_GMAC_CTRL_TX_FORCE_DELAY            RCC_GMAC_CTRL_TX_FORCE_DELAY_Msk                       /*!<GMAC TX_FORCE_DELAY control   */
#define RCC_GMAC_CTRL_RX_FORCE_NO_DELAY_Pos     (4U)
#define RCC_GMAC_CTRL_RX_FORCE_NO_DELAY_Msk     (0x01UL << RCC_GMAC_CTRL_RX_FORCE_NO_DELAY_Pos)        /*!< 0x00000010 */
#define RCC_GMAC_CTRL_RX_FORCE_NO_DELAY         RCC_GMAC_CTRL_RX_FORCE_NO_DELAY_Msk                    /*!<GMAC RX_FORCE_NO_DELAY control   */
#define RCC_GMAC_CTRL_RX_FORCE_DELAY_Pos        (5U)
#define RCC_GMAC_CTRL_RX_FORCE_DELAY_Msk        (0x01UL << RCC_GMAC_CTRL_RX_FORCE_DELAY_Pos)           /*!< 0x00000020 */
#define RCC_GMAC_CTRL_RX_FORCE_DELAY            RCC_GMAC_CTRL_RX_FORCE_DELAY_Msk                       /*!<GMAC RX_FORCE_DELAY control   */

#define RCC_SPI0_CTRL_PRES_Pos          (0U)
#define RCC_SPI0_CTRL_PRES_Msk          (0x07UL << RCC_SPI0_CTRL_PRES_Pos)               /*!< 0x00000007 */
#define RCC_SPI0_CTRL_PRES              RCC_SPI0_CTRL_PRES_Msk                           /*!<SPI0 PRES control   */
#define RCC_SPI1_CTRL_PRES_Pos          (0U)
#define RCC_SPI1_CTRL_PRES_Msk          (0x07UL << RCC_SPI1_CTRL_PRES_Pos)               /*!< 0x00000007 */
#define RCC_SPI1_CTRL_PRES              RCC_SPI1_CTRL_PRES_Msk                           /*!<SPI1 PRES control   */
#define RCC_SPI2_CTRL_PRES_Pos          (0U)
#define RCC_SPI2_CTRL_PRES_Msk          (0x07UL << RCC_SPI2_CTRL_PRES_Pos)               /*!< 0x00000007 */
#define RCC_SPI2_CTRL_PRES              RCC_SPI2_CTRL_PRES_Msk                           /*!<SPI2 PRES control   */
#define RCC_SPI3_CTRL_PRES_Pos          (0U)
#define RCC_SPI3_CTRL_PRES_Msk          (0x07UL << RCC_SPI3_CTRL_PRES_Pos)               /*!< 0x00000007 */
#define RCC_SPI3_CTRL_PRES              RCC_SPI3_CTRL_PRES_Msk                           /*!<SPI3 PRES control   */
#define RCC_SPI4_CTRL_PRES_Pos          (0U)
#define RCC_SPI4_CTRL_PRES_Msk          (0x07UL << RCC_SPI4_CTRL_PRES_Pos)               /*!< 0x00000007 */
#define RCC_SPI4_CTRL_PRES              RCC_SPI4_CTRL_PRES_Msk                           /*!<SPI4 PRES control   */

#define RCC_I2C0_CTRL_CLKEN_Pos          (0U)
#define RCC_I2C0_CTRL_CLKEN_Msk          (0x01UL << RCC_I2C0_CTRL_CLKEN_Pos)             /*!< 0x00000001 */
#define RCC_I2C0_CTRL_CLKEN              RCC_I2C0_CTRL_CLKEN_Msk                         /*!<I2C0 CLKEN control   */
#define RCC_I2C1_CTRL_CLKEN_Pos          (0U)
#define RCC_I2C1_CTRL_CLKEN_Msk          (0x01UL << RCC_I2C1_CTRL_CLKEN_Pos)             /*!< 0x00000001 */
#define RCC_I2C1_CTRL_CLKEN              RCC_I2C1_CTRL_CLKEN_Msk                         /*!<I2C1 CLKEN control   */
#define RCC_I2C2_CTRL_CLKEN_Pos          (0U)
#define RCC_I2C2_CTRL_CLKEN_Msk          (0x01UL << RCC_I2C2_CTRL_CLKEN_Pos)             /*!< 0x00000001 */
#define RCC_I2C2_CTRL_CLKEN              RCC_I2C2_CTRL_CLKEN_Msk                         /*!<I2C2 CLKEN control   */
#define RCC_I2C3_CTRL_CLKEN_Pos          (0U)
#define RCC_I2C3_CTRL_CLKEN_Msk          (0x01UL << RCC_I2C3_CTRL_CLKEN_Pos)             /*!< 0x00000001 */
#define RCC_I2C3_CTRL_CLKEN              RCC_I2C3_CTRL_CLKEN_Msk                         /*!<I2C3 CLKEN control   */

#define RCC_NO_DLA_RAM_CTRL_Pos          (0U)
#define RCC_NO_DLA_RAM_CTRL_Msk          (0x01UL << RCC_NO_DLA_RAM_CTRL_Pos)             /*!< 0x00000001 */
#define RCC_NO_DLA_RAM_CTRL              RCC_NO_DLA_RAM_CTRL_Msk                         /*!<NO DLA RAM  control   */

#define RCC_CAN0_CTRL_CLKEN_Pos          (0U)
#define RCC_CAN0_CTRL_CLKEN_Msk          (0x01UL << RCC_CAN0_CTRL_CLKEN_Pos)             /*!< 0x00000001 */
#define RCC_CAN0_CTRL_CLKEN              RCC_CAN0_CTRL_CLKEN_Msk                         /*!<CAN0 CLKEN  control   */
#define RCC_CAN1_CTRL_CLKEN_Pos          (0U)
#define RCC_CAN1_CTRL_CLKEN_Msk          (0x01UL << RCC_CAN1_CTRL_CLKEN_Pos)             /*!< 0x00000001 */
#define RCC_CAN1_CTRL_CLKEN              RCC_CAN1_CTRL_CLKEN_Msk                         /*!<CAN1 CLKEN  control   */

#define RCC_CPU1_NMI_CTRL_Pos            (0U)
#define RCC_CPU1_NMI_CTRL_Msk            (0x01UL << RCC_CPU1_NMI_CTRL_Pos)               /*!< 0x00000001 */
#define RCC_CPU1_NMI_CTRL                RCC_CPU1_NMI_CTRL_Msk                           /*!<CPU1 NMI  control   */

#define RCC_CLKOUT_CTRL_SEL_Pos          (0U)
#define RCC_CLKOUT_CTRL_SEL_Msk          (0x1FUL << RCC_CLKOUT_CTRL_SEL_Pos)             /*!< 0x0000001F */
#define RCC_CLKOUT_CTRL_SEL              RCC_CLKOUT_CTRL_SEL_Msk                         /*!<CLKOUT SEL  control   */
#define RCC_CLKOUT_CTRL_PRES_Pos         (16U)
#define RCC_CLKOUT_CTRL_PRES_Msk         (0x07UL << RCC_CLKOUT_CTRL_PRES_Pos)            /*!< 0x00070000 */
#define RCC_CLKOUT_CTRL_PRES             RCC_CLKOUT_CTRL_PRES_Msk                        /*!<CLKOUT PRES  control   */

#define RCC_RSTN_CTRL_DDR_Pos            (0U)
#define RCC_RSTN_CTRL_DDR_Msk            (0x01UL << RCC_RSTN_CTRL_DDR_Pos)               /*!< 0x00000001 */
#define RCC_RSTN_CTRL_DDR                RCC_RSTN_CTRL_DDR_Msk                           /*!<RSTN DDR  control   */
#define RCC_RSTN_CTRL_I2S_Pos            (1U)
#define RCC_RSTN_CTRL_I2S_Msk            (0x01UL << RCC_RSTN_CTRL_I2S_Pos)               /*!< 0x00000002 */
#define RCC_RSTN_CTRL_I2S                RCC_RSTN_CTRL_I2S_Msk                           /*!<RSTN I2S  control   */
#define RCC_RSTN_CTRL_FD_CAN0_Pos        (2U)
#define RCC_RSTN_CTRL_FD_CAN0_Msk        (0x01UL << RCC_RSTN_CTRL_FD_CAN0_Pos)           /*!< 0x00000004 */
#define RCC_RSTN_CTRL_FD_CAN0            RCC_RSTN_CTRL_FD_CAN0_Msk                       /*!<RSTN FD_CAN0  control   */
#define RCC_RSTN_CTRL_FD_CAN1_Pos        (3U)
#define RCC_RSTN_CTRL_FD_CAN1_Msk        (0x01UL << RCC_RSTN_CTRL_FD_CAN1_Pos)           /*!< 0x00000008 */
#define RCC_RSTN_CTRL_FD_CAN1            RCC_RSTN_CTRL_FD_CAN1_Msk                       /*!<RSTN FD_CAN1  control   */
#define RCC_RSTN_CTRL_H264_Pos           (4U)
#define RCC_RSTN_CTRL_H264_Msk           (0x01UL << RCC_RSTN_CTRL_H264_Pos)              /*!< 0x00000010 */
#define RCC_RSTN_CTRL_H264               RCC_RSTN_CTRL_H264_Msk                          /*!<RSTN H264  control   */
#define RCC_RSTN_CTRL_QSPI_Pos           (5U)
#define RCC_RSTN_CTRL_QSPI_Msk           (0x01UL << RCC_RSTN_CTRL_QSPI_Pos)              /*!< 0x00000020 */
#define RCC_RSTN_CTRL_QSPI               RCC_RSTN_CTRL_QSPI_Msk                          /*!<RSTN QSPI  control   */
#define RCC_RSTN_CTRL_SD_Pos             (6U)
#define RCC_RSTN_CTRL_SD_Msk             (0x01UL << RCC_RSTN_CTRL_SD_Pos)                /*!< 0x00000040 */
#define RCC_RSTN_CTRL_SD                 RCC_RSTN_CTRL_SD_Msk                            /*!<RSTN SD  control   */
#define RCC_RSTN_CTRL_USB_Pos            (7U)
#define RCC_RSTN_CTRL_USB_Msk            (0x01UL << RCC_RSTN_CTRL_USB_Pos)               /*!< 0x00000080 */
#define RCC_RSTN_CTRL_USB                RCC_RSTN_CTRL_USB_Msk                           /*!<RSTN USB  control   */
#define RCC_RSTN_CTRL_SPI0_Pos           (8U)
#define RCC_RSTN_CTRL_SPI0_Msk           (0x01UL << RCC_RSTN_CTRL_SPI0_Pos)              /*!< 0x00000100 */
#define RCC_RSTN_CTRL_SPI0               RCC_RSTN_CTRL_SPI0_Msk                          /*!<RSTN SPI0  control   */
#define RCC_RSTN_CTRL_SPI1_Pos           (9U)
#define RCC_RSTN_CTRL_SPI1_Msk           (0x01UL << RCC_RSTN_CTRL_SPI1_Pos)              /*!< 0x00000200 */
#define RCC_RSTN_CTRL_SPI1               RCC_RSTN_CTRL_SPI1_Msk                          /*!<RSTN SPI1  control   */
#define RCC_RSTN_CTRL_SPI2_Pos           (10U)
#define RCC_RSTN_CTRL_SPI2_Msk           (0x01UL << RCC_RSTN_CTRL_SPI2_Pos)              /*!< 0x00000400 */
#define RCC_RSTN_CTRL_SPI2               RCC_RSTN_CTRL_SPI2_Msk                          /*!<RSTN SPI2  control   */
#define RCC_RSTN_CTRL_SPI3_Pos           (11U)
#define RCC_RSTN_CTRL_SPI3_Msk           (0x01UL << RCC_RSTN_CTRL_SPI3_Pos)              /*!< 0x00000800 */
#define RCC_RSTN_CTRL_SPI3               RCC_RSTN_CTRL_SPI3_Msk                          /*!<RSTN SPI3  control   */
#define RCC_RSTN_CTRL_SPI4_Pos           (12U)
#define RCC_RSTN_CTRL_SPI4_Msk           (0x01UL << RCC_RSTN_CTRL_SPI4_Pos)              /*!< 0x00001000 */
#define RCC_RSTN_CTRL_SPI4               RCC_RSTN_CTRL_SPI4_Msk                          /*!<RSTN SPI4  control   */
#define RCC_RSTN_CTRL_DISP_Pos           (13U)
#define RCC_RSTN_CTRL_DISP_Msk           (0x01UL << RCC_RSTN_CTRL_DISP_Pos)              /*!< 0x00002000 */
#define RCC_RSTN_CTRL_DISP               RCC_RSTN_CTRL_DISP_Msk                          /*!<RSTN DISP  control   */
#define RCC_RSTN_CTRL_I2C0_Pos           (14U)
#define RCC_RSTN_CTRL_I2C0_Msk           (0x01UL << RCC_RSTN_CTRL_I2C0_Pos)              /*!< 0x00004000 */
#define RCC_RSTN_CTRL_I2C0               RCC_RSTN_CTRL_I2C0_Msk                          /*!<RSTN I2C0  control   */
#define RCC_RSTN_CTRL_I2C1_Pos           (15U)
#define RCC_RSTN_CTRL_I2C1_Msk           (0x01UL << RCC_RSTN_CTRL_I2C1_Pos)              /*!< 0x00008000 */
#define RCC_RSTN_CTRL_I2C1               RCC_RSTN_CTRL_I2C1_Msk                          /*!<RSTN I2C1  control   */
#define RCC_RSTN_CTRL_I2C2_Pos           (16U)
#define RCC_RSTN_CTRL_I2C2_Msk           (0x01UL << RCC_RSTN_CTRL_I2C2_Pos)              /*!< 0x00010000 */
#define RCC_RSTN_CTRL_I2C2               RCC_RSTN_CTRL_I2C2_Msk                          /*!<RSTN I2C2  control   */
#define RCC_RSTN_CTRL_I2C3_Pos           (17U)
#define RCC_RSTN_CTRL_I2C3_Msk           (0x01UL << RCC_RSTN_CTRL_I2C3_Pos)              /*!< 0x00020000 */
#define RCC_RSTN_CTRL_I2C3               RCC_RSTN_CTRL_I2C3_Msk                          /*!<RSTN I2C3  control   */
#define RCC_RSTN_CTRL_CAN0_Pos           (18U)
#define RCC_RSTN_CTRL_CAN0_Msk           (0x01UL << RCC_RSTN_CTRL_CAN0_Pos)              /*!< 0x00040000 */
#define RCC_RSTN_CTRL_CAN0               RCC_RSTN_CTRL_CAN0_Msk                          /*!<RSTN CAN0  control   */
#define RCC_RSTN_CTRL_CAN1_Pos           (19U)
#define RCC_RSTN_CTRL_CAN1_Msk           (0x01UL << RCC_RSTN_CTRL_CAN1_Pos)              /*!< 0x00080000 */
#define RCC_RSTN_CTRL_CAN1               RCC_RSTN_CTRL_CAN1_Msk                          /*!<RSTN CAN1  control   */
#define RCC_RSTN_CTRL_DC_Pos             (20U)
#define RCC_RSTN_CTRL_DC_Msk             (0x01UL << RCC_RSTN_CTRL_DC_Pos)                /*!< 0x00100000 */
#define RCC_RSTN_CTRL_DC                 RCC_RSTN_CTRL_DC_Msk                            /*!<RSTN DC  control   */
#define RCC_RSTN_CTRL_USB2_Pos           (23U)
#define RCC_RSTN_CTRL_USB2_Msk           (0x01UL << RCC_RSTN_CTRL_USB2_Pos)              /*!< 0x00800000 */
#define RCC_RSTN_CTRL_USB2               RCC_RSTN_CTRL_USB2_Msk                          /*!<RSTN USB2  control   */
#define RCC_RSTN_CTRL_CPU1_Pos           (30U)
#define RCC_RSTN_CTRL_CPU1_Msk           (0x01UL << RCC_RSTN_CTRL_CPU1_Pos)              /*!< 0x40000000 */
#define RCC_RSTN_CTRL_CPU1               RCC_RSTN_CTRL_CPU1_Msk                          /*!<RSTN CPU1  control   */
#define RCC_RSTN_CTRL_SW_Pos             (31U)
#define RCC_RSTN_CTRL_SW_Msk             (0x01UL << RCC_RSTN_CTRL_SW_Pos)                /*!< 0x80000000 */
#define RCC_RSTN_CTRL_SW                 RCC_RSTN_CTRL_SW_Msk                            /*!<RSTN SW  control   */

#define RCC_ROM_CTRL_PGEN_Pos            (0U)
#define RCC_ROM_CTRL_PGEN_Msk            (0x01UL << RCC_ROM_CTRL_PGEN_Pos)               /*!< 0x00000001 */
#define RCC_ROM_CTRL_PGEN                RCC_ROM_CTRL_PGEN_Msk                           /*!<ROM PGEN  control   */
#define RCC_WDG_CTRL_SPEEDUP_Pos         (0U)
#define RCC_WDG_CTRL_SPEEDUP_Msk         (0x01UL << RCC_WDG_CTRL_SPEEDUP_Pos)            /*!< 0x00000001 */
#define RCC_WDG_CTRL_SPEEDUP             RCC_WDG_CTRL_SPEEDUP_Msk                        /*!<WDG SPEEDUP  control   */
#define RCC_ADC0_CTRL_PRES_Pos           (0U)
#define RCC_ADC0_CTRL_PRES_Msk           (0x07UL << RCC_ADC0_CTRL_PRES_Pos)              /*!< 0x00000007 */
#define RCC_ADC0_CTRL_PRES               RCC_ADC0_CTRL_PRES_Msk                          /*!<ADC0 PRES  control   */
#define RCC_ADC1_CTRL_PRES_Pos           (0U)
#define RCC_ADC1_CTRL_PRES_Msk           (0x07UL << RCC_ADC1_CTRL_PRES_Pos)              /*!< 0x00000007 */
#define RCC_ADC1_CTRL_PRES               RCC_ADC1_CTRL_PRES_Msk                          /*!<ADC1 PRES  control   */
#define RCC_MOTOR_CTRL_PRES_Pos          (0U)
#define RCC_MOTOR_CTRL_PRES_Msk          (0x07UL << RCC_MOTOR_CTRL_PRES_Pos)             /*!< 0x00000007 */
#define RCC_MOTOR_CTRL_PRES              RCC_MOTOR_CTRL_PRES_Msk                         /*!<MOTOR PRES  control   */

#define RCC_WRITE_PROTECT_CTRL           (0x504F4646)                                    /*!< 写保护关闭*/

/******************************************************************************/
/*                                                                            */
/*                Secure Digital Input and Output                             */
/*                                                                            */
/******************************************************************************/
/******************  Bit definition for HRS0 register  ******************/
#define SD_GIR_SWR_Pos         (0)
#define SD_GIR_SWR_Msk         (0x01UL << SD_GIR_SWR_Pos)       /*!< 0x00000001 */
#define SD_GIR_SWR             SD_GIR_SWR_Msk                   /*!< Software reset. */
#define SD_GIR_S0AV_Pos        (16)
#define SD_GIR_S0AV_Msk        (0x01UL << SD_GIR_S0AV_Pos)      /*!< 0x00010000 */
#define SD_GIR_S0AV            SD_GIR_S0AV_Msk                  /*!< Slot #0 available. */
#define SD_GIR_S1AV_Pos        (17)
#define SD_GIR_S1AV_Msk        (0x01UL << SD_GIR_S1AV_Pos)      /*!< 0x00020000 */
#define SD_GIR_S1AV            SD_GIR_S1AV_Msk                  /*!< Slot #1 available. */
#define SD_GIR_S2AV_Pos        (18)
#define SD_GIR_S2AV_Msk        (0x01UL << SD_GIR_S2AV_Pos)      /*!< 0x00040000 */
#define SD_GIR_S2AV            SD_GIR_S2AV_Msk                  /*!< Slot #2 available. */
#define SD_GIR_S3AV_Pos        (19)
#define SD_GIR_S3AV_Msk        (0x01UL << SD_GIR_S3AV_Pos)      /*!< 0x00080000 */
#define SD_GIR_S3AV            SD_GIR_S3AV_Msk                  /*!< Slot #3 available. */
#define SD_GIR_S0MMC8_Pos      (24)
#define SD_GIR_S0MMC8_Msk      (0x01UL << SD_GIR_S0MMC8_Pos)    /*!< 0x01000000 */
#define SD_GIR_S0MMC8          SD_GIR_S0MMC8_Msk                /*!< MMC-8 mode on slot #0. */
#define SD_GIR_S1MMC8_Pos      (25)
#define SD_GIR_S1MMC8_Msk      (0x01UL << SD_GIR_S1MMC8_Pos)    /*!< 0x02000000 */
#define SD_GIR_S1MMC8          SD_GIR_S1MMC8_Msk                /*!< MMC-8 mode on slot #1. */
#define SD_GIR_S2MMC8_Pos      (26)
#define SD_GIR_S2MMC8_Msk      (0x01UL << SD_GIR_S2MMC8_Pos)    /*!< 0x04000000 */
#define SD_GIR_S2MMC8          SD_GIR_S2MMC8_Msk                /*!< MMC-8 mode on slot #2. */
#define SD_GIR_S3MMC8_Pos      (27)
#define SD_GIR_S3MMC8_Msk      (0x01UL << SD_GIR_S3MMC8_Pos)    /*!< 0x08000000 */
#define SD_GIR_S3MMC8          SD_GIR_S3MMC8_Msk                /*!< MMC-8 mode on slot #3. */
#define SD_GIR_S0DDR_Pos       (28)
#define SD_GIR_S0DDR_Msk       (0x01UL << SD_GIR_S0DDR_Pos)     /*!< 0x10000000 */
#define SD_GIR_S0DDR           SD_GIR_S0DDR_Msk                 /*!< DDR mode on slot #0. */
#define SD_GIR_S1DDR_Pos       (29)
#define SD_GIR_S1DDR_Msk       (0x01UL << SD_GIR_S1DDR_Pos)     /*!< 0x20000000 */
#define SD_GIR_S1DDR           SD_GIR_S1DDR_Msk                 /*!< DDR mode on slot #1. */
#define SD_GIR_S2DDR_Pos       (30)
#define SD_GIR_S2DDR_Msk       (0x01UL << SD_GIR_S2DDR_Pos)     /*!< 0x40000000 */
#define SD_GIR_S2DDR           SD_GIR_S2DDR_Msk                 /*!< DDR mode on slot #2. */
#define SD_GIR_S3DDR_Pos       (31)
#define SD_GIR_S3DDR_Msk       (0x01UL << SD_GIR_S3DDR_Pos)     /*!< 0x80000000 */
#define SD_GIR_S3DDR           SD_GIR_S3DDR_Msk                 /*!< DDR mode on slot #3. */
/******************  Bit definition for HRS1 register  ******************/
#define SD_DSR_DP_Pos          (0)
#define SD_DSR_DP_Msk          (0xFFFFFFUL << SD_DSR_DP_Pos)    /*!< 0x00FFFFFF */
#define SD_DSR_DP              SD_DSR_DP_Msk                    /*!< Debounce Period. */
/******************  Bit definition for HRS2 register  ******************/
#define SD_BSR_PBL_Pos         (0)
#define SD_BSR_PBL_Msk         (0xFUL << SD_BSR_PBL_Pos)        /*!< 0x0000000F */
#define SD_BSR_PBL             SD_BSR_PBL_Msk                   /*!< Programmable Burst Length. */
/******************  Bit definition for HRS20 register  ******************/
#define SD_CPRM_SR_CPRM_CMD_Pos         (0)
#define SD_CPRM_SR_CPRM_CMD_Msk         (0xFUL << SD_CPRM_SR_CPRM_CMD_Pos)          /*!< 0x0000000F */
#define SD_CPRM_SR_CPRM_CMD             SD_CPRM_SR_CPRM_CMD_Msk                     /*!< CPRM command. */
#define SD_CPRM_SR_CPRM_HALT_Pos        (6)
#define SD_CPRM_SR_CPRM_HALT_Msk        (0x1UL << SD_CPRM_SR_CPRM_HALT_Pos)         /*!< 0x00000040 */
#define SD_CPRM_SR_CPRM_HALT            SD_CPRM_SR_CPRM_HALT_Msk                    /*!< CPRM halt. */
#define SD_CPRM_SR_CPRM_EN_Pos          (7)
#define SD_CPRM_SR_CPRM_EN_Msk          (0x1UL << SD_CPRM_SR_CPRM_EN_Pos)           /*!< 0x00000080 */
#define SD_CPRM_SR_CPRM_EN              SD_CPRM_SR_CPRM_EN_Msk                      /*!< CPRM enable. */
#define SD_CPRM_SR_CPRM_CCI_IN_Pos      (8)
#define SD_CPRM_SR_CPRM_CCI_IN_Msk      (0xFFUL << SD_CPRM_SR_CPRM_CCI_IN_Pos)      /*!< 0x0000FF00 */
#define SD_CPRM_SR_CPRM_CCI_IN          SD_CPRM_SR_CPRM_CCI_IN_Msk                  /*!< Copy Control Information Input. */
#define SD_CPRM_SR_CPRM_CCI_OUT_Pos     (16)
#define SD_CPRM_SR_CPRM_CCI_OUT_Msk     (0xFFUL << SD_CPRM_SR_CPRM_CCI_OUT_Pos)     /*!< 0x00FF0000 */
#define SD_CPRM_SR_CPRM_CCI_OUT         SD_CPRM_SR_CPRM_CCI_OUT_Msk                 /*!< Copy Control Information Output. */
#define SD_CPRM_SR_CPRMCE_Pos           (29)
#define SD_CPRM_SR_CPRMCE_Msk           (0x1UL << SD_CPRM_SR_CPRMCE_Pos)            /*!< 0x20000000 */
#define SD_CPRM_SR_CPRMCE               SD_CPRM_SR_CPRMCE_Msk                       /*!< CPRM clock enable. */
#define SD_CPRM_SR_CPRMCS_Pos           (30)
#define SD_CPRM_SR_CPRMCS_Msk           (0x1UL << SD_CPRM_SR_CPRMCS_Pos)            /*!< 0x40000000 */
#define SD_CPRM_SR_CPRMCS               SD_CPRM_SR_CPRMCS_Msk                       /*!< CPRM clock stable. */
#define SD_CPRM_SR_CPRM_BUSY_Pos        (31)
#define SD_CPRM_SR_CPRM_BUSY_Msk        (0x1UL << SD_CPRM_SR_CPRM_BUSY_Pos)         /*!< 0x80000000 */
#define SD_CPRM_SR_CPRM_BUSY            SD_CPRM_SR_CPRM_BUSY_Msk                    /*!< CPRM busy. */
/******************  Bit definition for HRS21 register  ******************/
#define SD_CPRM_CBC_SR_SD_BIND_BLOCK_Pos     (16)
#define SD_CPRM_CBC_SR_SD_BIND_BLOCK_Msk     (0x1FUL << SD_CPRM_CBC_SR_SD_BIND_BLOCK_Pos)     /*!< 0x001F0000 */
#define SD_CPRM_CBC_SR_SD_BIND_BLOCK         SD_CPRM_CBC_SR_SD_BIND_BLOCK_Msk                 /*!< CBC block size. */
#define SD_CPRM_CBC_SR_SD_BIND_HEADER_Pos    (0)
#define SD_CPRM_CBC_SR_SD_BIND_HEADER_Msk    (0xFUL << SD_CPRM_CBC_SR_SD_BIND_HEADER_Pos)     /*!< 0x0000000F */
#define SD_CPRM_CBC_SR_SD_BIND_HEADER        SD_CPRM_CBC_SR_SD_BIND_HEADER_Msk                /*!< Unencrypted header size. */
/******************  Bit definition for SRS1 register  ******************/
#define SD_BLOCK_CSR_TBS_Pos      (0)
#define SD_BLOCK_CSR_TBS_Msk      (0xFFFUL << SD_BLOCK_CSR_TBS_Pos)       /*!< 0x00000FFF */
#define SD_BLOCK_CSR_TBS          SD_BLOCK_CSR_TBS_Msk                    /*!< Transfer Block Size. */
#define SD_BLOCK_CSR_HDMABB_Pos   (12)
#define SD_BLOCK_CSR_HDMABB_Msk   (0x7UL << SD_BLOCK_CSR_HDMABB_Pos)      /*!< 0x00007000 */
#define SD_BLOCK_CSR_HDMABB       SD_BLOCK_CSR_HDMABB_Msk                 /*!< Host DMA Buffer Boundary. */
#define SD_BLOCK_CSR_BCCT_Pos     (16)
#define SD_BLOCK_CSR_BCCT_Msk     (0xFFFFUL << SD_BLOCK_CSR_BCCT_Pos)     /*!< 0xFFFF0000 */
#define SD_BLOCK_CSR_BCCT         SD_BLOCK_CSR_BCCT_Msk                   /*!< Blocks Count For Current Transfer. */
/******************  Bit definition for SRS3 register  ******************/
#define SD_TMR_CIR_DMAE_Pos       (0)
#define SD_TMR_CIR_DMAE_Msk       (0x1UL << SD_TMR_CIR_DMAE_Pos)          /*!< 0x00000001 */
#define SD_TMR_CIR_DMAE           SD_TMR_CIR_DMAE_Msk                     /*!< DMA Enable. */
#define SD_TMR_CIR_BCE_Pos        (1)
#define SD_TMR_CIR_BCE_Msk        (0x1UL << SD_TMR_CIR_BCE_Pos)           /*!< 0x00000002 */
#define SD_TMR_CIR_BCE            SD_TMR_CIR_BCE_Msk                      /*!< Block Count Enable. */
#define SD_TMR_CIR_ACE_Pos        (2)
#define SD_TMR_CIR_ACE_Msk        (0x3UL << SD_TMR_CIR_ACE_Pos)           /*!< 0x000000C0 */
#define SD_TMR_CIR_ACE            SD_TMR_CIR_ACE_Msk                      /*!< Auto CMD Enable. */
#define SD_TMR_CIR_DTDS_Pos       (4)
#define SD_TMR_CIR_DTDS_Msk       (0x1UL << SD_TMR_CIR_DTDS_Pos)          /*!< 0x00000010 */
#define SD_TMR_CIR_DTDS           SD_TMR_CIR_DTDS_Msk                     /*!< Data Transfer Direction Select. */
#define SD_TMR_CIR_MSBS_Pos       (5)
#define SD_TMR_CIR_MSBS_Msk       (0x1UL << SD_TMR_CIR_MSBS_Pos)          /*!< 0x00000020 */
#define SD_TMR_CIR_MSBS           SD_TMR_CIR_MSBS_Msk                     /*!< Multi/Single Block Select. */
#define SD_TMR_CIR_RTS_Pos        (16)
#define SD_TMR_CIR_RTS_Msk        (0x3UL << SD_TMR_CIR_RTS_Pos)           /*!< 0x00030000 */
#define SD_TMR_CIR_RTS            SD_TMR_CIR_RTS_Msk                      /*!< Response Type Select. */
#define SD_TMR_CIR_CRCCE_Pos      (19)
#define SD_TMR_CIR_CRCCE_Msk      (0x1UL << SD_TMR_CIR_CRCCE_Pos)         /*!< 0x00080000 */
#define SD_TMR_CIR_CRCCE          SD_TMR_CIR_CRCCE_Msk                    /*!< Command CRC Check Enable. */
#define SD_TMR_CIR_CICE_Pos       (20)
#define SD_TMR_CIR_CICE_Msk       (0x1UL << SD_TMR_CIR_CICE_Pos)          /*!< 0x00100000 */
#define SD_TMR_CIR_CICE           SD_TMR_CIR_CICE_Msk                     /*!< Command Index Check Enable. */
#define SD_TMR_CIR_DPS_Pos        (21)
#define SD_TMR_CIR_DPS_Msk        (0x1UL << SD_TMR_CIR_DPS_Pos)           /*!< 0x00200000 */
#define SD_TMR_CIR_DPS            SD_TMR_CIR_DPS_Msk                      /*!< Data Present Select. */
#define SD_TMR_CIR_CT_Pos         (22)
#define SD_TMR_CIR_CT_Msk         (0x3UL << SD_TMR_CIR_CT_Pos)            /*!< 0x00C00000 */
#define SD_TMR_CIR_CT             SD_TMR_CIR_CT_Msk                       /*!< Command Type. */
#define SD_TMR_CIR_CI_Pos         (24)
#define SD_TMR_CIR_CI_Msk         (0x3FUL << SD_TMR_CIR_CI_Pos)           /*!< 0x3F000000 */
#define SD_TMR_CIR_CI             SD_TMR_CIR_CI_Msk                       /*!< Command Index. */
/******************  Bit definition for SRS9 register  ******************/
#define SD_PSR_CICMD_Pos          (0)
#define SD_PSR_CICMD_Msk          (0x1UL << SD_PSR_CICMD_Pos)             /*!< 0x00000001 */
#define SD_PSR_CICMD              SD_PSR_CICMD_Msk                        /*!< Command Inhibit CMD. */
#define SD_PSR_CIDAT_Pos          (1)
#define SD_PSR_CIDAT_Msk          (0x1UL << SD_PSR_CIDAT_Pos)             /*!< 0x00000002 */
#define SD_PSR_CIDAT              SD_PSR_CIDAT_Msk                        /*!< Command Inhibit DAT. */
#define SD_PSR_DATLA_Pos          (2)
#define SD_PSR_DATLA_Msk          (0x1UL << SD_PSR_DATLA_Pos)             /*!< 0x00000004 */
#define SD_PSR_DATLA              SD_PSR_DATLA_Msk                        /*!< DAT Line Active. */
#define SD_PSR_RTNGR_Pos          (3)
#define SD_PSR_RTNGR_Msk          (0x1UL << SD_PSR_RTNGR_Pos)             /*!< 0x00000008 */
#define SD_PSR_RTNGR              SD_PSR_RTNGR_Msk                        /*!< Re-Tuning Request. */
#define SD_PSR_WTA_Pos            (8)
#define SD_PSR_WTA_Msk            (0x1UL << SD_PSR_WTA_Pos)               /*!< 0x00000100 */
#define SD_PSR_WTA                SD_PSR_WTA_Msk                          /*!< Read Transfer Active. */
#define SD_PSR_RTA_Pos            (9)
#define SD_PSR_RTA_Msk            (0x1UL << SD_PSR_RTA_Pos)               /*!< 0x00000200 */
#define SD_PSR_RTA                SD_PSR_RTA_Msk                          /*!< Read Transfer Active. */
#define SD_PSR_BWE_Pos            (10)
#define SD_PSR_BWE_Msk            (0x1UL << SD_PSR_BWE_Pos)               /*!< 0x00000400 */
#define SD_PSR_BWE                SD_PSR_BWE_Msk                          /*!< Buffer Write Enable. */
#define SD_PSR_BRE_Pos            (11)
#define SD_PSR_BRE_Msk            (0x1UL << SD_PSR_BRE_Pos)               /*!< 0x00000800 */
#define SD_PSR_BRE                SD_PSR_BRE_Msk                          /*!< Buffer Read Enable. */
#define SD_PSR_CI_Pos             (16)
#define SD_PSR_CI_Msk             (0x1UL << SD_PSR_CI_Pos)                /*!< 0x00010000 */
#define SD_PSR_CI                 SD_PSR_CI_Msk                           /*!< Card Inserted. */
#define SD_PSR_CSS_Pos            (17)
#define SD_PSR_CSS_Msk            (0x1UL << SD_PSR_CSS_Pos)               /*!< 0x00020000 */
#define SD_PSR_CSS                SD_PSR_CSS_Msk                          /*!< Card State Stable. */
#define SD_PSR_CDL_Pos            (18)
#define SD_PSR_CDL_Msk            (0x1UL << SD_PSR_CDL_Pos)               /*!< 0x00040000 */
#define SD_PSR_CDL                SD_PSR_CDL_Msk                          /*!< Card Detect Pin Level. */
#define SD_PSR_WPSL_Pos           (19)
#define SD_PSR_WPSL_Msk           (0x1UL << SD_PSR_WPSL_Pos)              /*!< 0x00080000 */
#define SD_PSR_WPSL               SD_PSR_WPSL_Msk                         /*!< Write Protect Switch Pin Level. */
#define SD_PSR_DATSL_Pos          (20)
#define SD_PSR_DATSL_Msk          (0xFUL << SD_PSR_DATSL_Pos)             /*!< 0x00F00000 */
#define SD_PSR_DATSL              SD_PSR_DATSL_Msk                        /*!< DAT[3:0] Line Signal Level. */
#define SD_PSR_CMDSL_Pos          (24)
#define SD_PSR_CMDSL_Msk          (0x1UL << SD_PSR_CMDSL_Pos)             /*!< 0x01000000 */
#define SD_PSR_CMDSL              SD_PSR_CMDSL_Msk                        /*!< CMD Line Signal Level. */
/******************  Bit definition for SRS10 register  ******************/
#define SD_HCSR0_LEDC_Pos         (0)
#define SD_HCSR0_LEDC_Msk         (0x1UL << SD_HCSR0_LEDC_Pos)            /*!< 0x00000001 */
#define SD_HCSR0_LEDC             SD_HCSR0_LEDC_Msk                       /*!< LED Contro. */
#define SD_HCSR0_DTW_Pos          (1)
#define SD_HCSR0_DTW_Msk          (0x1UL << SD_HCSR0_DTW_Pos)             /*!< 0x00000002 */
#define SD_HCSR0_DTW              SD_HCSR0_DTW_Msk                        /*!< Data Transfer Width. */
#define SD_HCSR0_HSE_Pos          (2)
#define SD_HCSR0_HSE_Msk          (0x1UL << SD_HCSR0_HSE_Pos)             /*!< 0x00000004 */
#define SD_HCSR0_HSE              SD_HCSR0_HSE_Msk                        /*!< High Speed Enable. */
#define SD_HCSR0_DMASEL_Pos       (3)
#define SD_HCSR0_DMASEL_Msk       (0x3UL << SD_HCSR0_DMASEL_Pos)          /*!< 0x00000018 */
#define SD_HCSR0_DMASEL           SD_HCSR0_DMASEL_Msk                     /*!< DMA Select. */
#define SD_HCSR0_EDTW_Pos         (5)
#define SD_HCSR0_EDTW_Msk         (0x1UL << SD_HCSR0_EDTW_Pos)            /*!< 0x00000020 */
#define SD_HCSR0_EDTW             SD_HCSR0_EDTW_Msk                       /*!< Extended Data Transfer Width. */
#define SD_HCSR0_CDTL_Pos         (6)
#define SD_HCSR0_CDTL_Msk         (0x1UL << SD_HCSR0_CDTL_Pos)            /*!< 0x00000040 */
#define SD_HCSR0_CDTL             SD_HCSR0_CDTL_Msk                       /*!< Card Detect Test Level. */
#define SD_HCSR0_CDSS_Pos         (7)
#define SD_HCSR0_CDSS_Msk         (0x1UL << SD_HCSR0_CDSS_Pos)            /*!< 0x00000080 */
#define SD_HCSR0_CDSS             SD_HCSR0_CDSS_Msk                       /*!< Card Detect Signal Selection. */
#define SD_HCSR0_BP_Pos           (8)
#define SD_HCSR0_BP_Msk           (0x1UL << SD_HCSR0_BP_Pos)              /*!< 0x00000100 */
#define SD_HCSR0_BP               SD_HCSR0_BP_Msk                         /*!< SD Bus Power. */
#define SD_HCSR0_BVS_Pos          (9)
#define SD_HCSR0_BVS_Msk          (0x7UL << SD_HCSR0_BVS_Pos)             /*!< 0x00000E00 */
#define SD_HCSR0_BVS              SD_HCSR0_BVS_Msk                        /*!< SD Bus Voltage Select. */
#define SD_HCSR0_SBGR_Pos         (16)
#define SD_HCSR0_SBGR_Msk         (0x1UL << SD_HCSR0_SBGR_Pos)            /*!< 0x00010000 */
#define SD_HCSR0_SBGR             SD_HCSR0_SBGR_Msk                       /*!< Stop At Block Gap Request. */
#define SD_HCSR0_CR_Pos           (17)
#define SD_HCSR0_CR_Msk           (0x1UL << SD_HCSR0_CR_Pos)              /*!< 0x00020000 */
#define SD_HCSR0_CR               SD_HCSR0_CR_Msk                         /*!< Continue Request. */
#define SD_HCSR0_RWC_Pos          (18)
#define SD_HCSR0_RWC_Msk          (0x1UL << SD_HCSR0_RWC_Pos)             /*!< 0x00040000 */
#define SD_HCSR0_RWC              SD_HCSR0_RWC_Msk                        /*!< Read Wait Control. */
#define SD_HCSR0_IBG_Pos          (19)
#define SD_HCSR0_IBG_Msk          (0x1UL << SD_HCSR0_IBG_Pos)             /*!< 0x00080000 */
#define SD_HCSR0_IBG              SD_HCSR0_IBG_Msk                        /*!< Interrupt At Block Gap. */
#define SD_HCSR0_WCINT_Pos        (24)
#define SD_HCSR0_WCINT_Msk        (0x1UL << SD_HCSR0_WCINT_Pos)           /*!< 0x01000000 */
#define SD_HCSR0_WCINT            SD_HCSR0_WCINT_Msk                      /*!< Wakeup Event Enable On Card Interrupt. */
#define SD_HCSR0_WCI_Pos          (25)
#define SD_HCSR0_WCI_Msk          (0x1UL << SD_HCSR0_WCI_Pos)             /*!< 0x02000000 */
#define SD_HCSR0_WCI              SD_HCSR0_WCI_Msk                        /*!< Wakeup Event Enable On Card Inserted. */
#define SD_HCSR0_WCR_Pos          (26)
#define SD_HCSR0_WCR_Msk          (0x1UL << SD_HCSR0_WCR_Pos)             /*!< 0x04000000 */
#define SD_HCSR0_WCR              SD_HCSR0_WCR_Msk                        /*!< Wakeup Event Enable On SD Card Removal. */
/******************  Bit definition for SRS11 register  ******************/
#define SD_HCSR1_ICE_Pos          (0)
#define SD_HCSR1_ICE_Msk          (0x1UL << SD_HCSR1_ICE_Pos)             /*!< 0x00000001 */
#define SD_HCSR1_ICE              SD_HCSR1_ICE_Msk                        /*!< Internal Clock Enable. */
#define SD_HCSR1_ICS_Pos          (1)
#define SD_HCSR1_ICS_Msk          (0x1UL << SD_HCSR1_ICS_Pos)             /*!< 0x00000002 */
#define SD_HCSR1_ICS              SD_HCSR1_ICS_Msk                        /*!< Internal Clock Stable. */
#define SD_HCSR1_SDCE_Pos         (2)
#define SD_HCSR1_SDCE_Msk         (0x1UL << SD_HCSR1_SDCE_Pos)            /*!< 0x00000004 */
#define SD_HCSR1_SDCE             SD_HCSR1_SDCE_Msk                       /*!< SD Clock Enable. */
#define SD_HCSR1_CGS_Pos          (5)
#define SD_HCSR1_CGS_Msk          (0x1UL << SD_HCSR1_CGS_Pos)             /*!< 0x00000020 */
#define SD_HCSR1_CGS              SD_HCSR1_CGS_Msk                        /*!< SDCLK Frequency Select (upper). */
#define SD_HCSR1_USDCLKFS_Pos     (6)
#define SD_HCSR1_USDCLKFS_Msk     (0x3UL << SD_HCSR1_USDCLKFS_Pos)        /*!< 0x000000C0 */
#define SD_HCSR1_USDCLKFS         SD_HCSR1_USDCLKFS_Msk                   /*!< SDCLK Frequency Select (upper). */
#define SD_HCSR1_SDCLKFS_Pos      (8)
#define SD_HCSR1_SDCLKFS_Msk      (0xFFUL << SD_HCSR1_SDCLKFS_Pos)        /*!< 0x0000FF00 */
#define SD_HCSR1_SDCLKFS          SD_HCSR1_SDCLKFS_Msk                    /*!< SDCLK Frequency Select (lower). */
#define SD_HCSR1_DTCV_Pos         (16)
#define SD_HCSR1_DTCV_Msk         (0xFUL << SD_HCSR1_DTCV_Pos)            /*!< 0x000F0000 */
#define SD_HCSR1_DTCV             SD_HCSR1_DTCV_Msk                       /*!< Data Timeout Counter Value. */
#define SD_HCSR1_SRFA_Pos         (24)
#define SD_HCSR1_SRFA_Msk         (0x1UL << SD_HCSR1_SRFA_Pos)            /*!< 0x01000000 */
#define SD_HCSR1_SRFA             SD_HCSR1_SRFA_Msk                       /*!< Software Reset For All. */
#define SD_HCSR1_SRCMD_Pos        (25)
#define SD_HCSR1_SRCMD_Msk        (0x1UL << SD_HCSR1_SRCMD_Pos)           /*!< 0x02000000 */
#define SD_HCSR1_SRCMD            SD_HCSR1_SRCMD_Msk                      /*!< Software Reset For CMD Line. */
#define SD_HCSR1_SRDAT_Pos        (26)
#define SD_HCSR1_SRDAT_Msk        (0x1UL << SD_HCSR1_SRDAT_Pos)           /*!< 0x04000000 */
#define SD_HCSR1_SRDAT            SD_HCSR1_SRDAT_Msk                      /*!< Software Reset For DAT Line. */
/******************  Bit definition for SRS12 register  ******************/
#define SD_ISR_CC_Pos             (0)
#define SD_ISR_CC_Msk             (0x1UL << SD_ISR_CC_Pos)                /*!< 0x00000001 */
#define SD_ISR_CC                 SD_ISR_CC_Msk                           /*!< Command Complete. */
#define SD_ISR_TC_Pos             (1)
#define SD_ISR_TC_Msk             (0x1UL << SD_ISR_TC_Pos)                /*!< 0x00000002 */
#define SD_ISR_TC                 SD_ISR_TC_Msk                           /*!< Transfer Complete. */
#define SD_ISR_BGE_Pos            (2)
#define SD_ISR_BGE_Msk            (0x1UL << SD_ISR_BGE_Pos)               /*!< 0x00000004 */
#define SD_ISR_BGE                SD_ISR_BGE_Msk                          /*!< Block Gap Event. */
#define SD_ISR_DMAINT_Pos         (3)
#define SD_ISR_DMAINT_Msk         (0x1UL << SD_ISR_DMAINT_Pos)            /*!< 0x00000008 */
#define SD_ISR_DMAINT             SD_ISR_DMAINT_Msk                       /*!< DMA Interrupt. */
#define SD_ISR_BWR_Pos            (4)
#define SD_ISR_BWR_Msk            (0x1UL << SD_ISR_BWR_Pos)               /*!< 0x00000010 */
#define SD_ISR_BWR                SD_ISR_BWR_Msk                          /*!< Buffer Write Ready. */
#define SD_ISR_BRR_Pos            (5)
#define SD_ISR_BRR_Msk            (0x1UL << SD_ISR_BRR_Pos)               /*!< 0x00000020 */
#define SD_ISR_BRR                SD_ISR_BRR_Msk                          /*!< Buffer Read Ready. */
#define SD_ISR_CIN_Pos            (6)
#define SD_ISR_CIN_Msk            (0x1UL << SD_ISR_CIN_Pos)               /*!< 0x00000040 */
#define SD_ISR_CIN                SD_ISR_CIN_Msk                          /*!< Card Insertion. */
#define SD_ISR_CR_Pos             (7)
#define SD_ISR_CR_Msk             (0x1UL << SD_ISR_CR_Pos)                /*!< 0x00000080 */
#define SD_ISR_CR                 SD_ISR_CR_Msk                           /*!< Card Removal. */
#define SD_ISR_CINT_Pos           (8)
#define SD_ISR_CINT_Msk           (0x1UL << SD_ISR_CINT_Pos)              /*!< 0x00000100 */
#define SD_ISR_CINT               SD_ISR_CINT_Msk                         /*!< Card Interrupt. */
#define SD_ISR_INT_A_Pos          (9)
#define SD_ISR_INT_A_Msk          (0x1UL << SD_ISR_INT_A_Pos)             /*!< 0x00000200 */
#define SD_ISR_INT_A              SD_ISR_INT_A_Msk                        /*!< Interrupt on line A. */
#define SD_ISR_INT_B_Pos          (10)
#define SD_ISR_INT_B_Msk          (0x1UL << SD_ISR_INT_B_Pos)             /*!< 0x00000400 */
#define SD_ISR_INT_B              SD_ISR_INT_B_Msk                        /*!< Interrupt on line B. */
#define SD_ISR_INT_C_Pos          (11)
#define SD_ISR_INT_C_Msk          (0x1UL << SD_ISR_INT_C_Pos)             /*!< 0x00000800 */
#define SD_ISR_INT_C              SD_ISR_INT_C_Msk                        /*!< Interrupt on line C. */
#define SD_ISR_RTNGE_Pos          (12)
#define SD_ISR_RTNGE_Msk          (0x1UL << SD_ISR_RTNGE_Pos)             /*!< 0x00001000 */
#define SD_ISR_RTNGE              SD_ISR_RTNGE_Msk                        /*!< Re-Tuning Event. */
#define SD_ISR_EINT_Pos           (15)
#define SD_ISR_EINT_Msk           (0x1UL << SD_ISR_EINT_Pos)              /*!< 0x00008000 */
#define SD_ISR_EINT               SD_ISR_EINT_Msk                         /*!< Error Interrupt. */
#define SD_ISR_ECT_Pos            (16)
#define SD_ISR_ECT_Msk            (0x1UL << SD_ISR_ECT_Pos)               /*!< 0x00010000 */
#define SD_ISR_ECT                SD_ISR_ECT_Msk                          /*!< Command Timeout Error */
#define SD_ISR_ECCRC_Pos          (17)
#define SD_ISR_ECCRC_Msk          (0x1UL << SD_ISR_ECCRC_Pos)             /*!< 0x00020000 */
#define SD_ISR_ECCRC              SD_ISR_ECCRC_Msk                        /*!< Command CRC Error. */
#define SD_ISR_ECEB_Pos           (18)
#define SD_ISR_ECEB_Msk           (0x1UL << SD_ISR_ECEB_Pos)              /*!< 0x00040000 */
#define SD_ISR_ECEB               SD_ISR_ECEB_Msk                         /*!< Command End Bit Error. */
#define SD_ISR_ECI_Pos            (19)
#define SD_ISR_ECI_Msk            (0x1UL << SD_ISR_ECI_Pos)               /*!< 0x00080000 */
#define SD_ISR_ECI                SD_ISR_ECI_Msk                          /*!< Command Index Error. */
#define SD_ISR_EDT_Pos            (20)
#define SD_ISR_EDT_Msk            (0x1UL << SD_ISR_EDT_Pos)               /*!< 0x00100000 */
#define SD_ISR_EDT                SD_ISR_EDT_Msk                          /*!< Data Timeout Error. */
#define SD_ISR_EDCRC_Pos          (21)
#define SD_ISR_EDCRC_Msk          (0x1UL << SD_ISR_EDCRC_Pos)             /*!< 0x00200000 */
#define SD_ISR_EDCRC              SD_ISR_EDCRC_Msk                        /*!< Data CRC Error. */
#define SD_ISR_EDEB_Pos           (22)
#define SD_ISR_EDEB_Msk           (0x1UL << SD_ISR_EDEB_Pos)              /*!< 0x00400000 */
#define SD_ISR_EDEB               SD_ISR_EDEB_Msk                         /*!< Data End Bit Error. */
#define SD_ISR_ECL_Pos            (23)
#define SD_ISR_ECL_Msk            (0x1UL << SD_ISR_ECL_Pos)               /*!< 0x00800000 */
#define SD_ISR_ECL                SD_ISR_ECL_Msk                          /*!< Current Limit Error. */
#define SD_ISR_EAC_Pos            (24)
#define SD_ISR_EAC_Msk            (0x1UL << SD_ISR_EAC_Pos)               /*!< 0x01000000 */
#define SD_ISR_EAC                SD_ISR_EAC_Msk                          /*!< Auto CMD Error. */
#define SD_ISR_EADMA_Pos          (25)
#define SD_ISR_EADMA_Msk          (0x1UL << SD_ISR_EADMA_Pos)             /*!< 0x02000000 */
#define SD_ISR_EADMA              SD_ISR_EADMA_Msk                        /*!< ADMA Error. */
#define SD_ISR_ETNG_Pos           (26)
#define SD_ISR_ETNG_Msk           (0x1UL << SD_ISR_ETNG_Pos)              /*!< 0x04000000 */
#define SD_ISR_ETNG               SD_ISR_ETNG_Msk                         /*!< Tuning Error. */
/******************  Bit definition for SRS13 register  ******************/
#define SD_ISER_CC_Pos            (0)
#define SD_ISER_CC_Msk            (0x1UL << SD_ISER_CC_Pos)               /*!< 0x00000001 */
#define SD_ISER_CC                SD_ISER_CC_Msk                          /*!< Command Complete status enable. */
#define SD_ISER_TC_Pos            (1)
#define SD_ISER_TC_Msk            (0x1UL << SD_ISER_TC_Pos)               /*!< 0x00000002 */
#define SD_ISER_TC                SD_ISER_TC_Msk                          /*!< Transfer Complete status enable. */
#define SD_ISER_BGE_Pos           (2)
#define SD_ISER_BGE_Msk           (0x1UL << SD_ISER_BGE_Pos)              /*!< 0x00000004 */
#define SD_ISER_BGE               SD_ISER_BGE_Msk                         /*!< Block Gap Event status enable. */
#define SD_ISER_DMAINT_Pos        (3)
#define SD_ISER_DMAINT_Msk        (0x1UL << SD_ISER_DMAINT_Pos)           /*!< 0x00000008 */
#define SD_ISER_DMAINT            SD_ISER_DMAINT_Msk                      /*!< DMA Interrupt status enable. */
#define SD_ISER_BWR_Pos           (4)
#define SD_ISER_BWR_Msk           (0x1UL << SD_ISER_BWR_Pos)              /*!< 0x00000010 */
#define SD_ISER_BWR               SD_ISER_BWR_Msk                         /*!< Buffer Write Ready status enable. */
#define SD_ISER_BRR_Pos           (5)
#define SD_ISER_BRR_Msk           (0x1UL << SD_ISER_BRR_Pos)              /*!< 0x00000020 */
#define SD_ISER_BRR               SD_ISER_BRR_Msk                         /*!< Buffer Read Ready status enable. */
#define SD_ISER_CIN_Pos           (6)
#define SD_ISER_CIN_Msk           (0x1UL << SD_ISER_CIN_Pos)              /*!< 0x00000040 */
#define SD_ISER_CIN               SD_ISER_CIN_Msk                         /*!< Card Insertion status enable. */
#define SD_ISER_CR_Pos            (7)
#define SD_ISER_CR_Msk            (0x1UL << SD_ISER_CR_Pos)               /*!< 0x00000080 */
#define SD_ISER_CR                SD_ISER_CR_Msk                          /*!< Card Removal status enable. */
#define SD_ISER_CINT_Pos          (8)
#define SD_ISER_CINT_Msk          (0x1UL << SD_ISER_CINT_Pos)             /*!< 0x00000100 */
#define SD_ISER_CINT              SD_ISER_CINT_Msk                        /*!< Card Interrupt status enable. */
#define SD_ISER_INT_A_Pos         (9)
#define SD_ISER_INT_A_Msk         (0x1UL << SD_ISER_INT_A_Pos)            /*!< 0x00000200 */
#define SD_ISER_INT_A             SD_ISER_INT_A_Msk                       /*!< Interrupt on line A status enable. */
#define SD_ISER_INT_B_Pos         (10)
#define SD_ISER_INT_B_Msk         (0x1UL << SD_ISER_INT_B_Pos)            /*!< 0x00000400 */
#define SD_ISER_INT_B             SD_ISER_INT_B_Msk                       /*!< Interrupt on line B status enable. */
#define SD_ISER_INT_C_Pos         (11)
#define SD_ISER_INT_C_Msk         (0x1UL << SD_ISER_INT_C_Pos)            /*!< 0x00000800 */
#define SD_ISER_INT_C             SD_ISER_INT_C_Msk                       /*!< Interrupt on line C status enable. */
#define SD_ISER_RTNGE_Pos         (12)
#define SD_ISER_RTNGE_Msk         (0x1UL << SD_ISER_RTNGE_Pos)            /*!< 0x00001000 */
#define SD_ISER_RTNGE             SD_ISER_RTNGE_Msk                       /*!< Re-Tuning Event status enable. */
#define SD_ISER_ECT_Pos           (16)
#define SD_ISER_ECT_Msk           (0x1UL << SD_ISER_ECT_Pos)              /*!< 0x00010000 */
#define SD_ISER_ECT               SD_ISER_ECT_Msk                         /*!< Command Timeout Error status enable. */
#define SD_ISER_ECCRC_Pos         (17)
#define SD_ISER_ECCRC_Msk         (0x1UL << SD_ISER_ECCRC_Pos)            /*!< 0x00020000 */
#define SD_ISER_ECCRC             SD_ISER_ECCRC_Msk                       /*!< Command CRC Error status enable. */
#define SD_ISER_ECEB_Pos          (18)
#define SD_ISER_ECEB_Msk          (0x1UL << SD_ISER_ECEB_Pos)             /*!< 0x00040000 */
#define SD_ISER_ECEB              SD_ISER_ECEB_Msk                        /*!< Command End Bit Error status enable. */
#define SD_ISER_ECI_Pos           (19)
#define SD_ISER_ECI_Msk           (0x1UL << SD_ISER_ECI_Pos)              /*!< 0x00080000 */
#define SD_ISER_ECI               SD_ISER_ECI_Msk                         /*!< Command Index Error status enable. */
#define SD_ISER_EDT_Pos           (20)
#define SD_ISER_EDT_Msk           (0x1UL << SD_ISER_EDT_Pos)              /*!< 0x00100000 */
#define SD_ISER_EDT               SD_ISER_EDT_Msk                         /*!< Data Timeout Error status enable. */
#define SD_ISER_EDCRC_Pos         (21)
#define SD_ISER_EDCRC_Msk         (0x1UL << SD_ISER_EDCRC_Pos)            /*!< 0x00200000 */
#define SD_ISER_EDCRC             SD_ISER_EDCRC_Msk                       /*!< Data CRC Error status enable. */
#define SD_ISER_EDEB_Pos          (22)
#define SD_ISER_EDEB_Msk          (0x1UL << SD_ISER_EDEB_Pos)             /*!< 0x00400000 */
#define SD_ISER_EDEB              SD_ISER_EDEB_Msk                        /*!< Data End Bit Error status enable. */
#define SD_ISER_ECL_Pos           (23)
#define SD_ISER_ECL_Msk           (0x1UL << SD_ISER_ECL_Pos)              /*!< 0x00800000 */
#define SD_ISER_ECL               SD_ISER_ECL_Msk                         /*!< Current Limit Error status enable. */
#define SD_ISER_EAC_Pos           (24)
#define SD_ISER_EAC_Msk           (0x1UL << SD_ISER_EAC_Pos)              /*!< 0x01000000 */
#define SD_ISER_EAC               SD_ISER_EAC_Msk                         /*!< Auto CMD Error status enable. */
#define SD_ISER_EADMA_Pos         (25)
#define SD_ISER_EADMA_Msk         (0x1UL << SD_ISER_EADMA_Pos)            /*!< 0x02000000 */
#define SD_ISER_EADMA             SD_ISER_EADMA_Msk                       /*!< ADMA Error status enable. */
#define SD_ISER_ETNG_Pos          (26)
#define SD_ISER_ETNG_Msk          (0x1UL << SD_ISER_ETNG_Pos)             /*!< 0x04000000 */
#define SD_ISER_ETNG              SD_ISER_ETNG_Msk                        /*!< Tuning Error status enable. */
/******************  Bit definition for SRS14 register  ******************/
#define SD_IER_CC_Pos             (0)
#define SD_IER_CC_Msk             (0x1UL << SD_IER_CC_Pos)                /*!< 0x00000001 */
#define SD_IER_CC                 SD_IER_CC_Msk                           /*!< Command Complete interrupt enable. */
#define SD_IER_TC_Pos             (1)
#define SD_IER_TC_Msk             (0x1UL << SD_IER_TC_Pos)                /*!< 0x00000002 */
#define SD_IER_TC                 SD_IER_TC_Msk                           /*!< Transfer Complete interrupt enable. */
#define SD_IER_BGE_Pos            (2)
#define SD_IER_BGE_Msk            (0x1UL << SD_IER_BGE_Pos)               /*!< 0x00000004 */
#define SD_IER_BGE                SD_IER_BGE_Msk                          /*!< Block Gap Event interrupt enable. */
#define SD_IER_DMAINT_Pos         (3)
#define SD_IER_DMAINT_Msk         (0x1UL << SD_IER_DMAINT_Pos)            /*!< 0x00000008 */
#define SD_IER_DMAINT             SD_IER_DMAINT_Msk                       /*!< DMA Interrupt interrupt enable. */
#define SD_IER_BWR_Pos            (4)
#define SD_IER_BWR_Msk            (0x1UL << SD_IER_BWR_Pos)               /*!< 0x00000010 */
#define SD_IER_BWR                SD_IER_BWR_Msk                          /*!< Buffer Write Ready interrupt enable. */
#define SD_IER_BRR_Pos            (5)
#define SD_IER_BRR_Msk            (0x1UL << SD_IER_BRR_Pos)               /*!< 0x00000020 */
#define SD_IER_BRR                SD_IER_BRR_Msk                          /*!< Buffer Read Ready interrupt enable. */
#define SD_IER_CIN_Pos            (6)
#define SD_IER_CIN_Msk            (0x1UL << SD_IER_CIN_Pos)               /*!< 0x00000040 */
#define SD_IER_CIN                SD_IER_CIN_Msk                          /*!< Card Insertion interrupt enable. */
#define SD_IER_CR_Pos             (7)
#define SD_IER_CR_Msk             (0x1UL << SD_IER_CR_Pos)                /*!< 0x00000080 */
#define SD_IER_CR                 SD_IER_CR_Msk                           /*!< Card Removal interrupt enable. */
#define SD_IER_CINT_Pos           (8)
#define SD_IER_CINT_Msk           (0x1UL << SD_IER_CINT_Pos)              /*!< 0x00000100 */
#define SD_IER_CINT               SD_IER_CINT_Msk                         /*!< Card Interrupt interrupt enable. */
#define SD_IER_INT_A_Pos          (9)
#define SD_IER_INT_A_Msk          (0x1UL << SD_IER_INT_A_Pos)             /*!< 0x00000200 */
#define SD_IER_INT_A              SD_IER_INT_A_Msk                        /*!< Interrupt on line A interrupt enable. */
#define SD_IER_INT_B_Pos          (10)
#define SD_IER_INT_B_Msk          (0x1UL << SD_IER_INT_B_Pos)             /*!< 0x00000400 */
#define SD_IER_INT_B              SD_IER_INT_B_Msk                        /*!< Interrupt on line B interrupt enable. */
#define SD_IER_INT_C_Pos          (11)
#define SD_IER_INT_C_Msk          (0x1UL << SD_IER_INT_C_Pos)             /*!< 0x00000800 */
#define SD_IER_INT_C              SD_IER_INT_C_Msk                        /*!< Interrupt on line C interrupt enable. */
#define SD_IER_RTNGE_Pos          (12)
#define SD_IER_RTNGE_Msk          (0x1UL << SD_IER_RTNGE_Pos)             /*!< 0x00001000 */
#define SD_IER_RTNGE              SD_IER_RTNGE_Msk                        /*!< Re-Tuning Event interrupt enable. */
#define SD_IER_ECT_Pos            (16)
#define SD_IER_ECT_Msk            (0x1UL << SD_IER_ECT_Pos)               /*!< 0x00010000 */
#define SD_IER_ECT                SD_IER_ECT_Msk                          /*!< Command Timeout Error interrupt enable. */
#define SD_IER_ECCRC_Pos          (17)
#define SD_IER_ECCRC_Msk          (0x1UL << SD_IER_ECCRC_Pos)             /*!< 0x00020000 */
#define SD_IER_ECCRC              SD_IER_ECCRC_Msk                        /*!< Command CRC Error interrupt enable. */
#define SD_IER_ECEB_Pos           (18)
#define SD_IER_ECEB_Msk           (0x1UL << SD_IER_ECEB_Pos)              /*!< 0x00040000 */
#define SD_IER_ECEB               SD_IER_ECEB_Msk                         /*!< Command End Bit Error interrupt enable. */
#define SD_IER_ECI_Pos            (19)
#define SD_IER_ECI_Msk            (0x1UL << SD_IER_ECI_Pos)               /*!< 0x00080000 */
#define SD_IER_ECI                SD_IER_ECI_Msk                          /*!< Command Index Error interrupt enable. */
#define SD_IER_EDT_Pos            (20)
#define SD_IER_EDT_Msk            (0x1UL << SD_IER_EDT_Pos)               /*!< 0x00100000 */
#define SD_IER_EDT                SD_IER_EDT_Msk                          /*!< Data Timeout Error interrupt enable. */
#define SD_IER_EDCRC_Pos          (21)
#define SD_IER_EDCRC_Msk          (0x1UL << SD_IER_EDCRC_Pos)             /*!< 0x00200000 */
#define SD_IER_EDCRC              SD_IER_EDCRC_Msk                        /*!< Data CRC Error interrupt enable. */
#define SD_IER_EDEB_Pos           (22)
#define SD_IER_EDEB_Msk           (0x1UL << SD_IER_EDEB_Pos)              /*!< 0x00400000 */
#define SD_IER_EDEB               SD_IER_EDEB_Msk                         /*!< Data End Bit Error interrupt enable. */
#define SD_IER_ECL_Pos            (23)
#define SD_IER_ECL_Msk            (0x1UL << SD_IER_ECL_Pos)               /*!< 0x00800000 */
#define SD_IER_ECL                SD_IER_ECL_Msk                          /*!< Current Limit Error interrupt enable. */
#define SD_IER_EAC_Pos            (24)
#define SD_IER_EAC_Msk            (0x1UL << SD_IER_EAC_Pos)               /*!< 0x01000000 */
#define SD_IER_EAC                SD_IER_EAC_Msk                          /*!< Auto CMD Error interrupt enable. */
#define SD_IER_EADMA_Pos          (25)
#define SD_IER_EADMA_Msk          (0x1UL << SD_IER_EADMA_Pos)             /*!< 0x02000000 */
#define SD_IER_EADMA              SD_IER_EADMA_Msk                        /*!< ADMA Error interrupt enable. */
#define SD_IER_ETNG_Pos           (26)
#define SD_IER_ETNG_Msk           (0x1UL << SD_IER_ETNG_Pos)              /*!< 0x04000000 */
#define SD_IER_ETNG               SD_IER_ETNG_Msk                         /*!< Tuning Error interrupt enable. */
/******************  Bit definition for SRS15 register  ******************/
#define SD_AutoCMD12_ESR_ACNE_Pos     (0)
#define SD_AutoCMD12_ESR_ACNE_Msk     (0x1UL << SD_AutoCMD12_ESR_ACNE_Pos)          /*!< 0x00000001 */
#define SD_AutoCMD12_ESR_ACNE         SD_AutoCMD12_ESR_ACNE_Msk                     /*!< Auto CMD12 Not Executed. */
#define SD_AutoCMD12_ESR_ACTE_Pos     (1)
#define SD_AutoCMD12_ESR_ACTE_Msk     (0x1UL << SD_AutoCMD12_ESR_ACTE_Pos)          /*!< 0x00000002 */
#define SD_AutoCMD12_ESR_ACTE         SD_AutoCMD12_ESR_ACTE_Msk                     /*!< Auto CMD Timeout Error. */
#define SD_AutoCMD12_ESR_ACCE_Pos     (2)
#define SD_AutoCMD12_ESR_ACCE_Msk     (0x1UL << SD_AutoCMD12_ESR_ACCE_Pos)          /*!< 0x00000004 */
#define SD_AutoCMD12_ESR_ACCE         SD_AutoCMD12_ESR_ACCE_Msk                     /*!< Auto CMD CRC Error. */
#define SD_AutoCMD12_ESR_ACEBE_Pos    (3)
#define SD_AutoCMD12_ESR_ACEBE_Msk    (0x1UL << SD_AutoCMD12_ESR_ACEBE_Pos)         /*!< 0x00000008 */
#define SD_AutoCMD12_ESR_ACEBE        SD_AutoCMD12_ESR_ACEBE_Msk                    /*!< Auto CMD End Bit Error. */
#define SD_AutoCMD12_ESR_ACIE_Pos     (4)
#define SD_AutoCMD12_ESR_ACIE_Msk     (0x1UL << SD_AutoCMD12_ESR_ACIE_Pos)          /*!< 0x00000010 */
#define SD_AutoCMD12_ESR_ACIE         SD_AutoCMD12_ESR_ACIE_Msk                     /*!< Auto CMD Index Error. */
#define SD_AutoCMD12_ESR_CNIACE_Pos   (7)
#define SD_AutoCMD12_ESR_CNIACE_Msk   (0x1UL << SD_AutoCMD12_ESR_CNIACE_Pos)        /*!< 0x00000080 */
#define SD_AutoCMD12_ESR_CNIACE       SD_AutoCMD12_ESR_CNIACE_Msk                   /*!< Command Not Issued By Auto CMD12 Error. */
#define SD_AutoCMD12_ESR_UHSMS_Pos    (16)
#define SD_AutoCMD12_ESR_UHSMS_Msk    (0x7UL << SD_AutoCMD12_ESR_UHSMS_Pos)         /*!< 0x00070000 */
#define SD_AutoCMD12_ESR_UHSMS        SD_AutoCMD12_ESR_UHSMS_Msk                    /*!< UHS Mode Select. */
#define SD_AutoCMD12_ESR_1V8SE_Pos    (19)
#define SD_AutoCMD12_ESR_1V8SE_Msk    (0x1UL << SD_AutoCMD12_ESR_1V8SE_Pos)         /*!< 0x00080000 */
#define SD_AutoCMD12_ESR_1V8SE        SD_AutoCMD12_ESR_1V8SE_Msk                    /*!< 1.8V Signaling Enable. */
#define SD_AutoCMD12_ESR_DSS_Pos      (20)
#define SD_AutoCMD12_ESR_DSS_Msk      (0x3UL << SD_AutoCMD12_ESR_DSS_Pos)           /*!< 0x00300000 */
#define SD_AutoCMD12_ESR_DSS          SD_AutoCMD12_ESR_DSS_Msk                      /*!< Driver Strength Select. */
#define SD_AutoCMD12_ESR_EXTNG_Pos    (22)
#define SD_AutoCMD12_ESR_EXTNG_Msk    (0x1UL << SD_AutoCMD12_ESR_EXTNG_Pos)         /*!< 0x00400000 */
#define SD_AutoCMD12_ESR_EXTNG        SD_AutoCMD12_ESR_EXTNG_Msk                    /*!< Execute Tuning. */
#define SD_AutoCMD12_ESR_SCS_Pos      (23)
#define SD_AutoCMD12_ESR_SCS_Msk      (0x1UL << SD_AutoCMD12_ESR_SCS_Pos)           /*!< 0x00800000 */
#define SD_AutoCMD12_ESR_SCS          SD_AutoCMD12_ESR_SCS_Msk                      /*!< Sampling Clock Select. */
#define SD_AutoCMD12_ESR_AIE_Pos      (30)
#define SD_AutoCMD12_ESR_AIE_Msk      (0x1UL << SD_AutoCMD12_ESR_AIE_Pos)           /*!< 0x40000000 */
#define SD_AutoCMD12_ESR_AIE          SD_AutoCMD12_ESR_AIE_Msk                      /*!< Asynchronous Interrupt Enable. */
#define SD_AutoCMD12_ESR_PVE_Pos      (31)
#define SD_AutoCMD12_ESR_PVE_Msk      (0x1UL << SD_AutoCMD12_ESR_PVE_Pos)           /*!< 0x80000000 */
#define SD_AutoCMD12_ESR_PVE          SD_AutoCMD12_ESR_PVE_Msk                      /*!< Preset Value Enable. */
/******************  Bit definition for SRS16 register  ******************/
#define SD_Capabilities0_TCF_Pos      (0)
#define SD_Capabilities0_TCF_Msk      (0x3FUL << SD_Capabilities0_TCF_Pos)          /*!< 0x0000003F */
#define SD_Capabilities0_TCF          SD_Capabilities0_TCF_Msk                      /*!< Timeout Clock Frequency. */
#define SD_Capabilities0_TCU_Pos      (7)
#define SD_Capabilities0_TCU_Msk      (0x1UL << SD_Capabilities0_TCU_Pos)           /*!< 0x00000080 */
#define SD_Capabilities0_TCU          SD_Capabilities0_TCU_Msk                      /*!< Timeout Clock Unit. */
#define SD_Capabilities0_BCSDCLK_Pos  (8)
#define SD_Capabilities0_BCSDCLK_Msk  (0xFFUL << SD_Capabilities0_BCSDCLK_Pos)      /*!< 0x0000FF00 */
#define SD_Capabilities0_BCSDCLK      SD_Capabilities0_BCSDCLK_Msk                  /*!< Base Clock Frequency For SD Clock. */
#define SD_Capabilities0_MBL_Pos      (16)
#define SD_Capabilities0_MBL_Msk      (0x1UL << SD_Capabilities0_MBL_Pos)           /*!< 0x00030000 */
#define SD_Capabilities0_MBL          SD_Capabilities0_MBL_Msk                      /*!< Max Block Length. */
#define SD_Capabilities0_8EDS_Pos     (18)
#define SD_Capabilities0_8EDS_Msk     (0x1UL << SD_Capabilities0_8EDS_Pos)          /*!< 0x00040000 */
#define SD_Capabilities0_8EDS         SD_Capabilities0_8EDS_Msk                     /*!< 8-bit Embedded Device Support. */
#define SD_Capabilities0_ADMA2S_Pos   (19)
#define SD_Capabilities0_ADMA2S_Msk   (0x1UL << SD_Capabilities0_ADMA2S_Pos)        /*!< 0x00080000 */
#define SD_Capabilities0_ADMA2S       SD_Capabilities0_ADMA2S_Msk                   /*!< ADMA2 Support. */
#define SD_Capabilities0_ADMA1S_Pos   (20)
#define SD_Capabilities0_ADMA1S_Msk   (0x1UL << SD_Capabilities0_ADMA1S_Pos)        /*!< 0x00100000 */
#define SD_Capabilities0_ADMA1S       SD_Capabilities0_ADMA1S_Msk                   /*!< ADMA1 Support. */
#define SD_Capabilities0_HSS_Pos      (21)
#define SD_Capabilities0_HSS_Msk      (0x1UL << SD_Capabilities0_HSS_Pos)           /*!< 0x00200000 */
#define SD_Capabilities0_HSS          SD_Capabilities0_HSS_Msk                      /*!< High Speed Support. */
#define SD_Capabilities0_DMAS_Pos     (22)
#define SD_Capabilities0_DMAS_Msk     (0x1UL << SD_Capabilities0_DMAS_Pos)          /*!< 0x00400000 */
#define SD_Capabilities0_DMAS         SD_Capabilities0_DMAS_Msk                     /*!< DMA Support. */
#define SD_Capabilities0_SRS_Pos      (23)
#define SD_Capabilities0_SRS_Msk      (0x1UL << SD_Capabilities0_SRS_Pos)           /*!< 0x00800000 */
#define SD_Capabilities0_SRS          SD_Capabilities0_SRS_Msk                      /*!< Suspend/Resume Support. */
#define SD_Capabilities0_VS33_Pos     (24)
#define SD_Capabilities0_VS33_Msk     (0x1UL << SD_Capabilities0_VS33_Pos)          /*!< 0x01000000 */
#define SD_Capabilities0_VS33         SD_Capabilities0_VS33_Msk                     /*!< Voltage Support 3.3V. */
#define SD_Capabilities0_VS30_Pos     (25)
#define SD_Capabilities0_VS30_Msk     (0x1UL << SD_Capabilities0_VS30_Pos)          /*!< 0x02000000 */
#define SD_Capabilities0_VS30         SD_Capabilities0_VS30_Msk                     /*!< Voltage Support 3.0V. */
#define SD_Capabilities0_VS18_Pos     (26)
#define SD_Capabilities0_VS18_Msk     (0x1UL << SD_Capabilities0_VS18_Pos)          /*!< 0x04000000 */
#define SD_Capabilities0_VS18         SD_Capabilities0_VS18_Msk                     /*!< Voltage Support 1.8V. */
#define SD_Capabilities0_64BS_Pos     (28)
#define SD_Capabilities0_64BS_Msk     (0x1UL << SD_Capabilities0_64BS_Pos)          /*!< 0x10000000 */
#define SD_Capabilities0_64BS         SD_Capabilities0_64BS_Msk                     /*!< 64-bit System Bus Support. */
#define SD_Capabilities0_AIS_Pos      (29)
#define SD_Capabilities0_AIS_Msk      (0x1UL << SD_Capabilities0_AIS_Pos)           /*!< 0x20000000 */
#define SD_Capabilities0_AIS          SD_Capabilities0_AIS_Msk                      /*!< Asynchronous Interrupt Support. */
#define SD_Capabilities0_SLT_Pos      (30)
#define SD_Capabilities0_SLT_Msk      (0x3UL << SD_Capabilities0_SLT_Pos)           /*!< 0xC0000000 */
#define SD_Capabilities0_SLT          SD_Capabilities0_SLT_Msk                      /*!< Slot Type. */
/******************  Bit definition for SRS17 register  ******************/
#define SD_Capabilities1_SDR50_Pos    (0)
#define SD_Capabilities1_SDR50_Msk    (0x1UL << SD_Capabilities1_SDR50_Pos)         /*!< 0x00000001 */
#define SD_Capabilities1_SDR50        SD_Capabilities1_SDR50_Msk                    /*!< SDR50 Supported. */
#define SD_Capabilities1_SDR104_Pos   (1)
#define SD_Capabilities1_SDR104_Msk   (0x1UL << SD_Capabilities1_SDR104_Pos)        /*!< 0x00000002 */
#define SD_Capabilities1_SDR104       SD_Capabilities1_SDR104_Msk                   /*!< SDR104 Supported. */
#define SD_Capabilities1_DDR50_Pos    (2)
#define SD_Capabilities1_DDR50_Msk    (0x1UL << SD_Capabilities1_DDR50_Pos)         /*!< 0x00000004 */
#define SD_Capabilities1_DDR50        SD_Capabilities1_DDR50_Msk                    /*!< DDR50 Supported. */
#define SD_Capabilities1_DRVA_Pos     (4)
#define SD_Capabilities1_DRVA_Msk     (0x1UL << SD_Capabilities1_DRVA_Pos)          /*!< 0x00000010 */
#define SD_Capabilities1_DRVA         SD_Capabilities1_DRVA_Msk                     /*!< 1.8V Line Driver Type A Supported. */
#define SD_Capabilities1_DRVC_Pos     (5)
#define SD_Capabilities1_DRVC_Msk     (0x1UL << SD_Capabilities1_DRVC_Pos)          /*!< 0x00000020 */
#define SD_Capabilities1_DRVC         SD_Capabilities1_DRVC_Msk                     /*!< 1.8V Line Driver Type C Supported. */
#define SD_Capabilities1_DRVD_Pos     (6)
#define SD_Capabilities1_DRVD_Msk     (0x1UL << SD_Capabilities1_DRVD_Pos)          /*!< 0x00000040 */
#define SD_Capabilities1_DRVD         SD_Capabilities1_DRVD_Msk                     /*!< 1.8V Line Driver Type D Supported. */
#define SD_Capabilities1_RTNGCNT_Pos  (8)
#define SD_Capabilities1_RTNGCNT_Msk  (0xFUL << SD_Capabilities1_RTNGCNT_Pos)       /*!< 0x00000F00 */
#define SD_Capabilities1_RTNGCNT      SD_Capabilities1_RTNGCNT_Msk                  /*!< Timer Count for Re-Tuning. */
#define SD_Capabilities1_UTSM50_Pos   (14)
#define SD_Capabilities1_UTSM50_Msk   (0x1UL << SD_Capabilities1_UTSM50_Pos)        /*!< 0x00002000 */
#define SD_Capabilities1_UTSM50       SD_Capabilities1_UTSM50_Msk                   /*!< Use Tuning for SDR50. */
#define SD_Capabilities1_RTNGM_Pos    (14)
#define SD_Capabilities1_RTNGM_Msk    (0x3UL << SD_Capabilities1_RTNGM_Pos)         /*!< 0x0000C000 */
#define SD_Capabilities1_RTNGM        SD_Capabilities1_RTNGM_Msk                    /*!< Re-Tuning Modes. */
#define SD_Capabilities1_CLKMPR_Pos   (16)
#define SD_Capabilities1_CLKMPR_Msk   (0xFFUL << SD_Capabilities1_CLKMPR_Pos)       /*!< 0x00FF0000 */
#define SD_Capabilities1_CLKMPR       SD_Capabilities1_CLKMPR_Msk                   /*!< Clock Multiplier. */
/******************  Bit definition for SRS18 register  ******************/
#define SD_Capabilities2_MC33_Pos     (0)
#define SD_Capabilities2_MC33_Msk     (0xFFUL << SD_Capabilities2_MC33_Pos)         /*!< 0x000000FF */
#define SD_Capabilities2_MC33         SD_Capabilities2_MC33_Msk                     /*!< Maximum Current for 3.3V. */
#define SD_Capabilities2_MC30_Pos     (8)
#define SD_Capabilities2_MC30_Msk     (0xFFUL << SD_Capabilities2_MC30_Pos)         /*!< 0x0000FF00 */
#define SD_Capabilities2_MC30         SD_Capabilities2_MC30_Msk                     /*!< Maximum Current for 3.0V. */
#define SD_Capabilities2_MC18_Pos     (16)
#define SD_Capabilities2_MC18_Msk     (0xFFUL << SD_Capabilities2_MC18_Pos)         /*!< 0x00FF0000 */
#define SD_Capabilities2_MC18         SD_Capabilities2_MC18_Msk                     /*!< Maximum Current for 1.8V. */
/******************  Bit definition for SRS20 register  ******************/
#define SD_FETR_ACNE_FE_Pos           (0)
#define SD_FETR_ACNE_FE_Msk           (0x1UL << SD_FETR_ACNE_FE_Pos)              /*!< 0x00000001 */
#define SD_FETR_ACNE_FE               SD_FETR_ACNE_FE_Msk                         /*!< Force Auto CMD12 Not Executed Event. */
#define SD_FETR_ACTE_FE_Pos           (1)
#define SD_FETR_ACTE_FE_Msk           (0x1UL << SD_FETR_ACTE_FE_Pos)              /*!< 0x00000002 */
#define SD_FETR_ACTE_FE               SD_FETR_ACTE_FE_Msk                         /*!< Force Auto CMD12 Timeout Error Event. */
#define SD_FETR_ACCE_FE_Pos           (2)
#define SD_FETR_ACCE_FE_Msk           (0x1UL << SD_FETR_ACCE_FE_Pos)              /*!< 0x00000004 */
#define SD_FETR_ACCE_FE               SD_FETR_ACCE_FE_Msk                         /*!< Force Auto CMD12 CRC Error Event. */
#define SD_FETR_ACEBE_FE_Pos          (3)
#define SD_FETR_ACEBE_FE_Msk          (0x1UL << SD_FETR_ACEBE_FE_Pos)             /*!< 0x00000008 */
#define SD_FETR_ACEBE_FE              SD_FETR_ACEBE_FE_Msk                        /*!< Force Auto CMD12 End Bit Error Event. */
#define SD_FETR_ACIE_FE_Pos           (4)
#define SD_FETR_ACIE_FE_Msk           (0x1UL << SD_FETR_ACIE_FE_Pos)              /*!< 0x00000010 */
#define SD_FETR_ACIE_FE               SD_FETR_ACIE_FE_Msk                         /*!< Force Auto CMD12 Index Error Event. */
#define SD_FETR_CNIACE_FE_Pos         (7)
#define SD_FETR_CNIACE_FE_Msk         (0x1UL << SD_FETR_CNIACE_FE_Pos)            /*!< 0x00000080 */
#define SD_FETR_CNIACE_FE             SD_FETR_CNIACE_FE_Msk                       /*!< Force Command Not Issued By Auto CMD12 Error Event. */
#define SD_FETR_ECT_FE_Pos            (16)
#define SD_FETR_ECT_FE_Msk            (0x1UL << SD_FETR_ECT_FE_Pos)               /*!< 0x00010000 */
#define SD_FETR_ECT_FE                SD_FETR_ECT_FE_Msk                          /*!< Force Command Timeout Error Event. */
#define SD_FETR_ECCRC_FE_Pos          (17)
#define SD_FETR_ECCRC_FE_Msk          (0x1UL << SD_FETR_ECCRC_FE_Pos)             /*!< 0x00020000 */
#define SD_FETR_ECCRC_FE              SD_FETR_ECCRC_FE_Msk                        /*!< Force Command CRC Error Event. */
#define SD_FETR_ECEB_FE_Pos           (18)
#define SD_FETR_ECEB_FE_Msk           (0x1UL << SD_FETR_ECEB_FE_Pos)              /*!< 0x00040000 */
#define SD_FETR_ECEB_FE               SD_FETR_ECEB_FE_Msk                         /*!< Force Command End Bit Error Event. */
#define SD_FETR_ECI_FE_Pos            (19)
#define SD_FETR_ECI_FE_Msk            (0x1UL << SD_FETR_ECI_FE_Pos)               /*!< 0x00080000 */
#define SD_FETR_ECI_FE                SD_FETR_ECI_FE_Msk                          /*!< Force Command Index Error Event. */
#define SD_FETR_EDT_FE_Pos            (20)
#define SD_FETR_EDT_FE_Msk            (0x1UL << SD_FETR_EDT_FE_Pos)               /*!< 0x00100000 */
#define SD_FETR_EDT_FE                SD_FETR_EDT_FE_Msk                          /*!< Force Data Timeout Error Event. */
#define SD_FETR_EDCRC_FE_Pos          (21)
#define SD_FETR_EDCRC_FE_Msk          (0x1UL << SD_FETR_EDCRC_FE_Pos)             /*!< 0x00200000 */
#define SD_FETR_EDCRC_FE              SD_FETR_EDCRC_FE_Msk                        /*!< Force Data CRC Error Event. */
#define SD_FETR_EDEB_FE_Pos           (22)
#define SD_FETR_EDEB_FE_Msk           (0x1UL << SD_FETR_EDEB_FE_Pos)              /*!< 0x00400000 */
#define SD_FETR_EDEB_FE               SD_FETR_EDEB_FE_Msk                         /*!< Force Data End Bit Error Event. */
#define SD_FETR_ECL_FE_Pos            (23)
#define SD_FETR_ECL_FE_Msk            (0x1UL << SD_FETR_ECL_FE_Pos)               /*!< 0x00800000 */
#define SD_FETR_ECL_FE                SD_FETR_ECL_FE_Msk                          /*!< Force Current Limit Error Event. */
#define SD_FETR_EAC12_FE_Pos          (24)
#define SD_FETR_EAC12_FE_Msk          (0x1UL << SD_FETR_EAC12_FE_Pos)             /*!< 0x01000000 */
#define SD_FETR_EAC12_FE              SD_FETR_EAC12_FE_Msk                        /*!< Force Auto CMD12 Error Event. */
#define SD_FETR_EADMA_FE_Pos          (25)
#define SD_FETR_EADMA_FE_Msk          (0x1UL << SD_FETR_EADMA_FE_Pos)             /*!< 0x02000000 */
#define SD_FETR_EADMA_FE              SD_FETR_EADMA_FE_Msk                        /*!< Force ADMA Error Event. */
/******************  Bit definition for SRS21 register  ******************/
#define SD_ADMA_ESR_ADMAES_Pos        (0)
#define SD_ADMA_ESR_ADMAES_Msk        (0x3UL << SD_ADMA_ESR_ADMAES_Pos)           /*!< 0x00000003 */
#define SD_ADMA_ESR_ADMAES            SD_ADMA_ESR_ADMAES_Msk                      /*!< ADMA Error State. */
#define SD_ADMA_ESR_ADMAL_Pos         (2)
#define SD_ADMA_ESR_ADMAL_Msk         (0x1UL << SD_ADMA_ESR_ADMAL_Pos)            /*!< 0x00000004 */
#define SD_ADMA_ESR_ADMAL             SD_ADMA_ESR_ADMAL_Msk                       /*!< ADMA Length Mismatch Error. */
/******************  Bit definition for SRS24 register  ******************/
#define SD_PVR0_SDCLKFS_INIT_Pos      (0)
#define SD_PVR0_SDCLKFS_INIT_Msk      (0x3FFUL << SD_PVR0_SDCLKFS_INIT_Pos)       /*!< 0x000003FF */
#define SD_PVR0_SDCLKFS_INIT          SD_PVR0_SDCLKFS_INIT_Msk                    /*!< . */
#define SD_PVR0_CGSV_INIT_Pos         (10)
#define SD_PVR0_CGSV_INIT_Msk         (0x1UL << SD_PVR0_CGSV_INIT_Pos)            /*!< 0x00000400 */
#define SD_PVR0_CGSV_INIT             SD_PVR0_CGSV_INIT_Msk                       /*!< . */
#define SD_PVR0_DRVSSV_INIT_Pos       (14)
#define SD_PVR0_DRVSSV_INIT_Msk       (0x3UL << SD_PVR0_DRVSSV_INIT_Pos)          /*!< 0x0000C000 */
#define SD_PVR0_DRVSSV_INIT           SD_PVR0_DRVSSV_INIT_Msk                     /*!< . */
#define SD_PVR0_SDCLKFS_DS_Pos        (16)
#define SD_PVR0_SDCLKFS_DS_Msk        (0x3FFUL << SD_PVR0_SDCLKFS_DS_Pos)         /*!< 0x03FF0000 */
#define SD_PVR0_SDCLKFS_DS            SD_PVR0_SDCLKFS_DS_Msk                      /*!< . */
#define SD_PVR0_CGSV_DS_Pos           (26)
#define SD_PVR0_CGSV_DS_Msk           (0x1UL << SD_PVR0_CGSV_DS_Pos)              /*!< 0x04000000 */
#define SD_PVR0_CGSV_DS               SD_PVR0_CGSV_DS_Msk                         /*!< . */
#define SD_PVR0_DRVSSV_DS_Pos         (30)
#define SD_PVR0_DRVSSV_DS_Msk         (0x3UL << SD_PVR0_DRVSSV_DS_Pos)            /*!< 0xC0000000 */
#define SD_PVR0_DRVSSV_DS             SD_PVR0_DRVSSV_DS_Msk                       /*!< . */
/******************  Bit definition for SRS25 register  ******************/
#define SD_PVR1_SDCLKFS_HS_Pos        (0)
#define SD_PVR1_SDCLKFS_HS_Msk        (0x3FFUL << SD_PVR1_SDCLKFS_HS_Pos)         /*!< 0x000003FF */
#define SD_PVR1_SDCLKFS_HS            SD_PVR1_SDCLKFS_HS_Msk                      /*!< . */
#define SD_PVR1_CGSV_HS_Pos           (10)
#define SD_PVR1_CGSV_HS_Msk           (0x1UL << SD_PVR1_CGSV_HS_Pos)              /*!< 0x00000400 */
#define SD_PVR1_CGSV_HS               SD_PVR1_CGSV_HS_Msk                         /*!< . */
#define SD_PVR1_DRVSSV_HS_Pos         (14)
#define SD_PVR1_DRVSSV_HS_Msk         (0x3UL << SD_PVR1_DRVSSV_HS_Pos)            /*!< 0x0000C000 */
#define SD_PVR1_DRVSSV_HS             SD_PVR1_DRVSSV_HS_Msk                       /*!< . */
#define SD_PVR1_SDCLKFS_SDR12_Pos     (16)
#define SD_PVR1_SDCLKFS_SDR12_Msk     (0x3FFUL << SD_PVR1_SDCLKFS_SDR12_Pos)      /*!< 0x03FF0000 */
#define SD_PVR1_SDCLKFS_SDR12         SD_PVR1_SDCLKFS_SDR12_Msk                   /*!< . */
#define SD_PVR1_CGSV_SDR12_Pos        (26)
#define SD_PVR1_CGSV_SDR12_Msk        (0x1UL << SD_PVR1_CGSV_SDR12_Pos)           /*!< 0x04000000 */
#define SD_PVR1_CGSV_SDR12            SD_PVR1_CGSV_SDR12_Msk                      /*!< . */
#define SD_PVR1_DRVSSV_SDR12_Pos      (30)
#define SD_PVR1_DRVSSV_SDR12_Msk      (0x3UL << SD_PVR1_DRVSSV_SDR12_Pos)         /*!< 0xC0000000 */
#define SD_PVR1_DRVSSV_SDR12          SD_PVR1_DRVSSV_SDR12_Msk                    /*!< . */
/******************  Bit definition for SRS26 register  ******************/
#define SD_PVR2_SDCLKFS_SDR25_Pos     (0)
#define SD_PVR2_SDCLKFS_SDR25_Msk     (0x3FFUL << SD_PVR2_SDCLKFS_SDR25_Pos)      /*!< 0x000003FF */
#define SD_PVR2_SDCLKFS_SDR25         SD_PVR2_SDCLKFS_SDR25_Msk                   /*!< . */
#define SD_PVR2_CGSV_SDR25_Pos        (10)
#define SD_PVR2_CGSV_SDR25_Msk        (0x1UL << SD_PVR2_CGSV_SDR25_Pos)           /*!< 0x00000400 */
#define SD_PVR2_CGSV_SDR25            SD_PVR2_CGSV_SDR25_Msk                      /*!< . */
#define SD_PVR2_DRVSSV_SDR25_Pos      (14)
#define SD_PVR2_DRVSSV_SDR25_Msk      (0x3UL << SD_PVR2_DRVSSV_SDR25_Pos)         /*!< 0x0000C000 */
#define SD_PVR2_DRVSSV_SDR25          SD_PVR2_DRVSSV_SDR25_Msk                    /*!< . */
#define SD_PVR2_SDCLKFS_SDR50_Pos     (16)
#define SD_PVR2_SDCLKFS_SDR50_Msk     (0x3FFUL << SD_PVR2_SDCLKFS_SDR50_Pos)      /*!< 0x03FF0000 */
#define SD_PVR2_SDCLKFS_SDR50         SD_PVR2_SDCLKFS_SDR50_Msk                   /*!< . */
#define SD_PVR2_CGSV_SDR50_Pos        (26)
#define SD_PVR2_CGSV_SDR50_Msk        (0x1UL << SD_PVR2_CGSV_SDR50_Pos)           /*!< 0x04000000 */
#define SD_PVR2_CGSV_SDR50            SD_PVR2_CGSV_SDR50_Msk                      /*!< . */
#define SD_PVR2_DRVSSV_SDR50_Pos      (30)
#define SD_PVR2_DRVSSV_SDR50_Msk      (0x3UL << SD_PVR2_DRVSSV_SDR50_Pos)         /*!< 0xC0000000 */
#define SD_PVR2_DRVSSV_SDR50          SD_PVR2_DRVSSV_SDR50_Msk                    /*!< . */
/******************  Bit definition for SRS27 register  ******************/
#define SD_PVR3_SDCLKFS_SDR104_Pos    (0)
#define SD_PVR3_SDCLKFS_SDR104_Msk    (0x3FFUL << SD_PVR3_SDCLKFS_SDR104_Pos)     /*!< 0x000003FF */
#define SD_PVR3_SDCLKFS_SDR104        SD_PVR3_SDCLKFS_SDR104_Msk                  /*!< . */
#define SD_PVR3_CGSV_SDR104_Pos       (10)
#define SD_PVR3_CGSV_SDR104_Msk       (0x1UL << SD_PVR3_CGSV_SDR104_Pos)          /*!< 0x00000400 */
#define SD_PVR3_CGSV_SDR104           SD_PVR3_CGSV_SDR104_Msk                     /*!< . */
#define SD_PVR3_DRVSSV_SDR104_Pos     (14)
#define SD_PVR3_DRVSSV_SDR104_Msk     (0x3UL << SD_PVR3_DRVSSV_SDR104_Pos)        /*!< 0x0000C000 */
#define SD_PVR3_DRVSSV_SDR104         SD_PVR3_DRVSSV_SDR104_Msk                   /*!< . */
#define SD_PVR3_SDCLKFS_DDR50_Pos     (16)
#define SD_PVR3_SDCLKFS_DDR50_Msk     (0x3FFUL << SD_PVR3_SDCLKFS_DDR50_Pos)      /*!< 0x03FF0000 */
#define SD_PVR3_SDCLKFS_DDR50         SD_PVR3_SDCLKFS_DDR50_Msk                   /*!< . */
#define SD_PVR3_CGSV_DDR50_Pos        (26)
#define SD_PVR3_CGSV_DDR50_Msk        (0x1UL << SD_PVR3_CGSV_DDR50_Pos)           /*!< 0x04000000 */
#define SD_PVR3_CGSV_DDR50            SD_PVR3_CGSV_DDR50_Msk                      /*!< . */
#define SD_PVR3_DRVSSV_DDR50_Pos      (30)
#define SD_PVR3_DRVSSV_DDR50_Msk      (0x3UL << SD_PVR3_DRVSSV_DDR50_Pos)         /*!< 0xC0000000 */
#define SD_PVR3_DRVSSV_DDR50          SD_PVR3_DRVSSV_DDR50_Msk                    /*!< . */
/******************  Bit definition for SRS56 register  ******************/
#define SD_SBCR_NCP_Pos               (0)
#define SD_SBCR_NCP_Msk               (0x7UL << SD_SBCR_NCP_Pos)                  /*!< 0x00000007 */
#define SD_SBCR_NCP                   SD_SBCR_NCP_Msk                             /*!< Number of Clock Pins. */
#define SD_SBCR_NIIP_Pos              (4)
#define SD_SBCR_NIIP_Msk              (0x3UL << SD_SBCR_NIIP_Pos)                 /*!< 0x00000030 */
#define SD_SBCR_NIIP                  SD_SBCR_NIIP_Msk                            /*!< Number of Interrupt Input Pins. */
#define SD_SBCR_BWP_Pos               (8)
#define SD_SBCR_BWP_Msk               (0x7FUL << SD_SBCR_BWP_Pos)                 /*!< 0x00007F00 */
#define SD_SBCR_BWP                   SD_SBCR_BWP_Msk                             /*!< Bus Width Preset. */
#define SD_SBCR_CPS_Pos               (16)
#define SD_SBCR_CPS_Msk               (0x7UL << SD_SBCR_CPS_Pos)                  /*!< 0x00070000 */
#define SD_SBCR_CPS                   SD_SBCR_CPS_Msk                             /*!< Clock Pin Select. */
#define SD_SBCR_IPS_Pos               (20)
#define SD_SBCR_IPS_Msk               (0x7UL << SD_SBCR_IPS_Pos)                  /*!< 0x00700000 */
#define SD_SBCR_IPS                   SD_SBCR_IPS_Msk                             /*!< Interrupt Pin Select. */
#define SD_SBCR_BEPC_Pos              (24)
#define SD_SBCR_BEPC_Msk              (0x7FUL << SD_SBCR_BEPC_Pos)                /*!< 0x7F000000 */
#define SD_SBCR_BEPC                  SD_SBCR_BEPC_Msk                            /*!< Back-End Power Control. */
/******************  Bit definition for CRS register  ******************/
#define SD_CRS_ISES_Pos               (0)
#define SD_CRS_ISES_Msk               (0xFUL << SD_CRS_ISES_Pos)                  /*!< 0x0000000F */
#define SD_CRS_ISES                   SD_CRS_ISES_Msk                             /*!< Interrupt Signal For Each Slot. */
#define SD_CRS_SVN_Pos                (16)
#define SD_CRS_SVN_Msk                (0xFFUL << SD_CRS_SVN_Pos)                  /*!< 0x00FF0000 */
#define SD_CRS_SVN                    SD_CRS_SVN_Msk                              /*!< Specification Version Number. */
#define SD_CRS_VVN_Pos                (24)
#define SD_CRS_VVN_Msk                (0xFFUL << SD_CRS_VVN_Pos)                  /*!< 0xFF000000 */
#define SD_CRS_VVN                    SD_CRS_VVN_Msk                              /*!< Vendor Version Number. */

/******************************************************************************/
/*                                                                            */
/*                         Direct Memory Access                               */
/*                                                                            */
/******************************************************************************/
#define IS_DMA_ALL_INSTANCE(INSTANCE)     ((INSTANCE) == DMA)
/******************  Bit definition for DMAC_CFGREG register  ******************/
#define DMA_CFG_DMAC_EN_Pos               (0U)
#define DMA_CFG_DMAC_EN_Msk               (0x01UL << DMA_CFG_DMAC_EN_Pos)               /*!< 0x00000000 00000001 */
#define DMA_CFG_DMAC_EN                   DMA_CFG_DMAC_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac. */
#define DMA_CFG_INT_EN_Pos                (1U)
#define DMA_CFG_INT_EN_Msk                (0x01UL << DMA_CFG_INT_EN_Pos)                /*!< 0x00000000 00000002 */
#define DMA_CFG_INT_EN                    DMA_CFG_INT_EN_Msk                            /*!< This bit is used to globally enable the interrupt generation. */

/******************  Bit definition for DMAC_CHENREG register  ******************/
#define DMA_CHEN_CH1_EN_Pos               (0U)
#define DMA_CHEN_CH1_EN_Msk               (0x01UL << DMA_CHEN_CH1_EN_Pos)               /*!< 0x00000000 00000001 */
#define DMA_CHEN_CH1_EN                   DMA_CHEN_CH1_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-1. */
#define DMA_CHEN_CH2_EN_Pos               (1U)
#define DMA_CHEN_CH2_EN_Msk               (0x01UL << DMA_CHEN_CH2_EN_Pos)               /*!< 0x00000000 00000002 */
#define DMA_CHEN_CH2_EN                   DMA_CHEN_CH2_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-2. */
#define DMA_CHEN_CH3_EN_Pos               (2U)
#define DMA_CHEN_CH3_EN_Msk               (0x01UL << DMA_CHEN_CH3_EN_Pos)               /*!< 0x00000000 00000004 */
#define DMA_CHEN_CH3_EN                   DMA_CHEN_CH3_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-3. */
#define DMA_CHEN_CH4_EN_Pos               (3U)
#define DMA_CHEN_CH4_EN_Msk               (0x01UL << DMA_CHEN_CH4_EN_Pos)               /*!< 0x00000000 00000008 */
#define DMA_CHEN_CH4_EN                   DMA_CHEN_CH4_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-4. */
#define DMA_CHEN_CH5_EN_Pos               (4U)
#define DMA_CHEN_CH5_EN_Msk               (0x01UL << DMA_CHEN_CH5_EN_Pos)               /*!< 0x00000000 00000010 */
#define DMA_CHEN_CH5_EN                   DMA_CHEN_CH5_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-5. */
#define DMA_CHEN_CH6_EN_Pos               (5U)
#define DMA_CHEN_CH6_EN_Msk               (0x01UL << DMA_CHEN_CH6_EN_Pos)               /*!< 0x00000000 00000020 */
#define DMA_CHEN_CH6_EN                   DMA_CHEN_CH6_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-6. */
#define DMA_CHEN_CH7_EN_Pos               (6U)
#define DMA_CHEN_CH7_EN_Msk               (0x01UL << DMA_CHEN_CH7_EN_Pos)               /*!< 0x00000000 00000040 */
#define DMA_CHEN_CH7_EN                   DMA_CHEN_CH7_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-7. */
#define DMA_CHEN_CH8_EN_Pos               (7U)
#define DMA_CHEN_CH8_EN_Msk               (0x01UL << DMA_CHEN_CH8_EN_Pos)               /*!< 0x00000000 00000080 */
#define DMA_CHEN_CH8_EN                   DMA_CHEN_CH8_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-8. */
#define DMA_CHEN_CH1_EN_WE_Pos            (8U)
#define DMA_CHEN_CH1_EN_WE_Msk            (0x01UL << DMA_CHEN_CH1_EN_WE_Pos)            /*!< 0x00000000 00000100 */
#define DMA_CHEN_CH1_EN_WE                DMA_CHEN_CH1_EN_WE_Msk                        /*!< DW_axi_dmac Channel-1 Enable Write Enable bit. */
#define DMA_CHEN_CH2_EN_WE_Pos            (9U)
#define DMA_CHEN_CH2_EN_WE_Msk            (0x01UL << DMA_CHEN_CH2_EN_WE_Pos)            /*!< 0x00000000 00000200 */
#define DMA_CHEN_CH2_EN_WE                DMA_CHEN_CH2_EN_WE_Msk                        /*!< DW_axi_dmac Channel-2 Enable Write Enable bit. */
#define DMA_CHEN_CH3_EN_WE_Pos            (10U)
#define DMA_CHEN_CH3_EN_WE_Msk            (0x01UL << DMA_CHEN_CH3_EN_WE_Pos)            /*!< 0x00000000 00000400 */
#define DMA_CHEN_CH3_EN_WE                DMA_CHEN_CH3_EN_WE_Msk                        /*!< DW_axi_dmac Channel-3 Enable Write Enable bit. */
#define DMA_CHEN_CH4_EN_WE_Pos            (11U)
#define DMA_CHEN_CH4_EN_WE_Msk            (0x01UL << DMA_CHEN_CH4_EN_WE_Pos)            /*!< 0x00000000 00000800 */
#define DMA_CHEN_CH4_EN_WE                DMA_CHEN_CH4_EN_WE_Msk                        /*!< DW_axi_dmac Channel-4 Enable Write Enable bit. */
#define DMA_CHEN_CH5_EN_WE_Pos            (12U)
#define DMA_CHEN_CH5_EN_WE_Msk            (0x01UL << DMA_CHEN_CH5_EN_WE_Pos)            /*!< 0x00000000 00001000 */
#define DMA_CHEN_CH5_EN_WE                DMA_CHEN_CH5_EN_WE_Msk                        /*!< DW_axi_dmac Channel-5 Enable Write Enable bit. */
#define DMA_CHEN_CH6_EN_WE_Pos            (13U)
#define DMA_CHEN_CH6_EN_WE_Msk            (0x01UL << DMA_CHEN_CH6_EN_WE_Pos)            /*!< 0x00000000 00002000 */
#define DMA_CHEN_CH6_EN_WE                DMA_CHEN_CH6_EN_WE_Msk                        /*!< DW_axi_dmac Channel-6 Enable Write Enable bit. */
#define DMA_CHEN_CH7_EN_WE_Pos            (14U)
#define DMA_CHEN_CH7_EN_WE_Msk            (0x01UL << DMA_CHEN_CH7_EN_WE_Pos)            /*!< 0x00000000 00004000 */
#define DMA_CHEN_CH7_EN_WE                DMA_CHEN_CH7_EN_WE_Msk                        /*!< DW_axi_dmac Channel-7 Enable Write Enable bit. */
#define DMA_CHEN_CH8_EN_WE_Pos            (15U)
#define DMA_CHEN_CH8_EN_WE_Msk            (0x01UL << DMA_CHEN_CH8_EN_WE_Pos)            /*!< 0x00000000 00008000 */
#define DMA_CHEN_CH8_EN_WE                DMA_CHEN_CH8_EN_WE_Msk                        /*!< DW_axi_dmac Channel-8 Enable Write Enable bit. */
#define DMA_CHEN_CH1_SUSP_Pos             (16U)
#define DMA_CHEN_CH1_SUSP_Msk             (0x01UL << DMA_CHEN_CH1_SUSP_Pos)             /*!< 0x00000000 00010000 */
#define DMA_CHEN_CH1_SUSP                 DMA_CHEN_CH1_SUSP_Msk                         /*!< Channel-1 Suspend Request. */
#define DMA_CHEN_CH2_SUSP_Pos             (17U)
#define DMA_CHEN_CH2_SUSP_Msk             (0x01UL << DMA_CHEN_CH2_SUSP_Pos)             /*!< 0x00000000 00020000 */
#define DMA_CHEN_CH2_SUSP                 DMA_CHEN_CH2_SUSP_Msk                         /*!< Channel-2 Suspend Request. */
#define DMA_CHEN_CH3_SUSP_Pos             (18U)
#define DMA_CHEN_CH3_SUSP_Msk             (0x01UL << DMA_CHEN_CH3_SUSP_Pos)             /*!< 0x00000000 00040000 */
#define DMA_CHEN_CH3_SUSP                 DMA_CHEN_CH3_SUSP_Msk                         /*!< Channel-3 Suspend Request. */
#define DMA_CHEN_CH4_SUSP_Pos             (19U)
#define DMA_CHEN_CH4_SUSP_Msk             (0x01UL << DMA_CHEN_CH4_SUSP_Pos)             /*!< 0x00000000 00080000 */
#define DMA_CHEN_CH4_SUSP                 DMA_CHEN_CH4_SUSP_Msk                         /*!< Channel-4 Suspend Request. */
#define DMA_CHEN_CH5_SUSP_Pos             (20U)
#define DMA_CHEN_CH5_SUSP_Msk             (0x01UL << DMA_CHEN_CH5_SUSP_Pos)             /*!< 0x00000000 00100000 */
#define DMA_CHEN_CH5_SUSP                 DMA_CHEN_CH5_SUSP_Msk                         /*!< Channel-5 Suspend Request. */
#define DMA_CHEN_CH6_SUSP_Pos             (21U)
#define DMA_CHEN_CH6_SUSP_Msk             (0x01UL << DMA_CHEN_CH6_SUSP_Pos)             /*!< 0x00000000 00200000 */
#define DMA_CHEN_CH6_SUSP                 DMA_CHEN_CH6_SUSP_Msk                         /*!< Channel-6 Suspend Request. */
#define DMA_CHEN_CH7_SUSP_Pos             (22U)
#define DMA_CHEN_CH7_SUSP_Msk             (0x01UL << DMA_CHEN_CH7_SUSP_Pos)             /*!< 0x00000000 00400000 */
#define DMA_CHEN_CH7_SUSP                 DMA_CHEN_CH7_SUSP_Msk                         /*!< Channel-7 Suspend Request. */
#define DMA_CHEN_CH8_SUSP_Pos             (23U)
#define DMA_CHEN_CH8_SUSP_Msk             (0x01UL << DMA_CHEN_CH8_SUSP_Pos)             /*!< 0x00000000 00800000 */
#define DMA_CHEN_CH8_SUSP                 DMA_CHEN_CH8_SUSP_Msk                         /*!< Channel-8 Suspend Request. */
#define DMA_CHEN_CH1_SUSP_WE_Pos          (24U)
#define DMA_CHEN_CH1_SUSP_WE_Msk          (0x01UL << DMA_CHEN_CH1_SUSP_WE_Pos)          /*!< 0x00000000 01000000 */
#define DMA_CHEN_CH1_SUSP_WE              DMA_CHEN_CH1_SUSP_WE_Msk                      /*!< This bit is used as a write enable to the Channel-1 Suspend bit. The read back value of this register bit is always 0. */
#define DMA_CHEN_CH2_SUSP_WE_Pos          (25U)
#define DMA_CHEN_CH2_SUSP_WE_Msk          (0x01UL << DMA_CHEN_CH2_SUSP_WE_Pos)          /*!< 0x00000000 02000000 */
#define DMA_CHEN_CH2_SUSP_WE              DMA_CHEN_CH2_SUSP_WE_Msk                      /*!< This bit is used as a write enable to the Channel-2 Suspend bit. The read back value of this register bit is always 0. */
#define DMA_CHEN_CH3_SUSP_WE_Pos          (26U)
#define DMA_CHEN_CH3_SUSP_WE_Msk          (0x01UL << DMA_CHEN_CH3_SUSP_WE_Pos)          /*!< 0x00000000 04000000 */
#define DMA_CHEN_CH3_SUSP_WE              DMA_CHEN_CH3_SUSP_WE_Msk                      /*!< This bit is used as a write enable to the Channel-3 Suspend bit. The read back value of this register bit is always 0. */
#define DMA_CHEN_CH4_SUSP_WE_Pos          (27U)
#define DMA_CHEN_CH4_SUSP_WE_Msk          (0x01UL << DMA_CHEN_CH4_SUSP_WE_Pos)          /*!< 0x00000000 08000000 */
#define DMA_CHEN_CH4_SUSP_WE              DMA_CHEN_CH4_SUSP_WE_Msk                      /*!< This bit is used as a write enable to the Channel-4 Suspend bit. The read back value of this register bit is always 0. */
#define DMA_CHEN_CH5_SUSP_WE_Pos          (28U)
#define DMA_CHEN_CH5_SUSP_WE_Msk          (0x01UL << DMA_CHEN_CH5_SUSP_WE_Pos)          /*!< 0x00000000 10000000 */
#define DMA_CHEN_CH5_SUSP_WE              DMA_CHEN_CH5_SUSP_WE_Msk                      /*!< This bit is used as a write enable to the Channel-5 Suspend bit. The read back value of this register bit is always 0. */
#define DMA_CHEN_CH6_SUSP_WE_Pos          (29U)
#define DMA_CHEN_CH6_SUSP_WE_Msk          (0x01UL << DMA_CHEN_CH6_SUSP_WE_Pos)          /*!< 0x00000000 20000000 */
#define DMA_CHEN_CH6_SUSP_WE              DMA_CHEN_CH6_SUSP_WE_Msk                      /*!< This bit is used as a write enable to the Channel-6 Suspend bit. The read back value of this register bit is always 0. */
#define DMA_CHEN_CH7_SUSP_WE_Pos          (30U)
#define DMA_CHEN_CH7_SUSP_WE_Msk          (0x01UL << DMA_CHEN_CH7_SUSP_WE_Pos)          /*!< 0x00000000 40000000 */
#define DMA_CHEN_CH7_SUSP_WE              DMA_CHEN_CH7_SUSP_WE_Msk                      /*!< This bit is used as a write enable to the Channel-7 Suspend bit. The read back value of this register bit is always 0. */
#define DMA_CHEN_CH8_SUSP_WE_Pos          (31U)
#define DMA_CHEN_CH8_SUSP_WE_Msk          (0x01UL << DMA_CHEN_CH8_SUSP_WE_Pos)          /*!< 0x00000000 80000000 */
#define DMA_CHEN_CH8_SUSP_WE              DMA_CHEN_CH8_SUSP_WE_Msk                      /*!< This bit is used as a write enable to the Channel-8 Suspend bit. The read back value of this register bit is always 0. */
#define DMA_CHEN_CH1_ABORT_Pos            (32U)
#define DMA_CHEN_CH1_ABORT_Msk            (0x01UL << DMA_CHEN_CH1_ABORT_Pos)            /*!< 0x00000001 00000000 */
#define DMA_CHEN_CH1_ABORT                DMA_CHEN_CH1_ABORT_Msk                        /*!< Channel-1 Abort Request. */
#define DMA_CHEN_CH2_ABORT_Pos            (33U)
#define DMA_CHEN_CH2_ABORT_Msk            (0x01UL << DMA_CHEN_CH2_ABORT_Pos)            /*!< 0x00000002 00000000 */
#define DMA_CHEN_CH2_ABORT                DMA_CHEN_CH2_ABORT_Msk                        /*!< This bit is used to write enable the Channel-1 Abort bit. */
#define DMA_CHEN_CH3_ABORT_Pos            (34U)
#define DMA_CHEN_CH3_ABORT_Msk            (0x01UL << DMA_CHEN_CH3_ABORT_Pos)            /*!< 0x00000004 00000000 */
#define DMA_CHEN_CH3_ABORT                DMA_CHEN_CH3_ABORT_Msk                        /*!< Channel-3 Abort Request. */
#define DMA_CHEN_CH4_ABORT_Pos            (35U)
#define DMA_CHEN_CH4_ABORT_Msk            (0x01UL << DMA_CHEN_CH4_ABORT_Pos)            /*!< 0x00000008 00000000 */
#define DMA_CHEN_CH4_ABORT                DMA_CHEN_CH4_ABORT_Msk                        /*!< Channel-4 Abort Request. */
#define DMA_CHEN_CH5_ABORT_Pos            (36U)
#define DMA_CHEN_CH5_ABORT_Msk            (0x01UL << DMA_CHEN_CH5_ABORT_Pos)            /*!< 0x00000010 00000000 */
#define DMA_CHEN_CH5_ABORT                DMA_CHEN_CH5_ABORT_Msk                        /*!< Channel-5 Abort Request. */
#define DMA_CHEN_CH6_ABORT_Pos            (37U)
#define DMA_CHEN_CH6_ABORT_Msk            (0x01UL << DMA_CHEN_CH6_ABORT_Pos)            /*!< 0x00000020 00000000 */
#define DMA_CHEN_CH6_ABORT                DMA_CHEN_CH6_ABORT_Msk                        /*!< Channel-6 Abort Request. */
#define DMA_CHEN_CH7_ABORT_Pos            (38U)
#define DMA_CHEN_CH7_ABORT_Msk            (0x01UL << DMA_CHEN_CH7_ABORT_Pos)            /*!< 0x00000040 00000000 */
#define DMA_CHEN_CH7_ABORT                DMA_CHEN_CH7_ABORT_Msk                        /*!< Channel-7 Abort Request. */
#define DMA_CHEN_CH8_ABORT_Pos            (39U)
#define DMA_CHEN_CH8_ABORT_Msk            (0x01UL << DMA_CHEN_CH8_ABORT_Pos)            /*!< 0x00000080 00000000 */
#define DMA_CHEN_CH8_ABORT                DMA_CHEN_CH8_ABORT_Msk                        /*!< Channel-8 Abort Request. */
#define DMA_CHEN_CH1_ABORT_WE_Pos         (40U)
#define DMA_CHEN_CH1_ABORT_WE_Msk         (0x01UL << DMA_CHEN_CH1_ABORT_WE_Pos)         /*!< 0x00000100 00000000 */
#define DMA_CHEN_CH1_ABORT_WE             DMA_CHEN_CH1_ABORT_WE_Msk                     /*!< This bit is used to write enable the Channel-1 Abort bit. */
#define DMA_CHEN_CH2_ABORT_WE_Pos         (41U)
#define DMA_CHEN_CH2_ABORT_WE_Msk         (0x01UL << DMA_CHEN_CH2_ABORT_WE_Pos)         /*!< 0x00000200 00000000 */
#define DMA_CHEN_CH2_ABORT_WE             DMA_CHEN_CH2_ABORT_WE_Msk                     /*!< This bit is used to write enable the Channel-2 Abort bit. */
#define DMA_CHEN_CH3_ABORT_WE_Pos         (42U)
#define DMA_CHEN_CH3_ABORT_WE_Msk         (0x01UL << DMA_CHEN_CH3_ABORT_WE_Pos)         /*!< 0x00000400 00000000 */
#define DMA_CHEN_CH3_ABORT_WE             DMA_CHEN_CH3_ABORT_WE_Msk                     /*!< This bit is used to write enable the Channel-3 Abort bit. */
#define DMA_CHEN_CH4_ABORT_WE_Pos         (43U)
#define DMA_CHEN_CH4_ABORT_WE_Msk         (0x01UL << DMA_CHEN_CH4_ABORT_WE_Pos)         /*!< 0x00000800 00000000 */
#define DMA_CHEN_CH4_ABORT_WE             DMA_CHEN_CH4_ABORT_WE_Msk                     /*!< This bit is used to write enable the Channel-4 Abort bit. */
#define DMA_CHEN_CH5_ABORT_WE_Pos         (44U)
#define DMA_CHEN_CH5_ABORT_WE_Msk         (0x01UL << DMA_CHEN_CH5_ABORT_WE_Pos)         /*!< 0x00001000 00000000 */
#define DMA_CHEN_CH5_ABORT_WE             DMA_CHEN_CH5_ABORT_WE_Msk                     /*!< This bit is used to write enable the Channel-5 Abort bit. */
#define DMA_CHEN_CH6_ABORT_WE_Pos         (45U)
#define DMA_CHEN_CH6_ABORT_WE_Msk         (0x01UL << DMA_CHEN_CH6_ABORT_WE_Pos)         /*!< 0x00002000 00000000 */
#define DMA_CHEN_CH6_ABORT_WE             DMA_CHEN_CH6_ABORT_WE_Msk                     /*!< This bit is used to write enable the Channel-6 Abort bit. */
#define DMA_CHEN_CH7_ABORT_WE_Pos         (46U)
#define DMA_CHEN_CH7_ABORT_WE_Msk         (0x01UL << DMA_CHEN_CH7_ABORT_WE_Pos)         /*!< 0x00004000 00000000 */
#define DMA_CHEN_CH7_ABORT_WE             DMA_CHEN_CH7_ABORT_WE_Msk                     /*!< This bit is used to write enable the Channel-7 Abort bit. */
#define DMA_CHEN_CH8_ABORT_WE_Pos         (47U)
#define DMA_CHEN_CH8_ABORT_WE_Msk         (0x01UL << DMA_CHEN_CH8_ABORT_WE_Pos)         /*!< 0x00008000 00000000 */
#define DMA_CHEN_CH8_ABORT_WE             DMA_CHEN_CH8_ABORT_WE_Msk                     /*!< This bit is used to write enable the Channel-8 Abort bit. */

/******************  Bit definition for DMAC_CHENREG2 register  ******************/
#define DMA_CHEN2_CH1_EN_Pos               (0U)
#define DMA_CHEN2_CH1_EN_Msk               (0x01UL << DMA_CHEN2_CH1_EN_Pos)               /*!< 0x00000000 00000001 */
#define DMA_CHEN2_CH1_EN                   DMA_CHEN2_CH1_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-1. */
#define DMA_CHEN2_CH2_EN_Pos               (1U)
#define DMA_CHEN2_CH2_EN_Msk               (0x01UL << DMA_CHEN2_CH2_EN_Pos)               /*!< 0x00000000 00000002 */
#define DMA_CHEN2_CH2_EN                   DMA_CHEN2_CH2_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-2. */
#define DMA_CHEN2_CH3_EN_Pos               (2U)
#define DMA_CHEN2_CH3_EN_Msk               (0x01UL << DMA_CHEN2_CH3_EN_Pos)               /*!< 0x00000000 00000004 */
#define DMA_CHEN2_CH3_EN                   DMA_CHEN2_CH3_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-3. */
#define DMA_CHEN2_CH4_EN_Pos               (3U)
#define DMA_CHEN2_CH4_EN_Msk               (0x01UL << DMA_CHEN2_CH4_EN_Pos)               /*!< 0x00000000 00000008 */
#define DMA_CHEN2_CH4_EN                   DMA_CHEN2_CH4_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-4. */
#define DMA_CHEN2_CH5_EN_Pos               (4U)
#define DMA_CHEN2_CH5_EN_Msk               (0x01UL << DMA_CHEN2_CH5_EN_Pos)               /*!< 0x00000000 00000010 */
#define DMA_CHEN2_CH5_EN                   DMA_CHEN2_CH5_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-5. */
#define DMA_CHEN2_CH6_EN_Pos               (5U)
#define DMA_CHEN2_CH6_EN_Msk               (0x01UL << DMA_CHEN2_CH6_EN_Pos)               /*!< 0x00000000 00000020 */
#define DMA_CHEN2_CH6_EN                   DMA_CHEN2_CH6_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-6. */
#define DMA_CHEN2_CH7_EN_Pos               (6U)
#define DMA_CHEN2_CH7_EN_Msk               (0x01UL << DMA_CHEN2_CH7_EN_Pos)               /*!< 0x00000000 00000040 */
#define DMA_CHEN2_CH7_EN                   DMA_CHEN2_CH7_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-7. */
#define DMA_CHEN2_CH8_EN_Pos               (7U)
#define DMA_CHEN2_CH8_EN_Msk               (0x01UL << DMA_CHEN2_CH8_EN_Pos)               /*!< 0x00000000 00000080 */
#define DMA_CHEN2_CH8_EN                   DMA_CHEN2_CH8_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-8. */
#define DMA_CHEN2_CH9_EN_Pos               (8U)
#define DMA_CHEN2_CH9_EN_Msk               (0x01UL << DMA_CHEN2_CH9_EN_Pos)               /*!< 0x00000000 00000100 */
#define DMA_CHEN2_CH9_EN                   DMA_CHEN2_CH9_EN_Msk                           /*!< This bit is used to enable the DW_axi_dmac Channel-9. */
#define DMA_CHEN2_CH10_EN_Pos              (9U)
#define DMA_CHEN2_CH10_EN_Msk              (0x01UL << DMA_CHEN2_CH10_EN_Pos)              /*!< 0x00000000 00000200 */
#define DMA_CHEN2_CH10_EN                  DMA_CHEN2_CH10_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-10. */
#define DMA_CHEN2_CH11_EN_Pos              (10U)
#define DMA_CHEN2_CH11_EN_Msk              (0x01UL << DMA_CHEN2_CH11_EN_Pos)              /*!< 0x00000000 00000400 */
#define DMA_CHEN2_CH11_EN                  DMA_CHEN2_CH11_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-11. */
#define DMA_CHEN2_CH12_EN_Pos              (11U)
#define DMA_CHEN2_CH12_EN_Msk              (0x01UL << DMA_CHEN2_CH12_EN_Pos)              /*!< 0x00000000 00000800 */
#define DMA_CHEN2_CH12_EN                  DMA_CHEN2_CH12_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-12. */
#define DMA_CHEN2_CH13_EN_Pos              (12U)
#define DMA_CHEN2_CH13_EN_Msk              (0x01UL << DMA_CHEN2_CH13_EN_Pos)              /*!< 0x00000000 00001000 */
#define DMA_CHEN2_CH13_EN                  DMA_CHEN2_CH13_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-13. */
#define DMA_CHEN2_CH14_EN_Pos              (13U)
#define DMA_CHEN2_CH14_EN_Msk              (0x01UL << DMA_CHEN2_CH14_EN_Pos)              /*!< 0x00000000 00002000 */
#define DMA_CHEN2_CH14_EN                  DMA_CHEN2_CH14_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-14. */
#define DMA_CHEN2_CH15_EN_Pos              (14U)
#define DMA_CHEN2_CH15_EN_Msk              (0x01UL << DMA_CHEN2_CH15_EN_Pos)              /*!< 0x00000000 00004000 */
#define DMA_CHEN2_CH15_EN                  DMA_CHEN2_CH15_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-15. */
#define DMA_CHEN2_CH16_EN_Pos              (15U)
#define DMA_CHEN2_CH16_EN_Msk              (0x01UL << DMA_CHEN2_CH16_EN_Pos)              /*!< 0x00000000 00008000 */
#define DMA_CHEN2_CH16_EN                  DMA_CHEN2_CH16_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-16. */
#define DMA_CHEN2_CH1_EN_WE_Pos            (16U)
#define DMA_CHEN2_CH1_EN_WE_Msk            (0x01UL << DMA_CHEN2_CH1_EN_WE_Pos)            /*!< 0x00000000 00010000 */
#define DMA_CHEN2_CH1_EN_WE                DMA_CHEN2_CH1_EN_WE_Msk                        /*!< DW_axi_dmac Channel-1 Enable Write Enable bit. */
#define DMA_CHEN2_CH2_EN_WE_Pos            (17U)
#define DMA_CHEN2_CH2_EN_WE_Msk            (0x01UL << DMA_CHEN2_CH2_EN_WE_Pos)            /*!< 0x00000000 00020000 */
#define DMA_CHEN2_CH2_EN_WE                DMA_CHEN2_CH2_EN_WE_Msk                        /*!< DW_axi_dmac Channel-2 Enable Write Enable bit. */
#define DMA_CHEN2_CH3_EN_WE_Pos            (18U)
#define DMA_CHEN2_CH3_EN_WE_Msk            (0x01UL << DMA_CHEN2_CH3_EN_WE_Pos)            /*!< 0x00000000 00040000 */
#define DMA_CHEN2_CH3_EN_WE                DMA_CHEN2_CH3_EN_WE_Msk                        /*!< DW_axi_dmac Channel-3 Enable Write Enable bit. */
#define DMA_CHEN2_CH4_EN_WE_Pos            (19U)
#define DMA_CHEN2_CH4_EN_WE_Msk            (0x01UL << DMA_CHEN2_CH4_EN_WE_Pos)            /*!< 0x00000000 00080000 */
#define DMA_CHEN2_CH4_EN_WE                DMA_CHEN2_CH4_EN_WE_Msk                        /*!< DW_axi_dmac Channel-4 Enable Write Enable bit. */
#define DMA_CHEN2_CH5_EN_WE_Pos            (20U)
#define DMA_CHEN2_CH5_EN_WE_Msk            (0x01UL << DMA_CHEN2_CH5_EN_WE_Pos)            /*!< 0x00000000 00100000 */
#define DMA_CHEN2_CH5_EN_WE                DMA_CHEN2_CH5_EN_WE_Msk                        /*!< DW_axi_dmac Channel-5 Enable Write Enable bit. */
#define DMA_CHEN2_CH6_EN_WE_Pos            (21U)
#define DMA_CHEN2_CH6_EN_WE_Msk            (0x01UL << DMA_CHEN2_CH6_EN_WE_Pos)            /*!< 0x00000000 00200000 */
#define DMA_CHEN2_CH6_EN_WE                DMA_CHEN2_CH6_EN_WE_Msk                        /*!< DW_axi_dmac Channel-6 Enable Write Enable bit. */
#define DMA_CHEN2_CH7_EN_WE_Pos            (22U)
#define DMA_CHEN2_CH7_EN_WE_Msk            (0x01UL << DMA_CHEN2_CH7_EN_WE_Pos)            /*!< 0x00000000 00400000 */
#define DMA_CHEN2_CH7_EN_WE                DMA_CHEN2_CH7_EN_WE_Msk                        /*!< DW_axi_dmac Channel-7 Enable Write Enable bit. */
#define DMA_CHEN2_CH8_EN_WE_Pos            (23U)
#define DMA_CHEN2_CH8_EN_WE_Msk            (0x01UL << DMA_CHEN2_CH8_EN_WE_Pos)            /*!< 0x00000000 00800000 */
#define DMA_CHEN2_CH8_EN_WE                DMA_CHEN2_CH8_EN_WE_Msk                        /*!< DW_axi_dmac Channel-8 Enable Write Enable bit. */
#define DMA_CHEN2_CH9_EN_WE_Pos            (24U)
#define DMA_CHEN2_CH9_EN_WE_Msk            (0x01UL << DMA_CHEN2_CH9_EN_WE_Pos)            /*!< 0x00000000 01000000 */
#define DMA_CHEN2_CH9_EN_WE                DMA_CHEN2_CH9_EN_WE_Msk                        /*!< DW_axi_dmac Channel-9 Enable Write Enable bit. */
#define DMA_CHEN2_CH10_EN_WE_Pos           (25U)
#define DMA_CHEN2_CH10_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH10_EN_WE_Pos)           /*!< 0x00000000 02000000 */
#define DMA_CHEN2_CH10_EN_WE               DMA_CHEN2_CH10_EN_WE_Msk                       /*!< DW_axi_dmac Channel-10 Enable Write Enable bit. */
#define DMA_CHEN2_CH11_EN_WE_Pos           (26U)
#define DMA_CHEN2_CH11_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH11_EN_WE_Pos)           /*!< 0x00000000 04000000 */
#define DMA_CHEN2_CH11_EN_WE               DMA_CHEN2_CH11_EN_WE_Msk                       /*!< DW_axi_dmac Channel-11 Enable Write Enable bit. */
#define DMA_CHEN2_CH12_EN_WE_Pos           (27U)
#define DMA_CHEN2_CH12_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH12_EN_WE_Pos)           /*!< 0x00000000 08000000 */
#define DMA_CHEN2_CH12_EN_WE               DMA_CHEN2_CH12_EN_WE_Msk                       /*!< DW_axi_dmac Channel-12 Enable Write Enable bit. */
#define DMA_CHEN2_CH13_EN_WE_Pos           (28U)
#define DMA_CHEN2_CH13_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH13_EN_WE_Pos)           /*!< 0x00000000 10000000 */
#define DMA_CHEN2_CH13_EN_WE               DMA_CHEN2_CH13_EN_WE_Msk                       /*!< DW_axi_dmac Channel-13 Enable Write Enable bit. */
#define DMA_CHEN2_CH14_EN_WE_Pos           (29U)
#define DMA_CHEN2_CH14_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH14_EN_WE_Pos)           /*!< 0x00000000 20000000 */
#define DMA_CHEN2_CH14_EN_WE               DMA_CHEN2_CH14_EN_WE_Msk                       /*!< DW_axi_dmac Channel-14 Enable Write Enable bit. */
#define DMA_CHEN2_CH15_EN_WE_Pos           (30U)
#define DMA_CHEN2_CH15_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH15_EN_WE_Pos)           /*!< 0x00000000 40000000 */
#define DMA_CHEN2_CH15_EN_WE               DMA_CHEN2_CH15_EN_WE_Msk                       /*!< DW_axi_dmac Channel-15 Enable Write Enable bit. */
#define DMA_CHEN2_CH16_EN_WE_Pos           (31U)
#define DMA_CHEN2_CH16_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH16_EN_WE_Pos)           /*!< 0x00000000 80000000 */
#define DMA_CHEN2_CH16_EN_WE               DMA_CHEN2_CH16_EN_WE_Msk                       /*!< DW_axi_dmac Channel-16 Enable Write Enable bit. */
#define DMA_CHEN2_CH17_EN_Pos              (32U)
#define DMA_CHEN2_CH17_EN_Msk              (0x01UL << DMA_CHEN2_CH17_EN_Pos)              /*!< 0x00000001 00000000 */
#define DMA_CHEN2_CH17_EN                  DMA_CHEN2_CH17_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-17. */
#define DMA_CHEN2_CH18_EN_Pos              (33U)
#define DMA_CHEN2_CH18_EN_Msk              (0x01UL << DMA_CHEN2_CH18_EN_Pos)              /*!< 0x00000002 00000000 */
#define DMA_CHEN2_CH18_EN                  DMA_CHEN2_CH18_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-18. */
#define DMA_CHEN2_CH19_EN_Pos              (34U)
#define DMA_CHEN2_CH19_EN_Msk              (0x01UL << DMA_CHEN2_CH19_EN_Pos)              /*!< 0x00000004 00000000 */
#define DMA_CHEN2_CH19_EN                  DMA_CHEN2_CH19_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-19. */
#define DMA_CHEN2_CH20_EN_Pos              (35U)
#define DMA_CHEN2_CH20_EN_Msk              (0x01UL << DMA_CHEN2_CH20_EN_Pos)              /*!< 0x00000008 00000000 */
#define DMA_CHEN2_CH20_EN                  DMA_CHEN2_CH20_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-20. */
#define DMA_CHEN2_CH21_EN_Pos              (36U)
#define DMA_CHEN2_CH21_EN_Msk              (0x01UL << DMA_CHEN2_CH21_EN_Pos)              /*!< 0x00000010 00000000 */
#define DMA_CHEN2_CH21_EN                  DMA_CHEN2_CH21_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-21. */
#define DMA_CHEN2_CH22_EN_Pos              (37U)
#define DMA_CHEN2_CH22_EN_Msk              (0x01UL << DMA_CHEN2_CH22_EN_Pos)              /*!< 0x00000020 00000000 */
#define DMA_CHEN2_CH22_EN                  DMA_CHEN2_CH22_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-22. */
#define DMA_CHEN2_CH23_EN_Pos              (38U)
#define DMA_CHEN2_CH23_EN_Msk              (0x01UL << DMA_CHEN2_CH23_EN_Pos)              /*!< 0x00000040 00000000 */
#define DMA_CHEN2_CH23_EN                  DMA_CHEN2_CH23_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-28. */
#define DMA_CHEN2_CH24_EN_Pos              (39U)
#define DMA_CHEN2_CH24_EN_Msk              (0x01UL << DMA_CHEN2_CH24_EN_Pos)              /*!< 0x00000080 00000000 */
#define DMA_CHEN2_CH24_EN                  DMA_CHEN2_CH24_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-29. */
#define DMA_CHEN2_CH25_EN_Pos              (40U)
#define DMA_CHEN2_CH25_EN_Msk              (0x01UL << DMA_CHEN2_CH25_EN_Pos)              /*!< 0x00000100 00000000 */
#define DMA_CHEN2_CH25_EN                  DMA_CHEN2_CH25_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-30. */
#define DMA_CHEN2_CH26_EN_Pos              (41U)
#define DMA_CHEN2_CH26_EN_Msk              (0x01UL << DMA_CHEN2_CH26_EN_Pos)              /*!< 0x00000200 00000000 */
#define DMA_CHEN2_CH26_EN                  DMA_CHEN2_CH26_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-31. */
#define DMA_CHEN2_CH27_EN_Pos              (42U)
#define DMA_CHEN2_CH27_EN_Msk              (0x01UL << DMA_CHEN2_CH27_EN_Pos)              /*!< 0x00000400 00000000 */
#define DMA_CHEN2_CH27_EN                  DMA_CHEN2_CH27_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-32. */
#define DMA_CHEN2_CH28_EN_Pos              (43U)
#define DMA_CHEN2_CH28_EN_Msk              (0x01UL << DMA_CHEN2_CH28_EN_Pos)              /*!< 0x00000800 00000000 */
#define DMA_CHEN2_CH28_EN                  DMA_CHEN2_CH28_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-33. */
#define DMA_CHEN2_CH29_EN_Pos              (44U)
#define DMA_CHEN2_CH29_EN_Msk              (0x01UL << DMA_CHEN2_CH29_EN_Pos)              /*!< 0x00001000 00000000 */
#define DMA_CHEN2_CH29_EN                  DMA_CHEN2_CH29_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-34. */
#define DMA_CHEN2_CH30_EN_Pos              (45U)
#define DMA_CHEN2_CH30_EN_Msk              (0x01UL << DMA_CHEN2_CH30_EN_Pos)              /*!< 0x00002000 00000000 */
#define DMA_CHEN2_CH30_EN                  DMA_CHEN2_CH30_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-35. */
#define DMA_CHEN2_CH31_EN_Pos              (46U)
#define DMA_CHEN2_CH31_EN_Msk              (0x01UL << DMA_CHEN2_CH31_EN_Pos)              /*!< 0x00004000 00000000 */
#define DMA_CHEN2_CH31_EN                  DMA_CHEN2_CH31_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-36. */
#define DMA_CHEN2_CH32_EN_Pos              (47U)
#define DMA_CHEN2_CH32_EN_Msk              (0x01UL << DMA_CHEN2_CH32_EN_Pos)              /*!< 0x00008000 00000000 */
#define DMA_CHEN2_CH32_EN                  DMA_CHEN2_CH32_EN_Msk                          /*!< This bit is used to enable the DW_axi_dmac Channel-37. */
#define DMA_CHEN2_CH17_EN_WE_Pos           (48U)
#define DMA_CHEN2_CH17_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH17_EN_WE_Pos)           /*!< 0x00010000 00000000 */
#define DMA_CHEN2_CH17_EN_WE               DMA_CHEN2_CH17_EN_WE_Msk                       /*!< DW_axi_dmac Channel-17 Enable Write Enable bit. */
#define DMA_CHEN2_CH18_EN_WE_Pos           (49U)
#define DMA_CHEN2_CH18_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH18_EN_WE_Pos)           /*!< 0x00020000 00000000 */
#define DMA_CHEN2_CH18_EN_WE               DMA_CHEN2_CH18_EN_WE_Msk                       /*!< DW_axi_dmac Channel-18 Enable Write Enable bit. */
#define DMA_CHEN2_CH19_EN_WE_Pos           (50U)
#define DMA_CHEN2_CH19_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH19_EN_WE_Pos)           /*!< 0x00040000 00000000 */
#define DMA_CHEN2_CH19_EN_WE               DMA_CHEN2_CH19_EN_WE_Msk                       /*!< DW_axi_dmac Channel-19 Enable Write Enable bit. */
#define DMA_CHEN2_CH20_EN_WE_Pos           (51U)
#define DMA_CHEN2_CH20_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH20_EN_WE_Pos)           /*!< 0x00080000 00000000 */
#define DMA_CHEN2_CH20_EN_WE               DMA_CHEN2_CH20_EN_WE_Msk                       /*!< DW_axi_dmac Channel-20 Enable Write Enable bit. */
#define DMA_CHEN2_CH21_EN_WE_Pos           (52U)
#define DMA_CHEN2_CH21_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH21_EN_WE_Pos)           /*!< 0x00100000 00000000 */
#define DMA_CHEN2_CH21_EN_WE               DMA_CHEN2_CH21_EN_WE_Msk                       /*!< DW_axi_dmac Channel-21 Enable Write Enable bit. */
#define DMA_CHEN2_CH22_EN_WE_Pos           (53U)
#define DMA_CHEN2_CH22_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH22_EN_WE_Pos)           /*!< 0x00200000 00000000 */
#define DMA_CHEN2_CH22_EN_WE               DMA_CHEN2_CH22_EN_WE_Msk                       /*!< DW_axi_dmac Channel-22 Enable Write Enable bit. */
#define DMA_CHEN2_CH23_EN_WE_Pos           (54U)
#define DMA_CHEN2_CH23_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH23_EN_WE_Pos)           /*!< 0x00400000 00000000 */
#define DMA_CHEN2_CH23_EN_WE               DMA_CHEN2_CH23_EN_WE_Msk                       /*!< DW_axi_dmac Channel-23 Enable Write Enable bit. */
#define DMA_CHEN2_CH24_EN_WE_Pos           (55U)
#define DMA_CHEN2_CH24_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH24_EN_WE_Pos)           /*!< 0x00800000 00000000 */
#define DMA_CHEN2_CH24_EN_WE               DMA_CHEN2_CH24_EN_WE_Msk                       /*!< DW_axi_dmac Channel-24 Enable Write Enable bit. */
#define DMA_CHEN2_CH25_EN_WE_Pos           (56U)
#define DMA_CHEN2_CH25_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH25_EN_WE_Pos)           /*!< 0x01000000 00000000 */
#define DMA_CHEN2_CH25_EN_WE               DMA_CHEN2_CH25_EN_WE_Msk                       /*!< DW_axi_dmac Channel-25 Enable Write Enable bit. */
#define DMA_CHEN2_CH26_EN_WE_Pos           (57U)
#define DMA_CHEN2_CH26_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH26_EN_WE_Pos)           /*!< 0x02000000 00000000 */
#define DMA_CHEN2_CH26_EN_WE               DMA_CHEN2_CH26_EN_WE_Msk                       /*!< DW_axi_dmac Channel-26 Enable Write Enable bit. */
#define DMA_CHEN2_CH27_EN_WE_Pos           (58U)
#define DMA_CHEN2_CH27_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH27_EN_WE_Pos)           /*!< 0x04000000 00000000 */
#define DMA_CHEN2_CH27_EN_WE               DMA_CHEN2_CH27_EN_WE_Msk                       /*!< DW_axi_dmac Channel-27 Enable Write Enable bit. */
#define DMA_CHEN2_CH28_EN_WE_Pos           (59U)
#define DMA_CHEN2_CH28_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH28_EN_WE_Pos)           /*!< 0x08000000 00000000 */
#define DMA_CHEN2_CH28_EN_WE               DMA_CHEN2_CH28_EN_WE_Msk                       /*!< DW_axi_dmac Channel-28 Enable Write Enable bit. */
#define DMA_CHEN2_CH29_EN_WE_Pos           (60U)
#define DMA_CHEN2_CH29_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH29_EN_WE_Pos)           /*!< 0x10000000 00000000 */
#define DMA_CHEN2_CH29_EN_WE               DMA_CHEN2_CH29_EN_WE_Msk                       /*!< DW_axi_dmac Channel-29 Enable Write Enable bit. */
#define DMA_CHEN2_CH30_EN_WE_Pos           (61U)
#define DMA_CHEN2_CH30_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH30_EN_WE_Pos)           /*!< 0x20000000 00000000 */
#define DMA_CHEN2_CH30_EN_WE               DMA_CHEN2_CH30_EN_WE_Msk                       /*!< DW_axi_dmac Channel-30 Enable Write Enable bit. */
#define DMA_CHEN2_CH31_EN_WE_Pos           (62U)
#define DMA_CHEN2_CH31_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH31_EN_WE_Pos)           /*!< 0x40000000 00000000 */
#define DMA_CHEN2_CH31_EN_WE               DMA_CHEN2_CH31_EN_WE_Msk                       /*!< DW_axi_dmac Channel-31 Enable Write Enable bit. */
#define DMA_CHEN2_CH32_EN_WE_Pos           (63U)
#define DMA_CHEN2_CH32_EN_WE_Msk           (0x01UL << DMA_CHEN2_CH32_EN_WE_Pos)           /*!< 0x80000000 00000000 */
#define DMA_CHEN2_CH32_EN_WE               DMA_CHEN2_CH32_EN_WE_Msk                       /*!< DW_axi_dmac Channel-32 Enable Write Enable bit. */


/******************  Bit definition for DMAC_CHSUSPREG register  ******************/
#define DMA_CHSUSP_CH1_SUSP_Pos             (0U)
#define DMA_CHSUSP_CH1_SUSP_Msk             (0x01UL << DMA_CHSUSP_CH1_SUSP_Pos)               /*!< 0x00000000 00000001 */
#define DMA_CHSUSP_CH1_SUSP                 DMA_CHSUSP_CH1_SUSP_Msk                           /*!< Channel-1 Suspend Request. */
#define DMA_CHSUSP_CH2_SUSP_Pos             (1U)
#define DMA_CHSUSP_CH2_SUSP_Msk             (0x01UL << DMA_CHSUSP_CH2_SUSP_Pos)               /*!< 0x00000000 00000002 */
#define DMA_CHSUSP_CH2_SUSP                 DMA_CHSUSP_CH2_SUSP_Msk                           /*!< Channel-2 Suspend Request. */
#define DMA_CHSUSP_CH3_SUSP_Pos             (2U)
#define DMA_CHSUSP_CH3_SUSP_Msk             (0x01UL << DMA_CHSUSP_CH3_SUSP_Pos)               /*!< 0x00000000 00000004 */
#define DMA_CHSUSP_CH3_SUSP                 DMA_CHSUSP_CH3_SUSP_Msk                           /*!< Channel-3 Suspend Request. */
#define DMA_CHSUSP_CH4_SUSP_Pos             (3U)
#define DMA_CHSUSP_CH4_SUSP_Msk             (0x01UL << DMA_CHSUSP_CH4_SUSP_Pos)               /*!< 0x00000000 00000008 */
#define DMA_CHSUSP_CH4_SUSP                 DMA_CHSUSP_CH4_SUSP_Msk                           /*!< Channel-4 Suspend Request. */
#define DMA_CHSUSP_CH5_SUSP_Pos             (4U)
#define DMA_CHSUSP_CH5_SUSP_Msk             (0x01UL << DMA_CHSUSP_CH5_SUSP_Pos)               /*!< 0x00000000 00000010 */
#define DMA_CHSUSP_CH5_SUSP                 DMA_CHSUSP_CH5_SUSP_Msk                           /*!< Channel-5 Suspend Request. */
#define DMA_CHSUSP_CH6_SUSP_Pos             (5U)
#define DMA_CHSUSP_CH6_SUSP_Msk             (0x01UL << DMA_CHSUSP_CH6_SUSP_Pos)               /*!< 0x00000000 00000020 */
#define DMA_CHSUSP_CH6_SUSP                 DMA_CHSUSP_CH6_SUSP_Msk                           /*!< Channel-6 Suspend Request. */
#define DMA_CHSUSP_CH7_SUSP_Pos             (6U)
#define DMA_CHSUSP_CH7_SUSP_Msk             (0x01UL << DMA_CHSUSP_CH7_SUSP_Pos)               /*!< 0x00000000 00000040 */
#define DMA_CHSUSP_CH7_SUSP                 DMA_CHSUSP_CH7_SUSP_Msk                           /*!< Channel-7 Suspend Request. */
#define DMA_CHSUSP_CH8_SUSP_Pos             (7U)
#define DMA_CHSUSP_CH8_SUSP_Msk             (0x01UL << DMA_CHSUSP_CH8_SUSP_Pos)               /*!< 0x00000000 00000080 */
#define DMA_CHSUSP_CH8_SUSP                 DMA_CHSUSP_CH8_SUSP_Msk                           /*!< Channel-8 Suspend Request. */
#define DMA_CHSUSP_CH9_SUSP_Pos             (8U)
#define DMA_CHSUSP_CH9_SUSP_Msk             (0x01UL << DMA_CHSUSP_CH9_SUSP_Pos)               /*!< 0x00000000 00000100 */
#define DMA_CHSUSP_CH9_SUSP                 DMA_CHSUSP_CH9_SUSP_Msk                           /*!< Channel-9 Suspend Request. */
#define DMA_CHSUSP_CH10_SUSP_Pos            (9U)
#define DMA_CHSUSP_CH10_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH10_SUSP_Pos)              /*!< 0x00000000 00000200 */
#define DMA_CHSUSP_CH10_SUSP                DMA_CHSUSP_CH10_SUSP_Msk                          /*!< Channel-10 Suspend Request. */
#define DMA_CHSUSP_CH11_SUSP_Pos            (10U)
#define DMA_CHSUSP_CH11_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH11_SUSP_Pos)              /*!< 0x00000000 00000400 */
#define DMA_CHSUSP_CH11_SUSP                DMA_CHSUSP_CH11_SUSP_Msk                          /*!< Channel-11 Suspend Request. */
#define DMA_CHSUSP_CH12_SUSP_Pos            (11U)
#define DMA_CHSUSP_CH12_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH12_SUSP_Pos)              /*!< 0x00000000 00000800 */
#define DMA_CHSUSP_CH12_SUSP                DMA_CHSUSP_CH12_SUSP_Msk                          /*!< Channel-12 Suspend Request. */
#define DMA_CHSUSP_CH13_SUSP_Pos            (12U)
#define DMA_CHSUSP_CH13_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH13_SUSP_Pos)              /*!< 0x00000000 00001000 */
#define DMA_CHSUSP_CH13_SUSP                DMA_CHSUSP_CH13_SUSP_Msk                          /*!< Channel-13 Suspend Request. */
#define DMA_CHSUSP_CH14_SUSP_Pos            (13U)
#define DMA_CHSUSP_CH14_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH14_SUSP_Pos)              /*!< 0x00000000 00002000 */
#define DMA_CHSUSP_CH14_SUSP                DMA_CHSUSP_CH14_SUSP_Msk                          /*!< Channel-14 Suspend Request. */
#define DMA_CHSUSP_CH15_SUSP_Pos            (14U)
#define DMA_CHSUSP_CH15_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH15_SUSP_Pos)              /*!< 0x00000000 00004000 */
#define DMA_CHSUSP_CH15_SUSP                DMA_CHSUSP_CH15_SUSP_Msk                          /*!< Channel-15 Suspend Request. */
#define DMA_CHSUSP_CH16_SUSP_Pos            (15U)
#define DMA_CHSUSP_CH16_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH16_SUSP_Pos)              /*!< 0x00000000 00008000 */
#define DMA_CHSUSP_CH16_SUSP                DMA_CHSUSP_CH16_SUSP_Msk                          /*!< Channel-16 Suspend Request. */
#define DMA_CHSUSP_CH1_SUSP_WE_Pos          (16U)
#define DMA_CHSUSP_CH1_SUSP_WE_Msk          (0x01UL << DMA_CHSUSP_CH1_SUSP_WE_Pos)            /*!< 0x00000000 00010000 */
#define DMA_CHSUSP_CH1_SUSP_WE              DMA_CHSUSP_CH1_SUSP_WE_Msk                        /*!< This bit is used as a write enable to the Channel-1 Suspend bit. */
#define DMA_CHSUSP_CH2_SUSP_WE_Pos          (17U)
#define DMA_CHSUSP_CH2_SUSP_WE_Msk          (0x01UL << DMA_CHSUSP_CH2_SUSP_WE_Pos)            /*!< 0x00000000 00020000 */
#define DMA_CHSUSP_CH2_SUSP_WE              DMA_CHSUSP_CH2_SUSP_WE_Msk                        /*!< This bit is used as a write enable to the Channel-2 Suspend bit. */
#define DMA_CHSUSP_CH3_SUSP_WE_Pos          (18U)
#define DMA_CHSUSP_CH3_SUSP_WE_Msk          (0x01UL << DMA_CHSUSP_CH3_SUSP_WE_Pos)            /*!< 0x00000000 00040000 */
#define DMA_CHSUSP_CH3_SUSP_WE              DMA_CHSUSP_CH3_SUSP_WE_Msk                        /*!< This bit is used as a write enable to the Channel-3 Suspend bit. */
#define DMA_CHSUSP_CH4_SUSP_WE_Pos          (19U)
#define DMA_CHSUSP_CH4_SUSP_WE_Msk          (0x01UL << DMA_CHSUSP_CH4_SUSP_WE_Pos)            /*!< 0x00000000 00080000 */
#define DMA_CHSUSP_CH4_SUSP_WE              DMA_CHSUSP_CH4_SUSP_WE_Msk                        /*!< This bit is used as a write enable to the Channel-4 Suspend bit. */
#define DMA_CHSUSP_CH5_SUSP_WE_Pos          (20U)
#define DMA_CHSUSP_CH5_SUSP_WE_Msk          (0x01UL << DMA_CHSUSP_CH5_SUSP_WE_Pos)            /*!< 0x00000000 00100000 */
#define DMA_CHSUSP_CH5_SUSP_WE              DMA_CHSUSP_CH5_SUSP_WE_Msk                        /*!< This bit is used as a write enable to the Channel-5 Suspend bit. */
#define DMA_CHSUSP_CH6_SUSP_WE_Pos          (21U)
#define DMA_CHSUSP_CH6_SUSP_WE_Msk          (0x01UL << DMA_CHSUSP_CH6_SUSP_WE_Pos)            /*!< 0x00000000 00200000 */
#define DMA_CHSUSP_CH6_SUSP_WE              DMA_CHSUSP_CH6_SUSP_WE_Msk                        /*!< This bit is used as a write enable to the Channel-6 Suspend bit. */
#define DMA_CHSUSP_CH7_SUSP_WE_Pos          (22U)
#define DMA_CHSUSP_CH7_SUSP_WE_Msk          (0x01UL << DMA_CHSUSP_CH7_SUSP_WE_Pos)            /*!< 0x00000000 00400000 */
#define DMA_CHSUSP_CH7_SUSP_WE              DMA_CHSUSP_CH7_SUSP_WE_Msk                        /*!< This bit is used as a write enable to the Channel-7 Suspend bit. */
#define DMA_CHSUSP_CH8_SUSP_WE_Pos          (23U)
#define DMA_CHSUSP_CH8_SUSP_WE_Msk          (0x01UL << DMA_CHSUSP_CH8_SUSP_WE_Pos)            /*!< 0x00000000 00800000 */
#define DMA_CHSUSP_CH8_SUSP_WE              DMA_CHSUSP_CH8_SUSP_WE_Msk                        /*!< This bit is used as a write enable to the Channel-8 Suspend bit. */
#define DMA_CHSUSP_CH9_SUSP_WE_Pos          (24U)
#define DMA_CHSUSP_CH9_SUSP_WE_Msk          (0x01UL << DMA_CHSUSP_CH9_SUSP_WE_Pos)            /*!< 0x00000000 01000000 */
#define DMA_CHSUSP_CH9_SUSP_WE              DMA_CHSUSP_CH9_SUSP_WE_Msk                        /*!< This bit is used as a write enable to the Channel-9 Suspend bit. */
#define DMA_CHSUSP_CH10_SUSP_WE_Pos         (25U)
#define DMA_CHSUSP_CH10_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH10_SUSP_WE_Pos)           /*!< 0x00000000 02000000 */
#define DMA_CHSUSP_CH10_SUSP_WE             DMA_CHSUSP_CH10_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-10 Suspend bit. */
#define DMA_CHSUSP_CH11_SUSP_WE_Pos         (26U)
#define DMA_CHSUSP_CH11_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH11_SUSP_WE_Pos)           /*!< 0x00000000 04000000 */
#define DMA_CHSUSP_CH11_SUSP_WE             DMA_CHSUSP_CH11_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-11 Suspend bit. */
#define DMA_CHSUSP_CH12_SUSP_WE_Pos         (27U)
#define DMA_CHSUSP_CH12_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH12_SUSP_WE_Pos)           /*!< 0x00000000 08000000 */
#define DMA_CHSUSP_CH12_SUSP_WE             DMA_CHSUSP_CH12_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-12 Suspend bit. */
#define DMA_CHSUSP_CH13_SUSP_WE_Pos         (28U)
#define DMA_CHSUSP_CH13_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH13_SUSP_WE_Pos)           /*!< 0x00000000 10000000 */
#define DMA_CHSUSP_CH13_SUSP_WE             DMA_CHSUSP_CH13_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-13 Suspend bit. */
#define DMA_CHSUSP_CH14_SUSP_WE_Pos         (29U)
#define DMA_CHSUSP_CH14_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH14_SUSP_WE_Pos)           /*!< 0x00000000 20000000 */
#define DMA_CHSUSP_CH14_SUSP_WE             DMA_CHSUSP_CH14_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-14 Suspend bit. */
#define DMA_CHSUSP_CH15_SUSP_WE_Pos         (30U)
#define DMA_CHSUSP_CH15_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH15_SUSP_WE_Pos)           /*!< 0x00000000 40000000 */
#define DMA_CHSUSP_CH15_SUSP_WE             DMA_CHSUSP_CH15_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-15 Suspend bit. */
#define DMA_CHSUSP_CH16_SUSP_WE_Pos         (31U)
#define DMA_CHSUSP_CH16_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH16_SUSP_WE_Pos)           /*!< 0x00000000 80000000 */
#define DMA_CHSUSP_CH16_SUSP_WE             DMA_CHSUSP_CH16_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-16 Suspend bit. */
#define DMA_CHSUSP_CH17_SUSP_Pos            (32U)
#define DMA_CHSUSP_CH17_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH17_SUSP_Pos)              /*!< 0x00000001 00000000 */
#define DMA_CHSUSP_CH17_SUSP                DMA_CHSUSP_CH17_SUSP_Msk                          /*!< Channel-17 Suspend Request. */
#define DMA_CHSUSP_CH18_SUSP_Pos            (33U)
#define DMA_CHSUSP_CH18_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH18_SUSP_Pos)              /*!< 0x00000002 00000000 */
#define DMA_CHSUSP_CH18_SUSP                DMA_CHSUSP_CH18_SUSP_Msk                          /*!< Channel-18 Suspend Request. */
#define DMA_CHSUSP_CH19_SUSP_Pos            (34U)
#define DMA_CHSUSP_CH19_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH19_SUSP_Pos)              /*!< 0x00000004 00000000 */
#define DMA_CHSUSP_CH19_SUSP                DMA_CHSUSP_CH19_SUSP_Msk                          /*!< Channel-19 Suspend Request. */
#define DMA_CHSUSP_CH20_SUSP_Pos            (35U)
#define DMA_CHSUSP_CH20_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH20_SUSP_Pos)              /*!< 0x00000008 00000000 */
#define DMA_CHSUSP_CH20_SUSP                DMA_CHSUSP_CH20_SUSP_Msk                          /*!< Channel-20 Suspend Request. */
#define DMA_CHSUSP_CH21_SUSP_Pos            (36U)
#define DMA_CHSUSP_CH21_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH21_SUSP_Pos)              /*!< 0x00000010 00000000 */
#define DMA_CHSUSP_CH21_SUSP                DMA_CHSUSP_CH21_SUSP_Msk                          /*!< Channel-21 Suspend Request. */
#define DMA_CHSUSP_CH22_SUSP_Pos            (37U)
#define DMA_CHSUSP_CH22_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH22_SUSP_Pos)              /*!< 0x00000020 00000000 */
#define DMA_CHSUSP_CH22_SUSP                DMA_CHSUSP_CH22_SUSP_Msk                          /*!< Channel-22 Suspend Request. */
#define DMA_CHSUSP_CH23_SUSP_Pos            (38U)
#define DMA_CHSUSP_CH23_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH23_SUSP_Pos)              /*!< 0x00000040 00000000 */
#define DMA_CHSUSP_CH23_SUSP                DMA_CHSUSP_CH23_SUSP_Msk                          /*!< Channel-28 Suspend Request. */
#define DMA_CHSUSP_CH24_SUSP_Pos            (39U)
#define DMA_CHSUSP_CH24_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH24_SUSP_Pos)              /*!< 0x00000080 00000000 */
#define DMA_CHSUSP_CH24_SUSP                DMA_CHSUSP_CH24_SUSP_Msk                          /*!< Channel-29 Suspend Request. */
#define DMA_CHSUSP_CH25_SUSP_Pos            (40U)
#define DMA_CHSUSP_CH25_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH25_SUSP_Pos)              /*!< 0x00000100 00000000 */
#define DMA_CHSUSP_CH25_SUSP                DMA_CHSUSP_CH25_SUSP_Msk                          /*!< Channel-30 Suspend Request. */
#define DMA_CHSUSP_CH26_SUSP_Pos            (41U)
#define DMA_CHSUSP_CH26_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH26_SUSP_Pos)              /*!< 0x00000200 00000000 */
#define DMA_CHSUSP_CH26_SUSP                DMA_CHSUSP_CH26_SUSP_Msk                          /*!< Channel-31 Suspend Request. */
#define DMA_CHSUSP_CH27_SUSP_Pos            (42U)
#define DMA_CHSUSP_CH27_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH27_SUSP_Pos)              /*!< 0x00000400 00000000 */
#define DMA_CHSUSP_CH27_SUSP                DMA_CHSUSP_CH27_SUSP_Msk                          /*!< Channel-32 Suspend Request. */
#define DMA_CHSUSP_CH28_SUSP_Pos            (43U)
#define DMA_CHSUSP_CH28_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH28_SUSP_Pos)              /*!< 0x00000800 00000000 */
#define DMA_CHSUSP_CH28_SUSP                DMA_CHSUSP_CH28_SUSP_Msk                          /*!< Channel-33 Suspend Request. */
#define DMA_CHSUSP_CH29_SUSP_Pos            (44U)
#define DMA_CHSUSP_CH29_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH29_SUSP_Pos)              /*!< 0x00001000 00000000 */
#define DMA_CHSUSP_CH29_SUSP                DMA_CHSUSP_CH29_SUSP_Msk                          /*!< Channel-34 Suspend Request. */
#define DMA_CHSUSP_CH30_SUSP_Pos            (45U)
#define DMA_CHSUSP_CH30_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH30_SUSP_Pos)              /*!< 0x00002000 00000000 */
#define DMA_CHSUSP_CH30_SUSP                DMA_CHSUSP_CH30_SUSP_Msk                          /*!< Channel-35 Suspend Request. */
#define DMA_CHSUSP_CH31_SUSP_Pos            (46U)
#define DMA_CHSUSP_CH31_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH31_SUSP_Pos)              /*!< 0x00004000 00000000 */
#define DMA_CHSUSP_CH31_SUSP                DMA_CHSUSP_CH31_SUSP_Msk                          /*!< Channel-36 Suspend Request. */
#define DMA_CHSUSP_CH32_SUSP_Pos            (47U)
#define DMA_CHSUSP_CH32_SUSP_Msk            (0x01UL << DMA_CHSUSP_CH32_SUSP_Pos)              /*!< 0x00008000 00000000 */
#define DMA_CHSUSP_CH32_SUSP                DMA_CHSUSP_CH32_SUSP_Msk                          /*!< Channel-37 Suspend Request. */
#define DMA_CHSUSP_CH17_SUSP_WE_Pos         (48U)
#define DMA_CHSUSP_CH17_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH17_SUSP_WE_Pos)           /*!< 0x00010000 00000000 */
#define DMA_CHSUSP_CH17_SUSP_WE             DMA_CHSUSP_CH17_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-17 Suspend bit. */
#define DMA_CHSUSP_CH18_SUSP_WE_Pos         (49U)
#define DMA_CHSUSP_CH18_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH18_SUSP_WE_Pos)           /*!< 0x00020000 00000000 */
#define DMA_CHSUSP_CH18_SUSP_WE             DMA_CHSUSP_CH18_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-18 Suspend bit. */
#define DMA_CHSUSP_CH19_SUSP_WE_Pos         (50U)
#define DMA_CHSUSP_CH19_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH19_SUSP_WE_Pos)           /*!< 0x00040000 00000000 */
#define DMA_CHSUSP_CH19_SUSP_WE             DMA_CHSUSP_CH19_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-19 Suspend bit. */
#define DMA_CHSUSP_CH20_SUSP_WE_Pos         (51U)
#define DMA_CHSUSP_CH20_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH20_SUSP_WE_Pos)           /*!< 0x00080000 00000000 */
#define DMA_CHSUSP_CH20_SUSP_WE             DMA_CHSUSP_CH20_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-20 Suspend bit. */
#define DMA_CHSUSP_CH21_SUSP_WE_Pos         (52U)
#define DMA_CHSUSP_CH21_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH21_SUSP_WE_Pos)           /*!< 0x00100000 00000000 */
#define DMA_CHSUSP_CH21_SUSP_WE             DMA_CHSUSP_CH21_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-21 Suspend bit. */
#define DMA_CHSUSP_CH22_SUSP_WE_Pos         (53U)
#define DMA_CHSUSP_CH22_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH22_SUSP_WE_Pos)           /*!< 0x00200000 00000000 */
#define DMA_CHSUSP_CH22_SUSP_WE             DMA_CHSUSP_CH22_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-22 Suspend bit. */
#define DMA_CHSUSP_CH23_SUSP_WE_Pos         (54U)
#define DMA_CHSUSP_CH23_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH23_SUSP_WE_Pos)           /*!< 0x00400000 00000000 */
#define DMA_CHSUSP_CH23_SUSP_WE             DMA_CHSUSP_CH23_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-23 Suspend bit. */
#define DMA_CHSUSP_CH24_SUSP_WE_Pos         (55U)
#define DMA_CHSUSP_CH24_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH24_SUSP_WE_Pos)           /*!< 0x00800000 00000000 */
#define DMA_CHSUSP_CH24_SUSP_WE             DMA_CHSUSP_CH24_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-24 Suspend bit. */
#define DMA_CHSUSP_CH25_SUSP_WE_Pos         (56U)
#define DMA_CHSUSP_CH25_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH25_SUSP_WE_Pos)           /*!< 0x01000000 00000000 */
#define DMA_CHSUSP_CH25_SUSP_WE             DMA_CHSUSP_CH25_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-25 Suspend bit. */
#define DMA_CHSUSP_CH26_SUSP_WE_Pos         (57U)
#define DMA_CHSUSP_CH26_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH26_SUSP_WE_Pos)           /*!< 0x02000000 00000000 */
#define DMA_CHSUSP_CH26_SUSP_WE             DMA_CHSUSP_CH26_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-26 Suspend bit. */
#define DMA_CHSUSP_CH27_SUSP_WE_Pos         (58U)
#define DMA_CHSUSP_CH27_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH27_SUSP_WE_Pos)           /*!< 0x04000000 00000000 */
#define DMA_CHSUSP_CH27_SUSP_WE             DMA_CHSUSP_CH27_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-27 Suspend bit. */
#define DMA_CHSUSP_CH28_SUSP_WE_Pos         (59U)
#define DMA_CHSUSP_CH28_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH28_SUSP_WE_Pos)           /*!< 0x08000000 00000000 */
#define DMA_CHSUSP_CH28_SUSP_WE             DMA_CHSUSP_CH28_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-28 Suspend bit. */
#define DMA_CHSUSP_CH29_SUSP_WE_Pos         (60U)
#define DMA_CHSUSP_CH29_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH29_SUSP_WE_Pos)           /*!< 0x10000000 00000000 */
#define DMA_CHSUSP_CH29_SUSP_WE             DMA_CHSUSP_CH29_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-29 Suspend bit. */
#define DMA_CHSUSP_CH30_SUSP_WE_Pos         (61U)
#define DMA_CHSUSP_CH30_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH30_SUSP_WE_Pos)           /*!< 0x20000000 00000000 */
#define DMA_CHSUSP_CH30_SUSP_WE             DMA_CHSUSP_CH30_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-30 Suspend bit. */
#define DMA_CHSUSP_CH31_SUSP_WE_Pos         (62U)
#define DMA_CHSUSP_CH31_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH31_SUSP_WE_Pos)           /*!< 0x40000000 00000000 */
#define DMA_CHSUSP_CH31_SUSP_WE             DMA_CHSUSP_CH31_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-31 Suspend bit. */
#define DMA_CHSUSP_CH32_SUSP_WE_Pos         (63U)
#define DMA_CHSUSP_CH32_SUSP_WE_Msk         (0x01UL << DMA_CHSUSP_CH32_SUSP_WE_Pos)           /*!< 0x80000000 00000000 */
#define DMA_CHSUSP_CH32_SUSP_WE             DMA_CHSUSP_CH32_SUSP_WE_Msk                       /*!< This bit is used as a write enable to the Channel-32 Suspend bit. */


/******************  Bit definition for DMAC_CHABORTREG register  ******************/
#define DMA_CHABORT_CH1_ABORT_Pos             (0U)
#define DMA_CHABORT_CH1_ABORT_Msk             (0x01UL << DMA_CHABORT_CH1_ABORT_Pos)               /*!< 0x00000000 00000001 */
#define DMA_CHABORT_CH1_ABORT                 DMA_CHABORT_CH1_ABORT_Msk                           /*!< Channel-1 Abort Request. */
#define DMA_CHABORT_CH2_ABORT_Pos             (1U)
#define DMA_CHABORT_CH2_ABORT_Msk             (0x01UL << DMA_CHABORT_CH2_ABORT_Pos)               /*!< 0x00000000 00000002 */
#define DMA_CHABORT_CH2_ABORT                 DMA_CHABORT_CH2_ABORT_Msk                           /*!< Channel-2 Abort Request. */
#define DMA_CHABORT_CH3_ABORT_Pos             (2U)
#define DMA_CHABORT_CH3_ABORT_Msk             (0x01UL << DMA_CHABORT_CH3_ABORT_Pos)               /*!< 0x00000000 00000004 */
#define DMA_CHABORT_CH3_ABORT                 DMA_CHABORT_CH3_ABORT_Msk                           /*!< Channel-3 Abort Request. */
#define DMA_CHABORT_CH4_ABORT_Pos             (3U)
#define DMA_CHABORT_CH4_ABORT_Msk             (0x01UL << DMA_CHABORT_CH4_ABORT_Pos)               /*!< 0x00000000 00000008 */
#define DMA_CHABORT_CH4_ABORT                 DMA_CHABORT_CH4_ABORT_Msk                           /*!< Channel-4 Abort Request. */
#define DMA_CHABORT_CH5_ABORT_Pos             (4U)
#define DMA_CHABORT_CH5_ABORT_Msk             (0x01UL << DMA_CHABORT_CH5_ABORT_Pos)               /*!< 0x00000000 00000010 */
#define DMA_CHABORT_CH5_ABORT                 DMA_CHABORT_CH5_ABORT_Msk                           /*!< Channel-5 Abort Request. */
#define DMA_CHABORT_CH6_ABORT_Pos             (5U)
#define DMA_CHABORT_CH6_ABORT_Msk             (0x01UL << DMA_CHABORT_CH6_ABORT_Pos)               /*!< 0x00000000 00000020 */
#define DMA_CHABORT_CH6_ABORT                 DMA_CHABORT_CH6_ABORT_Msk                           /*!< Channel-6 Abort Request. */
#define DMA_CHABORT_CH7_ABORT_Pos             (6U)
#define DMA_CHABORT_CH7_ABORT_Msk             (0x01UL << DMA_CHABORT_CH7_ABORT_Pos)               /*!< 0x00000000 00000040 */
#define DMA_CHABORT_CH7_ABORT                 DMA_CHABORT_CH7_ABORT_Msk                           /*!< Channel-7 Abort Request. */
#define DMA_CHABORT_CH8_ABORT_Pos             (7U)
#define DMA_CHABORT_CH8_ABORT_Msk             (0x01UL << DMA_CHABORT_CH8_ABORT_Pos)               /*!< 0x00000000 00000080 */
#define DMA_CHABORT_CH8_ABORT                 DMA_CHABORT_CH8_ABORT_Msk                           /*!< Channel-8 Abort Request. */
#define DMA_CHABORT_CH9_ABORT_Pos             (8U)
#define DMA_CHABORT_CH9_ABORT_Msk             (0x01UL << DMA_CHABORT_CH9_ABORT_Pos)               /*!< 0x00000000 00000100 */
#define DMA_CHABORT_CH9_ABORT                 DMA_CHABORT_CH9_ABORT_Msk                           /*!< Channel-9 Abort Request. */
#define DMA_CHABORT_CH10_ABORT_Pos            (9U)
#define DMA_CHABORT_CH10_ABORT_Msk            (0x01UL << DMA_CHABORT_CH10_ABORT_Pos)              /*!< 0x00000000 00000200 */
#define DMA_CHABORT_CH10_ABORT                DMA_CHABORT_CH10_ABORT_Msk                          /*!< Channel-10 Abort Request. */
#define DMA_CHABORT_CH11_ABORT_Pos            (10U)
#define DMA_CHABORT_CH11_ABORT_Msk            (0x01UL << DMA_CHABORT_CH11_ABORT_Pos)              /*!< 0x00000000 00000400 */
#define DMA_CHABORT_CH11_ABORT                DMA_CHABORT_CH11_ABORT_Msk                          /*!< Channel-11 Abort Request. */
#define DMA_CHABORT_CH12_ABORT_Pos            (11U)
#define DMA_CHABORT_CH12_ABORT_Msk            (0x01UL << DMA_CHABORT_CH12_ABORT_Pos)              /*!< 0x00000000 00000800 */
#define DMA_CHABORT_CH12_ABORT                DMA_CHABORT_CH12_ABORT_Msk                          /*!< Channel-12 Abort Request. */
#define DMA_CHABORT_CH13_ABORT_Pos            (12U)
#define DMA_CHABORT_CH13_ABORT_Msk            (0x01UL << DMA_CHABORT_CH13_ABORT_Pos)              /*!< 0x00000000 00001000 */
#define DMA_CHABORT_CH13_ABORT                DMA_CHABORT_CH13_ABORT_Msk                          /*!< Channel-13 Abort Request. */
#define DMA_CHABORT_CH14_ABORT_Pos            (13U)
#define DMA_CHABORT_CH14_ABORT_Msk            (0x01UL << DMA_CHABORT_CH14_ABORT_Pos)              /*!< 0x00000000 00002000 */
#define DMA_CHABORT_CH14_ABORT                DMA_CHABORT_CH14_ABORT_Msk                          /*!< Channel-14 Abort Request. */
#define DMA_CHABORT_CH15_ABORT_Pos            (14U)
#define DMA_CHABORT_CH15_ABORT_Msk            (0x01UL << DMA_CHABORT_CH15_ABORT_Pos)              /*!< 0x00000000 00004000 */
#define DMA_CHABORT_CH15_ABORT                DMA_CHABORT_CH15_ABORT_Msk                          /*!< Channel-15 Abort Request. */
#define DMA_CHABORT_CH16_ABORT_Pos            (15U)
#define DMA_CHABORT_CH16_ABORT_Msk            (0x01UL << DMA_CHABORT_CH16_ABORT_Pos)              /*!< 0x00000000 00008000 */
#define DMA_CHABORT_CH16_ABORT                DMA_CHABORT_CH16_ABORT_Msk                          /*!< Channel-16 Abort Request. */
#define DMA_CHABORT_CH1_ABORT_WE_Pos          (16U)
#define DMA_CHABORT_CH1_ABORT_WE_Msk          (0x01UL << DMA_CHABORT_CH1_ABORT_WE_Pos)            /*!< 0x00000000 00010000 */
#define DMA_CHABORT_CH1_ABORT_WE              DMA_CHABORT_CH1_ABORT_WE_Msk                        /*!< This bit is used as a write enable to the Channel-1 Abort bit. */
#define DMA_CHABORT_CH2_ABORT_WE_Pos          (17U)
#define DMA_CHABORT_CH2_ABORT_WE_Msk          (0x01UL << DMA_CHABORT_CH2_ABORT_WE_Pos)            /*!< 0x00000000 00020000 */
#define DMA_CHABORT_CH2_ABORT_WE              DMA_CHABORT_CH2_ABORT_WE_Msk                        /*!< This bit is used as a write enable to the Channel-2 Abort bit. */
#define DMA_CHABORT_CH3_ABORT_WE_Pos          (18U)
#define DMA_CHABORT_CH3_ABORT_WE_Msk          (0x01UL << DMA_CHABORT_CH3_ABORT_WE_Pos)            /*!< 0x00000000 00040000 */
#define DMA_CHABORT_CH3_ABORT_WE              DMA_CHABORT_CH3_ABORT_WE_Msk                        /*!< This bit is used as a write enable to the Channel-3 Abort bit. */
#define DMA_CHABORT_CH4_ABORT_WE_Pos          (19U)
#define DMA_CHABORT_CH4_ABORT_WE_Msk          (0x01UL << DMA_CHABORT_CH4_ABORT_WE_Pos)            /*!< 0x00000000 00080000 */
#define DMA_CHABORT_CH4_ABORT_WE              DMA_CHABORT_CH4_ABORT_WE_Msk                        /*!< This bit is used as a write enable to the Channel-4 Abort bit. */
#define DMA_CHABORT_CH5_ABORT_WE_Pos          (20U)
#define DMA_CHABORT_CH5_ABORT_WE_Msk          (0x01UL << DMA_CHABORT_CH5_ABORT_WE_Pos)            /*!< 0x00000000 00100000 */
#define DMA_CHABORT_CH5_ABORT_WE              DMA_CHABORT_CH5_ABORT_WE_Msk                        /*!< This bit is used as a write enable to the Channel-5 Abort bit. */
#define DMA_CHABORT_CH6_ABORT_WE_Pos          (21U)
#define DMA_CHABORT_CH6_ABORT_WE_Msk          (0x01UL << DMA_CHABORT_CH6_ABORT_WE_Pos)            /*!< 0x00000000 00200000 */
#define DMA_CHABORT_CH6_ABORT_WE              DMA_CHABORT_CH6_ABORT_WE_Msk                        /*!< This bit is used as a write enable to the Channel-6 Abort bit. */
#define DMA_CHABORT_CH7_ABORT_WE_Pos          (22U)
#define DMA_CHABORT_CH7_ABORT_WE_Msk          (0x01UL << DMA_CHABORT_CH7_ABORT_WE_Pos)            /*!< 0x00000000 00400000 */
#define DMA_CHABORT_CH7_ABORT_WE              DMA_CHABORT_CH7_ABORT_WE_Msk                        /*!< This bit is used as a write enable to the Channel-7 Abort bit. */
#define DMA_CHABORT_CH8_ABORT_WE_Pos          (23U)
#define DMA_CHABORT_CH8_ABORT_WE_Msk          (0x01UL << DMA_CHABORT_CH8_ABORT_WE_Pos)            /*!< 0x00000000 00800000 */
#define DMA_CHABORT_CH8_ABORT_WE              DMA_CHABORT_CH8_ABORT_WE_Msk                        /*!< This bit is used as a write enable to the Channel-8 Abort bit. */
#define DMA_CHABORT_CH9_ABORT_WE_Pos          (24U)
#define DMA_CHABORT_CH9_ABORT_WE_Msk          (0x01UL << DMA_CHABORT_CH9_ABORT_WE_Pos)            /*!< 0x00000000 01000000 */
#define DMA_CHABORT_CH9_ABORT_WE              DMA_CHABORT_CH9_ABORT_WE_Msk                        /*!< This bit is used as a write enable to the Channel-9 Abort bit. */
#define DMA_CHABORT_CH10_ABORT_WE_Pos         (25U)
#define DMA_CHABORT_CH10_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH10_ABORT_WE_Pos)           /*!< 0x00000000 02000000 */
#define DMA_CHABORT_CH10_ABORT_WE             DMA_CHABORT_CH10_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-10 Abort bit. */
#define DMA_CHABORT_CH11_ABORT_WE_Pos         (26U)
#define DMA_CHABORT_CH11_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH11_ABORT_WE_Pos)           /*!< 0x00000000 04000000 */
#define DMA_CHABORT_CH11_ABORT_WE             DMA_CHABORT_CH11_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-11 Abort bit. */
#define DMA_CHABORT_CH12_ABORT_WE_Pos         (27U)
#define DMA_CHABORT_CH12_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH12_ABORT_WE_Pos)           /*!< 0x00000000 08000000 */
#define DMA_CHABORT_CH12_ABORT_WE             DMA_CHABORT_CH12_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-12 Abort bit. */
#define DMA_CHABORT_CH13_ABORT_WE_Pos         (28U)
#define DMA_CHABORT_CH13_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH13_ABORT_WE_Pos)           /*!< 0x00000000 10000000 */
#define DMA_CHABORT_CH13_ABORT_WE             DMA_CHABORT_CH13_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-13 Abort bit. */
#define DMA_CHABORT_CH14_ABORT_WE_Pos         (29U)
#define DMA_CHABORT_CH14_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH14_ABORT_WE_Pos)           /*!< 0x00000000 20000000 */
#define DMA_CHABORT_CH14_ABORT_WE             DMA_CHABORT_CH14_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-14 Abort bit. */
#define DMA_CHABORT_CH15_ABORT_WE_Pos         (30U)
#define DMA_CHABORT_CH15_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH15_ABORT_WE_Pos)           /*!< 0x00000000 40000000 */
#define DMA_CHABORT_CH15_ABORT_WE             DMA_CHABORT_CH15_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-15 Abort bit. */
#define DMA_CHABORT_CH16_ABORT_WE_Pos         (31U)
#define DMA_CHABORT_CH16_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH16_ABORT_WE_Pos)           /*!< 0x00000000 80000000 */
#define DMA_CHABORT_CH16_ABORT_WE             DMA_CHABORT_CH16_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-16 Abort bit. */
#define DMA_CHABORT_CH17_ABORT_Pos            (32U)
#define DMA_CHABORT_CH17_ABORT_Msk            (0x01UL << DMA_CHABORT_CH17_ABORT_Pos)              /*!< 0x00000001 00000000 */
#define DMA_CHABORT_CH17_ABORT                DMA_CHABORT_CH17_ABORT_Msk                          /*!< Channel-17 Abort Request. */
#define DMA_CHABORT_CH18_ABORT_Pos            (33U)
#define DMA_CHABORT_CH18_ABORT_Msk            (0x01UL << DMA_CHABORT_CH18_ABORT_Pos)              /*!< 0x00000002 00000000 */
#define DMA_CHABORT_CH18_ABORT                DMA_CHABORT_CH18_ABORT_Msk                          /*!< Channel-18 Abort Request. */
#define DMA_CHABORT_CH19_ABORT_Pos            (34U)
#define DMA_CHABORT_CH19_ABORT_Msk            (0x01UL << DMA_CHABORT_CH19_ABORT_Pos)              /*!< 0x00000004 00000000 */
#define DMA_CHABORT_CH19_ABORT                DMA_CHABORT_CH19_ABORT_Msk                          /*!< Channel-19 Abort Request. */
#define DMA_CHABORT_CH20_ABORT_Pos            (35U)
#define DMA_CHABORT_CH20_ABORT_Msk            (0x01UL << DMA_CHABORT_CH20_ABORT_Pos)              /*!< 0x00000008 00000000 */
#define DMA_CHABORT_CH20_ABORT                DMA_CHABORT_CH20_ABORT_Msk                          /*!< Channel-20 Abort Request. */
#define DMA_CHABORT_CH21_ABORT_Pos            (36U)
#define DMA_CHABORT_CH21_ABORT_Msk            (0x01UL << DMA_CHABORT_CH21_ABORT_Pos)              /*!< 0x00000010 00000000 */
#define DMA_CHABORT_CH21_ABORT                DMA_CHABORT_CH21_ABORT_Msk                          /*!< Channel-21 Abort Request. */
#define DMA_CHABORT_CH22_ABORT_Pos            (37U)
#define DMA_CHABORT_CH22_ABORT_Msk            (0x01UL << DMA_CHABORT_CH22_ABORT_Pos)              /*!< 0x00000020 00000000 */
#define DMA_CHABORT_CH22_ABORT                DMA_CHABORT_CH22_ABORT_Msk                          /*!< Channel-22 Abort Request. */
#define DMA_CHABORT_CH23_ABORT_Pos            (38U)
#define DMA_CHABORT_CH23_ABORT_Msk            (0x01UL << DMA_CHABORT_CH23_ABORT_Pos)              /*!< 0x00000040 00000000 */
#define DMA_CHABORT_CH23_ABORT                DMA_CHABORT_CH23_ABORT_Msk                          /*!< Channel-28 Abort Request. */
#define DMA_CHABORT_CH24_ABORT_Pos            (39U)
#define DMA_CHABORT_CH24_ABORT_Msk            (0x01UL << DMA_CHABORT_CH24_ABORT_Pos)              /*!< 0x00000080 00000000 */
#define DMA_CHABORT_CH24_ABORT                DMA_CHABORT_CH24_ABORT_Msk                          /*!< Channel-29 Abort Request. */
#define DMA_CHABORT_CH25_ABORT_Pos            (40U)
#define DMA_CHABORT_CH25_ABORT_Msk            (0x01UL << DMA_CHABORT_CH25_ABORT_Pos)              /*!< 0x00000100 00000000 */
#define DMA_CHABORT_CH25_ABORT                DMA_CHABORT_CH25_ABORT_Msk                          /*!< Channel-30 Abort Request. */
#define DMA_CHABORT_CH26_ABORT_Pos            (41U)
#define DMA_CHABORT_CH26_ABORT_Msk            (0x01UL << DMA_CHABORT_CH26_ABORT_Pos)              /*!< 0x00000200 00000000 */
#define DMA_CHABORT_CH26_ABORT                DMA_CHABORT_CH26_ABORT_Msk                          /*!< Channel-31 Abort Request. */
#define DMA_CHABORT_CH27_ABORT_Pos            (42U)
#define DMA_CHABORT_CH27_ABORT_Msk            (0x01UL << DMA_CHABORT_CH27_ABORT_Pos)              /*!< 0x00000400 00000000 */
#define DMA_CHABORT_CH27_ABORT                DMA_CHABORT_CH27_ABORT_Msk                          /*!< Channel-32 Abort Request. */
#define DMA_CHABORT_CH28_ABORT_Pos            (43U)
#define DMA_CHABORT_CH28_ABORT_Msk            (0x01UL << DMA_CHABORT_CH28_ABORT_Pos)              /*!< 0x00000800 00000000 */
#define DMA_CHABORT_CH28_ABORT                DMA_CHABORT_CH28_ABORT_Msk                          /*!< Channel-33 Abort Request. */
#define DMA_CHABORT_CH29_ABORT_Pos            (44U)
#define DMA_CHABORT_CH29_ABORT_Msk            (0x01UL << DMA_CHABORT_CH29_ABORT_Pos)              /*!< 0x00001000 00000000 */
#define DMA_CHABORT_CH29_ABORT                DMA_CHABORT_CH29_ABORT_Msk                          /*!< Channel-34 Abort Request. */
#define DMA_CHABORT_CH30_ABORT_Pos            (45U)
#define DMA_CHABORT_CH30_ABORT_Msk            (0x01UL << DMA_CHABORT_CH30_ABORT_Pos)              /*!< 0x00002000 00000000 */
#define DMA_CHABORT_CH30_ABORT                DMA_CHABORT_CH30_ABORT_Msk                          /*!< Channel-35 Abort Request. */
#define DMA_CHABORT_CH31_ABORT_Pos            (46U)
#define DMA_CHABORT_CH31_ABORT_Msk            (0x01UL << DMA_CHABORT_CH31_ABORT_Pos)              /*!< 0x00004000 00000000 */
#define DMA_CHABORT_CH31_ABORT                DMA_CHABORT_CH31_ABORT_Msk                          /*!< Channel-36 Abort Request. */
#define DMA_CHABORT_CH32_ABORT_Pos            (47U)
#define DMA_CHABORT_CH32_ABORT_Msk            (0x01UL << DMA_CHABORT_CH32_ABORT_Pos)              /*!< 0x00008000 00000000 */
#define DMA_CHABORT_CH32_ABORT                DMA_CHABORT_CH32_ABORT_Msk                          /*!< Channel-37 Abort Request. */
#define DMA_CHABORT_CH17_ABORT_WE_Pos         (48U)
#define DMA_CHABORT_CH17_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH17_ABORT_WE_Pos)           /*!< 0x00010000 00000000 */
#define DMA_CHABORT_CH17_ABORT_WE             DMA_CHABORT_CH17_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-17 Abort bit. */
#define DMA_CHABORT_CH18_ABORT_WE_Pos         (49U)
#define DMA_CHABORT_CH18_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH18_ABORT_WE_Pos)           /*!< 0x00020000 00000000 */
#define DMA_CHABORT_CH18_ABORT_WE             DMA_CHABORT_CH18_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-18 Abort bit. */
#define DMA_CHABORT_CH19_ABORT_WE_Pos         (50U)
#define DMA_CHABORT_CH19_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH19_ABORT_WE_Pos)           /*!< 0x00040000 00000000 */
#define DMA_CHABORT_CH19_ABORT_WE             DMA_CHABORT_CH19_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-19 Abort bit. */
#define DMA_CHABORT_CH20_ABORT_WE_Pos         (51U)
#define DMA_CHABORT_CH20_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH20_ABORT_WE_Pos)           /*!< 0x00080000 00000000 */
#define DMA_CHABORT_CH20_ABORT_WE             DMA_CHABORT_CH20_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-20 Abort bit. */
#define DMA_CHABORT_CH21_ABORT_WE_Pos         (52U)
#define DMA_CHABORT_CH21_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH21_ABORT_WE_Pos)           /*!< 0x00100000 00000000 */
#define DMA_CHABORT_CH21_ABORT_WE             DMA_CHABORT_CH21_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-21 Abort bit. */
#define DMA_CHABORT_CH22_ABORT_WE_Pos         (53U)
#define DMA_CHABORT_CH22_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH22_ABORT_WE_Pos)           /*!< 0x00200000 00000000 */
#define DMA_CHABORT_CH22_ABORT_WE             DMA_CHABORT_CH22_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-22 Abort bit. */
#define DMA_CHABORT_CH23_ABORT_WE_Pos         (54U)
#define DMA_CHABORT_CH23_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH23_ABORT_WE_Pos)           /*!< 0x00400000 00000000 */
#define DMA_CHABORT_CH23_ABORT_WE             DMA_CHABORT_CH23_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-23 Abort bit. */
#define DMA_CHABORT_CH24_ABORT_WE_Pos         (55U)
#define DMA_CHABORT_CH24_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH24_ABORT_WE_Pos)           /*!< 0x00800000 00000000 */
#define DMA_CHABORT_CH24_ABORT_WE             DMA_CHABORT_CH24_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-24 Abort bit. */
#define DMA_CHABORT_CH25_ABORT_WE_Pos         (56U)
#define DMA_CHABORT_CH25_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH25_ABORT_WE_Pos)           /*!< 0x01000000 00000000 */
#define DMA_CHABORT_CH25_ABORT_WE             DMA_CHABORT_CH25_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-25 Abort bit. */
#define DMA_CHABORT_CH26_ABORT_WE_Pos         (57U)
#define DMA_CHABORT_CH26_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH26_ABORT_WE_Pos)           /*!< 0x02000000 00000000 */
#define DMA_CHABORT_CH26_ABORT_WE             DMA_CHABORT_CH26_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-26 Abort bit. */
#define DMA_CHABORT_CH27_ABORT_WE_Pos         (58U)
#define DMA_CHABORT_CH27_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH27_ABORT_WE_Pos)           /*!< 0x04000000 00000000 */
#define DMA_CHABORT_CH27_ABORT_WE             DMA_CHABORT_CH27_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-27 Abort bit. */
#define DMA_CHABORT_CH28_ABORT_WE_Pos         (59U)
#define DMA_CHABORT_CH28_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH28_ABORT_WE_Pos)           /*!< 0x08000000 00000000 */
#define DMA_CHABORT_CH28_ABORT_WE             DMA_CHABORT_CH28_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-28 Abort bit. */
#define DMA_CHABORT_CH29_ABORT_WE_Pos         (60U)
#define DMA_CHABORT_CH29_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH29_ABORT_WE_Pos)           /*!< 0x10000000 00000000 */
#define DMA_CHABORT_CH29_ABORT_WE             DMA_CHABORT_CH29_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-29 Abort bit. */
#define DMA_CHABORT_CH30_ABORT_WE_Pos         (61U)
#define DMA_CHABORT_CH30_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH30_ABORT_WE_Pos)           /*!< 0x20000000 00000000 */
#define DMA_CHABORT_CH30_ABORT_WE             DMA_CHABORT_CH30_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-30 Abort bit. */
#define DMA_CHABORT_CH31_ABORT_WE_Pos         (62U)
#define DMA_CHABORT_CH31_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH31_ABORT_WE_Pos)           /*!< 0x40000000 00000000 */
#define DMA_CHABORT_CH31_ABORT_WE             DMA_CHABORT_CH31_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-31 Abort bit. */
#define DMA_CHABORT_CH32_ABORT_WE_Pos         (63U)
#define DMA_CHABORT_CH32_ABORT_WE_Msk         (0x01UL << DMA_CHABORT_CH32_ABORT_WE_Pos)           /*!< 0x80000000 00000000 */
#define DMA_CHABORT_CH32_ABORT_WE             DMA_CHABORT_CH32_ABORT_WE_Msk                       /*!< This bit is used as a write enable to the Channel-32 Abort bit. */


/******************  Bit definition for DMAC_INTSTATUSREG register  ******************/
#define DMA_INTSTATUS_CH1_IntStat_Pos         (0U)
#define DMA_INTSTATUS_CH1_IntStat_Msk         (0x01UL << DMA_INTSTATUS_CH1_IntStat_Pos)           /*!< 0x00000000 00000001 */
#define DMA_INTSTATUS_CH1_IntStat             DMA_INTSTATUS_CH1_IntStat_Msk                       /*!< Channel-1 Interrupt Status Bit. */
#define DMA_INTSTATUS_CH2_IntStat_Pos         (1U)
#define DMA_INTSTATUS_CH2_IntStat_Msk         (0x01UL << DMA_INTSTATUS_CH2_IntStat_Pos)           /*!< 0x00000000 00000002 */
#define DMA_INTSTATUS_CH2_IntStat             DMA_INTSTATUS_CH2_IntStat_Msk                       /*!< Channel-2 Interrupt Status Bit. */
#define DMA_INTSTATUS_CH3_IntStat_Pos         (2U)
#define DMA_INTSTATUS_CH3_IntStat_Msk         (0x01UL << DMA_INTSTATUS_CH3_IntStat_Pos)           /*!< 0x00000000 00000004 */
#define DMA_INTSTATUS_CH3_IntStat             DMA_INTSTATUS_CH3_IntStat_Msk                       /*!< Channel-3 Interrupt Status Bit. */
#define DMA_INTSTATUS_CH4_IntStat_Pos         (3U)
#define DMA_INTSTATUS_CH4_IntStat_Msk         (0x01UL << DMA_INTSTATUS_CH4_IntStat_Pos)           /*!< 0x00000000 00000008 */
#define DMA_INTSTATUS_CH4_IntStat             DMA_INTSTATUS_CH4_IntStat_Msk                       /*!< Channel-4 Interrupt Status Bit. */
#define DMA_INTSTATUS_CH5_IntStat_Pos         (4U)
#define DMA_INTSTATUS_CH5_IntStat_Msk         (0x01UL << DMA_INTSTATUS_CH5_IntStat_Pos)           /*!< 0x00000000 00000010 */
#define DMA_INTSTATUS_CH5_IntStat             DMA_INTSTATUS_CH5_IntStat_Msk                       /*!< Channel-5 Interrupt Status Bit. */
#define DMA_INTSTATUS_CH6_IntStat_Pos         (5U)
#define DMA_INTSTATUS_CH6_IntStat_Msk         (0x01UL << DMA_INTSTATUS_CH6_IntStat_Pos)           /*!< 0x00000000 00000020 */
#define DMA_INTSTATUS_CH6_IntStat             DMA_INTSTATUS_CH6_IntStat_Msk                       /*!< Channel-6 Interrupt Status Bit. */
#define DMA_INTSTATUS_CH7_IntStat_Pos         (6U)
#define DMA_INTSTATUS_CH7_IntStat_Msk         (0x01UL << DMA_INTSTATUS_CH7_IntStat_Pos)           /*!< 0x00000000 00000040 */
#define DMA_INTSTATUS_CH7_IntStat             DMA_INTSTATUS_CH7_IntStat_Msk                       /*!< Channel-7 Interrupt Status Bit. */
#define DMA_INTSTATUS_CH8_IntStat_Pos         (7U)
#define DMA_INTSTATUS_CH8_IntStat_Msk         (0x01UL << DMA_INTSTATUS_CH8_IntStat_Pos)           /*!< 0x00000000 00000080 */
#define DMA_INTSTATUS_CH8_IntStat             DMA_INTSTATUS_CH8_IntStat_Msk                       /*!< Channel-8 Interrupt Status Bit. */
#define DMA_INTSTATUS_CommonReg_IntStat_Pos   (16U)
#define DMA_INTSTATUS_CommonReg_IntStat_Msk   (0x01UL << DMA_INTSTATUS_CommonReg_IntStat_Pos)     /*!< 0x00000000 00010000 */
#define DMA_INTSTATUS_CommonReg_IntStat       DMA_INTSTATUS_CommonReg_IntStat_Msk                 /*!< Common Register Interrupt Status Bit. */


/******************  Bit definition for DMAC_INTSTATUSREG2 register  ******************/
#define DMA_INTSTATUS2_CH1_IntStat_Pos        (0U)
#define DMA_INTSTATUS2_CH1_IntStat_Msk        (0x01UL << DMA_INTSTATUS2_CH1_IntStat_Pos)          /*!< 0x00000000 00000001 */
#define DMA_INTSTATUS2_CH1_IntStat            DMA_INTSTATUS2_CH1_IntStat_Msk                      /*!< Channel-1 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH2_IntStat_Pos        (1U)
#define DMA_INTSTATUS2_CH2_IntStat_Msk        (0x01UL << DMA_INTSTATUS2_CH2_IntStat_Pos)          /*!< 0x00000000 00000002 */
#define DMA_INTSTATUS2_CH2_IntStat            DMA_INTSTATUS2_CH2_IntStat_Msk                      /*!< Channel-2 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH3_IntStat_Pos        (2U)
#define DMA_INTSTATUS2_CH3_IntStat_Msk        (0x01UL << DMA_INTSTATUS2_CH3_IntStat_Pos)          /*!< 0x00000000 00000004 */
#define DMA_INTSTATUS2_CH3_IntStat            DMA_INTSTATUS2_CH3_IntStat_Msk                      /*!< Channel-3 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH4_IntStat_Pos        (3U)
#define DMA_INTSTATUS2_CH4_IntStat_Msk        (0x01UL << DMA_INTSTATUS2_CH4_IntStat_Pos)          /*!< 0x00000000 00000008 */
#define DMA_INTSTATUS2_CH4_IntStat            DMA_INTSTATUS2_CH4_IntStat_Msk                      /*!< Channel-4 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH5_IntStat_Pos        (4U)
#define DMA_INTSTATUS2_CH5_IntStat_Msk        (0x01UL << DMA_INTSTATUS2_CH5_IntStat_Pos)          /*!< 0x00000000 00000010 */
#define DMA_INTSTATUS2_CH5_IntStat            DMA_INTSTATUS2_CH5_IntStat_Msk                      /*!< Channel-5 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH6_IntStat_Pos        (5U)
#define DMA_INTSTATUS2_CH6_IntStat_Msk        (0x01UL << DMA_INTSTATUS2_CH6_IntStat_Pos)          /*!< 0x00000000 00000020 */
#define DMA_INTSTATUS2_CH6_IntStat            DMA_INTSTATUS2_CH6_IntStat_Msk                      /*!< Channel-6 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH7_IntStat_Pos        (6U)
#define DMA_INTSTATUS2_CH7_IntStat_Msk        (0x01UL << DMA_INTSTATUS2_CH7_IntStat_Pos)          /*!< 0x00000000 00000040 */
#define DMA_INTSTATUS2_CH7_IntStat            DMA_INTSTATUS2_CH7_IntStat_Msk                      /*!< Channel-7 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH8_IntStat_Pos        (7U)
#define DMA_INTSTATUS2_CH8_IntStat_Msk        (0x01UL << DMA_INTSTATUS2_CH8_IntStat_Pos)          /*!< 0x00000000 00000080 */
#define DMA_INTSTATUS2_CH8_IntStat            DMA_INTSTATUS2_CH8_IntStat_Msk                      /*!< Channel-8 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH9_IntStat_Pos        (8U)
#define DMA_INTSTATUS2_CH9_IntStat_Msk        (0x01UL << DMA_INTSTATUS2_CH9_IntStat_Pos)          /*!< 0x00000000 00000100 */
#define DMA_INTSTATUS2_CH9_IntStat            DMA_INTSTATUS2_CH9_IntStat_Msk                      /*!< Channel-9 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH10_IntStat_Pos       (9U)
#define DMA_INTSTATUS2_CH10_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH10_IntStat_Pos)         /*!< 0x00000000 00000200 */
#define DMA_INTSTATUS2_CH10_IntStat           DMA_INTSTATUS2_CH10_IntStat_Msk                     /*!< Channel-10 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH11_IntStat_Pos       (10U)
#define DMA_INTSTATUS2_CH11_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH11_IntStat_Pos)         /*!< 0x00000000 00000400 */
#define DMA_INTSTATUS2_CH11_IntStat           DMA_INTSTATUS2_CH11_IntStat_Msk                     /*!< Channel-11 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH12_IntStat_Pos       (11U)
#define DMA_INTSTATUS2_CH12_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH12_IntStat_Pos)         /*!< 0x00000000 00000800 */
#define DMA_INTSTATUS2_CH12_IntStat           DMA_INTSTATUS2_CH12_IntStat_Msk                     /*!< Channel-12 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH13_IntStat_Pos       (12U)
#define DMA_INTSTATUS2_CH13_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH13_IntStat_Pos)         /*!< 0x00000000 00001000 */
#define DMA_INTSTATUS2_CH13_IntStat           DMA_INTSTATUS2_CH13_IntStat_Msk                     /*!< Channel-13 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH14_IntStat_Pos       (13U)
#define DMA_INTSTATUS2_CH14_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH14_IntStat_Pos)         /*!< 0x00000000 00002000 */
#define DMA_INTSTATUS2_CH14_IntStat           DMA_INTSTATUS2_CH14_IntStat_Msk                     /*!< Channel-14 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH15_IntStat_Pos       (14U)
#define DMA_INTSTATUS2_CH15_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH15_IntStat_Pos)         /*!< 0x00000000 00004000 */
#define DMA_INTSTATUS2_CH15_IntStat           DMA_INTSTATUS2_CH15_IntStat_Msk                     /*!< Channel-15 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH16_IntStat_Pos       (15U)
#define DMA_INTSTATUS2_CH16_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH16_IntStat_Pos)         /*!< 0x00000000 00008000 */
#define DMA_INTSTATUS2_CH16_IntStat           DMA_INTSTATUS2_CH16_IntStat_Msk                     /*!< Channel-16 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH17_IntStat_Pos       (16U)
#define DMA_INTSTATUS2_CH17_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH17_IntStat_Pos)         /*!< 0x00000000 00010000 */
#define DMA_INTSTATUS2_CH17_IntStat           DMA_INTSTATUS2_CH17_IntStat_Msk                     /*!< Channel-17 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH18_IntStat_Pos       (17U)
#define DMA_INTSTATUS2_CH18_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH18_IntStat_Pos)         /*!< 0x00000000 00020000 */
#define DMA_INTSTATUS2_CH18_IntStat           DMA_INTSTATUS2_CH18_IntStat_Msk                     /*!< Channel-18 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH19_IntStat_Pos       (18U)
#define DMA_INTSTATUS2_CH19_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH19_IntStat_Pos)         /*!< 0x00000000 00040000 */
#define DMA_INTSTATUS2_CH19_IntStat           DMA_INTSTATUS2_CH19_IntStat_Msk                     /*!< Channel-19 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH20_IntStat_Pos       (19U)
#define DMA_INTSTATUS2_CH20_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH20_IntStat_Pos)         /*!< 0x00000000 00080000 */
#define DMA_INTSTATUS2_CH20_IntStat           DMA_INTSTATUS2_CH20_IntStat_Msk                     /*!< Channel-20 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH21_IntStat_Pos       (20U)
#define DMA_INTSTATUS2_CH21_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH21_IntStat_Pos)         /*!< 0x00000000 00100000 */
#define DMA_INTSTATUS2_CH21_IntStat           DMA_INTSTATUS2_CH21_IntStat_Msk                     /*!< Channel-21 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH22_IntStat_Pos       (21U)
#define DMA_INTSTATUS2_CH22_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH22_IntStat_Pos)         /*!< 0x00000000 00200000 */
#define DMA_INTSTATUS2_CH22_IntStat           DMA_INTSTATUS2_CH22_IntStat_Msk                     /*!< Channel-22 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH23_IntStat_Pos       (22U)
#define DMA_INTSTATUS2_CH23_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH23_IntStat_Pos)         /*!< 0x00000000 00400000 */
#define DMA_INTSTATUS2_CH23_IntStat           DMA_INTSTATUS2_CH23_IntStat_Msk                     /*!< Channel-23 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH24_IntStat_Pos       (23U)
#define DMA_INTSTATUS2_CH24_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH24_IntStat_Pos)         /*!< 0x00000000 00800000 */
#define DMA_INTSTATUS2_CH24_IntStat           DMA_INTSTATUS2_CH24_IntStat_Msk                     /*!< Channel-24 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH25_IntStat_Pos       (24U)
#define DMA_INTSTATUS2_CH25_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH25_IntStat_Pos)         /*!< 0x00000000 01000000 */
#define DMA_INTSTATUS2_CH25_IntStat           DMA_INTSTATUS2_CH25_IntStat_Msk                     /*!< Channel-25 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH26_IntStat_Pos       (25U)
#define DMA_INTSTATUS2_CH26_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH26_IntStat_Pos)         /*!< 0x00000000 02000000 */
#define DMA_INTSTATUS2_CH26_IntStat           DMA_INTSTATUS2_CH26_IntStat_Msk                     /*!< Channel-26 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH27_IntStat_Pos       (26U)
#define DMA_INTSTATUS2_CH27_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH27_IntStat_Pos)         /*!< 0x00000000 04000000 */
#define DMA_INTSTATUS2_CH27_IntStat           DMA_INTSTATUS2_CH27_IntStat_Msk                     /*!< Channel-27 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH28_IntStat_Pos       (27U)
#define DMA_INTSTATUS2_CH28_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH28_IntStat_Pos)         /*!< 0x00000000 08000000 */
#define DMA_INTSTATUS2_CH28_IntStat           DMA_INTSTATUS2_CH28_IntStat_Msk                     /*!< Channel-28 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH29_IntStat_Pos       (28U)
#define DMA_INTSTATUS2_CH29_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH29_IntStat_Pos)         /*!< 0x00000000 10000000 */
#define DMA_INTSTATUS2_CH29_IntStat           DMA_INTSTATUS2_CH29_IntStat_Msk                     /*!< Channel-29 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH30_IntStat_Pos       (29U)
#define DMA_INTSTATUS2_CH30_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH30_IntStat_Pos)         /*!< 0x00000000 20000000 */
#define DMA_INTSTATUS2_CH30_IntStat           DMA_INTSTATUS2_CH30_IntStat_Msk                     /*!< Channel-30 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH31_IntStat_Pos       (30U)
#define DMA_INTSTATUS2_CH31_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH31_IntStat_Pos)         /*!< 0x00000000 40000000 */
#define DMA_INTSTATUS2_CH31_IntStat           DMA_INTSTATUS2_CH31_IntStat_Msk                     /*!< Channel-31 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CH32_IntStat_Pos       (31U)
#define DMA_INTSTATUS2_CH32_IntStat_Msk       (0x01UL << DMA_INTSTATUS2_CH32_IntStat_Pos)         /*!< 0x00000000 80000000 */
#define DMA_INTSTATUS2_CH32_IntStat           DMA_INTSTATUS2_CH32_IntStat_Msk                     /*!< Channel-32 Interrupt Status Bit. */
#define DMA_INTSTATUS2_CommonReg_IntStat_Pos  (32U)
#define DMA_INTSTATUS2_CommonReg_IntStat_Msk  (0x01UL << DMA_INTSTATUS2_CommonReg_IntStat_Pos)    /*!< 0x00000001 00000000 */
#define DMA_INTSTATUS2_CommonReg_IntStat      DMA_INTSTATUS2_CommonReg_IntStat_Msk                /*!< Common Register Interrupt Status Bit. */

/******************  Bit definition for DMAC_COMMONREG_INTCLEARREG register  ******************/
#define DMA_COM_INTCLEAR_SLVIF_DEC_ERR_IntStat_Pos            (0U)
#define DMA_COM_INTCLEAR_SLVIF_DEC_ERR_IntStat_Msk            (0x01UL << DMA_COM_INTCLEAR_SLVIF_DEC_ERR_IntStat_Pos)              /*!< 0x00000000 00000001 */
#define DMA_COM_INTCLEAR_SLVIF_DEC_ERR_IntStat                DMA_COM_INTCLEAR_SLVIF_DEC_ERR_IntStat_Msk                          /*!< Slave Interface Common Register Decode Error Interrupt clear Bit. */
#define DMA_COM_INTCLEAR_SLVIF_WR2RO_ERR_IntStat_Pos          (1U)
#define DMA_COM_INTCLEAR_SLVIF_WR2RO_ERR_IntStat_Msk          (0x01UL << DMA_COM_INTCLEAR_SLVIF_WR2RO_ERR_IntStat_Pos)            /*!< 0x00000000 00000002 */
#define DMA_COM_INTCLEAR_SLVIF_WR2RO_ERR_IntStat              DMA_COM_INTCLEAR_SLVIF_WR2RO_ERR_IntStat_Msk                        /*!< Slave Interface Common Register Write to Read only Error Interrupt clear Bit. */
#define DMA_COM_INTCLEAR_SLVIF_RD2WO_ERR_IntStat_Pos          (2U)
#define DMA_COM_INTCLEAR_SLVIF_RD2WO_ERR_IntStat_Msk          (0x01UL << DMA_COM_INTCLEAR_SLVIF_RD2WO_ERR_IntStat_Pos)            /*!< 0x00000000 00000004 */
#define DMA_COM_INTCLEAR_SLVIF_RD2WO_ERR_IntStat              DMA_COM_INTCLEAR_SLVIF_RD2WO_ERR_IntStat_Msk                        /*!< Slave Interface Common Register Read to Write only Error Interrupt clear Bit. */
#define DMA_COM_INTCLEAR_SLVIF_WrOnHold_ERR_IntStat_Pos       (3U)
#define DMA_COM_INTCLEAR_SLVIF_WrOnHold_ERR_IntStat_Msk       (0x01UL << DMA_COM_INTCLEAR_SLVIF_WrOnHold_ERR_IntStat_Pos)         /*!< 0x00000000 00000008 */
#define DMA_COM_INTCLEAR_SLVIF_WrOnHold_ERR_IntStat           DMA_COM_INTCLEAR_SLVIF_WrOnHold_ERR_IntStat_Msk                     /*!< Slave Interface Common Register Write On Hold Error Interrupt clear Bit. */
#define DMA_COM_INTCLEAR_SLVIF_UndefinedReg_DEC_IntStat_Pos   (8U)
#define DMA_COM_INTCLEAR_SLVIF_UndefinedReg_DEC_IntStat_Msk   (0x01UL << DMA_COM_INTCLEAR_SLVIF_UndefinedReg_DEC_IntStat_Pos)     /*!< 0x00000000 00000100 */
#define DMA_COM_INTCLEAR_SLVIF_UndefinedReg_DEC_IntStat       DMA_COM_INTCLEAR_SLVIF_UndefinedReg_DEC_IntStat_Msk                 /*!< Slave Interface Undefined register Decode Error Interrupt clear Bit. */
/******************  Bit definition for DMAC_COMMONREG_INTSTATUS_ENABLEREG register  ******************/
#define DMA_COM_INTSTATUS_EN_SLVIF_DEC_ERR_IntStat_Pos            (0U)
#define DMA_COM_INTSTATUS_EN_SLVIF_DEC_ERR_IntStat_Msk            (0x01UL << DMA_COM_INTSTATUS_EN_SLVIF_DEC_ERR_IntStat_Pos)              /*!< 0x00000000 00000001 */
#define DMA_COM_INTSTATUS_EN_SLVIF_DEC_ERR_IntStat                DMA_COM_INTSTATUS_EN_SLVIF_DEC_ERR_IntStat_Msk                          /*!< Slave Interface Common Register Decode Error Interrupt Enable Bit. */
#define DMA_COM_INTSTATUS_EN_SLVIF_WR2RO_ERR_IntStat_Pos          (1U)
#define DMA_COM_INTSTATUS_EN_SLVIF_WR2RO_ERR_IntStat_Msk          (0x01UL << DMA_COM_INTSTATUS_EN_SLVIF_WR2RO_ERR_IntStat_Pos)            /*!< 0x00000000 00000002 */
#define DMA_COM_INTSTATUS_EN_SLVIF_WR2RO_ERR_IntStat              DMA_COM_INTSTATUS_EN_SLVIF_WR2RO_ERR_IntStat_Msk                        /*!< Slave Interface Common Register Write to Read only Error Interrupt Enable Bit. */
#define DMA_COM_INTSTATUS_EN_SLVIF_RD2WO_ERR_IntStat_Pos          (2U)
#define DMA_COM_INTSTATUS_EN_SLVIF_RD2WO_ERR_IntStat_Msk          (0x01UL << DMA_COM_INTSTATUS_EN_SLVIF_RD2WO_ERR_IntStat_Pos)            /*!< 0x00000000 00000004 */
#define DMA_COM_INTSTATUS_EN_SLVIF_RD2WO_ERR_IntStat              DMA_COM_INTSTATUS_EN_SLVIF_RD2WO_ERR_IntStat_Msk                        /*!< Slave Interface Common Register Read to Write only Error Interrupt Enable Bit. */
#define DMA_COM_INTSTATUS_EN_SLVIF_WrOnHold_ERR_IntStat_Pos       (3U)
#define DMA_COM_INTSTATUS_EN_SLVIF_WrOnHold_ERR_IntStat_Msk       (0x01UL << DMA_COM_INTSTATUS_EN_SLVIF_WrOnHold_ERR_IntStat_Pos)         /*!< 0x00000000 00000008 */
#define DMA_COM_INTSTATUS_EN_SLVIF_WrOnHold_ERR_IntStat           DMA_COM_INTSTATUS_EN_SLVIF_WrOnHold_ERR_IntStat_Msk                     /*!< Slave Interface Common Register Write On Hold Error Interrupt Enable Bit. */
#define DMA_COM_INTSTATUS_EN_SLVIF_UndefinedReg_DEC_IntStat_Pos   (8U)
#define DMA_COM_INTSTATUS_EN_SLVIF_UndefinedReg_DEC_IntStat_Msk   (0x01UL << DMA_COM_INTSTATUS_EN_SLVIF_UndefinedReg_DEC_IntStat_Pos)     /*!< 0x00000000 00000100 */
#define DMA_COM_INTSTATUS_EN_SLVIF_UndefinedReg_DEC_IntStat       DMA_COM_INTSTATUS_EN_SLVIF_UndefinedReg_DEC_IntStat_Msk                 /*!< Slave Interface Undefined register Decode Error Interrupt Enable Bit. */
/******************  Bit definition for DMAC_COMMONREG_INTSIGNAL_ENABLEREG register  ******************/
#define DMA_COM_INTSIGNAL_EN_SLVIF_DEC_ERR_IntSignal_Pos            (0U)
#define DMA_COM_INTSIGNAL_EN_SLVIF_DEC_ERR_IntSignal_Msk            (0x01UL << DMA_COM_INTSIGNAL_EN_SLVIF_DEC_ERR_IntSignal_Pos)              /*!< 0x00000000 00000001 */
#define DMA_COM_INTSIGNAL_EN_SLVIF_DEC_ERR_IntSignal                DMA_COM_INTSIGNAL_EN_SLVIF_DEC_ERR_IntSignal_Msk                          /*!< Slave Interface Common Register Decode Error Interrupt Signal Enable Bit. */
#define DMA_COM_INTSIGNAL_EN_SLVIF_WR2RO_ERR_IntSignal_Pos          (1U)
#define DMA_COM_INTSIGNAL_EN_SLVIF_WR2RO_ERR_IntSignal_Msk          (0x01UL << DMA_COM_INTSIGNAL_EN_SLVIF_WR2RO_ERR_IntSignal_Pos)            /*!< 0x00000000 00000002 */
#define DMA_COM_INTSIGNAL_EN_SLVIF_WR2RO_ERR_IntSignal              DMA_COM_INTSIGNAL_EN_SLVIF_WR2RO_ERR_IntSignal_Msk                        /*!< Slave Interface Common Register Write to Read only Error Interrupt Signal Enable Bit. */
#define DMA_COM_INTSIGNAL_EN_SLVIF_RD2WO_ERR_IntSignal_Pos          (2U)
#define DMA_COM_INTSIGNAL_EN_SLVIF_RD2WO_ERR_IntSignal_Msk          (0x01UL << DMA_COM_INTSIGNAL_EN_SLVIF_RD2WO_ERR_IntSignal_Pos)            /*!< 0x00000000 00000004 */
#define DMA_COM_INTSIGNAL_EN_SLVIF_RD2WO_ERR_IntSignal              DMA_COM_INTSIGNAL_EN_SLVIF_RD2WO_ERR_IntSignal_Msk                        /*!< Slave Interface Common Register Read to Write only Error Interrupt Signal Enable Bit. */
#define DMA_COM_INTSIGNAL_EN_SLVIF_WrOnHold_ERR_IntSignal_Pos       (3U)
#define DMA_COM_INTSIGNAL_EN_SLVIF_WrOnHold_ERR_IntSignal_Msk       (0x01UL << DMA_COM_INTSIGNAL_EN_SLVIF_WrOnHold_ERR_IntSignal_Pos)         /*!< 0x00000000 00000008 */
#define DMA_COM_INTSIGNAL_EN_SLVIF_WrOnHold_ERR_IntSignal           DMA_COM_INTSIGNAL_EN_SLVIF_WrOnHold_ERR_IntSignal_Msk                     /*!< Slave Interface Common Register Write On Hold Error Interrupt Signal Enable Bit. */
#define DMA_COM_INTSIGNAL_EN_SLVIF_UndefinedReg_DEC_IntSignal_Pos   (8U)
#define DMA_COM_INTSIGNAL_EN_SLVIF_UndefinedReg_DEC_IntSignal_Msk   (0x01UL << DMA_COM_INTSIGNAL_EN_SLVIF_UndefinedReg_DEC_IntSignal_Pos)     /*!< 0x00000000 00000100 */
#define DMA_COM_INTSIGNAL_EN_SLVIF_UndefinedReg_DEC_IntSignal       DMA_COM_INTSIGNAL_EN_SLVIF_UndefinedReg_DEC_IntSignal_Msk                 /*!< Slave Interface Undefined register Decode Error Interrupt Signal Enable Bit. */
/******************  Bit definition for DMAC_COMMONREG_INTSTATUSREG register  ******************/
#define DMA_COM_INTSTATUS_SLVIF_DEC_ERR_IntSignal_Pos            (0U)
#define DMA_COM_INTSTATUS_SLVIF_DEC_ERR_IntSignal_Msk            (0x01UL << DMA_COM_INTSTATUS_SLVIF_DEC_ERR_IntSignal_Pos)              /*!< 0x00000000 00000001 */
#define DMA_COM_INTSTATUS_SLVIF_DEC_ERR_IntSignal                DMA_COM_INTSTATUS_SLVIF_DEC_ERR_IntSignal_Msk                          /*!< Slave Interface Common Register Decode Error Interrupt Signal Bit. */
#define DMA_COM_INTSTATUS_SLVIF_WR2RO_ERR_IntSignal_Pos          (1U)
#define DMA_COM_INTSTATUS_SLVIF_WR2RO_ERR_IntSignal_Msk          (0x01UL << DMA_COM_INTSTATUS_SLVIF_WR2RO_ERR_IntSignal_Pos)            /*!< 0x00000000 00000002 */
#define DMA_COM_INTSTATUS_SLVIF_WR2RO_ERR_IntSignal              DMA_COM_INTSTATUS_SLVIF_WR2RO_ERR_IntSignal_Msk                        /*!< Slave Interface Common Register Write to Read only Error Interrupt Signal Bit. */
#define DMA_COM_INTSTATUS_SLVIF_RD2WO_ERR_IntSignal_Pos          (2U)
#define DMA_COM_INTSTATUS_SLVIF_RD2WO_ERR_IntSignal_Msk          (0x01UL << DMA_COM_INTSTATUS_SLVIF_RD2WO_ERR_IntSignal_Pos)            /*!< 0x00000000 00000004 */
#define DMA_COM_INTSTATUS_SLVIF_RD2WO_ERR_IntSignal              DMA_COM_INTSTATUS_SLVIF_RD2WO_ERR_IntSignal_Msk                        /*!< Slave Interface Common Register Read to Write only Error Interrupt Signal Bit. */
#define DMA_COM_INTSTATUS_SLVIF_WrOnHold_ERR_IntSignal_Pos       (3U)
#define DMA_COM_INTSTATUS_SLVIF_WrOnHold_ERR_IntSignal_Msk       (0x01UL << DMA_COM_INTSTATUS_SLVIF_WrOnHold_ERR_IntSignal_Pos)         /*!< 0x00000000 00000008 */
#define DMA_COM_INTSTATUS_SLVIF_WrOnHold_ERR_IntSignal           DMA_COM_INTSTATUS_SLVIF_WrOnHold_ERR_IntSignal_Msk                     /*!< Slave Interface Common Register Write On Hold Error Interrupt Signal Bit. */
#define DMA_COM_INTSTATUS_SLVIF_UndefinedReg_DEC_IntSignal_Pos   (8U)
#define DMA_COM_INTSTATUS_SLVIF_UndefinedReg_DEC_IntSignal_Msk   (0x01UL << DMA_COM_INTSTATUS_SLVIF_UndefinedReg_DEC_IntSignal_Pos)     /*!< 0x00000000 00000100 */
#define DMA_COM_INTSTATUS_SLVIF_UndefinedReg_DEC_IntSignal       DMA_COM_INTSTATUS_SLVIF_UndefinedReg_DEC_IntSignal_Msk                 /*!< Slave Interface Undefined register Decode Error Interrupt Signal Enable Bit. */

/******************  Bit definition for DMAC_RESETREG register  ******************/
#define DMA_RESET_DMAC_RST_Pos                        (0U)
#define DMA_RESET_DMAC_RST_Msk                        (0x01UL << DMA_RESET_DMAC_RST_Pos)                    /*!< 0x00000000 00000001 */
#define DMA_RESET_DMAC_RST                            DMA_RESET_DMAC_RST_Msk                                /*!< DMAC Reset Request bit. */

/******************  Bit definition for DMAC_LOWPOWER_CFGREG register  ******************/
#define DMA_LOWPOWER_CFG_GBL_CSLP_EN_Pos                       (0U)
#define DMA_LOWPOWER_CFG_GBL_CSLP_EN_Msk                       (0x01UL << DMA_LOWPOWER_CFG_GBL_CSLP_EN_Pos)                    /*!< 0x00000000 00000001 */
#define DMA_LOWPOWER_CFG_GBL_CSLP_EN                           DMA_LOWPOWER_CFG_GBL_CSLP_EN_Msk                                /*!< Global Context Sensitive Low Power feature enable. */
#define DMA_LOWPOWER_CFG_CHNL_CSLP_EN_Pos                      (1U)
#define DMA_LOWPOWER_CFG_CHNL_CSLP_EN_Msk                      (0x01UL << DMA_LOWPOWER_CFG_CHNL_CSLP_EN_Pos)                    /*!< 0x00000000 00000002 */
#define DMA_LOWPOWER_CFG_CHNL_CSLP_EN                          DMA_LOWPOWER_CFG_CHNL_CSLP_EN_Msk                                /*!< DMA Channel Context Sensitive Low Power feature enable. */
#define DMA_LOWPOWER_CFG_SBIU_CSLP_EN_Pos                      (2U)
#define DMA_LOWPOWER_CFG_SBIU_CSLP_EN_Msk                      (0x01UL << DMA_LOWPOWER_CFG_SBIU_CSLP_EN_Pos)                    /*!< 0x00000000 00000004 */
#define DMA_LOWPOWER_CFG_SBIU_CSLP_EN                          DMA_LOWPOWER_CFG_SBIU_CSLP_EN_Msk                                /*!< SBIU Context Sensitive Low Power feature enable. */
#define DMA_LOWPOWER_CFG_MXIF_CSLP_EN_Pos                      (3U)
#define DMA_LOWPOWER_CFG_MXIF_CSLP_EN_Msk                      (0x01UL << DMA_LOWPOWER_CFG_MXIF_CSLP_EN_Pos)                    /*!< 0x00000000 00000004 */
#define DMA_LOWPOWER_CFG_MXIF_CSLP_EN                          DMA_LOWPOWER_CFG_MXIF_CSLP_EN_Msk                                /*!< AXI Master Interface Context Sensitive Low Power feature enable. */
#define DMA_LOWPOWER_CFG_GLCH_LPDLY_Pos                        (32U)
#define DMA_LOWPOWER_CFG_GLCH_LPDLY_Msk                        (0xFFUL << DMA_LOWPOWER_CFG_GLCH_LPDLY_Pos)                    /*!< 0x000000FF 00000000 */
#define DMA_LOWPOWER_CFG_GLCH_LPDLY                            DMA_LOWPOWER_CFG_GLCH_LPDLY_Msk                                /*!< Defines the load value to be programmed into the Global and DMA Channel low power delay counter.  */
#define DMA_LOWPOWER_CFG_SBIU_LPDLY_Pos                        (40U)
#define DMA_LOWPOWER_CFG_SBIU_LPDLY_Msk                        (0xFFUL << DMA_LOWPOWER_CFG_SBIU_LPDLY_Pos)                    /*!< 0x0000FF00 00000000 */
#define DMA_LOWPOWER_CFG_SBIU_LPDLY                            DMA_LOWPOWER_CFG_SBIU_LPDLY_Msk                                /*!< Defines the load value to be programmed into the SBIU low power delay counter.  */
#define DMA_LOWPOWER_CFG_MXIF_LPDLY_Pos                        (48U)
#define DMA_LOWPOWER_CFG_MXIF_LPDLY_Msk                        (0xFFUL << DMA_LOWPOWER_CFG_MXIF_LPDLY_Pos)                    /*!< 0x00FF0000 00000000 */
#define DMA_LOWPOWER_CFG_MXIF_LPDLY                            DMA_LOWPOWER_CFG_MXIF_LPDLY_Msk                                /*!< Defines the load value to be programmed into the AXI Master Interface low power delay counter. */

/******************  Bit definition for CHx_BLOCK_TS register  ******************/
#define DMA_CHx_BLOCK_TS_Pos                        (0U)
#define DMA_CHx_BLOCK_TS_Msk                        (0x3FFFFFUL << DMA_CHx_BLOCK_TS_Pos)                    /*!< 0x00000000 003FFFFF */
#define DMA_CHx_BLOCK_TS                            DMA_CHx_BLOCK_TS_Msk                                    /*!< Block Transfer Size. */
#define DMA_CHx_CTL_SMS_Pos                         (0U)
#define DMA_CHx_CTL_SMS_Msk                         (0x01UL << DMA_CHx_CTL_SMS_Pos)                         /*!< 0x00000000 00000001 */
#define DMA_CHx_CTL_SMS                             DMA_CHx_CTL_SMS_Msk                                     /*!< Source Master Select. */
#define DMA_CHx_CTL_DMS_Pos                         (2U)
#define DMA_CHx_CTL_DMS_Msk                         (0x01UL << DMA_CHx_CTL_DMS_Pos)                         /*!< 0x00000000 00000004 */
#define DMA_CHx_CTL_DMS                             DMA_CHx_CTL_DMS_Msk                                     /*!< Destination  Master Select. */
#define DMA_CHx_CTL_SINC_Pos                        (4U)
#define DMA_CHx_CTL_SINC_Msk                        (0x01UL << DMA_CHx_CTL_SINC_Pos)                        /*!< 0x00000000 00000010 */
#define DMA_CHx_CTL_SINC                            DMA_CHx_CTL_SINC_Msk                                    /*!< Source Address Increment. */
#define DMA_CHx_CTL_DINC_Pos                        (6U)
#define DMA_CHx_CTL_DINC_Msk                        (0x01UL << DMA_CHx_CTL_DINC_Pos)                        /*!< 0x00000000 00000040 */
#define DMA_CHx_CTL_DINC                            DMA_CHx_CTL_DINC_Msk                                    /*!< Destination Address Increment. */
#define DMA_CHx_CTL_SRC_TR_WIDTH_Pos                (8U)
#define DMA_CHx_CTL_SRC_TR_WIDTH_Msk                (0x07UL << DMA_CHx_CTL_SRC_TR_WIDTH_Pos)                /*!< 0x00000000 00000700 */
#define DMA_CHx_CTL_SRC_TR_WIDTH                    DMA_CHx_CTL_SRC_TR_WIDTH_Msk                            /*!< Source Transfer Width. */
#define DMA_CHx_CTL_DST_TR_WIDTH_Pos                (11U)
#define DMA_CHx_CTL_DST_TR_WIDTH_Msk                (0x07UL << DMA_CHx_CTL_DST_TR_WIDTH_Pos)                /*!< 0x00000000 00003800 */
#define DMA_CHx_CTL_DST_TR_WIDTH                    DMA_CHx_CTL_DST_TR_WIDTH_Msk                            /*!< Destination Transfer Width. */
#define DMA_CHx_CTL_SRC_MSIZE_Pos                   (14U)
#define DMA_CHx_CTL_SRC_MSIZE_Msk                   (0x0FUL << DMA_CHx_CTL_SRC_MSIZE_Pos)                   /*!< 0x00000000 0003C000 */
#define DMA_CHx_CTL_SRC_MSIZE                       DMA_CHx_CTL_SRC_MSIZE_Msk                               /*!< Source Burst Transaction Length. */
#define DMA_CHx_CTL_DST_MSIZE_Pos                   (18U)
#define DMA_CHx_CTL_DST_MSIZE_Msk                   (0x0FUL << DMA_CHx_CTL_DST_MSIZE_Pos)                   /*!< 0x00000000 003C0000 */
#define DMA_CHx_CTL_DST_MSIZE                       DMA_CHx_CTL_DST_MSIZE_Msk                               /*!< Destination Burst Transaction Length. */
#define DMA_CHx_CTL_AR_CACHE_Pos                    (22U)
#define DMA_CHx_CTL_AR_CACHE_Msk                    (0x0FUL << DMA_CHx_CTL_AR_CACHE_Pos)                    /*!< 0x00000000 03C00000 */
#define DMA_CHx_CTL_AR_CACHE                        DMA_CHx_CTL_AR_CACHE_Msk                                /*!< AXI 'ar_cache' signal. */
#define DMA_CHx_CTL_AW_CACHE_Pos                    (26U)
#define DMA_CHx_CTL_AW_CACHE_Msk                    (0x0FUL << DMA_CHx_CTL_AW_CACHE_Pos)                    /*!< 0x00000000 3C000000 */
#define DMA_CHx_CTL_AW_CACHE                        DMA_CHx_CTL_AW_CACHE_Msk                                /*!< AXI 'aw_cache' signal. */
#define DMA_CHx_CTL_NonPosted_LastWrite_En_Pos      (30U)
#define DMA_CHx_CTL_NonPosted_LastWrite_En_Msk      (0x01UL << DMA_CHx_CTL_NonPosted_LastWrite_En_Pos)      /*!< 0x00000000 40000000 */
#define DMA_CHx_CTL_NonPosted_LastWrite_En          DMA_CHx_CTL_NonPosted_LastWrite_En_Msk                  /*!< Non Posted Last Write Enable. */
#define DMA_CHx_CTL_AR_PROT_Pos                     (32U)
#define DMA_CHx_CTL_AR_PROT_Msk                     (0x07UL << DMA_CHx_CTL_AR_PROT_Pos)                     /*!< 0x00000007 00000000 */
#define DMA_CHx_CTL_AR_PROT                         DMA_CHx_CTL_AR_PROT_Msk                                 /*!< AXI 'ar_prot' signal. */
#define DMA_CHx_CTL_AW_PROT_Pos                     (35U)
#define DMA_CHx_CTL_AW_PROT_Msk                     (0x07UL << DMA_CHx_CTL_AW_PROT_Pos)                     /*!< 0x00000038 00000000 */
#define DMA_CHx_CTL_AW_PROT                         DMA_CHx_CTL_AW_PROT_Msk                                 /*!< AXI 'aw_prot' signal. */
#define DMA_CHx_CTL_ARLEN_EN_Pos                    (38U)
#define DMA_CHx_CTL_ARLEN_EN_Msk                    (0x01UL << DMA_CHx_CTL_ARLEN_EN_Pos)                    /*!< 0x00000040 00000000 */
#define DMA_CHx_CTL_ARLEN_EN                        DMA_CHx_CTL_ARLEN_EN_Msk                                /*!< Source Burst Length Enable. */
#define DMA_CHx_CTL_ARLEN_Pos                       (39U)
#define DMA_CHx_CTL_ARLEN_Msk                       (0xFFUL << DMA_CHx_CTL_ARLEN_Pos)                       /*!< 0x00003FC0 00000000 */
#define DMA_CHx_CTL_ARLEN                           DMA_CHx_CTL_ARLEN_Msk                                   /*!< Source Burst Length. */
#define DMA_CHx_CTL_AWLEN_EN_Pos                    (47U)
#define DMA_CHx_CTL_AWLEN_EN_Msk                    (0x01UL << DMA_CHx_CTL_AWLEN_EN_Pos)                    /*!< 0x00004000 00000000 */
#define DMA_CHx_CTL_AWLEN_EN                        DMA_CHx_CTL_AWLEN_EN_Msk                                /*!< Destination Burst Length Enable. */
#define DMA_CHx_CTL_AWLEN_Pos                       (48U)
#define DMA_CHx_CTL_AWLEN_Msk                       (0xFFUL << DMA_CHx_CTL_AWLEN_Pos)                       /*!< 0x007F8000 00000000 */
#define DMA_CHx_CTL_AWLEN                           DMA_CHx_CTL_AWLEN_Msk                                   /*!< Destination Burst Length. */
#define DMA_CHx_CTL_SRC_STAT_EN_Pos                 (56U)
#define DMA_CHx_CTL_SRC_STAT_EN_Msk                 (0x01UL << DMA_CHx_CTL_SRC_STAT_EN_Pos)                 /*!< 0x00800000 00000000 */
#define DMA_CHx_CTL_SRC_STAT_EN                     DMA_CHx_CTL_SRC_STAT_EN_Msk                             /*!< Source Status Enable. */
#define DMA_CHx_CTL_DST_STAT_EN_Pos                 (57U)
#define DMA_CHx_CTL_DST_STAT_EN_Msk                 (0x01UL << DMA_CHx_CTL_DST_STAT_EN_Pos)                 /*!< 0x01000000 00000000 */
#define DMA_CHx_CTL_DST_STAT_EN                     DMA_CHx_CTL_DST_STAT_EN_Msk                             /*!< Destination Status Enable. */
#define DMA_CHx_CTL_IOC_BlkTfr_Pos                  (58U)
#define DMA_CHx_CTL_IOC_BlkTfr_Msk                  (0x01UL << DMA_CHx_CTL_IOC_BlkTfr_Pos)                  /*!< 0x02000000 00000000 */
#define DMA_CHx_CTL_IOC_BlkTfr                      DMA_CHx_CTL_IOC_BlkTfr_Msk                              /*!< Interrupt On completion of Block Transfer. */
#define DMA_CHx_CTL_SHADOWREG_OR_LLI_LAST_Pos       (62U)
#define DMA_CHx_CTL_SHADOWREG_OR_LLI_LAST_Msk       (0x01UL << DMA_CHx_CTL_SHADOWREG_OR_LLI_LAST_Pos)       /*!< 0x40000000 00000000 */
#define DMA_CHx_CTL_SHADOWREG_OR_LLI_LAST           DMA_CHx_CTL_SHADOWREG_OR_LLI_LAST_Msk                   /*!< Last Shadow Register/Linked List Item. */
#define DMA_CHx_CTL_SHADOWREG_OR_LLI_VALID_Pos      (63U)
#define DMA_CHx_CTL_SHADOWREG_OR_LLI_VALID_Msk      (0x01UL << DMA_CHx_CTL_SHADOWREG_OR_LLI_VALID_Pos)      /*!< 0x80000000 00000000 */
#define DMA_CHx_CTL_SHADOWREG_OR_LLI_VALID          DMA_CHx_CTL_SHADOWREG_OR_LLI_VALID_Msk                  /*!< Shadow Register content/Linked List Item valid. */

/******************  Bit definition for CHx_CFG register  ******************/
#define DMA_CHx_CFG_SRC_MULTBLK_TYPE_Pos            (0)
#define DMA_CHx_CFG_SRC_MULTBLK_TYPE_Msk            (0x03UL << DMA_CHx_CFG_SRC_MULTBLK_TYPE_Pos)            /*!< 0x00000000 00000003 */
#define DMA_CHx_CFG_SRC_MULTBLK_TYPE                DMA_CHx_CFG_SRC_MULTBLK_TYPE_Msk                        /*!< Source Multi Block Transfer Type. */
#define DMA_CHx_CFG_DST_MULTBLK_TYPE_Pos            (2)
#define DMA_CHx_CFG_DST_MULTBLK_TYPE_Msk            (0x03UL << DMA_CHx_CFG_DST_MULTBLK_TYPE_Pos)            /*!< 0x00000000 0000000C */
#define DMA_CHx_CFG_DST_MULTBLK_TYPE                DMA_CHx_CFG_DST_MULTBLK_TYPE_Msk                        /*!< Destination Multi Block Transfer Type. */
#define DMA_CHx_CFG_TT_FC_Pos                       (32)
#define DMA_CHx_CFG_TT_FC_Msk                       (0x07UL << DMA_CHx_CFG_TT_FC_Pos)                       /*!< 0x00000007 00000000 */
#define DMA_CHx_CFG_TT_FC                           DMA_CHx_CFG_TT_FC_Msk                                   /*!< Transfer Type and Flow Control. */
#define DMA_CHx_CFG_HS_SEL_SRC_Pos                  (35)
#define DMA_CHx_CFG_HS_SEL_SRC_Msk                  (0x01UL << DMA_CHx_CFG_HS_SEL_SRC_Pos)                  /*!< 0x00000008 00000000 */
#define DMA_CHx_CFG_HS_SEL_SRC                      DMA_CHx_CFG_HS_SEL_SRC_Msk                              /*!< Source Software or Hardware Handshaking Select. */
#define DMA_CHx_CFG_HS_SEL_DST_Pos                  (36)
#define DMA_CHx_CFG_HS_SEL_DST_Msk                  (0x01UL << DMA_CHx_CFG_HS_SEL_DST_Pos)                  /*!< 0x00000010 00000000 */
#define DMA_CHx_CFG_HS_SEL_DST                      DMA_CHx_CFG_HS_SEL_DST_Msk                              /*!< Destination Software or Hardware Handshaking Select. */
#define DMA_CHx_CFG_SRC_HWHS_POL_Pos                (37)
#define DMA_CHx_CFG_SRC_HWHS_POL_Msk                (0x01UL << DMA_CHx_CFG_SRC_HWHS_POL_Pos)                /*!< 0x00000020 00000000 */
#define DMA_CHx_CFG_SRC_HWHS_POL                    DMA_CHx_CFG_SRC_HWHS_POL_Msk                            /*!< Source Hardware Handshaking Interface Polarity. */
#define DMA_CHx_CFG_DST_HWHS_POL_Pos                (38)
#define DMA_CHx_CFG_DST_HWHS_POL_Msk                (0x01UL << DMA_CHx_CFG_DST_HWHS_POL_Pos)                /*!< 0x00000040 00000000 */
#define DMA_CHx_CFG_DST_HWHS_POL                    DMA_CHx_CFG_DST_HWHS_POL_Msk                            /*!< Destination Hardware Handshaking Interface Polarity. */
#define DMA_CHx_CFG_CH_PRIOR_Pos                    (49)
#define DMA_CHx_CFG_CH_PRIOR_Msk                    (0x07UL << DMA_CHx_CFG_CH_PRIOR_Pos)                    /*!< 0x000E0000 00000000 */
#define DMA_CHx_CFG_CH_PRIOR                        DMA_CHx_CFG_CH_PRIOR_Msk                                /*!< Channel Priority. */
#define DMA_CHx_CFG_LOCK_CH_Pos                     (52)
#define DMA_CHx_CFG_LOCK_CH_Msk                     (0x01UL << DMA_CHx_CFG_LOCK_CH_Pos)                     /*!< 0x00100000 00000000 */
#define DMA_CHx_CFG_LOCK_CH                         DMA_CHx_CFG_LOCK_CH_Msk                                 /*!< Channel Lock bit. */
#define DMA_CHx_CFG_LOCK_CH_L_Pos                   (53)
#define DMA_CHx_CFG_LOCK_CH_L_Msk                   (0x03UL << DMA_CHx_CFG_LOCK_CH_L_Pos)                   /*!< 0x00600000 00000000 */
#define DMA_CHx_CFG_LOCK_CH_L                       DMA_CHx_CFG_LOCK_CH_L_Msk                               /*!< Channel Lock Level. */
#define DMA_CHx_CFG_SRC_OSR_LMT_Pos                 (55)
#define DMA_CHx_CFG_SRC_OSR_LMT_Msk                 (0x0FUL << DMA_CHx_CFG_SRC_OSR_LMT_Pos)                 /*!< 0x07800000 00000000 */
#define DMA_CHx_CFG_SRC_OSR_LMT                     DMA_CHx_CFG_SRC_OSR_LMT_Msk                             /*!< Source Outstanding Request Limit. */
#define DMA_CHx_CFG_DST_OSR_LMT_Pos                 (59)
#define DMA_CHx_CFG_DST_OSR_LMT_Msk                 (0x0FUL << DMA_CHx_CFG_DST_OSR_LMT_Pos)                 /*!< 0x78000000 00000000 */
#define DMA_CHx_CFG_DST_OSR_LMT                     DMA_CHx_CFG_DST_OSR_LMT_Msk                             /*!< Destination Outstanding Request Limit. */

/******************  Bit definition for CHx_CFG2 register  ******************/
#define DMA_CHx_CFG2_SRC_MULTBLK_TYPE_Pos           (0)
#define DMA_CHx_CFG2_SRC_MULTBLK_TYPE_Msk           (0x03UL << DMA_CHx_CFG2_SRC_MULTBLK_TYPE_Pos)           /*!< 0x00000000 00000003 */
#define DMA_CHx_CFG2_SRC_MULTBLK_TYPE               DMA_CHx_CFG2_SRC_MULTBLK_TYPE_Msk                       /*!< Source Multi Block Transfer Type. */
#define DMA_CHx_CFG2_DST_MULTBLK_TYPE_Pos           (2)
#define DMA_CHx_CFG2_DST_MULTBLK_TYPE_Msk           (0x03UL << DMA_CHx_CFG2_DST_MULTBLK_TYPE_Pos)           /*!< 0x00000000 0000000C */
#define DMA_CHx_CFG2_DST_MULTBLK_TYPE               DMA_CHx_CFG2_DST_MULTBLK_TYPE_Msk                       /*!< Destination Multi Block Transfer Type. */

#define DMA_CHx_CFG2_SRC_PER_Pos                    (4)
#define DMA_CHx_CFG2_DST_PER_Pos                    (11)

#define DMA_CHx_CFG2_TT_FC_Pos                      (32)
#define DMA_CHx_CFG2_TT_FC_Msk                      (0x07UL << DMA_CHx_CFG2_TT_FC_Pos)                      /*!< 0x00000007 00000000 */
#define DMA_CHx_CFG2_TT_FC                          DMA_CHx_CFG2_TT_FC_Msk                                  /*!< Destination Multi Block Transfer Type. */
#define DMA_CHx_CFG2_HS_SEL_SRC_Pos                 (35)
#define DMA_CHx_CFG2_HS_SEL_SRC_Msk                 (0x01UL << DMA_CHx_CFG2_HS_SEL_SRC_Pos)                 /*!< 0x00000008 00000000 */
#define DMA_CHx_CFG2_HS_SEL_SRC                     DMA_CHx_CFG2_HS_SEL_SRC_Msk                             /*!< Source Software or Hardware Handshaking Select. */
#define DMA_CHx_CFG2_HS_SEL_DST_Pos                 (36)
#define DMA_CHx_CFG2_HS_SEL_DST_Msk                 (0x01UL << DMA_CHx_CFG2_HS_SEL_DST_Pos)                 /*!< 0x00000010 00000000 */
#define DMA_CHx_CFG2_HS_SEL_DST                     DMA_CHx_CFG2_HS_SEL_DST_Msk                             /*!< Destination Software or Hardware Handshaking Select. */
#define DMA_CHx_CFG2_SRC_HWHS_POL_Pos               (37)
#define DMA_CHx_CFG2_SRC_HWHS_POL_Msk               (0x01UL << DMA_CHx_CFG2_SRC_HWHS_POL_Pos)               /*!< 0x00000020 00000000 */
#define DMA_CHx_CFG2_SRC_HWHS_POL                   DMA_CHx_CFG2_SRC_HWHS_POL_Msk                           /*!< Source Hardware Handshaking Interface Polarity. */
#define DMA_CHx_CFG2_DST_HWHS_POL_Pos               (38)
#define DMA_CHx_CFG2_DST_HWHS_POL_Msk               (0x01UL << DMA_CHx_CFG2_DST_HWHS_POL_Pos)               /*!< 0x00000040 00000000 */
#define DMA_CHx_CFG2_DST_HWHS_POL                   DMA_CHx_CFG2_DST_HWHS_POL_Msk                           /*!< Destination Hardware Handshaking Interface Polarity. */
#define DMA_CHx_CFG2_CH_PRIOR_Pos                   (47)
#define DMA_CHx_CFG2_CH_PRIOR_Msk                   (0x1FUL << DMA_CHx_CFG2_CH_PRIOR_Pos)                   /*!< 0x000F8000 00000000 */
#define DMA_CHx_CFG2_CH_PRIOR                       DMA_CHx_CFG2_CH_PRIOR_Msk                               /*!< Channel Priority. */
#define DMA_CHx_CFG2_LOCK_CH_Pos                    (52)
#define DMA_CHx_CFG2_LOCK_CH_Msk                    (0x01UL << DMA_CHx_CFG2_LOCK_CH_Pos)                    /*!< 0x00100000 00000000 */
#define DMA_CHx_CFG2_LOCK_CH                        DMA_CHx_CFG2_LOCK_CH_Msk                                /*!< Channel Lock bit. */
#define DMA_CHx_CFG2_LOCK_CH_L_Pos                  (53)
#define DMA_CHx_CFG2_LOCK_CH_L_Msk                  (0x03UL << DMA_CHx_CFG2_LOCK_CH_L_Pos)                  /*!< 0x00600000 00000000 */
#define DMA_CHx_CFG2_LOCK_CH_L                      DMA_CHx_CFG2_LOCK_CH_L_Msk                              /*!< Channel Lock Level. */
#define DMA_CHx_CFG2_SRC_OSR_LMT_Pos                (55)
#define DMA_CHx_CFG2_SRC_OSR_LMT_Msk                (0x0FUL << DMA_CHx_CFG2_SRC_OSR_LMT_Pos)                /*!< 0x07800000 00000000 */
#define DMA_CHx_CFG2_SRC_OSR_LMT                    DMA_CHx_CFG2_SRC_OSR_LMT_Msk                            /*!< Source Outstanding Request Limit. */
#define DMA_CHx_CFG2_DST_OSR_LMT_Pos                (59)
#define DMA_CHx_CFG2_DST_OSR_LMT_Msk                (0x0FUL << DMA_CHx_CFG2_DST_OSR_LMT_Pos)                /*!< 0x78000000 00000000 */
#define DMA_CHx_CFG2_DST_OSR_LMT                    DMA_CHx_CFG2_DST_OSR_LMT_Msk                            /*!< Destination Outstanding Request Limit. */

/******************  Bit definition for CHx_LLP register  ******************/
#define DMA_CHx_LLP_LMS_Pos                         (0)
#define DMA_CHx_LLP_LMS_Msk                         (0x01UL << DMA_CHx_LLP_LMS_Pos)                         /*!< 0x00000000 00000001 */
#define DMA_CHx_LLP_LMS                             DMA_CHx_LLP_LMS_Msk                                     /*!< LLI master Select. */
#define DMA_CHx_LLP_LOC_Pos                         (6)
#define DMA_CHx_LLP_LOC_Msk                         (0x01FFFFFFFFFFFFFFUL << DMA_CHx_LLP_LOC_Pos)           /*!< 0xFFFFFFFF FFFFFF80 */
#define DMA_CHx_LLP_LOC                             DMA_CHx_LLP_LOC_Msk                                     /*!< Starting Address Memory of LLI block. */

/******************  Bit definition for CHx_STATUSREG register  ******************/
#define DMA_CHx_STATUSREG_CMPLTD_BLK_TFR_SIZE_Pos   (0)
#define DMA_CHx_STATUSREG_CMPLTD_BLK_TFR_SIZE_Msk   (0x003FFFFFUL << DMA_CHx_STATUSREG_CMPLTD_BLK_TFR_SIZE_Pos)   /*!< 0x00000000 003FFFFF */
#define DMA_CHx_STATUSREG_CMPLTD_BLK_TFR_SIZE       DMA_CHx_STATUSREG_CMPLTD_BLK_TFR_SIZE_Msk                     /*!< Completed Block Transfer Size. */
#define DMA_CHx_STATUSREG_DATA_LEFT_IN_FIFO_Pos     (32)
#define DMA_CHx_STATUSREG_DATA_LEFT_IN_FIFO_Msk     (0x7FFFUL << DMA_CHx_STATUSREG_DATA_LEFT_IN_FIFO_Pos)         /*!< 0x00007FFF 00000000 */
#define DMA_CHx_STATUSREG_DATA_LEFT_IN_FIFO         DMA_CHx_STATUSREG_DATA_LEFT_IN_FIFO_Msk                       /*!< Data Left in FIFO. */

/******************  Bit definition for CHx_SWHSSRCREG register  ******************/
#define DMA_CHx_SWHSSRCREG_SWHS_REQ_SRC_Pos         (0)
#define DMA_CHx_SWHSSRCREG_SWHS_REQ_SRC_Msk         (0x01UL << DMA_CHx_SWHSSRCREG_SWHS_REQ_SRC_Pos)               /*!< 0x00000000 00000001 */
#define DMA_CHx_SWHSSRCREG_SWHS_REQ_SRC             DMA_CHx_SWHSSRCREG_SWHS_REQ_SRC_Msk                           /*!< Software Handshake Request for Channel Source. */
#define DMA_CHx_SWHSSRCREG_SWHS_REQ_SRC_WE_Pos      (1)
#define DMA_CHx_SWHSSRCREG_SWHS_REQ_SRC_WE_Msk      (0x01UL << DMA_CHx_SWHSSRCREG_SWHS_REQ_SRC_WE_Pos)            /*!< 0x00000000 00000002 */
#define DMA_CHx_SWHSSRCREG_SWHS_REQ_SRC_WE          DMA_CHx_SWHSSRCREG_SWHS_REQ_SRC_WE_Msk                        /*!< Write Enable bit for Software Handshake Request for Channel Source. */
#define DMA_CHx_SWHSSRCREG_SWHS_SGLREQ_SRC_Pos      (2)
#define DMA_CHx_SWHSSRCREG_SWHS_SGLREQ_SRC_Msk      (0x01UL << DMA_CHx_SWHSSRCREG_SWHS_SGLREQ_SRC_Pos)            /*!< 0x00000000 00000004 */
#define DMA_CHx_SWHSSRCREG_SWHS_SGLREQ_SRC          DMA_CHx_SWHSSRCREG_SWHS_SGLREQ_SRC_Msk                        /*!< Software Handshake Single Request for Channel Source. */
#define DMA_CHx_SWHSSRCREG_SWHS_SGLREQ_SRC_WE_Pos   (3)
#define DMA_CHx_SWHSSRCREG_SWHS_SGLREQ_SRC_WE_Msk   (0x01UL << DMA_CHx_SWHSSRCREG_SWHS_SGLREQ_SRC_WE_Pos)         /*!< 0x00000000 00000008 */
#define DMA_CHx_SWHSSRCREG_SWHS_SGLREQ_SRC_WE       DMA_CHx_SWHSSRCREG_SWHS_SGLREQ_SRC_WE_Msk                     /*!< Write Enable bit for Software Handshake Single Request for Channel Source. */
#define DMA_CHx_SWHSSRCREG_SWHS_LST_SRC_Pos         (4)
#define DMA_CHx_SWHSSRCREG_SWHS_LST_SRC_Msk         (0x01UL << DMA_CHx_SWHSSRCREG_SWHS_LST_SRC_Pos)               /*!< 0x00000000 00000010 */
#define DMA_CHx_SWHSSRCREG_SWHS_LST_SRC             DMA_CHx_SWHSSRCREG_SWHS_LST_SRC_Msk                           /*!< Software Handshake Last Request for Channel Source. */
#define DMA_CHx_SWHSSRCREG_SWHS_LST_SRC_WE_Pos      (5)
#define DMA_CHx_SWHSSRCREG_SWHS_LST_SRC_WE_Msk      (0x01UL << DMA_CHx_SWHSSRCREG_SWHS_LST_SRC_WE_Pos)            /*!< 0x00000000 00000020 */
#define DMA_CHx_SWHSSRCREG_SWHS_LST_SRC_WE          DMA_CHx_SWHSSRCREG_SWHS_LST_SRC_WE_Msk                        /*!< Write Enable bit for Software Handshake Last Request for Channel Source. */

/******************  Bit definition for CHx_SWHSDSTREG register  ******************/
#define DMA_CHx_SWHSDSTREG_SWHS_REQ_DST_Pos         (0)
#define DMA_CHx_SWHSDSTREG_SWHS_REQ_DST_Msk         (0x01UL << DMA_CHx_SWHSDSTREG_SWHS_REQ_DST_Pos)               /*!< 0x00000000 00000001 */
#define DMA_CHx_SWHSDSTREG_SWHS_REQ_DST             DMA_CHx_SWHSDSTREG_SWHS_REQ_DST_Msk                           /*!< Software Handshake Request for Channel Destination. */
#define DMA_CHx_SWHSDSTREG_SWHS_REQ_DST_WE_Pos      (1)
#define DMA_CHx_SWHSDSTREG_SWHS_REQ_DST_WE_Msk      (0x01UL << DMA_CHx_SWHSDSTREG_SWHS_REQ_DST_WE_Pos)            /*!< 0x00000000 00000002 */
#define DMA_CHx_SWHSDSTREG_SWHS_REQ_DST_WE          DMA_CHx_SWHSDSTREG_SWHS_REQ_DST_WE_Msk                        /*!< Write Enable bit for Software Handshake Request for Channel Destination. */
#define DMA_CHx_SWHSDSTREG_SWHS_SGLREQ_DST_Pos      (2)
#define DMA_CHx_SWHSDSTREG_SWHS_SGLREQ_DST_Msk      (0x01UL << DMA_CHx_SWHSDSTREG_SWHS_SGLREQ_DST_Pos)            /*!< 0x00000000 00000004 */
#define DMA_CHx_SWHSDSTREG_SWHS_SGLREQ_DST          DMA_CHx_SWHSDSTREG_SWHS_SGLREQ_DST_Msk                        /*!< Software Handshake Single Request for Channel Destination. */
#define DMA_CHx_SWHSDSTREG_SWHS_SGLREQ_DST_WE_Pos   (3)
#define DMA_CHx_SWHSDSTREG_SWHS_SGLREQ_DST_WE_Msk   (0x01UL << DMA_CHx_SWHSDSTREG_SWHS_SGLREQ_DST_WE_Pos)         /*!< 0x00000000 00000008 */
#define DMA_CHx_SWHSDSTREG_SWHS_SGLREQ_DST_WE       DMA_CHx_SWHSDSTREG_SWHS_SGLREQ_DST_WE_Msk                     /*!< Write Enable bit for Software Handshake Single Request for Channel Destination. */
#define DMA_CHx_SWHSDSTREG_SWHS_LST_DST_Pos         (4)
#define DMA_CHx_SWHSDSTREG_SWHS_LST_DST_Msk         (0x01UL << DMA_CHx_SWHSDSTREG_SWHS_LST_DST_Pos)               /*!< 0x00000000 00000010 */
#define DMA_CHx_SWHSDSTREG_SWHS_LST_DST             DMA_CHx_SWHSDSTREG_SWHS_LST_DST_Msk                           /*!< Software Handshake Last Request for Channel Destination. */
#define DMA_CHx_SWHSDSTREG_SWHS_LST_DST_WE_Pos      (5)
#define DMA_CHx_SWHSDSTREG_SWHS_LST_DST_WE_Msk      (0x01UL << DMA_CHx_SWHSDSTREG_SWHS_LST_DST_WE_Pos)            /*!< 0x00000000 00000020 */
#define DMA_CHx_SWHSDSTREG_SWHS_LST_DST_WE          DMA_CHx_SWHSDSTREG_SWHS_LST_DST_WE_Msk                        /*!< Write Enable bit for Software Handshake Last Request for Channel Destination. */

/******************  Bit definition for CHx_BLK_TFR_RESUMEREQREG register  ******************/
#define DMA_CHx_BLK_TFR_RESUMEREQREG_BLK_TFR_RESUMEREQ_Pos         (0)
#define DMA_CHx_BLK_TFR_RESUMEREQREG_BLK_TFR_RESUMEREQ_Msk         (0x01UL << DMA_CHx_BLK_TFR_RESUMEREQREG_BLK_TFR_RESUMEREQ_Pos)               /*!< 0x00000000 00000001 */
#define DMA_CHx_BLK_TFR_RESUMEREQREG_BLK_TFR_RESUMEREQ             DMA_CHx_BLK_TFR_RESUMEREQREG_BLK_TFR_RESUMEREQ_Msk                           /*!< Block Transfer Resume Request during Linked-List or Shadow-Register-based multi-block transfer. */
/******************  Bit definition for CHx_AXI_QOSREG register  ******************/
#define DMA_CHx_AXI_QOSREG_AXI_AWQOS_Pos            (0)
#define DMA_CHx_AXI_QOSREG_AXI_AWQOS_Msk            (0x0FUL << DMA_CHx_AXI_QOSREG_AXI_AWQOS_Pos)                 /*!< 0x00000000 0000000F */
#define DMA_CHx_AXI_QOSREG_AXI_AWQOS                DMA_CHx_AXI_QOSREG_AXI_AWQOS_Msk                             /*!< AXI AWQOS. */
#define DMA_CHx_AXI_QOSREG_AXI_ARQOS_Pos            (4)
#define DMA_CHx_AXI_QOSREG_AXI_ARQOS_Msk            (0x0FUL << DMA_CHx_AXI_QOSREG_AXI_ARQOS_Pos)                 /*!< 0x00000000 000000F0 */
#define DMA_CHx_AXI_QOSREG_AXI_ARQOS                DMA_CHx_AXI_QOSREG_AXI_ARQOS_Msk                             /*!< AXI AWQOS. */
/******************  Bit definition for CHx_SSTAT register  ******************/
#define DMA_CHx_SSTAT_SSTAT_Pos                     (0)
#define DMA_CHx_SSTAT_SSTAT_Msk                     (0xFFFFFFFFUL << DMA_CHx_SSTAT_SSTAT_Pos)                    /*!< 0x00000000 FFFFFFFF */
#define DMA_CHx_SSTAT_SSTAT                         DMA_CHx_SSTAT_SSTAT_Msk                                      /*!< Source Status. */
/******************  Bit definition for CHx_DSTAT register  ******************/
#define DMA_CHx_DSTAT_DSTAT_Pos                     (0)
#define DMA_CHx_DSTAT_DSTAT_Msk                     (0xFFFFFFFFUL << DMA_CHx_DSTAT_DSTAT_Pos)                    /*!< 0x00000000 FFFFFFFF */
#define DMA_CHx_DSTAT_DSTAT                         DMA_CHx_DSTAT_DSTAT_Msk                                      /*!< Destination Status. */

/******************  Bit definition for CHx_INTSTATUS_ENABLEREG register  ******************/
#define DMA_CHx_INTSTATUS_EN_BLOCK_TFR_DONE_IntStat_Pos       (0)
#define DMA_CHx_INTSTATUS_EN_BLOCK_TFR_DONE_IntStat_Msk       (0x01UL << DMA_CHx_INTSTATUS_EN_BLOCK_TFR_DONE_IntStat_Pos)     /*!< 0x00000000 00000001 */
#define DMA_CHx_INTSTATUS_EN_BLOCK_TFR_DONE_IntStat           DMA_CHx_INTSTATUS_EN_BLOCK_TFR_DONE_IntStat_Msk                 /*!< Block Transfer Done Interrupt Status Enable. */
#define DMA_CHx_INTSTATUS_EN_DMA_TFR_DONE_IntStat_Pos         (1)
#define DMA_CHx_INTSTATUS_EN_DMA_TFR_DONE_IntStat_Msk         (0x01UL << DMA_CHx_INTSTATUS_EN_DMA_TFR_DONE_IntStat_Pos)       /*!< 0x00000000 00000002 */
#define DMA_CHx_INTSTATUS_EN_DMA_TFR_DONE_IntStat             DMA_CHx_INTSTATUS_EN_DMA_TFR_DONE_IntStat_Msk                   /*!< DMA Transfer Done Interrupt Status Enable. */
#define DMA_CHx_INTSTATUS_EN_SRC_TRANSCOMP_IntStat_Pos        (3)
#define DMA_CHx_INTSTATUS_EN_SRC_TRANSCOMP_IntStat_Msk        (0x01UL << DMA_CHx_INTSTATUS_EN_SRC_TRANSCOMP_IntStat_Pos)      /*!< 0x00000000 00000008 */
#define DMA_CHx_INTSTATUS_EN_SRC_TRANSCOMP_IntStat            DMA_CHx_INTSTATUS_EN_SRC_TRANSCOMP_IntStat_Msk                  /*!< Source Transaction Completed Status Enable. */
#define DMA_CHx_INTSTATUS_EN_DST_TRANSCOMP_IntStat_Pos        (4)
#define DMA_CHx_INTSTATUS_EN_DST_TRANSCOMP_IntStat_Msk        (0x01UL << DMA_CHx_INTSTATUS_EN_DST_TRANSCOMP_IntStat_Pos)      /*!< 0x00000000 00000010 */
#define DMA_CHx_INTSTATUS_EN_DST_TRANSCOMP_IntStat            DMA_CHx_INTSTATUS_EN_DST_TRANSCOMP_IntStat_Msk                  /*!< Destination Transaction Completed Status Enable. */
#define DMA_CHx_INTSTATUS_EN_SRC_DEC_ERR_IntStat_Pos          (5)
#define DMA_CHx_INTSTATUS_EN_SRC_DEC_ERR_IntStat_Msk          (0x01UL << DMA_CHx_INTSTATUS_EN_SRC_DEC_ERR_IntStat_Pos)        /*!< 0x00000000 00000020 */
#define DMA_CHx_INTSTATUS_EN_SRC_DEC_ERR_IntStat              DMA_CHx_INTSTATUS_EN_SRC_DEC_ERR_IntStat_Msk                    /*!< Source Decode Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_DST_DEC_ERR_IntStat_Pos          (6)
#define DMA_CHx_INTSTATUS_EN_DST_DEC_ERR_IntStat_Msk          (0x01UL << DMA_CHx_INTSTATUS_EN_DST_DEC_ERR_IntStat_Pos)        /*!< 0x00000000 00000040 */
#define DMA_CHx_INTSTATUS_EN_DST_DEC_ERR_IntStat              DMA_CHx_INTSTATUS_EN_DST_DEC_ERR_IntStat_Msk                    /*!< Destination Decode Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_SRC_SLV_ERR_IntStat_Pos          (7)
#define DMA_CHx_INTSTATUS_EN_SRC_SLV_ERR_IntStat_Msk          (0x01UL << DMA_CHx_INTSTATUS_EN_SRC_SLV_ERR_IntStat_Pos)        /*!< 0x00000000 00000080 */
#define DMA_CHx_INTSTATUS_EN_SRC_SLV_ERR_IntStat              DMA_CHx_INTSTATUS_EN_SRC_SLV_ERR_IntStat_Msk                    /*!< Source Slave Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_DST_SLV_ERR_IntStat_Pos          (8)
#define DMA_CHx_INTSTATUS_EN_DST_SLV_ERR_IntStat_Msk          (0x01UL << DMA_CHx_INTSTATUS_EN_DST_SLV_ERR_IntStat_Pos)        /*!< 0x00000000 00000100 */
#define DMA_CHx_INTSTATUS_EN_DST_SLV_ERR_IntStat              DMA_CHx_INTSTATUS_EN_DST_SLV_ERR_IntStat_Msk                    /*!< Destination Slave Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_LLI_RD_DEC_ERR_IntStat_Pos       (9)
#define DMA_CHx_INTSTATUS_EN_LLI_RD_DEC_ERR_IntStat_Msk       (0x01UL << DMA_CHx_INTSTATUS_EN_LLI_RD_DEC_ERR_IntStat_Pos)     /*!< 0x00000000 00000200 */
#define DMA_CHx_INTSTATUS_EN_LLI_RD_DEC_ERR_IntStat           DMA_CHx_INTSTATUS_EN_LLI_RD_DEC_ERR_IntStat_Msk                 /*!< LLI Read Decode Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_LLI_WR_DEC_ERR_IntStat_Pos       (10)
#define DMA_CHx_INTSTATUS_EN_LLI_WR_DEC_ERR_IntStat_Msk       (0x01UL << DMA_CHx_INTSTATUS_EN_LLI_WR_DEC_ERR_IntStat_Pos)     /*!< 0x00000000 00000400 */
#define DMA_CHx_INTSTATUS_EN_LLI_WR_DEC_ERR_IntStat           DMA_CHx_INTSTATUS_EN_LLI_WR_DEC_ERR_IntStat_Msk                 /*!< LLI WRITE Decode Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_LLI_RD_SLV_ERR_IntStat_Pos       (11)
#define DMA_CHx_INTSTATUS_EN_LLI_RD_SLV_ERR_IntStat_Msk       (0x01UL << DMA_CHx_INTSTATUS_EN_LLI_RD_SLV_ERR_IntStat_Pos)     /*!< 0x00000000 00000800 */
#define DMA_CHx_INTSTATUS_EN_LLI_RD_SLV_ERR_IntStat           DMA_CHx_INTSTATUS_EN_LLI_RD_SLV_ERR_IntStat_Msk                 /*!< LLI Read Slave Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_LLI_WR_SLV_ERR_IntStat_Pos       (12)
#define DMA_CHx_INTSTATUS_EN_LLI_WR_SLV_ERR_IntStat_Msk       (0x01UL << DMA_CHx_INTSTATUS_EN_LLI_WR_SLV_ERR_IntStat_Pos)     /*!< 0x00000000 00001000 */
#define DMA_CHx_INTSTATUS_EN_LLI_WR_SLV_ERR_IntStat           DMA_CHx_INTSTATUS_EN_LLI_WR_SLV_ERR_IntStat_Msk                 /*!< LLI WRITE Slave Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_SHADOWREG_OR_LLI_INVALID_ERR_IntStat_Pos  (13)
#define DMA_CHx_INTSTATUS_EN_SHADOWREG_OR_LLI_INVALID_ERR_IntStat_Msk  (0x01UL << DMA_CHx_INTSTATUS_EN_SHADOWREG_OR_LLI_INVALID_ERR_IntStat_Pos)  /*!< 0x00000000 00002000 */
#define DMA_CHx_INTSTATUS_EN_SHADOWREG_OR_LLI_INVALID_ERR_IntStat      DMA_CHx_INTSTATUS_EN_SHADOWREG_OR_LLI_INVALID_ERR_IntStat_Msk              /*!< Shadow register or LLI Invalid Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_SLVIF_MULTIBLKTYPE_ERR_IntStat_Pos        (14)
#define DMA_CHx_INTSTATUS_EN_SLVIF_MULTIBLKTYPE_ERR_IntStat_Msk        (0x01UL << DMA_CHx_INTSTATUS_EN_SLVIF_MULTIBLKTYPE_ERR_IntStat_Pos)        /*!< 0x00000000 00004000 */
#define DMA_CHx_INTSTATUS_EN_SLVIF_MULTIBLKTYPE_ERR_IntStat            DMA_CHx_INTSTATUS_EN_SLVIF_MULTIBLKTYPE_ERR_IntStat_Msk                    /*!< Slave Interface Multi Block type Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_SLVIF_DEC_ERR_IntStat_Pos        (16)
#define DMA_CHx_INTSTATUS_EN_SLVIF_DEC_ERR_IntStat_Msk        (0x01UL << DMA_CHx_INTSTATUS_EN_SLVIF_DEC_ERR_IntStat_Pos)        /*!< 0x00000000 00010000 */
#define DMA_CHx_INTSTATUS_EN_SLVIF_DEC_ERR_IntStat            DMA_CHx_INTSTATUS_EN_SLVIF_DEC_ERR_IntStat_Msk                    /*!< Slave Interface Decode Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_SLVIF_WR2RO_ERR_IntStat_Pos      (17)
#define DMA_CHx_INTSTATUS_EN_SLVIF_WR2RO_ERR_IntStat_Msk      (0x01UL << DMA_CHx_INTSTATUS_EN_SLVIF_WR2RO_ERR_IntStat_Pos)      /*!< 0x00000000 00020000 */
#define DMA_CHx_INTSTATUS_EN_SLVIF_WR2RO_ERR_IntStat          DMA_CHx_INTSTATUS_EN_SLVIF_WR2RO_ERR_IntStat_Msk                  /*!< Slave Interface Write to Read Only Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_SLVIF_RD2RWO_ERR_IntStat_Pos     (18)
#define DMA_CHx_INTSTATUS_EN_SLVIF_RD2RWO_ERR_IntStat_Msk     (0x01UL << DMA_CHx_INTSTATUS_EN_SLVIF_RD2RWO_ERR_IntStat_Pos)     /*!< 0x00000000 00040000 */
#define DMA_CHx_INTSTATUS_EN_SLVIF_RD2RWO_ERR_IntStat         DMA_CHx_INTSTATUS_EN_SLVIF_RD2RWO_ERR_IntStat_Msk                 /*!< Slave Interface Read to write Only Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_SLVIF_WRONCHEN_ERR_IntStat_Pos   (19)
#define DMA_CHx_INTSTATUS_EN_SLVIF_WRONCHEN_ERR_IntStat_Msk   (0x01UL << DMA_CHx_INTSTATUS_EN_SLVIF_WRONCHEN_ERR_IntStat_Pos)   /*!< 0x00000000 00080000 */
#define DMA_CHx_INTSTATUS_EN_SLVIF_WRONCHEN_ERR_IntStat       DMA_CHx_INTSTATUS_EN_SLVIF_WRONCHEN_ERR_IntStat_Msk               /*!< Slave Interface Write On Channel Enabled Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat_Pos   (20)
#define DMA_CHx_INTSTATUS_EN_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat_Msk   (0x01UL << DMA_CHx_INTSTATUS_EN_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat_Pos)   /*!< 0x00000000 00100000 */
#define DMA_CHx_INTSTATUS_EN_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat       DMA_CHx_INTSTATUS_EN_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat_Msk               /*!< Shadow Register Write On Valid Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_SLVIF_WRONHOLD_ERR_IntStat_Pos   (21)
#define DMA_CHx_INTSTATUS_EN_SLVIF_WRONHOLD_ERR_IntStat_Msk   (0x01UL << DMA_CHx_INTSTATUS_EN_SLVIF_WRONHOLD_ERR_IntStat_Pos)   /*!< 0x00000000 00200000 */
#define DMA_CHx_INTSTATUS_EN_SLVIF_WRONHOLD_ERR_IntStat       DMA_CHx_INTSTATUS_EN_SLVIF_WRONHOLD_ERR_IntStat_Msk               /*!< Slave Interface Write On Hold Error Status Enable. */
#define DMA_CHx_INTSTATUS_EN_CH_LOCK_CLEARED_IntStat_Pos      (27)
#define DMA_CHx_INTSTATUS_EN_CH_LOCK_CLEARED_IntStat_Msk      (0x01UL << DMA_CHx_INTSTATUS_EN_CH_LOCK_CLEARED_IntStat_Pos)      /*!< 0x00000000 08000000 */
#define DMA_CHx_INTSTATUS_EN_CH_LOCK_CLEARED_IntStat          DMA_CHx_INTSTATUS_EN_CH_LOCK_CLEARED_IntStat_Msk                  /*!< Channel Lock Cleared Status Enable. */
#define DMA_CHx_INTSTATUS_EN_CH_SRC_SUSPENDED_IntStat_Pos     (28)
#define DMA_CHx_INTSTATUS_EN_CH_SRC_SUSPENDED_IntStat_Msk     (0x01UL << DMA_CHx_INTSTATUS_EN_CH_SRC_SUSPENDED_IntStat_Pos)     /*!< 0x00000000 10000000 */
#define DMA_CHx_INTSTATUS_EN_CH_SRC_SUSPENDED_IntStat         DMA_CHx_INTSTATUS_EN_CH_SRC_SUSPENDED_IntStat_Msk                 /*!< Channel Source Suspended Status Enable. */
#define DMA_CHx_INTSTATUS_EN_CH_SUSPENDED_IntStat_Pos         (29)
#define DMA_CHx_INTSTATUS_EN_CH_SUSPENDED_IntStat_Msk         (0x01UL << DMA_CHx_INTSTATUS_EN_CH_SUSPENDED_IntStat_Pos)         /*!< 0x00000000 20000000 */
#define DMA_CHx_INTSTATUS_EN_CH_SUSPENDED_IntStat             DMA_CHx_INTSTATUS_EN_CH_SUSPENDED_IntStat_Msk                     /*!< Channel Suspended Status Enable. */
#define DMA_CHx_INTSTATUS_EN_CH_DISABLED_IntStat_Pos          (30)
#define DMA_CHx_INTSTATUS_EN_CH_DISABLED_IntStat_Msk          (0x01UL << DMA_CHx_INTSTATUS_EN_CH_DISABLED_IntStat_Pos)          /*!< 0x00000000 40000000 */
#define DMA_CHx_INTSTATUS_EN_CH_DISABLED_IntStat              DMA_CHx_INTSTATUS_EN_CH_DISABLED_IntStat_Msk                      /*!< Channel Disabled Status Enable. */
#define DMA_CHx_INTSTATUS_EN_CH_ABORTED_IntStat_Pos           (31)
#define DMA_CHx_INTSTATUS_EN_CH_ABORTED_IntStat_Msk           (0x01UL << DMA_CHx_INTSTATUS_EN_CH_ABORTED_IntStat_Pos)           /*!< 0x00000000 80000000 */
#define DMA_CHx_INTSTATUS_EN_CH_ABORTED_IntStat               DMA_CHx_INTSTATUS_EN_CH_ABORTED_IntStat_Msk                       /*!< Channel Aborted Status Enable. */

/******************  Bit definition for CHx_INTSTATUS register  ******************/
#define DMA_CHx_INT_BLOCK_TFR_DONE_IntStat_Pos       (0)
#define DMA_CHx_INT_BLOCK_TFR_DONE_IntStat_Msk       (0x01UL << DMA_CHx_INT_BLOCK_TFR_DONE_IntStat_Pos)     /*!< 0x00000000 00000001 */
#define DMA_CHx_INT_BLOCK_TFR_DONE_IntStat           DMA_CHx_INT_BLOCK_TFR_DONE_IntStat_Msk                 /*!< Block Transfer Done Interrupt. */
#define DMA_CHx_INT_DMA_TFR_DONE_IntStat_Pos         (1)
#define DMA_CHx_INT_DMA_TFR_DONE_IntStat_Msk         (0x01UL << DMA_CHx_INT_DMA_TFR_DONE_IntStat_Pos)       /*!< 0x00000000 00000002 */
#define DMA_CHx_INT_DMA_TFR_DONE_IntStat             DMA_CHx_INT_DMA_TFR_DONE_IntStat_Msk                   /*!< DMA Transfer Done Interrupt. */
#define DMA_CHx_INT_SRC_TRANSCOMP_IntStat_Pos        (3)
#define DMA_CHx_INT_SRC_TRANSCOMP_IntStat_Msk        (0x01UL << DMA_CHx_INT_SRC_TRANSCOMP_IntStat_Pos)      /*!< 0x00000000 00000008 */
#define DMA_CHx_INT_SRC_TRANSCOMP_IntStat            DMA_CHx_INT_SRC_TRANSCOMP_IntStat_Msk                  /*!< Source Transaction Completed. */
#define DMA_CHx_INT_DST_TRANSCOMP_IntStat_Pos        (4)
#define DMA_CHx_INT_DST_TRANSCOMP_IntStat_Msk        (0x01UL << DMA_CHx_INT_DST_TRANSCOMP_IntStat_Pos)      /*!< 0x00000000 00000010 */
#define DMA_CHx_INT_DST_TRANSCOMP_IntStat            DMA_CHx_INT_DST_TRANSCOMP_IntStat_Msk                  /*!< Destination Transaction Completed. */
#define DMA_CHx_INT_SRC_DEC_ERR_IntStat_Pos          (5)
#define DMA_CHx_INT_SRC_DEC_ERR_IntStat_Msk          (0x01UL << DMA_CHx_INT_SRC_DEC_ERR_IntStat_Pos)        /*!< 0x00000000 00000020 */
#define DMA_CHx_INT_SRC_DEC_ERR_IntStat              DMA_CHx_INT_SRC_DEC_ERR_IntStat_Msk                    /*!< Source Decode Error. */
#define DMA_CHx_INT_DST_DEC_ERR_IntStat_Pos          (6)
#define DMA_CHx_INT_DST_DEC_ERR_IntStat_Msk          (0x01UL << DMA_CHx_INT_DST_DEC_ERR_IntStat_Pos)        /*!< 0x00000000 00000040 */
#define DMA_CHx_INT_DST_DEC_ERR_IntStat              DMA_CHx_INT_DST_DEC_ERR_IntStat_Msk                    /*!< Destination Decode Error. */
#define DMA_CHx_INT_SRC_SLV_ERR_IntStat_Pos          (7)
#define DMA_CHx_INT_SRC_SLV_ERR_IntStat_Msk          (0x01UL << DMA_CHx_INT_SRC_SLV_ERR_IntStat_Pos)        /*!< 0x00000000 00000080 */
#define DMA_CHx_INT_SRC_SLV_ERR_IntStat              DMA_CHx_INT_SRC_SLV_ERR_IntStat_Msk                    /*!< Source Slave Error. */
#define DMA_CHx_INT_DST_SLV_ERR_IntStat_Pos          (8)
#define DMA_CHx_INT_DST_SLV_ERR_IntStat_Msk          (0x01UL << DMA_CHx_INT_DST_SLV_ERR_IntStat_Pos)        /*!< 0x00000000 00000100 */
#define DMA_CHx_INT_DST_SLV_ERR_IntStat              DMA_CHx_INT_DST_SLV_ERR_IntStat_Msk                    /*!< Destination Slave Error. */
#define DMA_CHx_INT_LLI_RD_DEC_ERR_IntStat_Pos       (9)
#define DMA_CHx_INT_LLI_RD_DEC_ERR_IntStat_Msk       (0x01UL << DMA_CHx_INT_LLI_RD_DEC_ERR_IntStat_Pos)     /*!< 0x00000000 00000200 */
#define DMA_CHx_INT_LLI_RD_DEC_ERR_IntStat           DMA_CHx_INT_LLI_RD_DEC_ERR_IntStat_Msk                 /*!< LLI Read Decode Error. */
#define DMA_CHx_INT_LLI_WR_DEC_ERR_IntStat_Pos       (10)
#define DMA_CHx_INT_LLI_WR_DEC_ERR_IntStat_Msk       (0x01UL << DMA_CHx_INT_LLI_WR_DEC_ERR_IntStat_Pos)     /*!< 0x00000000 00000400 */
#define DMA_CHx_INT_LLI_WR_DEC_ERR_IntStat           DMA_CHx_INT_LLI_WR_DEC_ERR_IntStat_Msk                 /*!< LLI WRITE Decode Error. */
#define DMA_CHx_INT_LLI_RD_SLV_ERR_IntStat_Pos       (11)
#define DMA_CHx_INT_LLI_RD_SLV_ERR_IntStat_Msk       (0x01UL << DMA_CHx_INT_LLI_RD_SLV_ERR_IntStat_Pos)     /*!< 0x00000000 00000800 */
#define DMA_CHx_INT_LLI_RD_SLV_ERR_IntStat           DMA_CHx_INT_LLI_RD_SLV_ERR_IntStat_Msk                 /*!< LLI Read Slave Error. */
#define DMA_CHx_INT_LLI_WR_SLV_ERR_IntStat_Pos       (12)
#define DMA_CHx_INT_LLI_WR_SLV_ERR_IntStat_Msk       (0x01UL << DMA_CHx_INT_LLI_WR_SLV_ERR_IntStat_Pos)     /*!< 0x00000000 00001000 */
#define DMA_CHx_INT_LLI_WR_SLV_ERR_IntStat           DMA_CHx_INT_LLI_WR_SLV_ERR_IntStat_Msk                 /*!< LLI WRITE Slave Error. */
#define DMA_CHx_INT_SHADOWREG_OR_LLI_INVALID_ERR_IntStat_Pos  (13)
#define DMA_CHx_INT_SHADOWREG_OR_LLI_INVALID_ERR_IntStat_Msk  (0x01UL << DMA_CHx_INT_SHADOWREG_OR_LLI_INVALID_ERR_IntStat_Pos)  /*!< 0x00000000 00002000 */
#define DMA_CHx_INT_SHADOWREG_OR_LLI_INVALID_ERR_IntStat      DMA_CHx_INT_SHADOWREG_OR_LLI_INVALID_ERR_IntStat_Msk              /*!< Shadow register or LLI Invalid Error. */
#define DMA_CHx_INT_SLVIF_MULTIBLKTYPE_ERR_IntStat_Pos        (14)
#define DMA_CHx_INT_SLVIF_MULTIBLKTYPE_ERR_IntStat_Msk        (0x01UL << DMA_CHx_INT_SLVIF_MULTIBLKTYPE_ERR_IntStat_Pos)        /*!< 0x00000000 00004000 */
#define DMA_CHx_INT_SLVIF_MULTIBLKTYPE_ERR_IntStat            DMA_CHx_INT_SLVIF_MULTIBLKTYPE_ERR_IntStat_Msk                    /*!< Slave Interface Multi Block type Error. */
#define DMA_CHx_INT_SLVIF_DEC_ERR_IntStat_Pos        (16)
#define DMA_CHx_INT_SLVIF_DEC_ERR_IntStat_Msk        (0x01UL << DMA_CHx_INT_SLVIF_DEC_ERR_IntStat_Pos)        /*!< 0x00000000 00010000 */
#define DMA_CHx_INT_SLVIF_DEC_ERR_IntStat            DMA_CHx_INT_SLVIF_DEC_ERR_IntStat_Msk                    /*!< Slave Interface Decode Error. */
#define DMA_CHx_INT_SLVIF_WR2RO_ERR_IntStat_Pos      (17)
#define DMA_CHx_INT_SLVIF_WR2RO_ERR_IntStat_Msk      (0x01UL << DMA_CHx_INT_SLVIF_WR2RO_ERR_IntStat_Pos)      /*!< 0x00000000 00020000 */
#define DMA_CHx_INT_SLVIF_WR2RO_ERR_IntStat          DMA_CHx_INT_SLVIF_WR2RO_ERR_IntStat_Msk                  /*!< Slave Interface Write to Read Only Error. */
#define DMA_CHx_INT_SLVIF_RD2RWO_ERR_IntStat_Pos     (18)
#define DMA_CHx_INT_SLVIF_RD2RWO_ERR_IntStat_Msk     (0x01UL << DMA_CHx_INT_SLVIF_RD2RWO_ERR_IntStat_Pos)     /*!< 0x00000000 00040000 */
#define DMA_CHx_INT_SLVIF_RD2RWO_ERR_IntStat         DMA_CHx_INT_SLVIF_RD2RWO_ERR_IntStat_Msk                 /*!< Slave Interface Read to write Only Error. */
#define DMA_CHx_INT_SLVIF_WRONCHEN_ERR_IntStat_Pos   (19)
#define DMA_CHx_INT_SLVIF_WRONCHEN_ERR_IntStat_Msk   (0x01UL << DMA_CHx_INT_SLVIF_WRONCHEN_ERR_IntStat_Pos)   /*!< 0x00000000 00080000 */
#define DMA_CHx_INT_SLVIF_WRONCHEN_ERR_IntStat       DMA_CHx_INT_SLVIF_WRONCHEN_ERR_IntStat_Msk               /*!< Slave Interface Write On Channel Enabled Error. */
#define DMA_CHx_INT_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat_Pos   (20)
#define DMA_CHx_INT_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat_Msk   (0x01UL << DMA_CHx_INT_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat_Pos)   /*!< 0x00000000 00100000 */
#define DMA_CHx_INT_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat       DMA_CHx_INT_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat_Msk               /*!< Shadow Register Write On Valid Error. */
#define DMA_CHx_INT_SLVIF_WRONHOLD_ERR_IntStat_Pos   (21)
#define DMA_CHx_INT_SLVIF_WRONHOLD_ERR_IntStat_Msk   (0x01UL << DMA_CHx_INT_SLVIF_WRONHOLD_ERR_IntStat_Pos)   /*!< 0x00000000 00200000 */
#define DMA_CHx_INT_SLVIF_WRONHOLD_ERR_IntStat       DMA_CHx_INT_SLVIF_WRONHOLD_ERR_IntStat_Msk               /*!< Slave Interface Write On Hold Error. */
#define DMA_CHx_INT_CH_LOCK_CLEARED_IntStat_Pos      (27)
#define DMA_CHx_INT_CH_LOCK_CLEARED_IntStat_Msk      (0x01UL << DMA_CHx_INT_CH_LOCK_CLEARED_IntStat_Pos)      /*!< 0x00000000 08000000 */
#define DMA_CHx_INT_CH_LOCK_CLEARED_IntStat          DMA_CHx_INT_CH_LOCK_CLEARED_IntStat_Msk                  /*!< Channel Lock Cleared. */
#define DMA_CHx_INT_CH_SRC_SUSPENDED_IntStat_Pos     (28)
#define DMA_CHx_INT_CH_SRC_SUSPENDED_IntStat_Msk     (0x01UL << DMA_CHx_INT_CH_SRC_SUSPENDED_IntStat_Pos)     /*!< 0x00000000 10000000 */
#define DMA_CHx_INT_CH_SRC_SUSPENDED_IntStat         DMA_CHx_INT_CH_SRC_SUSPENDED_IntStat_Msk                 /*!< Channel Source Suspended. */
#define DMA_CHx_INT_CH_SUSPENDED_IntStat_Pos         (29)
#define DMA_CHx_INT_CH_SUSPENDED_IntStat_Msk         (0x01UL << DMA_CHx_INT_CH_SUSPENDED_IntStat_Pos)         /*!< 0x00000000 20000000 */
#define DMA_CHx_INT_CH_SUSPENDED_IntStat             DMA_CHx_INT_CH_SUSPENDED_IntStat_Msk                     /*!< Channel Suspended. */
#define DMA_CHx_INT_CH_DISABLED_IntStat_Pos          (30)
#define DMA_CHx_INT_CH_DISABLED_IntStat_Msk          (0x01UL << DMA_CHx_INT_CH_DISABLED_IntStat_Pos)          /*!< 0x00000000 40000000 */
#define DMA_CHx_INT_CH_DISABLED_IntStat              DMA_CHx_INT_CH_DISABLED_IntStat_Msk                      /*!< Channel Disabled. */
#define DMA_CHx_INT_CH_ABORTED_IntStat_Pos           (31)
#define DMA_CHx_INT_CH_ABORTED_IntStat_Msk           (0x01UL << DMA_CHx_INT_CH_ABORTED_IntStat_Pos)           /*!< 0x00000000 80000000 */
#define DMA_CHx_INT_CH_ABORTED_IntStat               DMA_CHx_INT_CH_ABORTED_IntStat_Msk                       /*!< Channel Aborted . */

/******************  Bit definition for CHx_INTSIGNAL_ENABLEREG register  ******************/
#define DMA_CHx_INTSIGNAL_EN_BLOCK_TFR_DONE_IntSignal_Pos       (0)
#define DMA_CHx_INTSIGNAL_EN_BLOCK_TFR_DONE_IntSignal_Msk       (0x01UL << DMA_CHx_INTSIGNAL_EN_BLOCK_TFR_DONE_IntSignal_Pos)     /*!< 0x00000000 00000001 */
#define DMA_CHx_INTSIGNAL_EN_BLOCK_TFR_DONE_IntSignal           DMA_CHx_INTSIGNAL_EN_BLOCK_TFR_DONE_IntSignal_Msk                 /*!< Block Transfer Done Interrupt Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_DMA_TFR_DONE_IntSignal_Pos         (1)
#define DMA_CHx_INTSIGNAL_EN_DMA_TFR_DONE_IntSignal_Msk         (0x01UL << DMA_CHx_INTSIGNAL_EN_DMA_TFR_DONE_IntSignal_Pos)       /*!< 0x00000000 00000002 */
#define DMA_CHx_INTSIGNAL_EN_DMA_TFR_DONE_IntSignal             DMA_CHx_INTSIGNAL_EN_DMA_TFR_DONE_IntSignal_Msk                   /*!< DMA Transfer Done Interrupt Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_SRC_TRANSCOMP_IntSignal_Pos        (3)
#define DMA_CHx_INTSIGNAL_EN_SRC_TRANSCOMP_IntSignal_Msk        (0x01UL << DMA_CHx_INTSIGNAL_EN_SRC_TRANSCOMP_IntSignal_Pos)      /*!< 0x00000000 00000008 */
#define DMA_CHx_INTSIGNAL_EN_SRC_TRANSCOMP_IntSignal            DMA_CHx_INTSIGNAL_EN_SRC_TRANSCOMP_IntSignal_Msk                  /*!< Source Transaction Completed Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_DST_TRANSCOMP_IntSignal_Pos        (4)
#define DMA_CHx_INTSIGNAL_EN_DST_TRANSCOMP_IntSignal_Msk        (0x01UL << DMA_CHx_INTSIGNAL_EN_DST_TRANSCOMP_IntSignal_Pos)      /*!< 0x00000000 00000010 */
#define DMA_CHx_INTSIGNAL_EN_DST_TRANSCOMP_IntSignal            DMA_CHx_INTSIGNAL_EN_DST_TRANSCOMP_IntSignal_Msk                  /*!< Destination Transaction Completed Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_SRC_DEC_ERR_IntSignal_Pos          (5)
#define DMA_CHx_INTSIGNAL_EN_SRC_DEC_ERR_IntSignal_Msk          (0x01UL << DMA_CHx_INTSIGNAL_EN_SRC_DEC_ERR_IntSignal_Pos)        /*!< 0x00000000 00000020 */
#define DMA_CHx_INTSIGNAL_EN_SRC_DEC_ERR_IntSignal              DMA_CHx_INTSIGNAL_EN_SRC_DEC_ERR_IntSignal_Msk                    /*!< Source Decode Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_DST_DEC_ERR_IntSignal_Pos          (6)
#define DMA_CHx_INTSIGNAL_EN_DST_DEC_ERR_IntSignal_Msk          (0x01UL << DMA_CHx_INTSIGNAL_EN_DST_DEC_ERR_IntSignal_Pos)        /*!< 0x00000000 00000040 */
#define DMA_CHx_INTSIGNAL_EN_DST_DEC_ERR_IntSignal              DMA_CHx_INTSIGNAL_EN_DST_DEC_ERR_IntSignal_Msk                    /*!< Destination Decode Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_SRC_SLV_ERR_IntSignal_Pos          (7)
#define DMA_CHx_INTSIGNAL_EN_SRC_SLV_ERR_IntSignal_Msk          (0x01UL << DMA_CHx_INTSIGNAL_EN_SRC_SLV_ERR_IntSignal_Pos)        /*!< 0x00000000 00000080 */
#define DMA_CHx_INTSIGNAL_EN_SRC_SLV_ERR_IntSignal              DMA_CHx_INTSIGNAL_EN_SRC_SLV_ERR_IntSignal_Msk                    /*!< Source Slave Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_DST_SLV_ERR_IntSignal_Pos          (8)
#define DMA_CHx_INTSIGNAL_EN_DST_SLV_ERR_IntSignal_Msk          (0x01UL << DMA_CHx_INTSIGNAL_EN_DST_SLV_ERR_IntSignal_Pos)        /*!< 0x00000000 00000100 */
#define DMA_CHx_INTSIGNAL_EN_DST_SLV_ERR_IntSignal              DMA_CHx_INTSIGNAL_EN_DST_SLV_ERR_IntSignal_Msk                    /*!< Destination Slave Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_LLI_RD_DEC_ERR_IntSignal_Pos       (9)
#define DMA_CHx_INTSIGNAL_EN_LLI_RD_DEC_ERR_IntSignal_Msk       (0x01UL << DMA_CHx_INTSIGNAL_EN_LLI_RD_DEC_ERR_IntSignal_Pos)     /*!< 0x00000000 00000200 */
#define DMA_CHx_INTSIGNAL_EN_LLI_RD_DEC_ERR_IntSignal           DMA_CHx_INTSIGNAL_EN_LLI_RD_DEC_ERR_IntSignal_Msk                 /*!< LLI Read Decode Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_LLI_WR_DEC_ERR_IntSignal_Pos       (10)
#define DMA_CHx_INTSIGNAL_EN_LLI_WR_DEC_ERR_IntSignal_Msk       (0x01UL << DMA_CHx_INTSIGNAL_EN_LLI_WR_DEC_ERR_IntSignal_Pos)     /*!< 0x00000000 00000400 */
#define DMA_CHx_INTSIGNAL_EN_LLI_WR_DEC_ERR_IntSignal           DMA_CHx_INTSIGNAL_EN_LLI_WR_DEC_ERR_IntSignal_Msk                 /*!< LLI WRITE Decode Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_LLI_RD_SLV_ERR_IntSignal_Pos       (11)
#define DMA_CHx_INTSIGNAL_EN_LLI_RD_SLV_ERR_IntSignal_Msk       (0x01UL << DMA_CHx_INTSIGNAL_EN_LLI_RD_SLV_ERR_IntSignal_Pos)     /*!< 0x00000000 00000800 */
#define DMA_CHx_INTSIGNAL_EN_LLI_RD_SLV_ERR_IntSignal           DMA_CHx_INTSIGNAL_EN_LLI_RD_SLV_ERR_IntSignal_Msk                 /*!< LLI Read Slave Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_LLI_WR_SLV_ERR_IntSignal_Pos       (12)
#define DMA_CHx_INTSIGNAL_EN_LLI_WR_SLV_ERR_IntSignal_Msk       (0x01UL << DMA_CHx_INTSIGNAL_EN_LLI_WR_SLV_ERR_IntSignal_Pos)     /*!< 0x00000000 00001000 */
#define DMA_CHx_INTSIGNAL_EN_LLI_WR_SLV_ERR_IntSignal           DMA_CHx_INTSIGNAL_EN_LLI_WR_SLV_ERR_IntSignal_Msk                 /*!< LLI WRITE Slave Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_SHADOWREG_OR_LLI_INVALID_ERR_IntSignal_Pos  (13)
#define DMA_CHx_INTSIGNAL_EN_SHADOWREG_OR_LLI_INVALID_ERR_IntSignal_Msk  (0x01UL << DMA_CHx_INTSIGNAL_EN_SHADOWREG_OR_LLI_INVALID_ERR_IntSignal_Pos)  /*!< 0x00000000 00002000 */
#define DMA_CHx_INTSIGNAL_EN_SHADOWREG_OR_LLI_INVALID_ERR_IntSignal      DMA_CHx_INTSIGNAL_EN_SHADOWREG_OR_LLI_INVALID_ERR_IntSignal_Msk              /*!< Shadow register or LLI Invalid Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_SLVIF_MULTIBLKTYPE_ERR_IntSignal_Pos        (14)
#define DMA_CHx_INTSIGNAL_EN_SLVIF_MULTIBLKTYPE_ERR_IntSignal_Msk        (0x01UL << DMA_CHx_INTSIGNAL_EN_SLVIF_MULTIBLKTYPE_ERR_IntSignal_Pos)        /*!< 0x00000000 00004000 */
#define DMA_CHx_INTSIGNAL_EN_SLVIF_MULTIBLKTYPE_ERR_IntSignal            DMA_CHx_INTSIGNAL_EN_SLVIF_MULTIBLKTYPE_ERR_IntSignal_Msk                    /*!< Slave Interface Multi Block type Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_SLVIF_DEC_ERR_IntSignal_Pos        (16)
#define DMA_CHx_INTSIGNAL_EN_SLVIF_DEC_ERR_IntSignal_Msk        (0x01UL << DMA_CHx_INTSIGNAL_EN_SLVIF_DEC_ERR_IntSignal_Pos)        /*!< 0x00000000 00010000 */
#define DMA_CHx_INTSIGNAL_EN_SLVIF_DEC_ERR_IntSignal            DMA_CHx_INTSIGNAL_EN_SLVIF_DEC_ERR_IntSignal_Msk                    /*!< Slave Interface Decode Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_SLVIF_WR2RO_ERR_IntSignal_Pos      (17)
#define DMA_CHx_INTSIGNAL_EN_SLVIF_WR2RO_ERR_IntSignal_Msk      (0x01UL << DMA_CHx_INTSIGNAL_EN_SLVIF_WR2RO_ERR_IntSignal_Pos)      /*!< 0x00000000 00020000 */
#define DMA_CHx_INTSIGNAL_EN_SLVIF_WR2RO_ERR_IntSignal          DMA_CHx_INTSIGNAL_EN_SLVIF_WR2RO_ERR_IntSignal_Msk                  /*!< Slave Interface Write to Read Only Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_SLVIF_RD2RWO_ERR_IntSignal_Pos     (18)
#define DMA_CHx_INTSIGNAL_EN_SLVIF_RD2RWO_ERR_IntSignal_Msk     (0x01UL << DMA_CHx_INTSIGNAL_EN_SLVIF_RD2RWO_ERR_IntSignal_Pos)     /*!< 0x00000000 00040000 */
#define DMA_CHx_INTSIGNAL_EN_SLVIF_RD2RWO_ERR_IntSignal         DMA_CHx_INTSIGNAL_EN_SLVIF_RD2RWO_ERR_IntSignal_Msk                 /*!< Slave Interface Read to write Only Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_SLVIF_WRONCHEN_ERR_IntSignal_Pos   (19)
#define DMA_CHx_INTSIGNAL_EN_SLVIF_WRONCHEN_ERR_IntSignal_Msk   (0x01UL << DMA_CHx_INTSIGNAL_EN_SLVIF_WRONCHEN_ERR_IntSignal_Pos)   /*!< 0x00000000 00080000 */
#define DMA_CHx_INTSIGNAL_EN_SLVIF_WRONCHEN_ERR_IntSignal       DMA_CHx_INTSIGNAL_EN_SLVIF_WRONCHEN_ERR_IntSignal_Msk               /*!< Slave Interface Write On Channel Enabled Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_SLVIF_SHADOWREG_WRON_VALID_ERR_IntSignal_Pos   (20)
#define DMA_CHx_INTSIGNAL_EN_SLVIF_SHADOWREG_WRON_VALID_ERR_IntSignal_Msk   (0x01UL << DMA_CHx_INTSIGNAL_EN_SLVIF_SHADOWREG_WRON_VALID_ERR_IntSignal_Pos)   /*!< 0x00000000 00100000 */
#define DMA_CHx_INTSIGNAL_EN_SLVIF_SHADOWREG_WRON_VALID_ERR_IntSignal       DMA_CHx_INTSIGNAL_EN_SLVIF_SHADOWREG_WRON_VALID_ERR_IntSignal_Msk               /*!< Shadow Register Write On Valid Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_SLVIF_WRONHOLD_ERR_IntSignal_Pos   (21)
#define DMA_CHx_INTSIGNAL_EN_SLVIF_WRONHOLD_ERR_IntSignal_Msk   (0x01UL << DMA_CHx_INTSIGNAL_EN_SLVIF_WRONHOLD_ERR_IntSignal_Pos)   /*!< 0x00000000 00200000 */
#define DMA_CHx_INTSIGNAL_EN_SLVIF_WRONHOLD_ERR_IntSignal       DMA_CHx_INTSIGNAL_EN_SLVIF_WRONHOLD_ERR_IntSignal_Msk               /*!< Slave Interface Write On Hold Error Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_CH_LOCK_CLEARED_IntSignal_Pos      (27)
#define DMA_CHx_INTSIGNAL_EN_CH_LOCK_CLEARED_IntSignal_Msk      (0x01UL << DMA_CHx_INTSIGNAL_EN_CH_LOCK_CLEARED_IntSignal_Pos)      /*!< 0x00000000 08000000 */
#define DMA_CHx_INTSIGNAL_EN_CH_LOCK_CLEARED_IntSignal          DMA_CHx_INTSIGNAL_EN_CH_LOCK_CLEARED_IntSignal_Msk                  /*!< Channel Lock Cleared Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_CH_SRC_SUSPENDED_IntSignal_Pos     (28)
#define DMA_CHx_INTSIGNAL_EN_CH_SRC_SUSPENDED_IntSignal_Msk     (0x01UL << DMA_CHx_INTSIGNAL_EN_CH_SRC_SUSPENDED_IntSignal_Pos)     /*!< 0x00000000 10000000 */
#define DMA_CHx_INTSIGNAL_EN_CH_SRC_SUSPENDED_IntSignal         DMA_CHx_INTSIGNAL_EN_CH_SRC_SUSPENDED_IntSignal_Msk                 /*!< Channel Source Suspended Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_CH_SUSPENDED_IntSignal_Pos         (29)
#define DMA_CHx_INTSIGNAL_EN_CH_SUSPENDED_IntSignal_Msk         (0x01UL << DMA_CHx_INTSIGNAL_EN_CH_SUSPENDED_IntSignal_Pos)         /*!< 0x00000000 20000000 */
#define DMA_CHx_INTSIGNAL_EN_CH_SUSPENDED_IntSignal             DMA_CHx_INTSIGNAL_EN_CH_SUSPENDED_IntSignal_Msk                     /*!< Channel Suspended Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_CH_DISABLED_IntSignal_Pos          (30)
#define DMA_CHx_INTSIGNAL_EN_CH_DISABLED_IntSignal_Msk          (0x01UL << DMA_CHx_INTSIGNAL_EN_CH_DISABLED_IntSignal_Pos)          /*!< 0x00000000 40000000 */
#define DMA_CHx_INTSIGNAL_EN_CH_DISABLED_IntSignal              DMA_CHx_INTSIGNAL_EN_CH_DISABLED_IntSignal_Msk                      /*!< Channel Disabled Signal  Enable. */
#define DMA_CHx_INTSIGNAL_EN_CH_ABORTED_IntSignal_Pos           (31)
#define DMA_CHx_INTSIGNAL_EN_CH_ABORTED_IntSignal_Msk           (0x01UL << DMA_CHx_INTSIGNAL_EN_CH_ABORTED_IntSignal_Pos)           /*!< 0x00000000 80000000 */
#define DMA_CHx_INTSIGNAL_EN_CH_ABORTED_IntSignal               DMA_CHx_INTSIGNAL_EN_CH_ABORTED_IntSignal_Msk                       /*!< Channel Aborted Signal  Enable. */

/******************  Bit definition for CHx_INTCLEARREG register  ******************/
#define DMA_CHx_INTCLEAR_BLOCK_TFR_DONE_IntStat_Pos       (0)
#define DMA_CHx_INTCLEAR_BLOCK_TFR_DONE_IntStat_Msk       (0x01UL << DMA_CHx_INTCLEAR_BLOCK_TFR_DONE_IntStat_Pos)     /*!< 0x00000000 00000001 */
#define DMA_CHx_INTCLEAR_BLOCK_TFR_DONE_IntStat           DMA_CHx_INTCLEAR_BLOCK_TFR_DONE_IntStat_Msk                 /*!< Block Transfer Done Interrupt Clear Bit. */
#define DMA_CHx_INTCLEAR_DMA_TFR_DONE_IntStat_Pos         (1)
#define DMA_CHx_INTCLEAR_DMA_TFR_DONE_IntStat_Msk         (0x01UL << DMA_CHx_INTCLEAR_DMA_TFR_DONE_IntStat_Pos)       /*!< 0x00000000 00000002 */
#define DMA_CHx_INTCLEAR_DMA_TFR_DONE_IntStat             DMA_CHx_INTCLEAR_DMA_TFR_DONE_IntStat_Msk                   /*!< DMA Transfer Done Interrupt Clear Bit. */
#define DMA_CHx_INTCLEAR_SRC_TRANSCOMP_IntStat_Pos        (3)
#define DMA_CHx_INTCLEAR_SRC_TRANSCOMP_IntStat_Msk        (0x01UL << DMA_CHx_INTCLEAR_SRC_TRANSCOMP_IntStat_Pos)      /*!< 0x00000000 00000008 */
#define DMA_CHx_INTCLEAR_SRC_TRANSCOMP_IntStat            DMA_CHx_INTCLEAR_SRC_TRANSCOMP_IntStat_Msk                  /*!< Source Transaction Completed Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_DST_TRANSCOMP_IntStat_Pos        (4)
#define DMA_CHx_INTCLEAR_DST_TRANSCOMP_IntStat_Msk        (0x01UL << DMA_CHx_INTCLEAR_DST_TRANSCOMP_IntStat_Pos)      /*!< 0x00000000 00000010 */
#define DMA_CHx_INTCLEAR_DST_TRANSCOMP_IntStat            DMA_CHx_INTCLEAR_DST_TRANSCOMP_IntStat_Msk                  /*!< Destination Transaction Completed Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_SRC_DEC_ERR_IntStat_Pos          (5)
#define DMA_CHx_INTCLEAR_SRC_DEC_ERR_IntStat_Msk          (0x01UL << DMA_CHx_INTCLEAR_SRC_DEC_ERR_IntStat_Pos)        /*!< 0x00000000 00000020 */
#define DMA_CHx_INTCLEAR_SRC_DEC_ERR_IntStat              DMA_CHx_INTCLEAR_SRC_DEC_ERR_IntStat_Msk                    /*!< Source Decode Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_DST_DEC_ERR_IntStat_Pos          (6)
#define DMA_CHx_INTCLEAR_DST_DEC_ERR_IntStat_Msk          (0x01UL << DMA_CHx_INTCLEAR_DST_DEC_ERR_IntStat_Pos)        /*!< 0x00000000 00000040 */
#define DMA_CHx_INTCLEAR_DST_DEC_ERR_IntStat              DMA_CHx_INTCLEAR_DST_DEC_ERR_IntStat_Msk                    /*!< Destination Decode Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_SRC_SLV_ERR_IntStat_Pos          (7)
#define DMA_CHx_INTCLEAR_SRC_SLV_ERR_IntStat_Msk          (0x01UL << DMA_CHx_INTCLEAR_SRC_SLV_ERR_IntStat_Pos)        /*!< 0x00000000 00000080 */
#define DMA_CHx_INTCLEAR_SRC_SLV_ERR_IntStat              DMA_CHx_INTCLEAR_SRC_SLV_ERR_IntStat_Msk                    /*!< Source Slave Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_DST_SLV_ERR_IntStat_Pos          (8)
#define DMA_CHx_INTCLEAR_DST_SLV_ERR_IntStat_Msk          (0x01UL << DMA_CHx_INTCLEAR_DST_SLV_ERR_IntStat_Pos)        /*!< 0x00000000 00000100 */
#define DMA_CHx_INTCLEAR_DST_SLV_ERR_IntStat              DMA_CHx_INTCLEAR_DST_SLV_ERR_IntStat_Msk                    /*!< Destination Slave Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_LLI_RD_DEC_ERR_IntStat_Pos       (9)
#define DMA_CHx_INTCLEAR_LLI_RD_DEC_ERR_IntStat_Msk       (0x01UL << DMA_CHx_INTCLEAR_LLI_RD_DEC_ERR_IntStat_Pos)     /*!< 0x00000000 00000200 */
#define DMA_CHx_INTCLEAR_LLI_RD_DEC_ERR_IntStat           DMA_CHx_INTCLEAR_LLI_RD_DEC_ERR_IntStat_Msk                 /*!< LLI Read Decode Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_LLI_WR_DEC_ERR_IntStat_Pos       (10)
#define DMA_CHx_INTCLEAR_LLI_WR_DEC_ERR_IntStat_Msk       (0x01UL << DMA_CHx_INTCLEAR_LLI_WR_DEC_ERR_IntStat_Pos)     /*!< 0x00000000 00000400 */
#define DMA_CHx_INTCLEAR_LLI_WR_DEC_ERR_IntStat           DMA_CHx_INTCLEAR_LLI_WR_DEC_ERR_IntStat_Msk                 /*!< LLI WRITE Decode Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_LLI_RD_SLV_ERR_IntStat_Pos       (11)
#define DMA_CHx_INTCLEAR_LLI_RD_SLV_ERR_IntStat_Msk       (0x01UL << DMA_CHx_INTCLEAR_LLI_RD_SLV_ERR_IntStat_Pos)     /*!< 0x00000000 00000800 */
#define DMA_CHx_INTCLEAR_LLI_RD_SLV_ERR_IntStat           DMA_CHx_INTCLEAR_LLI_RD_SLV_ERR_IntStat_Msk                 /*!< LLI Read Slave Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_LLI_WR_SLV_ERR_IntStat_Pos       (12)
#define DMA_CHx_INTCLEAR_LLI_WR_SLV_ERR_IntStat_Msk       (0x01UL << DMA_CHx_INTCLEAR_LLI_WR_SLV_ERR_IntStat_Pos)     /*!< 0x00000000 00001000 */
#define DMA_CHx_INTCLEAR_LLI_WR_SLV_ERR_IntStat           DMA_CHx_INTCLEAR_LLI_WR_SLV_ERR_IntStat_Msk                 /*!< LLI WRITE Slave Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_SHADOWREG_OR_LLI_INVALID_ERR_IntStat_Pos  (13)
#define DMA_CHx_INTCLEAR_SHADOWREG_OR_LLI_INVALID_ERR_IntStat_Msk  (0x01UL << DMA_CHx_INTCLEAR_SHADOWREG_OR_LLI_INVALID_ERR_IntStat_Pos)  /*!< 0x00000000 00002000 */
#define DMA_CHx_INTCLEAR_SHADOWREG_OR_LLI_INVALID_ERR_IntStat      DMA_CHx_INTCLEAR_SHADOWREG_OR_LLI_INVALID_ERR_IntStat_Msk              /*!< Shadow register or LLI Invalid Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_SLVIF_MULTIBLKTYPE_ERR_IntStat_Pos        (14)
#define DMA_CHx_INTCLEAR_SLVIF_MULTIBLKTYPE_ERR_IntStat_Msk        (0x01UL << DMA_CHx_INTCLEAR_SLVIF_MULTIBLKTYPE_ERR_IntStat_Pos)        /*!< 0x00000000 00004000 */
#define DMA_CHx_INTCLEAR_SLVIF_MULTIBLKTYPE_ERR_IntStat            DMA_CHx_INTCLEAR_SLVIF_MULTIBLKTYPE_ERR_IntStat_Msk                    /*!< Slave Interface Multi Block type Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_SLVIF_DEC_ERR_IntStat_Pos        (16)
#define DMA_CHx_INTCLEAR_SLVIF_DEC_ERR_IntStat_Msk        (0x01UL << DMA_CHx_INTCLEAR_SLVIF_DEC_ERR_IntStat_Pos)        /*!< 0x00000000 00010000 */
#define DMA_CHx_INTCLEAR_SLVIF_DEC_ERR_IntStat            DMA_CHx_INTCLEAR_SLVIF_DEC_ERR_IntStat_Msk                    /*!< Slave Interface Decode Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_SLVIF_WR2RO_ERR_IntStat_Pos      (17)
#define DMA_CHx_INTCLEAR_SLVIF_WR2RO_ERR_IntStat_Msk      (0x01UL << DMA_CHx_INTCLEAR_SLVIF_WR2RO_ERR_IntStat_Pos)      /*!< 0x00000000 00020000 */
#define DMA_CHx_INTCLEAR_SLVIF_WR2RO_ERR_IntStat          DMA_CHx_INTCLEAR_SLVIF_WR2RO_ERR_IntStat_Msk                  /*!< Slave Interface Write to Read Only Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_SLVIF_RD2RWO_ERR_IntStat_Pos     (18)
#define DMA_CHx_INTCLEAR_SLVIF_RD2RWO_ERR_IntStat_Msk     (0x01UL << DMA_CHx_INTCLEAR_SLVIF_RD2RWO_ERR_IntStat_Pos)     /*!< 0x00000000 00040000 */
#define DMA_CHx_INTCLEAR_SLVIF_RD2RWO_ERR_IntStat         DMA_CHx_INTCLEAR_SLVIF_RD2RWO_ERR_IntStat_Msk                 /*!< Slave Interface Read to write Only Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_SLVIF_WRONCHEN_ERR_IntStat_Pos   (19)
#define DMA_CHx_INTCLEAR_SLVIF_WRONCHEN_ERR_IntStat_Msk   (0x01UL << DMA_CHx_INTCLEAR_SLVIF_WRONCHEN_ERR_IntStat_Pos)   /*!< 0x00000000 00080000 */
#define DMA_CHx_INTCLEAR_SLVIF_WRONCHEN_ERR_IntStat       DMA_CHx_INTCLEAR_SLVIF_WRONCHEN_ERR_IntStat_Msk               /*!< Slave Interface Write On Channel Enabled Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat_Pos   (20)
#define DMA_CHx_INTCLEAR_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat_Msk   (0x01UL << DMA_CHx_INTCLEAR_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat_Pos)   /*!< 0x00000000 00100000 */
#define DMA_CHx_INTCLEAR_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat       DMA_CHx_INTCLEAR_SLVIF_SHADOWREG_WRON_VALID_ERR_IntStat_Msk               /*!< Shadow Register Write On Valid Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_SLVIF_WRONHOLD_ERR_IntStat_Pos   (21)
#define DMA_CHx_INTCLEAR_SLVIF_WRONHOLD_ERR_IntStat_Msk   (0x01UL << DMA_CHx_INTCLEAR_SLVIF_WRONHOLD_ERR_IntStat_Pos)   /*!< 0x00000000 00200000 */
#define DMA_CHx_INTCLEAR_SLVIF_WRONHOLD_ERR_IntStat       DMA_CHx_INTCLEAR_SLVIF_WRONHOLD_ERR_IntStat_Msk               /*!< Slave Interface Write On Hold Error Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_CH_LOCK_CLEARED_IntStat_Pos      (27)
#define DMA_CHx_INTCLEAR_CH_LOCK_CLEARED_IntStat_Msk      (0x01UL << DMA_CHx_INTCLEAR_CH_LOCK_CLEARED_IntStat_Pos)      /*!< 0x00000000 08000000 */
#define DMA_CHx_INTCLEAR_CH_LOCK_CLEARED_IntStat          DMA_CHx_INTCLEAR_CH_LOCK_CLEARED_IntStat_Msk                  /*!< Channel Lock Cleared Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_CH_SRC_SUSPENDED_IntStat_Pos     (28)
#define DMA_CHx_INTCLEAR_CH_SRC_SUSPENDED_IntStat_Msk     (0x01UL << DMA_CHx_INTCLEAR_CH_SRC_SUSPENDED_IntStat_Pos)     /*!< 0x00000000 10000000 */
#define DMA_CHx_INTCLEAR_CH_SRC_SUSPENDED_IntStat         DMA_CHx_INTCLEAR_CH_SRC_SUSPENDED_IntStat_Msk                 /*!< Channel Source Suspended Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_CH_SUSPENDED_IntStat_Pos         (29)
#define DMA_CHx_INTCLEAR_CH_SUSPENDED_IntStat_Msk         (0x01UL << DMA_CHx_INTCLEAR_CH_SUSPENDED_IntStat_Pos)         /*!< 0x00000000 20000000 */
#define DMA_CHx_INTCLEAR_CH_SUSPENDED_IntStat             DMA_CHx_INTCLEAR_CH_SUSPENDED_IntStat_Msk                     /*!< Channel Suspended Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_CH_DISABLED_IntStat_Pos          (30)
#define DMA_CHx_INTCLEAR_CH_DISABLED_IntStat_Msk          (0x01UL << DMA_CHx_INTCLEAR_CH_DISABLED_IntStat_Pos)          /*!< 0x00000000 40000000 */
#define DMA_CHx_INTCLEAR_CH_DISABLED_IntStat              DMA_CHx_INTCLEAR_CH_DISABLED_IntStat_Msk                      /*!< Channel Disabled Interrupt Clear Bit */
#define DMA_CHx_INTCLEAR_CH_ABORTED_IntStat_Pos           (31)
#define DMA_CHx_INTCLEAR_CH_ABORTED_IntStat_Msk           (0x01UL << DMA_CHx_INTCLEAR_CH_ABORTED_IntStat_Pos)           /*!< 0x00000000 80000000 */
#define DMA_CHx_INTCLEAR_CH_ABORTED_IntStat               DMA_CHx_INTCLEAR_CH_ABORTED_IntStat_Msk                       /*!< Channel Aborted  Interrupt Clear Bit */

/******************************************************************************/
/*                                                                            */
/*                    DISPLAY                                                 */
/*                                                                            */
/******************************************************************************/
/******************************** DISPLAY Instances *******************************/
#define IS_DISPLAY_INSTANCE(INSTANCE)   ((INSTANCE) == DISPLAY)

/******************  Bit definition for CTRL register  ******************/
#define DISPLAY_ENABLE_DIS_Pos                 (0)
#define DISPLAY_ENABLE_DIS_Msk                 (0x1UL << DISPLAY_ENABLE_DIS_Pos)              /*!< 0x00000001 */
#define DISPLAY_ENABLE_DIS                     DISPLAY_ENABLE_DIS_Msk                         /*!< enable display bit. */
#define DISPLAY_CLK_INVERT_Pos                 (1)
#define DISPLAY_CLK_INVERT_Msk                 (0x1UL << DISPLAY_CLK_INVERT_Pos)              /*!< 0x00000002 */
#define DISPLAY_CLK_INVERT                     DISPLAY_CLK_INVERT_Msk                         /*!< clk invert bit*/
#define DISPLAY_HS_INVERT_Pos                  (2)
#define DISPLAY_HS_INVERT_Msk                  (0x1UL << DISPLAY_HS_INVERT_Pos)               /*!< 0x00000004 */
#define DISPLAY_HS_INVERT                      DISPLAY_HS_INVERT_Msk                          /*!< hs invert bit*/
#define DISPLAY_VS_INVERT_Pos                  (3)
#define DISPLAY_VS_INVERT_Msk                  (0x1UL << DISPLAY_VS_INVERT_Pos)               /*!< 0x00000008 */
#define DISPLAY_VS_INVERT                      DISPLAY_VS_INVERT_Msk                          /*!< vs invert bit*/
#define DISPLAY_UPDATE_RAM_Pos                 (4)
#define DISPLAY_UPDATE_RAM_Msk                 (0x1UL << DISPLAY_UPDATE_RAM_Pos)              /*!< 0x00000010 */
#define DISPLAY_UPDATE_RAM                     DISPLAY_UPDATE_RAM_Msk                         /*!< update ram bit*/
#define DISPLAY_ENLARGE_ENABLE_Pos             (5)
#define DISPLAY_ENLARGE_ENABLE_Msk             (0x1UL << DISPLAY_ENLARGE_ENABLE_Pos)          /*!< 0x00000020 */
#define DISPLAY_ENLARGE                        DISPLAY_ENLARGE_ENABLE_Msk                     /*!< enlarge enable bit*/
#define DISPLAY_CHANNEL1_ENABLE_Pos            (7)
#define DISPLAY_CHANNEL1_ENABLE_Msk            (0x1UL << DISPLAY_CHANNEL1_ENABLE_Pos)         /*!< 0x00000080 */
#define DISPLAY_CHANNEL1_ENABLE                DISPLAY_CHANNEL1_ENABLE_Msk                    /*!< channel 1 enable bit*/
#define DISPLAY_CHANNEL0_ENABLE_Pos            (8)
#define DISPLAY_CHANNEL0_ENABLE_Msk            (0x1UL << DISPLAY_CHANNEL0_ENABLE_Pos)         /*!< 0x00000100 */
#define DISPLAY_CHANNEL0_ENABLE                DISPLAY_CHANNEL0_ENABLE_Msk                    /*!< channel 0 enable bit*/
#define DISPLAY_COLOR_MODE_Pos                 (10)
#define DISPLAY_COLOR_MODE_Msk                 (0x7UL << DISPLAY_COLOR_MODE_Pos)              /*!< 0x00001C00 */
#define DISPLAY_CHANNEL1_CLK_INVERT_Pos        (13)
#define DISPLAY_CHANNEL1_CLK_INVERT_Msk        (0x1UL << DISPLAY_CHANNEL1_CLK_INVERT_Pos)     /*!< 0x00002000 */
#define DISPLAY_CHANNEL1_CLK_INVERT            DISPLAY_CHANNEL1_CLK_INVERT_Msk                /*!< clk invert bit*/
#define DISPLAY_CHANNEL1_HS_INVERT_Pos         (14)
#define DISPLAY_CHANNEL1_HS_INVERT_Msk         (0x1UL << DISPLAY_CHANNEL1_HS_INVERT_Pos)      /*!< 0x00004000 */
#define DISPLAY_CHANNEL1_HS_INVERT             DISPLAY_CHANNEL1_HS_INVERT_Msk                 /*!< hs invert bit*/
#define DISPLAY_CHANNEL1_VS_INVERT_Pos         (15)
#define DISPLAY_CHANNEL1_VS_INVERT_Msk         (0x1UL << DISPLAY_CHANNEL1_VS_INVERT_Pos)      /*!< 0x00008000 */
#define DISPLAY_CHANNEL1_VS_INVERT             DISPLAY_CHANNEL1_VS_INVERT_Msk                 /*!< vs invert bit*/
#define DISPLAY_CHANNEL1_UPDATE_RAM_Pos        (16)
#define DISPLAY_CHANNEL1_UPDATE_RAM_Msk        (0x1UL << DISPLAY_CHANNEL1_UPDATE_RAM_Pos)     /*!< 0x00010000 */
#define DISPLAY_CHANNEL1_UPDATE_RAM            DISPLAY_CHANNEL1_UPDATE_RAM_Msk                /*!< update ram bit*/
#define DISPLAY_CHANNEL1_COLOR_MODE_Pos        (18)
#define DISPLAY_CHANNEL1_COLOR_MODE_Msk        (0x7UL << DISPLAY_CHANNEL1_COLOR_MODE_Pos)     /*!< 0x001C0000 */
#define DISPLAY_MODE_Pos                       (31)
#define DISPLAY_MODE_Msk                       (0x1UL << DISPLAY_MODE_Pos)                    /*!< 0x80000000 */
#define DISPLAY_MODE_RGB                       (0x00000000UL)                                 /*!< display mode RGB*/
#define DISPLAY_MODE_LVDS                      DISPLAY_MODE_Msk                               /*!< display mode LVDS*/

/******************  Bit definition for interrupt enable register  ******************/
#define DISPLAY_DRAW_DONE_INT_ENABLE_Pos       (0)
#define DISPLAY_DRAW_DONE_INT_ENABLE_Msk       (0x1UL << DISPLAY_DRAW_DONE_INT_ENABLE_Pos)    /*!< 0x00000001 */
#define DISPLAY_DRAW_DONE_INT_ENABLE           DISPLAY_DRAW_DONE_INT_ENABLE_Msk               /*!< draw done int enable bit. */
#define DISPLAY_FIFO_ERROR_INT_ENABLE_Pos      (1)
#define DISPLAY_FIFO_ERROR_INT_ENABLE_Msk      (0x1UL << DISPLAY_FIFO_ERROR_INT_ENABLE_Pos)   /*!< 0x00000002 */
#define DISPLAY_FIFO_ERROR_INT_ENABLE          DISPLAY_FIFO_ERROR_INT_ENABLE_Msk              /*!< fifo error int enable bit*/

/******************  Bit definition for interrupt status register  ******************/
#define DISPLAY_DRAW_DONE_INT_Pos              (0)
#define DISPLAY_DRAW_DONE_INT_Msk              (0x1UL << DISPLAY_DRAW_DONE_INT_Pos)           /*!< 0x00000001 */
#define DISPLAY_DRAW_DONE_INT                  DISPLAY_DRAW_DONE_INT_Msk                      /*!< draw done int enable bit. */
#define DISPLAY_FIFO_ERROR_INT_Pos             (1)
#define DISPLAY_FIFO_ERROR_INT_Msk             (0x1UL << DISPLAY_FIFO_ERROR_INT_Pos)          /*!< 0x00000002 */
#define DISPLAY_FIFO_ERROR_INT                 DISPLAY_FIFO_ERROR_INT_Msk                     /*!< fifo error int enable bit*/

/******************  Bit definition for display param1 register  ******************/
#define DISPLAY_PARAM1_HSYNCPW_Pos             (0)
#define DISPLAY_PARAM1_HSYNCPW_Msk             (0xFFFFUL << DISPLAY_PARAM1_HSYNCPW_Pos)       /*!< 0x0000FFFF */
#define DISPLAY_PARAM1_HPIXELS_Pos             (16)
#define DISPLAY_PARAM1_HPIXELS_Msk             (0xFFFFUL << DISPLAY_PARAM1_HPIXELS_Pos)       /*!< 0xFFFF0000 */

/******************  Bit definition for display param2 register  ******************/
#define DISPLAY_PARAM2_HBKPRCH_Pos             (0)
#define DISPLAY_PARAM2_HBKPRCH_Msk             (0xFFFFUL << DISPLAY_PARAM2_HBKPRCH_Pos)       /*!< 0x0000FFFF */
#define DISPLAY_PARAM2_HFNPRCH_Pos             (16)
#define DISPLAY_PARAM2_HFNPRCH_Msk             (0xFFFFUL << DISPLAY_PARAM2_HFNPRCH_Pos)       /*!< 0xFFFF0000 */

/******************  Bit definition for display param3 register  ******************/
#define DISPLAY_PARAM3_VSYNCPW_Pos             (0)
#define DISPLAY_PARAM3_VSYNCPW_Msk             (0xFFFFUL << DISPLAY_PARAM3_VSYNCPW_Pos)       /*!< 0x0000FFFF */
#define DISPLAY_PARAM3_VLINES_Pos              (16)
#define DISPLAY_PARAM3_VLINES_Msk              (0xFFFFUL << DISPLAY_PARAM3_VLINES_Pos)        /*!< 0xFFFF0000 */

/******************  Bit definition for display param4 register  ******************/
#define DISPLAY_PARAM4_VBKPRCH_Pos             (0)
#define DISPLAY_PARAM4_VBKPRCH_Msk             (0xFFFFUL << DISPLAY_PARAM4_VBKPRCH_Pos)       /*!< 0x0000FFFF */
#define DISPLAY_PARAM4_VFNPRCH_Pos             (16)
#define DISPLAY_PARAM4_VFNPRCH_Msk             (0xFFFFUL << DISPLAY_PARAM4_VFNPRCH_Pos)       /*!< 0xFFFF0000 */

/******************  Bit definition for display color adjust factor1 register  ******************/
#define DISPLAY_CAF1_BRIGHTNESS_Pos            (0)
#define DISPLAY_CAF1_BRIGHTNESS_Msk            (0xFFFFUL << DISPLAY_CAF1_BRIGHTNESS_Pos)      /*!< 0x0000FFFF */
#define DISPLAY_CAF1_CONTRAST_Pos              (16)
#define DISPLAY_CAF1_CONTRAST_Msk              (0xFFFFUL << DISPLAY_CAF1_CONTRAST_Pos)        /*!< 0xFFFF0000 */

/******************  Bit definition for display color adjust factor2 register  ******************/
#define DISPLAY_CAF2_SATURATION_Pos             (0)
#define DISPLAY_CAF2_SATURATION_Msk             (0xFFFFFFFFUL )                               /*!< 0x0000FFFF */

/******************  Bit definition for frame v window register  ******************/
#define DISPLAY_FRAME_WIN_HEIGHT_Pos           (0)
#define DISPLAY_FRAME_WIN_HEIGHT_Msk           (0xFFFFUL << DISPLAY_FRAME_WIN_HEIGHT_Pos)     /*!< 0x0000FFFF */
#define DISPLAY_FRAME_WIN_V_WINDOW_BLANK_Pos   (16)
#define DISPLAY_FRAME_WIN_V_WINDOW_BLANK_Msk   (0xFFFFUL << DISPLAY_FRAME_WIN_V_WINDOW_BLANK_Pos)  /*!< 0xFFFF0000 */

/******************  Bit definition for frame h window register  ******************/
#define DISPLAY_FRAME_WIN_WIDTH_Pos            (0)
#define DISPLAY_FRAME_WIN_WIDTH_Msk            (0xFFFFUL << DISPLAY_FRAME_WIN_WIDTH_Pos)      /*!< 0x0000FFFF */
#define DISPLAY_FRAME_WIN_H_WINDOW_BLANK_Pos   (16)
#define DISPLAY_FRAME_WIN_H_WINDOW_BLANK_Msk   (0xFFFFUL << DISPLAY_FRAME_WIN_H_WINDOW_BLANK_Pos)  /*!< 0xFFFF0000 */

/******************************************************************************/
/*                                                                            */
/*                    H264PP                                                  */
/*                                                                            */
/******************************************************************************/
/******************  Bit definition for CTRL register  ******************/
#define H264_COMPRESS_START_Pos                (0)
#define H264_COMPRESS_START_Msk                (0x1UL << H264_COMPRESS_START_Pos)             /*!< 0x00000001 */
#define H264_COMPRESS_START                    H264_COMPRESS_START_Msk                        /*!< . */
#define H264_QUAN_Pos                          (1)
#define H264_QUAN_Msk                          (0x1UL << H264_QUAN_Pos)                       /*!< 0x00000002 */
#define H264_QUAN_FULL_RANGE                   (0x0UL << H264_QUAN_Pos)                       /*!< quantify range, full range. */
#define H264_QUAN_LIMITED_RANGE                (0x1UL << H264_QUAN_Pos)                       /*!< quantify range, limited range. */
#define H264_CB_CR_Pos                         (2)
#define H264_CB_CR_Msk                         (0x3UL << H264_CB_CR_Pos)                      /*!< 0x0000000C */
#define H264_CB_LOW                            (0x0UL << H264_CB_CR_Pos)                      /*!< . */
#define H264_CR_LOW                            (0x1UL << H264_CB_CR_Pos)                      /*!< . */

/******************  Bit definition for H264_HEIGHT_WIDTH register  ******************/
#define H264_WIDTH_Pos                         (0)
#define H264_WIDTH_Msk                         (0xFFFFUL << H264_WIDTH_Pos)                   /*!< 0x0000FFFF */
#define H264_HEIGHT_Pos                        (16)
#define H264_HEIGHT_Msk                        (0xFFFFUL << H264_HEIGHT_Pos)                  /*!< 0xFFFF0000 */

/******************  Bit definition for INTERRUPT_ENABLE register  ******************/
#define H264_INTERRUPT_ENABLE_Pos              (0)
#define H264_INTERRUPT_ENABLE_Msk              (0x1UL << H264_INTERRUPT_ENABLE_Pos)           /*!< 0x00000001 */
#define H264_INTERRUPT_ENABLE                  H264_INTERRUPT_ENABLE_Msk                      /*!< . */

/******************  Bit definition for DONE register  ******************/
#define H264_DONE_Pos                          (0)
#define H264_DONE_Msk                          (0x1UL << H264_DONE_Pos)                       /*!< 0x00000001 */
#define H264_DONE                              H264_DONE_Msk                                  /*!< . */

/******************  Bit definition for TILE_X_Y_SIZE register  ******************/
#define H264_TILE_Y_Pos                        (0)
#define H264_TILE_Y_Msk                        (0xFFFFUL << H264_TILE_Y_Pos)                  /*!< 0x0000FFFF */
#define H264_TILE_X_Pos                        (16)
#define H264_TILE_X_Msk                        (0xFFFFUL << H264_TILE_X_Pos)                  /*!< 0xFFFF0000 */

/******************  Bit definition for TOTAL_TILE_NUM_X_Y register  ******************/
#define H264_TILE_NUM_Y_Pos                    (0)
#define H264_TILE_NUM_Y_Msk                    (0xFFFFUL << H264_TILE_NUM_Y_Pos)              /*!< 0x0000FFFF */
#define H264_TILE_NUM_X_Pos                    (16)
#define H264_TILE_NUM_X_Msk                    (0xFFFFUL << H264_TILE_NUM_X_Pos)              /*!< 0xFFFF0000 */

/******************************************************************************/
/*                                                                            */
/*                    MEM CTRL                                                */
/*                                                                            */
/******************************************************************************/
/******************  Bit definition for STATUS register  ******************/
#define MEM_CTRL_MCSR_STATUS_Pos               (0)
#define MEM_CTRL_MCSR_STATUS_Msk               (0x3UL << MEM_CTRL_MCSR_STATUS_Pos)            /*!< 0x00000003 */
#define MEM_CTRL_MCSR_STATUS_CONFIG            (0x0UL << MEM_CTRL_MCSR_STATUS_Pos)            /*!< . */
#define MEM_CTRL_MCSR_STATUS_READY             (0x1UL << MEM_CTRL_MCSR_STATUS_Pos)            /*!< . */
#define MEM_CTRL_MCSR_STATUS_PAUSED            (0x2UL << MEM_CTRL_MCSR_STATUS_Pos)            /*!< . */
#define MEM_CTRL_MCSR_STATUS_LOW_POWER         (0x3UL << MEM_CTRL_MCSR_STATUS_Pos)            /*!< . */
#define MEM_CTRL_MCSR_MEM_WIDTH_Pos            (2)
#define MEM_CTRL_MCSR_MEM_WIDTH_Msk            (0x3UL << MEM_CTRL_MCSR_MEM_WIDTH_Pos)         /*!< 0x0000000C */
#define MEM_CTRL_MCSR_MEM_WIDTH_16_BIT         (0x0UL << MEM_CTRL_MCSR_MEM_WIDTH_Pos)         /*!< . */
#define MEM_CTRL_MCSR_MEM_WIDTH_32_BIT         (0x1UL << MEM_CTRL_MCSR_MEM_WIDTH_Pos)         /*!< . */
#define MEM_CTRL_MCSR_MEM_WIDTH_64_BIT         (0x2UL << MEM_CTRL_MCSR_MEM_WIDTH_Pos)         /*!< . */
#define MEM_CTRL_MCSR_MEM_TYPE_Pos             (4)
#define MEM_CTRL_MCSR_MEM_TYPE_Msk             (0x7UL << MEM_CTRL_MCSR_MEM_TYPE_Pos)          /*!< 0x00000070 */
#define MEM_CTRL_MCSR_MEM_TYPE_SDR             (0x0UL << MEM_CTRL_MCSR_MEM_TYPE_Pos)          /*!< SDR SDRAM */
#define MEM_CTRL_MCSR_MEM_TYPE_DDR             (0x1UL << MEM_CTRL_MCSR_MEM_TYPE_Pos)          /*!< DDR SDRAM */
#define MEM_CTRL_MCSR_MEM_TYPE_MDDR            (0x3UL << MEM_CTRL_MCSR_MEM_TYPE_Pos)          /*!< Mobile DDR SDRAM */
#define MEM_CTRL_MCSR_MEM_TYPE_EDRAM           (0x2UL << MEM_CTRL_MCSR_MEM_TYPE_Pos)          /*!< eDRAM */
#define MEM_CTRL_MCSR_MEM_CHIPS_Pos            (7)
#define MEM_CTRL_MCSR_MEM_CHIPS_Msk            (0x3UL << MEM_CTRL_MCSR_MEM_CHIPS_Pos)         /*!< 0x00000180 */
#define MEM_CTRL_MCSR_MEM_CHIPS_ONE            (0x0UL << MEM_CTRL_MCSR_MEM_CHIPS_Pos)
#define MEM_CTRL_MCSR_MEM_CHIPS_TWO            (0x1UL << MEM_CTRL_MCSR_MEM_CHIPS_Pos)
#define MEM_CTRL_MCSR_MEM_CHIPS_THREE          (0x2UL << MEM_CTRL_MCSR_MEM_CHIPS_Pos)
#define MEM_CTRL_MCSR_MEM_CHIPS_FOUR           (0x3UL << MEM_CTRL_MCSR_MEM_CHIPS_Pos)
/******************  Bit definition for COMMAND register  ******************/
#define MEM_CTRL_MCCMDR_MEMC_CMD_Pos           (0)
#define MEM_CTRL_MCCMDR_MEMC_CMD_Msk           (0x3UL << MEM_CTRL_MCCMDR_MEMC_CMD_Pos)        /*!< 0x00000007 */
#define MEM_CTRL_MCCMDR_MEMC_CMD_GO            (0x0UL << MEM_CTRL_MCCMDR_MEMC_CMD_Pos)        /*!< . */
#define MEM_CTRL_MCCMDR_MEMC_CMD_SLEEP         (0x1UL << MEM_CTRL_MCCMDR_MEMC_CMD_Pos)        /*!< . */
#define MEM_CTRL_MCCMDR_MEMC_CMD_WAKEUP        (0x2UL << MEM_CTRL_MCCMDR_MEMC_CMD_Pos)        /*!< . */
#define MEM_CTRL_MCCMDR_MEMC_CMD_PAUSE         (0x3UL << MEM_CTRL_MCCMDR_MEMC_CMD_Pos)        /*!< . */
#define MEM_CTRL_MCCMDR_MEMC_CMD_CONFIG        (0x4UL << MEM_CTRL_MCCMDR_MEMC_CMD_Pos)        /*!< . */
#define MEM_CTRL_MCCMDR_MEMC_CMD_ACTIVE_PAUSE  (0x7UL << MEM_CTRL_MCCMDR_MEMC_CMD_Pos)        /*!< . */
/******************  Bit definition for DIRECT COMMAND register  ******************/
#define MEM_CTRL_DCMDR_0_13_ADDR_Pos           (0)
#define MEM_CTRL_DCMDR_0_13_ADDR_Msk           (0x3FFFUL << MEM_CTRL_DCMDR_0_13_ADDR_Pos)     /*!< 0x00003FFF */
#define MEM_CTRL_DCMDR_BANK_ADDR_Pos           (16)
#define MEM_CTRL_DCMDR_BANK_ADDR_Msk           (0x3UL << MEM_CTRL_DCMDR_BANK_ADDR_Pos)        /*!< 0x00030000 */
#define MEM_CTRL_DCMDR_BANK_ADDR_0             (0x0UL << MEM_CTRL_DCMDR_BANK_ADDR_Pos)        /*!< . */
#define MEM_CTRL_DCMDR_BANK_ADDR_1             (0x1UL << MEM_CTRL_DCMDR_BANK_ADDR_Pos)        /*!< . */
#define MEM_CTRL_DCMDR_BANK_ADDR_2             (0x2UL << MEM_CTRL_DCMDR_BANK_ADDR_Pos)        /*!< . */
#define MEM_CTRL_DCMDR_BANK_ADDR_3             (0x3UL << MEM_CTRL_DCMDR_BANK_ADDR_Pos)        /*!< . */
#define MEM_CTRL_DCMDR_MEMCMD_Pos              (18)
#define MEM_CTRL_DCMDR_MMECMD_Msk              (0x3UL << MEM_CTRL_DCMDR_MEMCMD_Pos)           /*!< 0x000C0000 */
#define MEM_CTRL_DCMDR_CHIP_NMBR_Pos           (20)
#define MEM_CTRL_DCMDR_CHIP_NMBR_Msk           (0x3UL << MEM_CTRL_DCMDR_CHIP_NMBR_Pos)        /*!< 0x00300000 */
#define MEM_CTRL_DCMDR_EXT_CMD_Pos             (22)
#define MEM_CTRL_DCMDR_EXT_CMD_Msk             (0x1UL << MEM_CTRL_DCMDR_EXT_CMD_Pos)          /*!< 0x00400000 */
/******************  Bit definition for CONFIGURE register  ******************/
#define MEM_CTRL_MCR_COLUMN_BITS_Pos           (0)
#define MEM_CTRL_MCR_COLUMN_BITS_Msk           (0x7UL << MEM_CTRL_MCR_COLUMN_BITS_Pos)        /*!< 0x00000007 */
#define MEM_CTRL_MCR_COLUMN_BITS_8             (0x0UL << MEM_CTRL_MCR_COLUMN_BITS_Pos)        /*!< . */
#define MEM_CTRL_MCR_COLUMN_BITS_9             (0x1UL << MEM_CTRL_MCR_COLUMN_BITS_Pos)        /*!< . */
#define MEM_CTRL_MCR_COLUMN_BITS_10            (0x2UL << MEM_CTRL_MCR_COLUMN_BITS_Pos)        /*!< . */
#define MEM_CTRL_MCR_COLUMN_BITS_11            (0x3UL << MEM_CTRL_MCR_COLUMN_BITS_Pos)        /*!< . */
#define MEM_CTRL_MCR_COLUMN_BITS_12            (0x4UL << MEM_CTRL_MCR_COLUMN_BITS_Pos)        /*!< . */
#define MEM_CTRL_MCR_ROW_BITS_Pos              (3)
#define MEM_CTRL_MCR_ROW_BITS_Msk              (0x7UL << MEM_CTRL_MCR_ROW_BITS_Pos)           /*!< 0x00000038 */
#define MEM_CTRL_MCR_ROW_BITS_11               (0x0UL << MEM_CTRL_MCR_ROW_BITS_Pos)           /*!< . */
#define MEM_CTRL_MCR_ROW_BITS_12               (0x1UL << MEM_CTRL_MCR_ROW_BITS_Pos)           /*!< . */
#define MEM_CTRL_MCR_ROW_BITS_13               (0x2UL << MEM_CTRL_MCR_ROW_BITS_Pos)           /*!< . */
#define MEM_CTRL_MCR_ROW_BITS_14               (0x3UL << MEM_CTRL_MCR_ROW_BITS_Pos)           /*!< . */
#define MEM_CTRL_MCR_ROW_BITS_15               (0x4UL << MEM_CTRL_MCR_ROW_BITS_Pos)           /*!< . */
#define MEM_CTRL_MCR_ROW_BITS_16               (0x5UL << MEM_CTRL_MCR_ROW_BITS_Pos)           /*!< . */
#define MEM_CTRL_MCR_AP_BIT_Pos                (6)
#define MEM_CTRL_MCR_AP_BIT_Msk                (0x1UL << MEM_CTRL_MCR_AP_BIT_Pos)             /*!< 0x00000040 */
#define MEM_CTRL_MCR_AP_BIT_10                 (0x0UL << MEM_CTRL_MCR_AP_BIT_Pos)             /*!< . */
#define MEM_CTRL_MCR_AP_BIT_8                  (0x1UL << MEM_CTRL_MCR_AP_BIT_Pos)             /*!< . */
#define MEM_CTRL_MCR_PD_PRD_Pos                (7)
#define MEM_CTRL_MCR_PD_PRD_Msk                (0x3FUL << MEM_CTRL_MCR_PD_PRD_Pos)            /*!< 0x00001F80 */
#define MEM_CTRL_MCR_AUTO_PD_Pos               (13)
#define MEM_CTRL_MCR_AUTO_PD_Msk               (0x1UL << MEM_CTRL_MCR_AUTO_PD_Pos)            /*!< 0x00002000 */
#define MEM_CTRL_MCR_STOP_MEM_CLK_Pos          (14)
#define MEM_CTRL_MCR_STOP_MEM_CLK_Msk          (0x1UL << MEM_CTRL_MCR_STOP_MEM_CLK_Pos)       /*!< 0x00004000 */
#define MEM_CTRL_MCR_MEM_BURST_Pos             (15)
#define MEM_CTRL_MCR_MEM_BURST_Msk             (0x7UL << MEM_CTRL_MCR_MEM_BURST_Pos)          /*!< 0x00038000 */
#define MEM_CTRL_MCR_MEM_BURST_1               (0x0UL << MEM_CTRL_MCR_MEM_BURST_Pos)          /*!< . */
#define MEM_CTRL_MCR_MEM_BURST_2               (0x1UL << MEM_CTRL_MCR_MEM_BURST_Pos)          /*!< . */
#define MEM_CTRL_MCR_MEM_BURST_4               (0x2UL << MEM_CTRL_MCR_MEM_BURST_Pos)          /*!< . */
#define MEM_CTRL_MCR_MEM_BURST_8               (0x3UL << MEM_CTRL_MCR_MEM_BURST_Pos)          /*!< . */
#define MEM_CTRL_MCR_MEM_BURST_16              (0x4UL << MEM_CTRL_MCR_MEM_BURST_Pos)          /*!< . */
#define MEM_CTRL_MCR_QOS_M_BITS_Pos            (18)
#define MEM_CTRL_MCR_QOS_M_BITS_Msk            (0x7UL << MEM_CTRL_MCR_QOS_M_BITS_Pos)         /*!< 0x001C0000 */
#define MEM_CTRL_MCR_QOS_M_BITS_ARID_0_3       (0x0UL << MEM_CTRL_MCR_QOS_M_BITS_Pos)         /*!< . */
#define MEM_CTRL_MCR_QOS_M_BITS_ARID_1_4       (0x1UL << MEM_CTRL_MCR_QOS_M_BITS_Pos)         /*!< . */
#define MEM_CTRL_MCR_QOS_M_BITS_ARID_2_5       (0x2UL << MEM_CTRL_MCR_QOS_M_BITS_Pos)         /*!< . */
#define MEM_CTRL_MCR_QOS_M_BITS_ARID_3_6       (0x3UL << MEM_CTRL_MCR_QOS_M_BITS_Pos)         /*!< . */
#define MEM_CTRL_MCR_QOS_M_BITS_ARID_4_7       (0x4UL << MEM_CTRL_MCR_QOS_M_BITS_Pos)         /*!< . */
#define MEM_CTRL_MCR_QOS_M_BITS_ARID_5_8       (0x5UL << MEM_CTRL_MCR_QOS_M_BITS_Pos)         /*!< . */
#define MEM_CTRL_MCR_QOS_M_BITS_ARID_6_9       (0x6UL << MEM_CTRL_MCR_QOS_M_BITS_Pos)         /*!< . */
#define MEM_CTRL_MCR_QOS_M_BITS_ARID_7_10      (0x7UL << MEM_CTRL_MCR_QOS_M_BITS_Pos)         /*!< . */
#define MEM_CTRL_MCR_ACTIVE_CHIPS_Pos          (21)
#define MEM_CTRL_MCR_ACTIVE_CHIPS_Msk          (0x3UL << MEM_CTRL_MCR_ACTIVE_CHIPS_Pos)       /*!< 0x00600000 */
#define MEM_CTRL_MCR_ACTIVE_CHIPS_1            (0x0UL << MEM_CTRL_MCR_ACTIVE_CHIPS_Pos)       /*!< . */
#define MEM_CTRL_MCR_ACTIVE_CHIPS_2            (0x1UL << MEM_CTRL_MCR_ACTIVE_CHIPS_Pos)       /*!< . */
#define MEM_CTRL_MCR_ACTIVE_CHIPS_3            (0x2UL << MEM_CTRL_MCR_ACTIVE_CHIPS_Pos)       /*!< . */
#define MEM_CTRL_MCR_ACTIVE_CHIPS_4            (0x3UL << MEM_CTRL_MCR_ACTIVE_CHIPS_Pos)       /*!< . */
#define MEM_CTRL_MCR_FP_EN_Pos                 (23)
#define MEM_CTRL_MCR_FP_EN_Msk                 (0x1UL << MEM_CTRL_MCR_FP_EN_Pos)              /*!< 0x00800000 */
#define MEM_CTRL_MCR_FP_EN                     MEM_CTRL_MCR_FP_EN_Msk
#define MEM_CTRL_MCR_FP_TIME_Pos               (24)
#define MEM_CTRL_MCR_FP_TIME_Msk               (0x7FUL << MEM_CTRL_MCR_FP_TIME_Pos)           /*!< 0x7F000000 */
#define MEM_CTRL_MCR_SR_EN_Pos                 (31)
#define MEM_CTRL_MCR_SR_EN_Msk                 (0x1UL << MEM_CTRL_MCR_SR_EN_Pos)              /*!< 0x80000000 */
/******************  Bit definition for REFRESH PERIOD register  ******************/
#define MEM_CTRL_RPR_PERIOD_Pos                (0)
#define MEM_CTRL_RPR_PERIOD_Msk                (0x7FFFUL << MEM_CTRL_RPR_PERIOD_Pos)          /*!< 0x00007FFF */
/******************  Bit definition for CAS LATENCY register  ******************/
#define MEM_CTRL_CLR_CAS_HALF_CYCLE_Pos        (0)
#define MEM_CTRL_CLR_CAS_HALF_CYCLE_Msk        (0x1UL << MEM_CTRL_CLR_CAS_HALF_CYCLE_Pos)     /*!< 0x00000001 */
#define MEM_CTRL_CLR_CAS_LATENCY_Pos           (1)
#define MEM_CTRL_CLR_CAS_LATENCY_Msk           (0x7UL << MEM_CTRL_CLR_CAS_LATENCY_Pos)        /*!< 0x0000000E */
/******************  Bit definition for T_MRD register  ******************/
#define MEM_CTRL_TMRDR_MRD_Pos                 (0)
#define MEM_CTRL_TMRDR_MRD_Msk                 (0x3FUL << MEM_CTRL_TMRDR_MRD_Pos)             /*!< 0x0000003F */
/******************  Bit definition for T_RAS register  ******************/
#define MEM_CTRL_TRASR_RAS_Pos                 (0)
#define MEM_CTRL_TRASR_RAS_Msk                 (0xFUL << MEM_CTRL_TRASR_RAS_Pos)              /*!< 0x0000000F */
/******************  Bit definition for T_RC register  ******************/
#define MEM_CTRL_TRCR_RC_Pos                   (0)
#define MEM_CTRL_TRCR_RC_Msk                   (0xFUL << MEM_CTRL_TRCR_RC_Pos)                /*!< 0x0000000F */
/******************  Bit definition for T_RCD register  ******************/
#define MEM_CTRL_TRCDR_RCD_Pos                 (0)
#define MEM_CTRL_TRCDR_RCD_Msk                 (0x7UL << MEM_CTRL_TRCDR_RCD_Pos)              /*!< 0x00000007 */
#define MEM_CTRL_TRCDR_SCHEDULE_RCD_Pos        (3)
#define MEM_CTRL_TRCDR_SCHEDULE_RCD_Msk        (0x7UL << MEM_CTRL_TRCDR_SCHEDULE_RCD_Pos)     /*!< 0x00000038 */
/******************  Bit definition for T_RFC register  ******************/
#define MEM_CTRL_TRFCR_RFC_Pos                 (0)
#define MEM_CTRL_TRFCR_RFC_Msk                 (0x1FUL << MEM_CTRL_TRFCR_RFC_Pos)             /*!< 0x0000001F */
#define MEM_CTRL_TRFCR_SCHEDULE_RFC_Pos        (5)
#define MEM_CTRL_TRFCR_SCHEDULE_RFC_Msk        (0x1FUL << MEM_CTRL_TRFCR_SCHEDULE_RFC_Pos)    /*!< 0x000003E0 */
/******************  Bit definition for T_RP register  ******************/
#define MEM_CTRL_TRPR_RP_Pos                   (0)
#define MEM_CTRL_TRPR_RP_Msk                   (0x7UL << MEM_CTRL_TRPR_RP_Pos)                /*!< 0x00000007 */
#define MEM_CTRL_TRPR_SCHEDULE_RP_Pos          (5)
#define MEM_CTRL_TRPR_SCHEDULE_RP_Msk          (0x7UL << MEM_CTRL_TRPR_SCHEDULE_RP_Pos)       /*!< 0x00000038 */
/******************  Bit definition for T_RRD register  ******************/
#define MEM_CTRL_TRRDR_RRD_Pos                 (0)
#define MEM_CTRL_TRRDR_RRD_Msk                 (0xFUL << MEM_CTRL_TRRDR_RRD_Pos)              /*!< 0x0000000F */
/******************  Bit definition for T_WR register  ******************/
#define MEM_CTRL_TWRR_WR_Pos                   (0)
#define MEM_CTRL_TWRR_WR_Msk                   (0x7UL << MEM_CTRL_TWRR_WR_Pos)                /*!< 0x00000007 */
/******************  Bit definition for T_WTR register  ******************/
#define MEM_CTRL_TWTRR_WTR_Pos                 (0)
#define MEM_CTRL_TWTRR_WTR_Msk                 (0x7UL << MEM_CTRL_TWTRR_WTR_Pos)              /*!< 0x00000007 */
/******************  Bit definition for T_XP register  ******************/
#define MEM_CTRL_TXPR_XP_Pos                   (0)
#define MEM_CTRL_TXPR_XP_Msk                   (0xFFUL << MEM_CTRL_TXPR_XP_Pos)               /*!< 0x000000FF */
/******************  Bit definition for T_XSR register  ******************/
#define MEM_CTRL_TXSRR_XSR_Pos                 (0)
#define MEM_CTRL_TXSRR_XSR_Msk                 (0xFFUL << MEM_CTRL_TXSRR_XSR_Pos)             /*!< 0x000000FF */
/******************  Bit definition for T_ESR register  ******************/
#define MEM_CTRL_TESRR_ESR_Pos                 (0)
#define MEM_CTRL_TESRR_ESR_Msk                 (0xFFUL << MEM_CTRL_TESRR_ESR_Pos)             /*!< 0x000000FF */
/******************  Bit definition for MEM CFG2 register  ******************/
#define MEM_CTRL_MCFG2R_SYNC_Pos               (0)
#define MEM_CTRL_MCFG2R_SYNC_Msk               (0x1UL << MEM_CTRL_MCFG2R_SYNC_Pos)            /*!< 0x00000001 */
#define MEM_CTRL_MCFG2R_A_GT_M_SYNC_Pos        (1)
#define MEM_CTRL_MCFG2R_A_GT_M_SYNC_Msk        (0x1UL << MEM_CTRL_MCFG2R_A_GT_M_SYNC_Pos)     /*!< 0x00000002 */
#define MEM_CTRL_MCFG2R_DQM_INIT_Pos           (2)
#define MEM_CTRL_MCFG2R_DQM_INIT_Msk           (0x1UL << MEM_CTRL_MCFG2R_DQM_INIT_Pos)        /*!< 0x00000004 */
#define MEM_CTRL_MCFG2R_CKE_INIT_Pos           (3)
#define MEM_CTRL_MCFG2R_CKE_INIT_Msk           (0x1UL << MEM_CTRL_MCFG2R_CKE_INIT_Pos)        /*!< 0x00000008 */
#define MEM_CTRL_MCFG2R_MEM_WIDTH_Pos          (4)
#define MEM_CTRL_MCFG2R_MEM_WIDTH_Msk          (0x3UL << MEM_CTRL_MCFG2R_MEM_WIDTH_Pos)       /*!< 0x00000030 */
#define MEM_CTRL_MCFG2R_MEM_WIDTH_16_BIT       (0x0UL << MEM_CTRL_MCFG2R_MEM_WIDTH_Pos)       /*!< . */
#define MEM_CTRL_MCFG2R_MEM_WIDTH_32_BIT       (0x1UL << MEM_CTRL_MCFG2R_MEM_WIDTH_Pos)       /*!< . */
#define MEM_CTRL_MCFG2R_MEM_WIDTH_64_BIT       (0x2UL << MEM_CTRL_MCFG2R_MEM_WIDTH_Pos)       /*!< . */
#define MEM_CTRL_MCFG2R_MEM_TYPE_Pos           (6)
#define MEM_CTRL_MCFG2R_MEM_TYPE_Msk           (0x7UL << MEM_CTRL_MCFG2R_MEM_TYPE_Pos)        /*!< 0x000001C0 */
#define MEM_CTRL_MCFG2R_MEM_TYPE_SDR           (0x0UL << MEM_CTRL_MCFG2R_MEM_TYPE_Pos)        /*!< . */
#define MEM_CTRL_MCFG2R_MEM_TYPE_DDR           (0x1UL << MEM_CTRL_MCFG2R_MEM_TYPE_Pos)        /*!< . */
#define MEM_CTRL_MCFG2R_MEM_TYPE_EDRAM         (0x2UL << MEM_CTRL_MCFG2R_MEM_TYPE_Pos)        /*!< . */
#define MEM_CTRL_MCFG2R_MEM_TYPE_LPDDR         (0x3UL << MEM_CTRL_MCFG2R_MEM_TYPE_Pos)        /*!< . */
#define MEM_CTRL_MCFG2R_RD_DELAY_Pos           (9)
#define MEM_CTRL_MCFG2R_RD_DELAY_Msk           (0x3UL << MEM_CTRL_MCFG2R_RD_DELAY_Pos)        /*!< 0x00000600 */
#define MEM_CTRL_MCFG2R_RD_DELAY_0             (0x0UL << MEM_CTRL_MCFG2R_RD_DELAY_Pos)        /*!< . */
#define MEM_CTRL_MCFG2R_RD_DELAY_1             (0x1UL << MEM_CTRL_MCFG2R_RD_DELAY_Pos)        /*!< . */
#define MEM_CTRL_MCFG2R_RD_DELAY_2             (0x2UL << MEM_CTRL_MCFG2R_RD_DELAY_Pos)        /*!< . */
/******************  Bit definition for MEM CFG3 register  ******************/
#define MEM_CTRL_MCFG3R_MAX_OUT_REFS_Pos       (0)
#define MEM_CTRL_MCFG3R_MAX_OUT_REFS_Msk       (0x7UL << MEM_CTRL_MCFG3R_MAX_OUT_REFS_Pos)    /*!< 0x00000007 */
#define MEM_CTRL_MCFG3R_PRESCALE_Pos           (3)
#define MEM_CTRL_MCFG3R_PRESCALE_Msk           (0x3FFUL << MEM_CTRL_MCFG3R_PRESCALE_Pos)      /*!< 0x00001FF8 */
/******************  Bit definition for USER STATUS register  ******************/
#define MEM_CTRL_USR_INIT_STATUS_Pos           (0)
#define MEM_CTRL_USR_INIT_STATUS_Msk           (0x1UL << MEM_CTRL_USR_INIT_STATUS_Pos)        /*!< 0x00000001 */
#define MEM_CTRL_USR_INIT_DONE                 (0x1UL << MEM_CTRL_USR_INIT_STATUS_Pos)
/******************  Bit definition for USER CFG register  ******************/
#define MEM_CTRL_UCR_POWER_CFG_Pos             (0)
#define MEM_CTRL_UCR_POWER_CFG_Msk             (0x1UL << MEM_CTRL_UCR_POWER_CFG_Pos)          /*!< 0x00000001 */
#define MEM_CTRL_UCR_POWER_DOWN                (0x0UL << MEM_CTRL_UCR_POWER_CFG_Pos)
#define MEM_CTRL_UCR_POWER_UP                  (0x1UL << MEM_CTRL_UCR_POWER_CFG_Pos)

#ifdef __cplusplus
}
#endif

#endif  /* __GC9005_H__ */
