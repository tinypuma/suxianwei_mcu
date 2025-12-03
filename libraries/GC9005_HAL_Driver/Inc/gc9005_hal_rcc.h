/**
  ******************************************************************************
  * @file    gc9005_hal_rcc.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-18
  * @brief   This file contains all the functions prototypes for the RCC
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_RCC_H__
#define __GC9005_HAL_RCC_H__

#ifdef __cplusplus
 extern "C" {
#endif

 /* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_RCC_MODULE_ENABLED

#if (defined CPU0_BOOTLOADER)
#define __HAL_RCC_DRIVER_ATTRIBUTE              __attribute__((used, section(HAL_CONFIG_SECTION_DLM_RAM), optimize(0)))
#else
#define __HAL_RCC_DRIVER_ATTRIBUTE              __attribute__((optimize(0)))
#endif

enum
{
	RCC_DISP_PLL_LOCKOUT = 0x00010000,
	RCC_DISP_PLL_PDRST = 0x00008000,
	RCC_DISP_PLL_BP = 0x00004000,
	RCC_DISP_PLL_OD	= 0x00003000,
	RCC_DISP_PLL_N = 0x00000f00,
	RCC_DISP_PLL_M = 0x000000ff,
	
	RCC_DDR_PLL_LOCKOUT = 0x00010000,
	RCC_DDR_PLL_PDRST = 0x00008000,
	RCC_DDR_PLL_BP = 0x00004000,
	RCC_DDR_PLL_OD	= 0x00003000,
	RCC_DDR_PLL_N = 0x00000f00,
	RCC_DDR_PLL_M = 0x000000ff,
	
	RCC_AUD_PLL_LOCKOUT = 0x00010000,
	RCC_AUD_PLL_PDRST = 0x00008000,
	RCC_AUD_PLL_BP = 0x00004000,
	RCC_AUD_PLL_OD	= 0x00003000,
	RCC_AUD_PLL_N = 0x00000f00,
	RCC_AUD_PLL_M = 0x000000ff,
	
	RCC_SYS_PLL_LOCKOUT = 0x00010000,
	RCC_SYS_PLL_PDRST = 0x00008000,
	RCC_SYS_PLL_BP = 0x00004000,
	RCC_SYS_PLL_OD	= 0x00003000,
	RCC_SYS_PLL_N = 0x00000f00,
	RCC_SYS_PLL_M = 0x000000ff,
	
	RCC_DDR_CLK_EN = 0x00000001,
	
	RCC_AUD_CLK_EN = 0x00000001,
	
	RCC_DISP_PRES1 = 0x00000008,
	RCC_DISP_PRES0 = 0x00000007,
	
	RCC_I2S_DIV2 = 0x000000e0,
	RCC_I2S_DIV1 = 0x0000001c,
	RCC_I2S_DIV0 = 0x00000003,
	RCC_I2S_DIV2_SHIFT = 5,
	RCC_I2S_DIV1_SHIFT = 2,
	RCC_I2S_DIV0_SHIFT = 0,
	
	RCC_SYS_CLK_EN = 0x00000010,
	RCC_SYS_CLK_SEL = 0x00000001,
	
	RCC_FD_CAN0_FD_EN = 0x00000010,
	RCC_FD_CAN0_PRES = 0x00000006,
	RCC_FD_CAN0_CLK_EN = 0x00000001,
	
	RCC_FD_CAN1_FD_EN = 0x00000010,
	RCC_FD_CAN1_PRES = 0x00000006,
	RCC_FD_CAN1_CLK_EN = 0x00000001,
	
	RCC_H264_PRES = 0x00000006,
	RCC_H264_CLK_EN = 0x00000001,
	
	RCC_GPU_PRES = 0x00000003,
	
	RCC_CPU0_DBG_CLK_EN = 0x00000004,
	RCC_CPU0_PRES = 0x00000003,
	
	RCC_CPU1_CLK_EN = 0x00000001,
	
	RCC_QSPI_PRES = 0x00000006,
	RCC_QSPI_CLK_EN = 0x00000001,
	
	RCC_CLK48_PRES = 0x00000003,
	
	RCC_SD_ICS = 0x00000020,
	RCC_SD_DUALBUFFER = 0x00000010,
	RCC_SD_CLK_EN = 0x00000001,
	
	RCC_USB_VBUSVAL = 0x00000080,
	RCC_USB_VBUSSES = 0x00000040,
	RCC_USB_VBUSLO = 0x00000020,
	RCC_USB_USB_CID = 0x00000010,
	RCC_USB_CLK_EN = 0x00000001,
	
	RCC_GMAC_PTP_PRES = 0x00000006,
	RCC_GMAC_PTP_CLK_EN = 0x00000001,
	
	RCC_SPI0_PRES = 0x00000007,
	RCC_SPI1_PRES = 0x00000007,
	RCC_SPI2_PRES = 0x00000007,
	RCC_SPI3_PRES = 0x00000007,
	RCC_SPI4_PRES = 0x00000007,
	
	RCC_I2C0_PRE = 0x0000000e,
	RCC_I2C0_CLKEN = 0x00000001,
	
	RCC_I2C1_PRE = 0x0000000e,
	RCC_I2C1_CLKEN = 0x00000001,
	
	RCC_I2C2_PRE = 0x0000000e,
	RCC_I2C2_CLKEN = 0x00000001,
	
	RCC_I2C3_PRE = 0x0000000e,
	RCC_I2C3_CLKEN = 0x00000001,
	
	RCC_NO_DLA_RAM = 0x00000001,
	
	RCC_CAN2_CLKEN = 0x00000001,
	
	RCC_CAN3_CLKEN = 0x00000001,
	
	RCC_CPU1_NMI = 0x00000001,
	
	RCC_CLKOUT_PRES = 0x00000007,
	
	RCC_CLKOUT_SEL = 0x0000001f,
	
	RCC_SW_RSTN = 0x80000000,
	RCC_CPU1_RSTN = 0x40000000,
	RCC_DC_RSTN = 0x00100000,
	RCC_CAN3_RSTN = 0x00080000,
	RCC_CAN2_RSTN = 0x00040000,
	RCC_I2C3_RSTN = 0x00020000,
	RCC_I2C2_RSTN = 0x00010000,
	RCC_I2C1_RSTN = 0x00008000,
	RCC_I2C0_RSTN = 0x00004000,
	RCC_DISP_RSTN = 0x00002000,
	RCC_SPI4_RSTN = 0x00001000,
	RCC_SPI3_RSTN = 0x00000800,
	RCC_SPI2_RSTN = 0x00000400,
	RCC_SPI1_RSTN = 0x00000200,
	RCC_SPI0_RSTN = 0x00000100,
	RCC_USB_RSTN = 0x00000080,
	RCC_SD_RSTN = 0x00000040,
	RCC_QSPI_RSTN = 0x00000020,
	RCC_H264_RSTN = 0x00000010,
	RCC_FD_CAN1_RSTN = 0x00000008,
	RCC_FD_CAN0_RSTN = 0x00000004,
	RCC_I2S_RSTN = 0x00000002,
	RCC_DDR_RSTN = 0x00000001,
	
	RCC_ROM_PGEN = 0x00000001,
	
	RCC_WDG_SPEED_UP = 0x00000001,
};

#define CPU0_CLK_DIV_2 0x00000000
#define CPU0_CLK_DIV_3 0x00000001
#define CPU0_CLK_DIV_4 0x00000002
#define CPU0_CLK_DIV_6 0x00000003

#define RCC_QSPI_CLK_DIV4   0x00000000
#define RCC_QSPI_CLK_DIV6   0x00000001
#define RCC_QSPI_CLK_DIV8   0x00000002
#define RCC_QSPI_CLK_DIV10  0x00000003

#define RCC_PLL_FREQ0       720000000
#define RCC_PLL_FREQ1       960000000
#define RCC_PLL_FREQ2       1200000000
#define RCC_PLL_FREQ3       1440000000

#define RCC_HSE_Frequency ((uint32_t)0x016e3600) //24000000
#define RCC_LSI_Frequency ((uint32_t)0x00008000) //32768

#define RCC_SYSCLK_Source_HSE ((uint32_t)0)//24MHz 外部高速晶体振荡器(HOSC)
#define RCC_SYSCLK_Source_PLL ((uint32_t)1)//内部锁相环倍频时钟(PLL)

#define I2C0_CLK_ON  RCC->I2C0_CTRL |= RCC_I2C0_CLKEN
#define I2C1_CLK_ON  RCC->I2C1_CTRL |= RCC_I2C1_CLKEN
#define I2C2_CLK_ON  RCC->I2C2_CTRL |= RCC_I2C2_CLKEN
#define I2C3_CLK_ON  RCC->I2C3_CTRL |= RCC_I2C3_CLKEN
#define I2C0_CLK_OFF RCC->I2C0_CTRL &= ~RCC_I2C0_CLKEN
#define I2C1_CLK_OFF RCC->I2C1_CTRL &= ~RCC_I2C1_CLKEN
#define I2C2_CLK_OFF RCC->I2C2_CTRL &= ~RCC_I2C2_CLKEN
#define I2C3_CLK_OFF RCC->I2C3_CTRL &= ~RCC_I2C3_CLKEN

#define __HAL_RCC_CANFD0_SET_PRES(_PRES_)   MODIFY_REG(RCC->FD_CAN0_CTRL, RCC_FD_CAN0_CTRL_PRES_Msk, \
                                                      ((_PRES_) << RCC_FD_CAN0_CTRL_PRES_Pos))
#define __HAL_RCC_CANFD1_SET_PRES(_PRES_)   MODIFY_REG(RCC->FD_CAN1_CTRL, RCC_FD_CAN1_CTRL_PRES_Msk, \
                                                      ((_PRES_) << RCC_FD_CAN1_CTRL_PRES_Pos))

#define __HAL_RCC_CANFD0_FD_ENABLE()    SET_BIT(RCC->FD_CAN0_CTRL, RCC_FD_CAN0_CTRL_FD_EN)
#define __HAL_RCC_CANFD1_FD_ENABLE()    SET_BIT(RCC->FD_CAN1_CTRL, RCC_FD_CAN1_CTRL_FD_EN)
#define __HAL_RCC_CANFD0_FD_DISABLE()   CLEAR_BIT(RCC->FD_CAN0_CTRL, RCC_FD_CAN0_CTRL_FD_EN)
#define __HAL_RCC_CANFD1_FD_DISABLE()   CLEAR_BIT(RCC->FD_CAN1_CTRL, RCC_FD_CAN1_CTRL_FD_EN)

#define __HAL_RCC_CANFD0_CLK_ENABLE()    SET_BIT(RCC->FD_CAN0_CTRL, RCC_FD_CAN0_CTRL_CLK_EN)
#define __HAL_RCC_CANFD1_CLK_ENABLE()    SET_BIT(RCC->FD_CAN1_CTRL, RCC_FD_CAN1_CTRL_CLK_EN)
#define __HAL_RCC_CANFD0_CLK_DISABLE()   CLEAR_BIT(RCC->FD_CAN0_CTRL, RCC_FD_CAN0_CTRL_CLK_EN)
#define __HAL_RCC_CANFD1_CLK_DISABLE()   CLEAR_BIT(RCC->FD_CAN1_CTRL, RCC_FD_CAN1_CTRL_CLK_EN)

#define __HAL_RCC_CAN0_CLK_ENABLE()      SET_BIT(RCC->CAN0_CTRL, RCC_CAN0_CTRL_CLKEN)
#define __HAL_RCC_CAN1_CLK_ENABLE()      SET_BIT(RCC->CAN1_CTRL, RCC_CAN1_CTRL_CLKEN)
#define __HAL_RCC_CAN0_CLK_DISABLE()     CLEAR_BIT(RCC->CAN0_CTRL, RCC_CAN0_CTRL_CLKEN)
#define __HAL_RCC_CAN1_CLK_DISABLE()     CLEAR_BIT(RCC->CAN1_CTRL, RCC_CAN1_CTRL_CLKEN)


#define __HAL_RCC_DDR_CLK_ON()  (RCC->DDR_CTRL |=  RCC_DDR_CLK_EN)
#define __HAL_RCC_DDR_CLK_OFF() (RCC->DDR_CTRL &= ~RCC_DDR_CLK_EN)

/* define APB_to_SPI_PER_DIV */
#define   APBtoSPI_PRE_DIV1       (0x0)
#define   APBtoSPI_PRE_DIV2       (0x1)
#define   APBtoSPI_PRE_DIV4       (0x2)
#define   APBtoSPI_PRE_DIV8       (0x3)
#define   APBtoSPI_PRE_DIV16      (0x4)
#define   APBtoSPI_PRE_DIV32      (0x5)
#define   APBtoSPI_PRE_DIV64      (0x6)
#define   APBtoSPI_PRE_DIV128     (0x7)
enum RCC_Disp_Pre
{
    RCC_Disp_Pre_1,
    RCC_Disp_Pre_2,
    RCC_Disp_Pre_4,
    RCC_Disp_Pre_8,
    RCC_Disp_Pre_16,
    RCC_Disp_Pre_32,
    RCC_Disp_Pre_64,
    RCC_Disp_Pre_128,
};

/* define APB_to_ADC_PER_DIV */
#define   APBtoADC_PRE_DIV1       (0x0)
#define   APBtoADC_PRE_DIV2       (0x1)
#define   APBtoADC_PRE_DIV4       (0x2)
#define   APBtoADC_PRE_DIV8       (0x3)
#define   APBtoADC_PRE_DIV16      (0x4)
#define   APBtoADC_PRE_DIV32      (0x5)
#define   APBtoADC_PRE_DIV64      (0x6)
#define   APBtoADC_PRE_DIV128     (0x7)

void HAL_RCC_SYSCLKConfig(uint32_t RCC_SYSCLKSource);
void HAL_RCC_DispConfig(uint32_t m, uint32_t n, uint32_t od, enum RCC_Disp_Pre pre);
uint32_t HAL_RCC_GetSYSCLKSource(void);
void HAL_RCC_CPUCLKConfig(uint32_t CLK_Div);
void HAL_RCC_USBCLKConfig(uint32_t CLK_Div);
void HAL_RCC_PCLKConfig(uint32_t CLK_Div);
void HAL_RCC_SetCLK48(void);
void HAL_RCC_PCLKEnable(FunctionalState NewState);
uint32_t HAL_RCC_GetAPBClock(void);
uint32_t HAL_RCC_GetSYSCLK(void);
void HAL_RCC_DDRCLKConfig(void);
uint32_t HAL_RCC_GetCPUFreq(void);
uint32_t HAL_RCC_GetPCLK1Freq(void);
uint32_t HAL_RCC_GetPCLK2Freq(void);


#define HAL_RCC_SystemReset()           (RCC->RSTN_CTRL &= (~RCC_RSTN_CTRL_SW))

#define __HAL_RCC_SDIO_CLK_ENABLE()     (RCC->SD_CTRL |= 0x000F0001)
#define __HAL_RCC_SDIO0_DELAY_ENABLE()  (RCC->SD_CTRL |= 0x00030000)
#define __HAL_RCC_SDIO0_DELAY_DISABLE() (RCC->SD_CTRL &= ~0x00030000)
#define __HAL_RCC_SDIO1_DELAY_ENABLE()  (RCC->SD_CTRL |= 0x000C0000)
#define __HAL_RCC_SDIO1_DELAY_DISABLE() (RCC->SD_CTRL &= ~0x000C0000)

#define __HAL_RCC_I2S_SET_DIV(DIV0, DIV1, DIV2) \
        MODIFY_REG(RCC->I2S_CTRL, RCC_I2S_CTRL_DIV2_Msk | RCC_I2S_CTRL_DIV1_Msk | RCC_I2S_CTRL_DIV0_Msk, \
                ((DIV2) << RCC_I2S_CTRL_DIV2_Pos) | ((DIV1) << RCC_I2S_CTRL_DIV1_Pos) | ((DIV0) << RCC_I2S_CTRL_DIV0_Pos))

#define __HAL_RCC_DDR_CLK_ENABLE()  (RCC->DDR_CTRL |= RCC_DDR_CTRL_CLK_EN)

#define __HAL_RCC_I2C0_CLK_ENABLE()     (RCC->I2C0_CTRL |= RCC_I2C0_CTRL_CLKEN)
#define __HAL_RCC_I2C1_CLK_ENABLE()     (RCC->I2C1_CTRL |= RCC_I2C1_CTRL_CLKEN)
#define __HAL_RCC_I2C2_CLK_ENABLE()     (RCC->I2C2_CTRL |= RCC_I2C2_CTRL_CLKEN)
#define __HAL_RCC_I2C3_CLK_ENABLE()     (RCC->I2C3_CTRL |= RCC_I2C3_CTRL_CLKEN)

#define __HAL_RCC_QSPI_CLK_ENABLE()     (RCC->QSPI_CTRL |= RCC_QSPI_CTRL_CLK_EN)
#define __HAL_RCC_QSPI_SET_PRES(PRES)   (MODIFY_REG(RCC->QSPI_CTRL, RCC_QSPI_CTRL_PRES_Msk, (PRES) << RCC_QSPI_CTRL_PRES_Pos))

#define PLL_CLK_720M                    720000000
#define PLL_CLK_960M                    960000000
#define PLL_CLK_1200M                   1200000000
#define PLL_CLK_1440M                   1440000000
uint32_t HAL_RCC_GetPLLCLKFreq(void);

void HAL_RCC_Init_SYSPLL_DDRPLL(void);
void HAL_RCC_DISPCLKConfig(void);
void HAL_RCC_DISPCLKConfigEx(uint32_t m, uint32_t n, uint32_t od);
void HAL_RCC_SetDISPCLK(uint32_t pre);
void HAL_RCC_EnableCPU1CLK(void);
void HAL_RCC_DisableCPU1CLK(void);
void HAL_RCC_Set_No_DLA_RAM(uint8_t arg);
void HAL_RCC_ResetDDR(void);
void HAL_RCC_ResetI2S(void);
void HAL_RCC_ResetCANFD0(void);
void HAL_RCC_ResetCANFD1(void);
void HAL_RCC_ResetH264(void);
void HAL_RCC_ResetQSPI(void);
void HAL_RCC_ResetSD(void);
void HAL_RCC_ResetUSB(void);
void HAL_RCC_ResetSPI0(void);
void HAL_RCC_ResetSPI1(void);
void HAL_RCC_ResetSPI2(void);
void HAL_RCC_ResetSPI3(void);
void HAL_RCC_ResetSPI4(void);
void HAL_RCC_ResetDISP(void);
void HAL_RCC_ResetI2C0(void);
void HAL_RCC_ResetI2C1(void);
void HAL_RCC_ResetI2C2(void);
void HAL_RCC_ResetI2C3(void);
void HAL_RCC_ResetCAN0(void);
void HAL_RCC_ResetCAN1(void);
void HAL_RCC_ResetDC(void);
void HAL_RCC_ResetUSB1(void);
void HAL_RCC_ResetUSB2(void);
void HAL_RCC_ResetCPU1SYS(void);
void HAL_RCC_ResetWDG(void);
void HAL_RCC_SetADC0PreDiv(uint32_t div);
void HAL_RCC_SetADC1PreDiv(uint32_t div);
void HAL_RCC_SetSPI0PreDiv(uint32_t div);
void HAL_RCC_SetSPI1PreDiv(uint32_t div);
void HAL_RCC_SetSPI2PreDiv(uint32_t div);
void HAL_RCC_SetSPI3PreDiv(uint32_t div);
void HAL_RCC_SetSPI4PreDiv(uint32_t div);
void RCC_QSPICLKConfig(uint32_t CLK_Div);
void HAL_RCC_EnableH264CLK(void);
void HAL_RCC_SetH264PreDiv(uint32_t div);
void HAL_RCC_EnableUSB1CLK(void);
void HAL_RCC_EnableUSB2CLK(void);
void HAL_RCC_DisableUSB2CLK(void);
uint32_t HAL_RCC_GetAHBClock(void);
uint32_t HAL_RCC_GetCANFDCLKFreq(uint8_t div);
uint32_t HAL_RCC_GetFreqofSource(uint16_t source);

typedef enum
{
    I2S_DIV0_7 = 0x0UL,
    I2S_DIV0_13,
    I2S_DIV0_16,
    I2S_DIV0_17,
    I2S_DIV_Invalid = 0xFF,
}I2S_DIV0_TypeDef;
typedef enum
{
    I2S_DIV1_1 = 0x0UL,
    I2S_DIV1_2,
    I2S_DIV1_3,
    I2S_DIV1_5,
    I2S_DIV1_7,
    I2S_DIV1_9,
    I2S_DIV1_11,
    I2S_DIV1_13,
}I2S_DIV1_TypeDef;
typedef enum
{
    I2S_DIV2_1 = 0x0UL,
    I2S_DIV2_2,
    I2S_DIV2_3,
    I2S_DIV2_4,
    I2S_DIV2_5,
    I2S_DIV2_6,
    I2S_DIV2_7,
    I2S_DIV2_8,
}I2S_DIV2_TypeDef;
void HAL_RCC_ConfigI2SCLK(uint32_t audioFreq, uint32_t byte_cycles);
HAL_StatusTypeDef HAL_RCC_ConfigSPICLK(uint8_t id, uint32_t hz, uint16_t *cpsdvr, uint16_t *scr);
#ifdef CHIP_100PINS
/* BGA100:
 * 0: all
 * group 1: PB24/25
 * group 2: PB26/27
 * group 3: PB28/29
 * */
void HAL_RCC_EnableCodecGroup(uint8_t group);
void HAL_RCC_DisableCodecGroup(uint8_t group);
#endif /* CHIP_100PINS */

#endif /* HAL_RCC_MODULE_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_RCC_H__ */
