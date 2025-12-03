/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2018-11-06     SummerGift   first version
 * 2019-01-03     zylx         modify DMA support
 */
#ifndef __SPI_CONFIG_H__
#define __SPI_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif

#define DRV_SPI_DEBUG_LVL           DBG_INFO
#define DRV_TX_CPLT_EVT_ID          0x01
#define DRV_RX_CPLT_EVT_ID          0x10
#define DRV_SPI_CMD_TIMEOUT_MS      (1000)

/*--------------------------------------------------------------------------------------SPI0---------------------------------------*/
#ifdef BSP_USING_SPI0
#ifndef SPI0_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define SPI0_CONFIG                                 \
    {                                               \
        .name = "spi0",                             \
        .Instance = SPI0,                           \
        .irq_type = SPI0_IRQn,                      \
        .pin_sck  = {.pin_AFM = BSP_SPI0_SCK_PIN_AFM,  .pin_AFx = BSP_SPI0_SCK_PIN_AFx,  .pin_name = BSP_SPI0_SCK_PIN},   \
        .pin_nss  = {.pin_AFM = BSP_SPI0_NSS_PIN_AFM,  .pin_AFx = BSP_SPI0_NSS_PIN_AFx,  .pin_name = BSP_SPI0_NSS_PIN},   \
        .pin_mosi = {.pin_AFM = BSP_SPI0_MOSI_PIN_AFM, .pin_AFx = BSP_SPI0_MOSI_PIN_AFx, .pin_name = BSP_SPI0_MOSI_PIN},  \
        .pin_miso = {.pin_AFM = BSP_SPI0_MISO_PIN_AFM, .pin_AFx = BSP_SPI0_MISO_PIN_AFx, .pin_name = BSP_SPI0_MISO_PIN},  \
    }
#else
#define SPI0_CONFIG                                 \
    {                                               \
        .name = "spi0",                             \
        .Instance = SPI0,                           \
        .irq_type = SPI0_IRQn,                      \
        .pin_sck  = {.pin_AFx = BSP_SPI0_SCK_PIN_AFx,  .pin_name = BSP_SPI0_SCK_PIN},   \
        .pin_nss  = {.pin_AFx = BSP_SPI0_NSS_PIN_AFx,  .pin_name = BSP_SPI0_NSS_PIN},   \
        .pin_mosi = {.pin_AFx = BSP_SPI0_MOSI_PIN_AFx, .pin_name = BSP_SPI0_MOSI_PIN},  \
        .pin_miso = {.pin_AFx = BSP_SPI0_MISO_PIN_AFx, .pin_name = BSP_SPI0_MISO_PIN},  \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* SPI0_CONFIG */
#endif /* BSP_USING_SPI0 */

#if defined(BSP_SPI0_TX_USING_DMA)
#ifndef SPI0_DMA_TX_CONFIG
#define SPI0_DMA_TX_CONFIG                        \
    {                                             \
        .Instance     = SPI0_TX_DMA_INSTANCE,     \
        .channel      = SPI0_TX_DMA_CHANNEL,      \
        .dma_irq      = SPI0_TX_DMA_IRQ,          \
        .S_Peripheral = SPI0_TX_SRC_DMA_HS,       \
        .D_Peripheral = SPI0_TX_DST_DMA_HS,       \
    }
#endif /* SPI0_DMA_TX_CONFIG */
#endif /* BSP_SPI0_TX_USING_DMA */

#if defined(BSP_SPI0_RX_USING_DMA)
#ifndef SPI0_DMA_RX_CONFIG
#define SPI0_DMA_RX_CONFIG                        \
    {                                             \
        .Instance     = SPI0_RX_DMA_INSTANCE,     \
        .channel      = SPI0_RX_DMA_CHANNEL,      \
        .dma_irq      = SPI0_RX_DMA_IRQ,          \
        .S_Peripheral = SPI0_RX_SRC_DMA_HS,       \
        .D_Peripheral = SPI0_RX_DST_DMA_HS,       \
    }
#endif /* SPI0_DMA_RX_CONFIG */
#endif /* BSP_SPI0_RX_USING_DMA */
/*--------------------------------------------------------------------------------------SPI1---------------------------------------*/
#ifdef BSP_USING_SPI1
#ifndef SPI1_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define SPI1_CONFIG                                 \
    {                                               \
        .name = "spi1",                             \
        .Instance = SPI1,                           \
        .irq_type = SPI1_IRQn,                      \
        .pin_sck  = {.pin_AFM = BSP_SPI1_SCK_PIN_AFM,  .pin_AFx = BSP_SPI1_SCK_PIN_AFx,  .pin_name = BSP_SPI1_SCK_PIN},   \
        .pin_nss  = {.pin_AFM = BSP_SPI1_NSS_PIN_AFM,  .pin_AFx = BSP_SPI1_NSS_PIN_AFx,  .pin_name = BSP_SPI1_NSS_PIN},   \
        .pin_mosi = {.pin_AFM = BSP_SPI1_MOSI_PIN_AFM, .pin_AFx = BSP_SPI1_MOSI_PIN_AFx, .pin_name = BSP_SPI1_MOSI_PIN},  \
        .pin_miso = {.pin_AFM = BSP_SPI1_MISO_PIN_AFM, .pin_AFx = BSP_SPI1_MISO_PIN_AFx, .pin_name = BSP_SPI1_MISO_PIN},  \
    }
#else
#define SPI1_CONFIG                                 \
    {                                               \
        .name = "spi1",                             \
        .Instance = SPI1,                           \
        .irq_type = SPI1_IRQn,                      \
        .pin_sck  = {.pin_AFx = BSP_SPI1_SCK_PIN_AFx,  .pin_name = BSP_SPI1_SCK_PIN},   \
        .pin_nss  = {.pin_AFx = BSP_SPI1_NSS_PIN_AFx,  .pin_name = BSP_SPI1_NSS_PIN},   \
        .pin_mosi = {.pin_AFx = BSP_SPI1_MOSI_PIN_AFx, .pin_name = BSP_SPI1_MOSI_PIN},  \
        .pin_miso = {.pin_AFx = BSP_SPI1_MISO_PIN_AFx, .pin_name = BSP_SPI1_MISO_PIN},  \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* SPI1_CONFIG */
#endif /* BSP_USING_SPI1 */

#if defined(BSP_SPI1_TX_USING_DMA)
#ifndef SPI1_DMA_TX_CONFIG
#define SPI1_DMA_TX_CONFIG                        \
    {                                             \
        .Instance     = SPI1_TX_DMA_INSTANCE,     \
        .channel      = SPI1_TX_DMA_CHANNEL,      \
        .dma_irq      = SPI1_TX_DMA_IRQ,          \
        .S_Peripheral = SPI1_TX_SRC_DMA_HS,       \
        .D_Peripheral = SPI1_TX_DST_DMA_HS,       \
    }
#endif /* SPI1_DMA_TX_CONFIG */
#endif /* BSP_SPI1_TX_USING_DMA */

#if defined(BSP_SPI1_RX_USING_DMA)
#ifndef SPI1_DMA_RX_CONFIG
#define SPI1_DMA_RX_CONFIG                        \
    {                                             \
        .Instance     = SPI1_RX_DMA_INSTANCE,     \
        .channel      = SPI1_RX_DMA_CHANNEL,      \
        .dma_irq      = SPI1_RX_DMA_IRQ,          \
        .S_Peripheral = SPI1_RX_SRC_DMA_HS,       \
        .D_Peripheral = SPI1_RX_DST_DMA_HS,       \
    }
#endif /* SPI1_DMA_RX_CONFIG */
#endif /* BSP_SPI1_RX_USING_DMA */
/*--------------------------------------------------------------------------------------SPI2---------------------------------------*/
#ifdef BSP_USING_SPI2
#ifndef SPI2_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define SPI2_CONFIG                                 \
    {                                               \
        .name = "spi2",                             \
        .Instance = SPI2,                           \
        .irq_type = SPI2_IRQn,                      \
        .pin_sck  = {.pin_AFM = BSP_SPI2_SCK_PIN_AFM,  .pin_AFx = BSP_SPI2_SCK_PIN_AFx,  .pin_name = BSP_SPI2_SCK_PIN},   \
        .pin_nss  = {.pin_AFM = BSP_SPI2_NSS_PIN_AFM,  .pin_AFx = BSP_SPI2_NSS_PIN_AFx,  .pin_name = BSP_SPI2_NSS_PIN},   \
        .pin_mosi = {.pin_AFM = BSP_SPI2_MOSI_PIN_AFM, .pin_AFx = BSP_SPI2_MOSI_PIN_AFx, .pin_name = BSP_SPI2_MOSI_PIN},  \
        .pin_miso = {.pin_AFM = BSP_SPI2_MISO_PIN_AFM, .pin_AFx = BSP_SPI2_MISO_PIN_AFx, .pin_name = BSP_SPI2_MISO_PIN},  \
    }
#else
#define SPI2_CONFIG                                 \
    {                                               \
        .name = "spi2",                             \
        .Instance = SPI2,                           \
        .irq_type = SPI2_IRQn,                      \
        .pin_sck  = {.pin_AFx = BSP_SPI2_SCK_PIN_AFx,  .pin_name = BSP_SPI2_SCK_PIN},   \
        .pin_nss  = {.pin_AFx = BSP_SPI2_NSS_PIN_AFx,  .pin_name = BSP_SPI2_NSS_PIN},   \
        .pin_mosi = {.pin_AFx = BSP_SPI2_MOSI_PIN_AFx, .pin_name = BSP_SPI2_MOSI_PIN},  \
        .pin_miso = {.pin_AFx = BSP_SPI2_MISO_PIN_AFx, .pin_name = BSP_SPI2_MISO_PIN},  \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* SPI2_CONFIG */
#endif /* BSP_USING_SPI2 */

#if defined(BSP_SPI2_TX_USING_DMA)
#ifndef SPI2_DMA_TX_CONFIG
#define SPI2_DMA_TX_CONFIG                        \
    {                                             \
        .Instance     = SPI2_TX_DMA_INSTANCE,     \
        .channel      = SPI2_TX_DMA_CHANNEL,      \
        .dma_irq      = SPI2_TX_DMA_IRQ,          \
        .S_Peripheral = SPI2_TX_SRC_DMA_HS,       \
        .D_Peripheral = SPI2_TX_DST_DMA_HS,       \
    }
#endif /* SPI2_DMA_TX_CONFIG */
#endif /* BSP_SPI2_TX_USING_DMA */

#if defined(BSP_SPI2_RX_USING_DMA)
#ifndef SPI2_DMA_RX_CONFIG
#define SPI2_DMA_RX_CONFIG                        \
    {                                             \
        .Instance     = SPI2_RX_DMA_INSTANCE,     \
        .channel      = SPI2_RX_DMA_CHANNEL,      \
        .dma_irq      = SPI2_RX_DMA_IRQ,          \
        .S_Peripheral = SPI2_RX_SRC_DMA_HS,       \
        .D_Peripheral = SPI2_RX_DST_DMA_HS,       \
    }
#endif /* SPI2_DMA_RX_CONFIG */
#endif /* BSP_SPI2_RX_USING_DMA */
/*--------------------------------------------------------------------------------------SPI3---------------------------------------*/
#ifdef BSP_USING_SPI3
#ifndef SPI3_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define SPI3_CONFIG                                 \
    {                                               \
        .name = "spi1",                             \
        .Instance = SPI3,                           \
        .irq_type = SPI3_IRQn,                      \
        .pin_sck  = {.pin_AFM = BSP_SPI3_SCK_PIN_AFM,  .pin_AFx = BSP_SPI3_SCK_PIN_AFx,  .pin_name = BSP_SPI3_SCK_PIN},   \
        .pin_nss  = {.pin_AFM = BSP_SPI3_NSS_PIN_AFM,  .pin_AFx = BSP_SPI3_NSS_PIN_AFx,  .pin_name = BSP_SPI3_NSS_PIN},   \
        .pin_mosi = {.pin_AFM = BSP_SPI3_MOSI_PIN_AFM, .pin_AFx = BSP_SPI3_MOSI_PIN_AFx, .pin_name = BSP_SPI3_MOSI_PIN},  \
        .pin_miso = {.pin_AFM = BSP_SPI3_MISO_PIN_AFM, .pin_AFx = BSP_SPI3_MISO_PIN_AFx, .pin_name = BSP_SPI3_MISO_PIN},  \
    }
#else
#define SPI3_CONFIG                                 \
    {                                               \
        .name = "spi3",                             \
        .Instance = SPI3,                           \
        .irq_type = SPI3_IRQn,                      \
        .pin_sck  = {.pin_AFx = BSP_SPI3_SCK_PIN_AFx,  .pin_name = BSP_SPI3_SCK_PIN},   \
        .pin_nss  = {.pin_AFx = BSP_SPI3_NSS_PIN_AFx,  .pin_name = BSP_SPI3_NSS_PIN},   \
        .pin_mosi = {.pin_AFx = BSP_SPI3_MOSI_PIN_AFx, .pin_name = BSP_SPI3_MOSI_PIN},  \
        .pin_miso = {.pin_AFx = BSP_SPI3_MISO_PIN_AFx, .pin_name = BSP_SPI3_MISO_PIN},  \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* SPI3_CONFIG */
#endif /* BSP_USING_SPI3 */

#if defined(BSP_SPI3_TX_USING_DMA)
#ifndef SPI3_DMA_TX_CONFIG
#define SPI3_DMA_TX_CONFIG                        \
    {                                             \
        .Instance     = SPI3_TX_DMA_INSTANCE,     \
        .channel      = SPI3_TX_DMA_CHANNEL,      \
        .dma_irq      = SPI3_TX_DMA_IRQ,          \
        .S_Peripheral = SPI3_TX_SRC_DMA_HS,       \
        .D_Peripheral = SPI3_TX_DST_DMA_HS,       \
    }
#endif /* SPI3_DMA_TX_CONFIG */
#endif /* BSP_SPI3_TX_USING_DMA */

#if defined(BSP_SPI3_RX_USING_DMA)
#ifndef SPI3_DMA_RX_CONFIG
#define SPI3_DMA_RX_CONFIG                        \
    {                                             \
        .Instance     = SPI3_RX_DMA_INSTANCE,     \
        .channel      = SPI3_RX_DMA_CHANNEL,      \
        .dma_irq      = SPI3_RX_DMA_IRQ,          \
        .S_Peripheral = SPI3_RX_SRC_DMA_HS,       \
        .D_Peripheral = SPI3_RX_DST_DMA_HS,       \
    }
#endif /* SPI3_DMA_RX_CONFIG */
#endif /* BSP_SPI3_RX_USING_DMA */
/*--------------------------------------------------------------------------------------SPI4---------------------------------------*/
#ifdef BSP_USING_SPI4
#ifndef SPI4_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define SPI4_CONFIG                                 \
    {                                               \
        .name = "spi1",                             \
        .Instance = SPI4,                           \
        .irq_type = SPI4_IRQn,                      \
        .pin_sck  = {.pin_AFM = BSP_SPI4_SCK_PIN_AFM,  .pin_AFx = BSP_SPI4_SCK_PIN_AFx,  .pin_name = BSP_SPI4_SCK_PIN},   \
        .pin_nss  = {.pin_AFM = BSP_SPI4_NSS_PIN_AFM,  .pin_AFx = BSP_SPI4_NSS_PIN_AFx,  .pin_name = BSP_SPI4_NSS_PIN},   \
        .pin_mosi = {.pin_AFM = BSP_SPI4_MOSI_PIN_AFM, .pin_AFx = BSP_SPI4_MOSI_PIN_AFx, .pin_name = BSP_SPI4_MOSI_PIN},  \
        .pin_miso = {.pin_AFM = BSP_SPI4_MISO_PIN_AFM, .pin_AFx = BSP_SPI4_MISO_PIN_AFx, .pin_name = BSP_SPI4_MISO_PIN},  \
    }
#else
#define SPI4_CONFIG                                 \
    {                                               \
        .name = "spi4",                             \
        .Instance = SPI4,                           \
        .irq_type = SPI4_IRQn,                      \
        .pin_sck  = {.pin_AFx = BSP_SPI4_SCK_PIN_AFx,  .pin_name = BSP_SPI4_SCK_PIN},   \
        .pin_nss  = {.pin_AFx = BSP_SPI4_NSS_PIN_AFx,  .pin_name = BSP_SPI4_NSS_PIN},   \
        .pin_mosi = {.pin_AFx = BSP_SPI4_MOSI_PIN_AFx, .pin_name = BSP_SPI4_MOSI_PIN},  \
        .pin_miso = {.pin_AFx = BSP_SPI4_MISO_PIN_AFx, .pin_name = BSP_SPI4_MISO_PIN},  \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* SPI4_CONFIG */
#endif /* BSP_USING_SPI4 */

#if defined(BSP_SPI4_TX_USING_DMA)
#ifndef SPI4_DMA_TX_CONFIG
#define SPI4_DMA_TX_CONFIG                        \
    {                                             \
        .Instance     = SPI4_TX_DMA_INSTANCE,     \
        .channel      = SPI4_TX_DMA_CHANNEL,      \
        .dma_irq      = SPI4_TX_DMA_IRQ,          \
        .S_Peripheral = SPI4_TX_SRC_DMA_HS,       \
        .D_Peripheral = SPI4_TX_DST_DMA_HS,       \
    }
#endif /* SPI4_DMA_TX_CONFIG */
#endif /* BSP_SPI4_TX_USING_DMA */

#if defined(BSP_SPI4_RX_USING_DMA)
#ifndef SPI4_DMA_RX_CONFIG
#define SPI4_DMA_RX_CONFIG                        \
    {                                             \
        .Instance     = SPI4_RX_DMA_INSTANCE,     \
        .channel      = SPI4_RX_DMA_CHANNEL,      \
        .dma_irq      = SPI4_RX_DMA_IRQ,          \
        .S_Peripheral = SPI4_RX_SRC_DMA_HS,       \
        .D_Peripheral = SPI4_RX_DST_DMA_HS,       \
    }
#endif /* SPI4_DMA_RX_CONFIG */
#endif /* BSP_SPI4_RX_USING_DMA */





#ifdef __cplusplus
}
#endif

#endif /*__SPI_CONFIG_H__ */
