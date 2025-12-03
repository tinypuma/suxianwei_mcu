/*
 * Copyright (c) 2006-2018, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-07-22     huyt         first version
 */
#ifndef __UART_CONFIG_H__
#define __UART_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif

#define DRV_UART_DEBUG_LVL               DBG_INFO
#define DRV_UART_DMA_RX_BUFF_SIZE        256

#if defined(BSP_USING_UART0)
#ifndef UART0_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define UART0_CONFIG                                                                                                \
    {                                                                                                               \
        .name = "uart0",                                                                                            \
        .Instance = UART0,                                                                                          \
        .irq_type = UART0_IRQn,                                                                                     \
        .clock_source = 0,                                                                                          \
        .pin_tx = {.pin_AFM = BSP_UART0_TX_PIN_AFM, .pin_AFx = BSP_UART0_TX_PIN_AFx, .pin_name = BSP_UART0_TX_PIN}, \
        .pin_rx = {.pin_AFM = BSP_UART0_RX_PIN_AFM, .pin_AFx = BSP_UART0_RX_PIN_AFx, .pin_name = BSP_UART0_RX_PIN}, \
    }
#else
#define UART0_CONFIG                                                               \
    {                                                                              \
        .name = "uart0",                                                           \
        .Instance = UART0,                                                         \
        .irq_type = UART0_IRQn,                                                    \
        .pin_tx = {.pin_AFx = BSP_UART0_TX_PIN_AFx, .pin_name = BSP_UART0_TX_PIN}, \
        .pin_rx = {.pin_AFx = BSP_UART0_RX_PIN_AFx, .pin_name = BSP_UART0_RX_PIN}, \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* UART0_CONFIG */

#if defined(BSP_UART0_RX_USING_DMA)
#ifndef UART0_DMA_RX_CONFIG
#define UART0_DMA_RX_CONFIG                                         \
    {                                                               \
        .Instance = UART0_RX_DMA_INSTANCE,                          \
        .channel = UART0_RX_DMA_CHANNEL,                            \
        .dma_irq = UART0_RX_DMA_IRQ,                                \
        .S_Peripheral = UART0_RX_SRC_DMA_HS,                        \
        .D_Peripheral = UART0_RX_DST_DMA_HS,                        \
    }
#endif /* UART0_DMA_RX_CONFIG */
#endif /* BSP_UART0_RX_USING_DMA */

#if defined(BSP_UART0_TX_USING_DMA)
#ifndef UART0_DMA_TX_CONFIG
#define UART0_DMA_TX_CONFIG                                         \
    {                                                               \
        .Instance = UART0_TX_DMA_INSTANCE,                          \
        .channel = UART0_TX_DMA_CHANNEL,                            \
        .dma_irq = UART0_TX_DMA_IRQ,                                \
        .S_Peripheral = UART0_TX_SRC_DMA_HS,                        \
        .D_Peripheral = UART0_TX_DST_DMA_HS,                        \
    }
#endif /* UART0_DMA_TX_CONFIG */
#endif /* BSP_UART0_TX_USING_DMA */
#endif /* BSP_USING_UART0 */


#if defined(BSP_USING_UART1)
#ifndef UART1_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define UART1_CONFIG                                                                                                \
    {                                                                                                               \
        .name = "uart1",                                                                                            \
        .Instance = UART1,                                                                                          \
        .irq_type = UART1_IRQn,                                                                                     \
        .clock_source = 0,                                                                                          \
        .pin_tx = {.pin_AFM = BSP_UART1_TX_PIN_AFM, .pin_AFx = BSP_UART1_TX_PIN_AFx, .pin_name = BSP_UART1_TX_PIN}, \
        .pin_rx = {.pin_AFM = BSP_UART1_RX_PIN_AFM, .pin_AFx = BSP_UART1_RX_PIN_AFx, .pin_name = BSP_UART1_RX_PIN}, \
    }
#else
#define UART1_CONFIG                                                               \
    {                                                                              \
        .name = "uart1",                                                           \
        .Instance = UART1,                                                         \
        .irq_type = UART1_IRQn,                                                    \
        .pin_tx = {.pin_AFx = BSP_UART1_TX_PIN_AFx, .pin_name = BSP_UART1_TX_PIN}, \
        .pin_rx = {.pin_AFx = BSP_UART1_RX_PIN_AFx, .pin_name = BSP_UART1_RX_PIN}, \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* UART1_CONFIG */

#if defined(BSP_UART1_RX_USING_DMA)
#ifndef UART1_DMA_RX_CONFIG
#define UART1_DMA_RX_CONFIG                                         \
    {                                                               \
        .Instance = UART1_RX_DMA_INSTANCE,                          \
        .channel = UART1_RX_DMA_CHANNEL,                            \
        .dma_irq = UART1_RX_DMA_IRQ,                                \
        .S_Peripheral = UART1_RX_SRC_DMA_HS,                        \
        .D_Peripheral = UART1_RX_DST_DMA_HS,                        \
    }
#endif /* UART1_DMA_RX_CONFIG */
#endif /* BSP_UART1_RX_USING_DMA */

#if defined(BSP_UART1_TX_USING_DMA)
#ifndef UART1_DMA_TX_CONFIG
#define UART1_DMA_TX_CONFIG                                         \
    {                                                               \
        .Instance = UART1_TX_DMA_INSTANCE,                          \
        .channel = UART1_TX_DMA_CHANNEL,                            \
        .dma_irq = UART1_TX_DMA_IRQ,                                \
        .S_Peripheral = UART1_TX_SRC_DMA_HS,                        \
        .D_Peripheral = UART1_TX_DST_DMA_HS,                        \
    }
#endif /* UART1_DMA_TX_CONFIG */
#endif /* BSP_UART1_TX_USING_DMA */
#endif /* BSP_USING_UART1 */


#if defined(BSP_USING_UART2)
#ifndef UART2_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define UART2_CONFIG                                                                                                \
    {                                                                                                               \
        .name = "uart2",                                                                                            \
        .Instance = UART2,                                                                                          \
        .irq_type = UART2_IRQn,                                                                                     \
        .clock_source = 0,                                                                                          \
        .pin_tx = {.pin_AFM = BSP_UART2_TX_PIN_AFM, .pin_AFx = BSP_UART2_TX_PIN_AFx, .pin_name = BSP_UART2_TX_PIN}, \
        .pin_rx = {.pin_AFM = BSP_UART2_RX_PIN_AFM, .pin_AFx = BSP_UART2_RX_PIN_AFx, .pin_name = BSP_UART2_RX_PIN}, \
    }
#else
#define UART2_CONFIG                                                               \
    {                                                                              \
        .name = "uart2",                                                           \
        .Instance = UART2,                                                         \
        .irq_type = UART2_IRQn,                                                    \
        .pin_tx = {.pin_AFx = BSP_UART2_TX_PIN_AFx, .pin_name = BSP_UART2_TX_PIN}, \
        .pin_rx = {.pin_AFx = BSP_UART2_RX_PIN_AFx, .pin_name = BSP_UART2_RX_PIN}, \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* UART2_CONFIG */

#if defined(BSP_UART2_RX_USING_DMA)
#ifndef UART2_DMA_RX_CONFIG
#define UART2_DMA_RX_CONFIG                                         \
    {                                                               \
        .Instance = UART2_RX_DMA_INSTANCE,                          \
        .channel = UART2_RX_DMA_CHANNEL,                            \
        .dma_irq = UART2_RX_DMA_IRQ,                                \
        .S_Peripheral = UART2_RX_SRC_DMA_HS,                        \
        .D_Peripheral = UART2_RX_DST_DMA_HS,                        \
    }
#endif /* UART2_DMA_RX_CONFIG */
#endif /* BSP_UART2_RX_USING_DMA */

#if defined(BSP_UART2_TX_USING_DMA)
#ifndef UART2_DMA_TX_CONFIG
#define UART2_DMA_TX_CONFIG                                         \
    {                                                               \
        .Instance = UART2_TX_DMA_INSTANCE,                          \
        .channel = UART2_TX_DMA_CHANNEL,                            \
        .dma_irq = UART2_TX_DMA_IRQ,                                \
        .S_Peripheral = UART2_TX_SRC_DMA_HS,                        \
        .D_Peripheral = UART2_TX_DST_DMA_HS,                        \
    }
#endif /* UART2_DMA_TX_CONFIG */
#endif /* BSP_UART2_TX_USING_DMA */
#endif /* BSP_USING_UART2 */


#if defined(BSP_USING_UART3)
#ifndef UART3_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define UART3_CONFIG                                                                                                \
    {                                                                                                               \
        .name = "uart3",                                                                                            \
        .Instance = UART3,                                                                                          \
        .irq_type = UART3_IRQn,                                                                                     \
        .clock_source = 0,                                                                                          \
        .pin_tx = {.pin_AFM = BSP_UART3_TX_PIN_AFM, .pin_AFx = BSP_UART3_TX_PIN_AFx, .pin_name = BSP_UART3_TX_PIN}, \
        .pin_rx = {.pin_AFM = BSP_UART3_RX_PIN_AFM, .pin_AFx = BSP_UART3_RX_PIN_AFx, .pin_name = BSP_UART3_RX_PIN}, \
    }
#else
#define UART3_CONFIG                                                               \
    {                                                                              \
        .name = "uart3",                                                           \
        .Instance = UART3,                                                         \
        .irq_type = UART3_IRQn,                                                    \
        .pin_tx = {.pin_AFx = BSP_UART3_TX_PIN_AFx, .pin_name = BSP_UART3_TX_PIN}, \
        .pin_rx = {.pin_AFx = BSP_UART3_RX_PIN_AFx, .pin_name = BSP_UART3_RX_PIN}, \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* UART3_CONFIG */

#if defined(BSP_UART3_RX_USING_DMA)
#ifndef UART3_DMA_RX_CONFIG
#define UART3_DMA_RX_CONFIG                                         \
    {                                                               \
        .Instance = UART3_RX_DMA_INSTANCE,                          \
        .channel = UART3_RX_DMA_CHANNEL,                            \
        .dma_irq = UART3_RX_DMA_IRQ,                                \
        .S_Peripheral = UART3_RX_SRC_DMA_HS,                        \
        .D_Peripheral = UART3_RX_DST_DMA_HS,                        \
    }
#endif /* UART3_DMA_RX_CONFIG */
#endif /* BSP_UART3_RX_USING_DMA */

#if defined(BSP_UART3_TX_USING_DMA)
#ifndef UART3_DMA_TX_CONFIG
#define UART3_DMA_TX_CONFIG                                         \
    {                                                               \
        .Instance = UART3_TX_DMA_INSTANCE,                          \
        .channel = UART3_TX_DMA_CHANNEL,                            \
        .dma_irq = UART3_TX_DMA_IRQ,                                \
        .S_Peripheral = UART3_TX_SRC_DMA_HS,                        \
        .D_Peripheral = UART3_TX_DST_DMA_HS,                        \
    }
#endif /* UART3_DMA_TX_CONFIG */
#endif /* BSP_UART3_TX_USING_DMA */
#endif /* BSP_USING_UART3 */


#if defined(BSP_USING_UART4)
#ifndef UART4_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define UART4_CONFIG                                                                                                \
    {                                                                                                               \
        .name = "uart4",                                                                                            \
        .Instance = UART4,                                                                                          \
        .irq_type = UART4_IRQn,                                                                                     \
        .clock_source = 0,                                                                                          \
        .pin_tx = {.pin_AFM = BSP_UART4_TX_PIN_AFM, .pin_AFx = BSP_UART4_TX_PIN_AFx, .pin_name = BSP_UART4_TX_PIN}, \
        .pin_rx = {.pin_AFM = BSP_UART4_RX_PIN_AFM, .pin_AFx = BSP_UART4_RX_PIN_AFx, .pin_name = BSP_UART4_RX_PIN}, \
    }
#else
#define UART4_CONFIG                                                               \
    {                                                                              \
        .name = "uart4",                                                           \
        .Instance = UART4,                                                         \
        .irq_type = UART4_IRQn,                                                    \
        .pin_tx = {.pin_AFx = BSP_UART4_TX_PIN_AFx, .pin_name = BSP_UART4_TX_PIN}, \
        .pin_rx = {.pin_AFx = BSP_UART4_RX_PIN_AFx, .pin_name = BSP_UART4_RX_PIN}, \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* UART4_CONFIG */

#if defined(BSP_UART4_RX_USING_DMA)
#ifndef UART4_DMA_RX_CONFIG
#define UART4_DMA_RX_CONFIG                                         \
    {                                                               \
        .Instance = UART4_RX_DMA_INSTANCE,                          \
        .channel = UART4_RX_DMA_CHANNEL,                            \
        .dma_irq = UART4_RX_DMA_IRQ,                                \
        .S_Peripheral = UART4_RX_SRC_DMA_HS,                        \
        .D_Peripheral = UART4_RX_DST_DMA_HS,                        \
    }
#endif /* UART4_DMA_RX_CONFIG */
#endif /* BSP_UART4_RX_USING_DMA */

#if defined(BSP_UART4_TX_USING_DMA)
#ifndef UART4_DMA_TX_CONFIG
#define UART4_DMA_TX_CONFIG                                         \
    {                                                               \
        .Instance = UART4_TX_DMA_INSTANCE,                          \
        .channel = UART4_TX_DMA_CHANNEL,                            \
        .dma_irq = UART4_TX_DMA_IRQ,                                \
        .S_Peripheral = UART4_TX_SRC_DMA_HS,                        \
        .D_Peripheral = UART4_TX_DST_DMA_HS,                        \
    }
#endif /* UART4_DMA_TX_CONFIG */
#endif /* BSP_UART4_TX_USING_DMA */
#endif /* BSP_USING_UART4 */


#if defined(BSP_USING_UART5)
#ifndef UART5_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define UART5_CONFIG                                                                                                \
    {                                                                                                               \
        .name = "uart5",                                                                                            \
        .Instance = UART5,                                                                                          \
        .irq_type = UART5_IRQn,                                                                                     \
        .clock_source = 0,                                                                                          \
        .pin_tx = {.pin_AFM = BSP_UART5_TX_PIN_AFM, .pin_AFx = BSP_UART5_TX_PIN_AFx, .pin_name = BSP_UART5_TX_PIN}, \
        .pin_rx = {.pin_AFM = BSP_UART5_RX_PIN_AFM, .pin_AFx = BSP_UART5_RX_PIN_AFx, .pin_name = BSP_UART5_RX_PIN}, \
    }
#else
#define UART5_CONFIG                                                               \
    {                                                                              \
        .name = "uart5",                                                           \
        .Instance = UART5,                                                         \
        .irq_type = UART5_IRQn,                                                    \
        .pin_tx = {.pin_AFx = BSP_UART5_TX_PIN_AFx, .pin_name = BSP_UART5_TX_PIN}, \
        .pin_rx = {.pin_AFx = BSP_UART5_RX_PIN_AFx, .pin_name = BSP_UART5_RX_PIN}, \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* UART5_CONFIG */

#if defined(BSP_UART5_RX_USING_DMA)
#ifndef UART5_DMA_RX_CONFIG
#define UART5_DMA_RX_CONFIG                                         \
    {                                                               \
        .Instance = UART5_RX_DMA_INSTANCE,                          \
        .channel = UART5_RX_DMA_CHANNEL,                            \
        .dma_irq = UART5_RX_DMA_IRQ,                                \
        .S_Peripheral = UART5_RX_SRC_DMA_HS,                        \
        .D_Peripheral = UART5_RX_DST_DMA_HS,                        \
    }
#endif /* UART5_DMA_RX_CONFIG */
#endif /* BSP_UART5_RX_USING_DMA */

#if defined(BSP_UART5_TX_USING_DMA)
#ifndef UART5_DMA_TX_CONFIG
#define UART5_DMA_TX_CONFIG                                         \
    {                                                               \
        .Instance = UART5_TX_DMA_INSTANCE,                          \
        .channel = UART5_TX_DMA_CHANNEL,                            \
        .dma_irq = UART5_TX_DMA_IRQ,                                \
        .S_Peripheral = UART5_TX_SRC_DMA_HS,                        \
        .D_Peripheral = UART5_TX_DST_DMA_HS,                        \
    }
#endif /* UART5_DMA_TX_CONFIG */
#endif /* BSP_UART5_TX_USING_DMA */
#endif /* BSP_USING_UART5 */


#if defined(BSP_USING_UART6)
#ifndef UART6_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define UART6_CONFIG                                                                                                \
    {                                                                                                               \
        .name = "uart6",                                                                                            \
        .Instance = UART6,                                                                                          \
        .irq_type = UART6_IRQn,                                                                                     \
        .clock_source = 0,                                                                                          \
        .pin_tx = {.pin_AFM = BSP_UART6_TX_PIN_AFM, .pin_AFx = BSP_UART6_TX_PIN_AFx, .pin_name = BSP_UART6_TX_PIN}, \
        .pin_rx = {.pin_AFM = BSP_UART6_RX_PIN_AFM, .pin_AFx = BSP_UART6_RX_PIN_AFx, .pin_name = BSP_UART6_RX_PIN}, \
    }
#else
#define UART6_CONFIG                                                               \
    {                                                                              \
        .name = "uart6",                                                           \
        .Instance = UART6,                                                         \
        .irq_type = UART6_IRQn,                                                    \
        .pin_tx = {.pin_AFx = BSP_UART6_TX_PIN_AFx, .pin_name = BSP_UART6_TX_PIN}, \
        .pin_rx = {.pin_AFx = BSP_UART6_RX_PIN_AFx, .pin_name = BSP_UART6_RX_PIN}, \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* UART6_CONFIG */

#if defined(BSP_UART6_RX_USING_DMA)
#ifndef UART6_DMA_RX_CONFIG
#define UART6_DMA_RX_CONFIG                                         \
    {                                                               \
        .Instance = UART6_RX_DMA_INSTANCE,                          \
        .channel = UART6_RX_DMA_CHANNEL,                            \
        .dma_irq = UART6_RX_DMA_IRQ,                                \
        .S_Peripheral = UART6_RX_SRC_DMA_HS,                        \
        .D_Peripheral = UART6_RX_DST_DMA_HS,                        \
    }
#endif /* UART6_DMA_RX_CONFIG */
#endif /* BSP_UART6_RX_USING_DMA */

#if defined(BSP_UART6_TX_USING_DMA)
#ifndef UART6_DMA_TX_CONFIG
#define UART6_DMA_TX_CONFIG                                         \
    {                                                               \
        .Instance = UART6_TX_DMA_INSTANCE,                          \
        .channel = UART6_TX_DMA_CHANNEL,                            \
        .dma_irq = UART6_TX_DMA_IRQ,                                \
        .S_Peripheral = UART6_TX_SRC_DMA_HS,                        \
        .D_Peripheral = UART6_TX_DST_DMA_HS,                        \
    }
#endif /* UART6_DMA_TX_CONFIG */
#endif /* BSP_UART6_TX_USING_DMA */
#endif /* BSP_USING_UART6 */


#if defined(BSP_USING_UART7)
#ifndef UART7_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define UART7_CONFIG                                                                                                \
    {                                                                                                               \
        .name = "uart7",                                                                                            \
        .Instance = UART7,                                                                                          \
        .irq_type = UART7_IRQn,                                                                                     \
        .clock_source = 1,                                                                                          \
        .pin_tx = {.pin_AFM = BSP_UART7_TX_PIN_AFM, .pin_AFx = BSP_UART7_TX_PIN_AFx, .pin_name = BSP_UART7_TX_PIN}, \
        .pin_rx = {.pin_AFM = BSP_UART7_RX_PIN_AFM, .pin_AFx = BSP_UART7_RX_PIN_AFx, .pin_name = BSP_UART7_RX_PIN}, \
    }
#else
#define UART7_CONFIG                                                               \
    {                                                                              \
        .name = "uart7",                                                           \
        .Instance = UART7,                                                         \
        .irq_type = UART7_IRQn,                                                    \
        .pin_tx = {.pin_AFx = BSP_UART7_TX_PIN_AFx, .pin_name = BSP_UART7_TX_PIN}, \
        .pin_rx = {.pin_AFx = BSP_UART7_RX_PIN_AFx, .pin_name = BSP_UART7_RX_PIN}, \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* UART7_CONFIG */

#if defined(BSP_UART7_RX_USING_DMA)
#ifndef UART7_DMA_RX_CONFIG
#define UART7_DMA_RX_CONFIG                                         \
    {                                                               \
        .Instance = UART7_RX_DMA_INSTANCE,                          \
        .channel = UART7_RX_DMA_CHANNEL,                            \
        .dma_irq = UART7_RX_DMA_IRQ,                                \
        .S_Peripheral = UART7_RX_SRC_DMA_HS,                        \
        .D_Peripheral = UART7_RX_DST_DMA_HS,                        \
    }
#endif /* UART7_DMA_RX_CONFIG */
#endif /* BSP_UART7_RX_USING_DMA */

#if defined(BSP_UART7_TX_USING_DMA)
#ifndef UART7_DMA_TX_CONFIG
#define UART7_DMA_TX_CONFIG                                         \
    {                                                               \
        .Instance = UART7_TX_DMA_INSTANCE,                          \
        .channel = UART7_TX_DMA_CHANNEL,                            \
        .dma_irq = UART7_TX_DMA_IRQ,                                \
        .S_Peripheral = UART7_TX_SRC_DMA_HS,                        \
        .D_Peripheral = UART7_TX_DST_DMA_HS,                        \
    }
#endif /* UART7_DMA_TX_CONFIG */
#endif /* BSP_UART7_TX_USING_DMA */
#endif /* BSP_USING_UART7 */

#ifdef __cplusplus
}
#endif

#endif /* __UART_CONFIG_H__ */
