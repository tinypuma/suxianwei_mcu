/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-02     huyt       the first version
 */
#ifndef __PIN_CONFIG_H__
#define __PIN_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif


#define DRV_PIN_DEBUG_LVL               DBG_INFO

#define DRV_PIN_PORT_FAMILY_COUNT       32
#define DRV_GPIOA_PORT                  GPIOA
#define DRV_GPIOB_PORT                  GPIOB
#define DRV_GPIOC_PORT                  GPIOC
#define DRV_GPIOD_PORT                  GPIOD

#define __HW_PIN(_port, _irq)   \
{                               \
    .port = GPIO##_port,        \
    .irq_type = _irq,           \
    {                           \
        {.pin = GPIO_PIN_0,  .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_1,  .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_2,  .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_3,  .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_4,  .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_5,  .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_6,  .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_7,  .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_8,  .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_9,  .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_10, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_11, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_12, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_13, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_14, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_15, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_16, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_17, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_18, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_19, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_20, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_21, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_22, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_23, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_24, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_25, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_26, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_27, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_28, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_29, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_30, .mode = 0, .hdr = 0, .args = 0}, \
        {.pin = GPIO_PIN_31, .mode = 0, .hdr = 0, .args = 0}, \
    }, \
}

#if defined(BSP_USING_GPIOA)
#ifndef GPIOA_CONFIG
#define GPIOA_CONFIG   __HW_PIN(A, GPIOA_IRQn)
#endif /* GPIOA_CONFIG */
#endif /* BSP_USING_GPIOA */

#if defined(BSP_USING_GPIOB)
#ifndef GPIOB_CONFIG
#define GPIOB_CONFIG   __HW_PIN(B, GPIOB_IRQn)
#endif /* GPIOB_CONFIG */
#endif /* BSP_USING_GPIOB */

#if defined(BSP_USING_GPIOC)
#ifndef GPIOC_CONFIG
#define GPIOC_CONFIG   __HW_PIN(C, GPIOC_IRQn)
#endif /* GPIOC_CONFIG */
#endif /* BSP_USING_GPIOC */

#if defined(BSP_USING_GPIOD)
#ifndef GPIOD_CONFIG
#define GPIOD_CONFIG   __HW_PIN(D, GPIOD_IRQn)
#endif /* GPIOD_CONFIG */
#endif /* BSP_USING_GPIOD */


#ifdef __cplusplus
}
#endif

#endif /* __PIN_CONFIG_H__ */
