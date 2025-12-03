/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-09     huyt         the first version
 */
#ifndef _AUDIO_CONFIG_H_
#define _AUDIO_CONFIG_H_

#ifdef __cplusplus
extern "C" {
#endif

#define DRV_AUDIO_DEBUG_LVL             DBG_INFO
#define DRV_I2S_TX_DMA_FIFO_SIZE        (DMA_MAX_VALUE_OF_BLOCK_SIZE*2)

/* Default config for audio_configure structure */
#define RT_AUDIO_CONFIG_DEFAULT             \
{                                           \
    .samplerate = I2S_AUDIOFREQ_48K,        \
    .channels   = 1,                        \
    .samplebits = 16,                       \
}

#if defined(BSP_USING_AUDIO)
#ifdef BSP_AUDIO_USE_HARD_CODEC
#ifdef BSP_AUDIO_USING_EN_PIN
#ifndef I2S0_CONFIG
#define I2S0_CONFIG                                                                               \
    {                                                                                             \
        .name = "sound0",                                                                         \
        .Instance = I2S,                                                                          \
        .irq_type = I2S_IRQn,                                                                     \
        .Instance_codec = CODEC,                                                                  \
        .pin_en   = {.pin_AFx = GPIO_AF0, .pin_name = BSP_AUDIO_CODEC_EN_PIN},                    \
        .pin_clk  = {.pin_AFx = BSP_AUDIO_I2S_BCLK_PIN_AFx, .pin_name = BSP_AUDIO_I2S_BCLK_PIN},  \
        .pin_ws   = {.pin_AFx = BSP_AUDIO_I2S_WS_PIN_AFx, .pin_name = BSP_AUDIO_I2S_WS_PIN},      \
        .pin_data = {.pin_AFx = BSP_AUDIO_I2S_SD0_PIN_AFx, .pin_name = BSP_AUDIO_I2S_SD0_PIN},    \
    }
#endif /* I2S0_CONFIG */
#else
#ifndef I2S0_CONFIG
#define I2S0_CONFIG                                                                               \
    {                                                                                             \
        .name = "sound0",                                                                         \
        .Instance = I2S,                                                                          \
        .irq_type = I2S_IRQn,                                                                     \
        .Instance_codec = CODEC,                                                                  \
        .pin_clk  = {.pin_AFx = BSP_AUDIO_I2S_BCLK_PIN_AFx, .pin_name = BSP_AUDIO_I2S_BCLK_PIN},  \
        .pin_ws   = {.pin_AFx = BSP_AUDIO_I2S_WS_PIN_AFx, .pin_name = BSP_AUDIO_I2S_WS_PIN},      \
        .pin_data = {.pin_AFx = BSP_AUDIO_I2S_SD0_PIN_AFx, .pin_name = BSP_AUDIO_I2S_SD0_PIN},    \
    }
#endif /* I2S0_CONFIG */
#endif /* BSP_AUDIO_USING_EN_PIN */
#else
#ifndef I2S0_CONFIG
#define I2S0_CONFIG                                                                               \
    {                                                                                             \
        .name = "sound0",                                                                         \
        .Instance = I2S,                                                                          \
        .irq_type = I2S_IRQn,                                                                     \
        .pin_clk  = {.pin_AFx = BSP_AUDIO_I2S_BCLK_PIN_AFx, .pin_name = BSP_AUDIO_I2S_BCLK_PIN},  \
        .pin_ws   = {.pin_AFx = BSP_AUDIO_I2S_WS_PIN_AFx, .pin_name = BSP_AUDIO_I2S_WS_PIN},      \
        .pin_data = {.pin_AFx = BSP_AUDIO_I2S_SD0_PIN_AFx, .pin_name = BSP_AUDIO_I2S_SD0_PIN},    \
    }
#endif /* I2S0_CONFIG */
#endif
#endif /* BSP_USING_AUDIO */

#if defined(BSP_AUDIO_TX_USING_DMA)
#ifndef AUDIO_DMA_TX_CONFIG
#define AUDIO_DMA_TX_CONFIG                                         \
    {                                                               \
        .Instance     = AUDIO_TX_DMA_INSTANCE,                      \
        .channel      = AUDIO_TX_DMA_CHANNEL,                       \
        .dma_irq      = AUDIO_TX_DMA_IRQ,                           \
        .S_Peripheral = AUDIO_TX_SRC_DMA_HS,                        \
        .D_Peripheral = AUDIO_TX_DST_DMA_HS,                        \
    }
#endif /* AUDIO_DMA_TX_CONFIG */
#endif /* BSP_AUDIO_TX_USING_DMA */

#if defined(BSP_AUDIO_RX0_USING_DMA)
#ifndef AUDIO_DMA_RX0_CONFIG
#define AUDIO_DMA_RX0_CONFIG                                        \
    {                                                               \
        .Instance     = AUDIO_RX0_DMA_INSTANCE,                     \
        .channel      = AUDIO_RX0_DMA_CHANNEL,                      \
        .dma_irq      = AUDIO_RX0_DMA_IRQ,                          \
        .S_Peripheral = AUDIO_RX0_SRC_DMA_HS,                       \
        .D_Peripheral = AUDIO_RX0_DST_DMA_HS,                       \
    }
#endif /* AUDIO_DMA_RX0_CONFIG */
#endif /* BSP_AUDIO_RX0_USING_DMA */

#if defined(BSP_AUDIO_RX1_USING_DMA)
#ifndef AUDIO_DMA_RX1_CONFIG
#define AUDIO_DMA_RX1_CONFIG                                        \
    {                                                               \
        .Instance     = AUDIO_RX1_DMA_INSTANCE,                     \
        .channel      = AUDIO_RX1_DMA_CHANNEL,                      \
        .dma_irq      = AUDIO_RX1_DMA_IRQ,                          \
        .S_Peripheral = AUDIO_RX1_SRC_DMA_HS,                       \
        .D_Peripheral = AUDIO_RX1_DST_DMA_HS,                       \
    }
#endif /* AUDIO_DMA_RX1_CONFIG */
#endif /* BSP_AUDIO_RX1_USING_DMA */

#ifdef __cplusplus
}
#endif

#endif /* _AUDIO_CONFIG_H_ */
