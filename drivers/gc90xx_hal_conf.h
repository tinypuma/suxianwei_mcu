/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-07-25     huyt         the first version
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC90XX_HAL_CONF_H__
#define __GC90XX_HAL_CONF_H__

#ifdef __cplusplus
 extern "C" {
#endif

#include "gc90xx_cpu_core.h"

#define HAL_CONFIG_SECTION_DLM_RAM      ".initstage2"
#if (defined CPU0_BOOTLOADER)
#define __INIT_STAGE1      __attribute__((used, section(".initstage1")))
#define __INIT_STAGE2      __attribute__((used, section(".initstage2")))
#define __DRAMCACHE_CODE   __attribute__((used, section(".dramcachecode")))
#else
#define __INIT_STAGE1
#define __INIT_STAGE2
#define __DRAMCACHE_CODE
#endif

#define __RCC_INIT         __INIT_STAGE2
#define __DDR_INIT         __INIT_STAGE2
/* ########################## Module Selection ############################## */
/**
  * @brief This is the list of modules to be used in the HAL driver
  */

#define HAL_MODULE_ENABLED
#define HAL_SOFT_LIBC_MODULE_ENABLED
#define HAL_CANFD_MODULE_ENABLED
#define HAL_TIM_MODULE_ENABLED
#define HAL_CAN_MODULE_ENABLED
#define HAL_EFUSE_MODULE_ENABLED
#define HAL_GPIO_MODULE_ENABLED
#define HAL_I2C_MODULE_ENABLED
#define HAL_UART_MODULE_ENABLED
#define HAL_SPI_MODULE_ENABLED
#define HAL_QSPI_MODULE_ENABLED
//#define HAL_QSPI_FLASH_MODULE_ENABLED
#define HAL_I2S_MODULE_ENABLED
#define HAL_ADC_MODULE_ENABLED
#define HAL_CODEC_MODULE_ENABLED
#define HAL_WDT_MODULE_ENABLED
#define HAL_RTC_MODULE_ENABLED
#define HAL_PMU_MODULE_ENABLED
#define HAL_ETH_MODULE_ENABLED
#define HAL_SHAREDRAM_MODULE_ENABLED
#define HAL_RCC_MODULE_ENABLED
#define HAL_SDMMC_MODULE_ENABLED
#define HAL_SD_MODULE_ENABLED
#define HAL_MMC_MODULE_ENABLED
#define HAL_DMA_MODULE_ENABLED
//#define HAL_SXDLA_MODULE_ENABLED
#define HAL_MIPI_MODULE_ENABLED
#define HAL_GPE_MODULE_ENABLED
#define HAL_DISPLAY_MODULE_ENABLED
#define HAL_VIDEOCAP_MODULE_ENABLED
#define HAL_H264PP_MODULE_ENABLED
#define HAL_DDR_MODULE_ENABLED
#define HAL_CCM_MODULE_ENABLED
//#define HAL_FLASH_MODULE_ENABLED

/* ########################## Assert Selection ############################## */
/**
  * @brief Uncomment the line below to expanse the "assert_param" macro in the
  *        HAL drivers code
  */
#define USE_FULL_ASSERT    1U

/* ################## Ethernet peripheral configuration ##################### */
/* Section 1 : Ethernet peripheral configuration */

/* MAC ADDRESS: MAC_ADDR0:MAC_ADDR1:MAC_ADDR2:MAC_ADDR3:MAC_ADDR4:MAC_ADDR5 */
#define MAC_ADDR0   0x00U
#define MAC_ADDR1   0x55U
#define MAC_ADDR2   0x7BU
#define MAC_ADDR3   0xB5U
#define MAC_ADDR4   0x7DU
#define MAC_ADDR5   0xF7U

/* Definition of the Ethernet driver buffers size and count */
#define ETH_RX_BUF_SIZE                ETH_MAX_PACKET_SIZE /* buffer size for receive               */
#define ETH_TX_BUF_SIZE                ETH_MAX_PACKET_SIZE /* buffer size for transmit              */
#define ETH_RXBUFNB                    ((uint32_t)16U)       /* 16 Rx buffers of size ETH_RX_BUF_SIZE  */
#define ETH_TXBUFNB                    ((uint32_t)16U)       /* 16 Tx buffers of size ETH_TX_BUF_SIZE  */

/* Section 2: PHY configuration section */

/* RTL8211E_PHY_ADDRESS Address*/
#define RTL8211E_PHY_ADDRESS            0x00U
/* PHY Reset delay these values are based on a 1 ms Systick interrupt*/
#define PHY_RESET_DELAY                 ((uint32_t)0x0000000FU)
/* PHY Configuration delay */
#define PHY_CONFIG_DELAY                ((uint32_t)0x0000000FU)

#define PHY_READ_TO                     ((uint32_t)0x0000FFFFU)
#define PHY_WRITE_TO                    ((uint32_t)0x0000FFFFU)

/* Section 3: Common PHY Registers */

#define PHY_BCR                         ((uint16_t)0x0000U)    /*!< Transceiver Basic Control Register   */
#define PHY_BSR                         ((uint16_t)0x0001U)    /*!< Transceiver Basic Status Register    */

#define PHY_RESET                       ((uint16_t)0x8000U)  /*!< PHY Reset */
#define PHY_LOOPBACK                    ((uint16_t)0x4000U)  /*!< Select loop-back mode */
#define PHY_FULLDUPLEX_1000M            ((uint16_t)0x4100U)  /*!< Set the full-duplex mode at 1000 Mb/s*/
#define PHY_HALFDUPLEX_1000M            ((uint16_t)0x4000U)  /*!< Set the half-duplex mode at 1000 Mb/s*/
#define PHY_FULLDUPLEX_100M             ((uint16_t)0x2100U)  /*!< Set the full-duplex mode at 100 Mb/s */
#define PHY_HALFDUPLEX_100M             ((uint16_t)0x2000U)  /*!< Set the half-duplex mode at 100 Mb/s */
#define PHY_FULLDUPLEX_10M              ((uint16_t)0x0100U)  /*!< Set the full-duplex mode at 10 Mb/s  */
#define PHY_HALFDUPLEX_10M              ((uint16_t)0x0000U)  /*!< Set the half-duplex mode at 10 Mb/s  */
#define PHY_AUTONEGOTIATION             ((uint16_t)0x1000U)  /*!< Enable auto-negotiation function     */
#define PHY_RESTART_AUTONEGOTIATION     ((uint16_t)0x0200U)  /*!< Restart auto-negotiation function    */
#define PHY_POWERDOWN                   ((uint16_t)0x0800U)  /*!< Select the power down mode           */
#define PHY_ISOLATE                     ((uint16_t)0x0400U)  /*!< Isolate PHY from MII                 */

#define PHY_AUTONEGO_COMPLETE           ((uint16_t)0x0020U)  /*!< Auto-Negotiation process completed   */
#define PHY_LINKED_STATUS               ((uint16_t)0x0004U)  /*!< Valid link established               */
#define PHY_JABBER_DETECTION            ((uint16_t)0x0002U)  /*!< Jabber condition detected            */

/* Section 4: Extended PHY Registers */
//RTL8211E
//#define PHY_SR                          ((uint16_t)0x11U)    /*!< PHY status register Offset         */
//#define PHY_SPEED_STATUS                ((uint16_t)0x0002U)  /*!< PHY Speed mask                     */
//#define PHY_DUPLEX_STATUS               ((uint16_t)0x0004U)  /*!< PHY Duplex mask                    */
//KSZ9031
#define PHY_SR                          ((uint16_t)0x1FU)    /*!< PHY status register Offset           */
#define PHY_SPEED_STATUS                ((uint16_t)0x0070U)  /*!< PHY Speed mask                       */
#define PHY_DUPLEX_STATUS               ((uint16_t)0x0008U)  /*!< PHY Duplex mask                      */

/* ########################### System Configuration ######################### */
#define USE_RTOS                                (0U)
#define USE_PERIPHERAL_LOCK                     (1U)
#define EXCE_RESET_CPU_CORE_EN                  (1U)

/* =========================================================================================================================== */
/* ================                                  Macro defined switch                                     ================ */
/* =========================================================================================================================== */
#define DMA_FLUSH_INVALIDATE_DCACHE_EN          (0U)// 9002 dma Don't need Flush DCache
#define DMA_FLUSH_INVALIDATE_DCACHE_ALL_EN      (0U)
#define DRAM_CACHE_ENABLED                      (0U)
/** @defgroup DMA_HS_selection
 * @brief    DMA per selection
 */
#define DMA_HS_SPI0_TX          (0UL)
#define DMA_HS_SPI0_RX          (1UL)
#define DMA_HS_SPI1_TX          (2UL)
#define DMA_HS_SPI1_RX          (3UL)
#define DMA_HS_SPI2_TX          (4UL)
#define DMA_HS_SPI2_RX          (5UL)
#define DMA_HS_SPI3_TX          (6UL)
#define DMA_HS_SPI3_RX          (7UL)
#define DMA_HS_SPI4_TX          (8UL)
#define DMA_HS_SPI4_RX          (9UL)
#define DMA_HS_I2C0_TX          (10UL)
#define DMA_HS_I2C0_RX          (11UL)
#define DMA_HS_I2C1_TX          (12UL)
#define DMA_HS_I2C1_RX          (13UL)
#define DMA_HS_I2C2_TX          (14UL)
#define DMA_HS_I2C2_RX          (15UL)
#define DMA_HS_I2C3_TX          (16UL)
#define DMA_HS_I2C3_RX          (17UL)
#define DMA_HS_I2S_TX0          (18UL)
#define DMA_HS_I2S_RX0          (19UL)
#define DMA_HS_I2S_RX1          (20UL)
#define DMA_HS_UART0_TX         (21UL)
#define DMA_HS_UART0_RX         (22UL)
#define DMA_HS_UART1_TX         (23UL)
#define DMA_HS_UART1_RX         (24UL)
#define DMA_HS_UART2_TX         (25UL)
#define DMA_HS_UART2_RX         (26UL)
#define DMA_HS_UART3_TX         (27UL)
#define DMA_HS_UART3_RX         (28UL)
#define DMA_HS_UART4_TX         (29UL)
#define DMA_HS_UART4_RX         (30UL)
#define DMA_HS_UART5_TX         (31UL)
#define DMA_HS_UART5_RX         (32UL)
#define DMA_HS_ADC0             (33UL)
#define DMA_HS_ADC1             (34UL)
#define DMA_HS_QSPI_WR          (35UL)
#define DMA_HS_MUSBHSFC_TX_0    (36UL)
#define DMA_HS_MUSBHSFC_TX_1    (37UL)
#define DMA_HS_MUSBHSFC_TX_2    (38UL)
#define DMA_HS_MUSBHSFC_RX_0    (39UL)
#define DMA_HS_MUSBHSFC_RX_1    (40UL)
#define DMA_HS_MUSBHSFC_RX_2    (41UL)
#define DMA_HS_MUSBFDRC_0       (42UL)
#define DMA_HS_MUSBFDRC_1       (43UL)
#define DMA_HS_MUSBFDRC_2       (44UL)
#define DMA_HS_MUSBFDRC_3       (45UL)
#define DMA_HS_MUSBFDRC_4       (46UL)
#define DMA_HS_MUSBFDRC_5       (47UL)
#define DMA_HS_MEMORY           (0UL)//memory map
/**
 * @brief UART Configuration
 */
#define BSP_UART_BAUDRATE_MAX       (3000000)
/**
 * @brief If use QSPI bus Implement write protection, must set 1
 */
#define USE_HAL_QSPI_WRITE_PROTECTION           (1U)
#define USE_HAL_QSPI_WRITE_LOW_DIV              (8U)
/**
* @brief I2S Configuration
*/
#define BSP_I2S_TXRX_FIFO                       (16U)
#define BSP_I2S_RX_CHANNELS                     (2U)
#define BSP_I2S_TX_CHANNELS                     (1U)
#define BSP_I2S_TXRX_DMA_ENABLED                (1U) /* If I2S support DMA, please set 1U */
/**
* @brief I2C Configuration
*/
#define I2C_IC_EMPTYFIFO_HOLD_MASTER_EN         (0U)
#define BSP_I2C_TXRX_DMA_ENABLED                (1U) /* If I2C support DMA, please set 1U */
#define BSP_I2C_TX_FIFO_DEPTH                   (8U)
#define BSP_I2C_RX_FIFO_DEPTH                   (8U)

#define USE_HAL_UART_REGISTER_CALLBACKS         (1U) /* UART register callback disabled      */
#define USE_HAL_RTC_REGISTER_CALLBACKS          (1U)
#define USE_HAL_TIM_REGISTER_CALLBACKS          (1U)
#define USE_HAL_I2S_REGISTER_CALLBACKS          (1U)
#define USE_HAL_SPI_REGISTER_CALLBACKS          (1U)
#define USE_HAL_CAN_REGISTER_CALLBACKS          (1U)
#define USE_HAL_CANFD_REGISTER_CALLBACKS        (1U)
#define USE_HAL_I2C_REGISTER_CALLBACKS          (1U)
#define USE_HAL_DISPLAY_REGISTER_CALLBACKS      (1U)
#define USE_HAL_SD_REGISTER_CALLBACKS           (1U)
#define USE_HAL_MMC_REGISTER_CALLBACKS          (1U)
#define USE_HAL_ADC_REGISTER_CALLBACKS          (1U)
/**
* @brief CANFD Configuration
*/
#define BSP_CANFD_STB_SLOTS                     (10U)
#define BSP_CANFD_PTB_SLOTS                     (1U)
// CANFD_PrescalerTypeDef
#define BSP_CANFD_PRESCALER_18                  CANFD_PRESCALER_0
#define BSP_CANFD_PRESCALER_24                  CANFD_PRESCALER_1
#define BSP_CANFD_PRESCALER_30                  CANFD_PRESCALER_2
#define BSP_CANFD_PRESCALER_36                  CANFD_PRESCALER_3

 /**
 * @brief GPIO Configuration
 */
#define BSP_GPIO_USE_PHY                        (1U)
#define BSP_GPIO_USE_AFMODE                     (0U)

#if(defined BSP_GPIO_USE_PHY && BSP_GPIO_USE_PHY == 1U)
#define BSP_GPIO_PHY_PORT                       GPIOD

#define GPIO_MIPI_GROUP0                        0x000003FF
#define GPIO_MIPI_GROUP1                        0x000FFC00
#define GPIO_MIPI_PIN_CLEAR(PIN, GROUP)         (PIN) &= ~(GROUP)
#define IS_GPIO_MIPI_GROUP0_PIN(PIN)            ((PIN) & GPIO_MIPI_GROUP0)
#define IS_GPIO_MIPI_GROUP1_PIN(PIN)            ((PIN) & GPIO_MIPI_GROUP1)
#define IS_GPIO_PHY_PIN(PIN)                    ((PIN) & (GPIO_MIPI_GROUP0 | GPIO_MIPI_GROUP1))
#define IS_GPIO_PHY_PORT(GPIOx)                 ((GPIOx) == BSP_GPIO_PHY_PORT)

#define GPIO_PHY_CH0_DATA_LANE0                 0x00000003
#define GPIO_PHY_CH0_DATA_LANE1                 0x0000000C
#define GPIO_PHY_CH0_DATA_LANE2                 0x00000030
#define GPIO_PHY_CH0_CLOCK_LANE                 0x000000C0
#define GPIO_PHY_CH0_DATA_LANE3                 0x00000300
#define IS_GPIO_PHY_CH0_CLOCK_LANE(PIN)         ((PIN) & GPIO_PHY_CH0_CLOCK_LANE)
#define IS_GPIO_PHY_CH0_DATA_LANE0(PIN)         ((PIN) & GPIO_PHY_CH0_DATA_LANE0)
#define IS_GPIO_PHY_CH0_DATA_LANE1(PIN)         ((PIN) & GPIO_PHY_CH0_DATA_LANE1)
#define IS_GPIO_PHY_CH0_DATA_LANE2(PIN)         ((PIN) & GPIO_PHY_CH0_DATA_LANE2)
#define IS_GPIO_PHY_CH0_DATA_LANE3(PIN)         ((PIN) & GPIO_PHY_CH0_DATA_LANE3)

#define GPIO_PHY_CH1_DATA_LANE0                 0x00000C00
#define GPIO_PHY_CH1_DATA_LANE1                 0x00003000
#define GPIO_PHY_CH1_DATA_LANE2                 0x0000C000
#define GPIO_PHY_CH1_CLOCK_LANE                 0x00030000
#define GPIO_PHY_CH1_DATA_LANE3                 0x000C0000
#define IS_GPIO_PHY_CH1_CLOCK_LANE(PIN)         ((PIN) & GPIO_PHY_CH1_CLOCK_LANE)
#define IS_GPIO_PHY_CH1_DATA_LANE0(PIN)         ((PIN) & GPIO_PHY_CH1_DATA_LANE0)
#define IS_GPIO_PHY_CH1_DATA_LANE1(PIN)         ((PIN) & GPIO_PHY_CH1_DATA_LANE1)
#define IS_GPIO_PHY_CH1_DATA_LANE2(PIN)         ((PIN) & GPIO_PHY_CH1_DATA_LANE2)
#define IS_GPIO_PHY_CH1_DATA_LANE3(PIN)         ((PIN) & GPIO_PHY_CH1_DATA_LANE3)
#endif

/* Includes ------------------------------------------------------------------*/
#include "mmalloc.h"
/**
 * @brief Include module's header file
  */
#ifdef HAL_RCC_MODULE_ENABLED
#include "gc9005_hal_rcc.h"
#endif /* HAL_RCC_MODULE_ENABLED */

#ifdef HAL_DDR_MODULE_ENABLED
#include "gc9005_hal_ddr.h"
#endif /* HAL_DDR_MODULE_ENABLED */

#ifdef HAL_DMA_MODULE_ENABLED
#include "gc9005_hal_dma.h"
#endif /* HAL_DMA_MODULE_ENABLED */

#ifdef HAL_CANFD_MODULE_ENABLED
#include "gc90xx_hal_canfd.h"
#endif /* HAL_CANFD_MODULE_ENABLED */

#ifdef HAL_TIM_MODULE_ENABLED
#include <gc90xx_hal_tim.h>
#include <gc90xx_hal_tim_ex.h>
#endif /* HAL_TIMER_MODULE_ENABLED */

#ifdef HAL_CAN_MODULE_ENABLED
#include <gc90xx_hal_can.h>
#endif /* HAL_CAN_MODULE_ENABLED */

#ifdef HAL_EFUSE_MODULE_ENABLED
#include "gc9005_hal_efuse.h"
#endif /* HAL_EFUSE_MODULE_ENABLED */

#ifdef HAL_GPIO_MODULE_ENABLED
#include "gc90xx_hal_gpio.h"
#endif /* HAL_GPIO_MODULE_ENABLED */

#ifdef HAL_I2C_MODULE_ENABLED
#include <gc90xx_hal_i2c.h>
#endif /* HAL_I2C_MODULE_ENABLED */

#ifdef HAL_UART_MODULE_ENABLED
#include <gc90xx_hal_uart.h>
#endif /* HAL_UART_MODULE_ENABLED */

#ifdef HAL_SPI_MODULE_ENABLED
#include <gc90xx_hal_spi.h>
#include <gc90xx_ll_spi.h>
#endif /* HAL_SPI_MODULE_ENABLED */

#ifdef HAL_QSPI_MODULE_ENABLED
#include <gc90xx_ll_qspi.h>
#endif /* HAL_QSPI_MODULE_ENABLED */

#ifdef HAL_QSPI_FLASH_MODULE_ENABLED
#include "gc9005_hal_qspi_flash.h"
#endif /* HAL_QSPI_FLASH_MODULE_ENABLED */

#ifdef HAL_I2S_MODULE_ENABLED
#include <gc90xx_hal_i2s.h>
#endif /* HAL_I2S_MODULE_ENABLED */

#ifdef HAL_ADC_MODULE_ENABLED
#include "gc9005_hal_adc.h"
#endif /* HAL_ADC_MODULE_ENABLED */

#ifdef HAL_CODEC_MODULE_ENABLED
#include <gc9005_hal_codec.h>
#endif /* HAL_CODEC_MODULE_ENABLED */

#ifdef HAL_WDT_MODULE_ENABLED
#include "gc9005_hal_wdt.h"
#endif /* HAL_WDT_MODULE_ENABLED */

#ifdef HAL_RTC_MODULE_ENABLED
#include <gc90xx_hal_rtc.h>
#endif /* HAL_RTC_MODULE_ENABLED */

#ifdef HAL_PMU_MODULE_ENABLED
#include "gc9005_hal_pmu.h"
#endif /* HAL_PMU_MODULE_ENABLED */

#ifdef HAL_ETH_MODULE_ENABLED
 #include "gc9005_hal_eth.h"
#endif /* HAL_ETH_MODULE_ENABLED */

#ifdef HAL_SHAREDRAM_MODULE_ENABLED
 #include "gc9005_hal_sharedRam.h"
#endif /* HAL_SHAREDRAM_MODULE_ENABLED */

#ifdef HAL_SDMMC_MODULE_ENABLED
#ifdef HAL_SD_MODULE_ENABLED
#include "gc90xx_hal_sd.h"
#endif /* HAL_SD_MODULE_ENABLED */
#ifdef HAL_MMC_MODULE_ENABLED
#include "gc90xx_hal_mmc.h"
#endif /* HAL_MMC_MODULE_ENABLED */
#endif /* HAL_SDMMC_MODULE_ENABLED */

#ifdef HAL_MIPI_MODULE_ENABLED
#include "gc9005_hal_mipi.h"
#include "gc9005_hal_mipiPHY.h"
#include "gc9005_hal_mipiHostCtrl.h"
#include "gc9005_hal_mipiDataConvert.h"
//#include "dwc_host/dwc_mipi_dsi_host.h"
//#include "mipi_dsih_dphy.h"
//#include "mipi_dsih_hal.h"
//#include "mipi_dsih_api.h"
#endif

#ifdef HAL_GPE_MODULE_ENABLED
#include "gc9005_hal_gpe.h"
#endif /* HAL_GPE_MODULE_ENABLED */

#ifdef HAL_DISPLAY_MODULE_ENABLED
 #include "gc9005_hal_display.h"
#endif /* HAL_DISPLAY_MODULE_ENABLED */

#ifdef HAL_VIDEOCAP_MODULE_ENABLED
#include "gc90xx_hal_videocap.h"
#endif /* HAL_VIDEOCAP_MODULE_ENABLED */

#ifdef HAL_H264PP_MODULE_ENABLED
 #include "gc9005_hal_h264pp.h"
#endif /* HAL_H264PP_MODULE_ENABLED */

#ifdef HAL_CCM_MODULE_ENABLED
#include <gc9005_hal_ccm.h>
#endif /* HAL_CCM_MODULE_ENABLED */

#ifdef HAL_FLASH_MODULE_ENABLED
#include "gc9005_hal_flash.h"
#endif /* HAL_FLASH_MODULE_ENABLED */

#ifdef HAL_SOFT_LIBC_MODULE_ENABLED
#include <soft_libc.h>
#endif /* HAL_SOFT_LIBC_MODULE_ENABLED */

#ifdef __cplusplus
}
#endif

#endif /* __GC90XX_HAL_CONF_H__ */
