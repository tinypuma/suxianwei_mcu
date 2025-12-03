/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-24     huyt        the first version
 */
#ifndef __I2C_CONFIG_H__
#define __I2C_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif


#define DRV_I2C_DEBUG_LVL               DBG_INFO
#define DRV_I2C_TIMEOUT_MS              (1000)

#if defined(BSP_USING_I2C0)
#ifndef I2C0_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define I2C0_CONFIG                                                                                                     \
    {                                                                                                                   \
        .name = "i2c0",                                                                                                 \
        .Instance = I2C0,                                                                                               \
        .irq_type = I2C0_IRQn,                                                                                          \
        .pin_scl = {.pin_AFx = BSP_I2C0_SCL_PIN_AFx, .pin_AFx = BSP_I2C0_SCL_PIN_AFx,  .pin_name = BSP_I2C0_SCL_PIN},   \
        .pin_sda = {.pin_AFx = BSP_I2C0_SDA_PIN_AFx, .pin_AFx = BSP_I2C0_SDA_PIN_AFx,  .pin_name = BSP_I2C0_SDA_PIN},   \
    }
#else
#define I2C0_CONFIG                                                                   \
    {                                                                                 \
        .name = "i2c0",                                                               \
        .Instance = I2C0,                                                             \
        .irq_type = I2C0_IRQn,                                                        \
        .pin_scl = {.pin_AFx = BSP_I2C0_SCL_PIN_AFx, .pin_name = BSP_I2C0_SCL_PIN},   \
        .pin_sda = {.pin_AFx = BSP_I2C0_SDA_PIN_AFx, .pin_name = BSP_I2C0_SDA_PIN},   \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* I2C0_CONFIG */
#endif /* BSP_USING_I2C0 */

#if defined(BSP_USING_I2C1)
#ifndef I2C1_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define I2C1_CONFIG                                                                                                     \
    {                                                                                                                   \
        .name = "i2c1",                                                                                                 \
        .Instance = I2C1,                                                                                               \
        .irq_type = I2C1_IRQn,                                                                                          \
        .pin_scl = {.pin_AFx = BSP_I2C1_SCL_PIN_AFx, .pin_AFx = BSP_I2C1_SCL_PIN_AFx,  .pin_name = BSP_I2C1_SCL_PIN},   \
        .pin_sda = {.pin_AFx = BSP_I2C1_SDA_PIN_AFx, .pin_AFx = BSP_I2C1_SDA_PIN_AFx,  .pin_name = BSP_I2C1_SDA_PIN},   \
    }
#else
#define I2C1_CONFIG                                                                   \
    {                                                                                 \
        .name = "i2c1",                                                               \
        .Instance = I2C1,                                                             \
        .irq_type = I2C1_IRQn,                                                        \
        .pin_scl = {.pin_AFx = BSP_I2C1_SCL_PIN_AFx, .pin_name = BSP_I2C1_SCL_PIN},   \
        .pin_sda = {.pin_AFx = BSP_I2C1_SDA_PIN_AFx, .pin_name = BSP_I2C1_SDA_PIN},   \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* I2C1_CONFIG */
#endif /* BSP_USING_I2C1 */

#if defined(BSP_USING_I2C2)
#ifndef I2C2_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 2U)
#define I2C2_CONFIG                                                                                                     \
    {                                                                                                                   \
        .name = "i2c2",                                                                                                 \
        .Instance = I2C2,                                                                                               \
        .irq_type = I2C2_IRQn,                                                                                          \
        .pin_scl = {.pin_AFx = BSP_I2C2_SCL_PIN_AFx, .pin_AFx = BSP_I2C2_SCL_PIN_AFx,  .pin_name = BSP_I2C2_SCL_PIN},   \
        .pin_sda = {.pin_AFx = BSP_I2C2_SDA_PIN_AFx, .pin_AFx = BSP_I2C2_SDA_PIN_AFx,  .pin_name = BSP_I2C2_SDA_PIN},   \
    }
#else
#define I2C2_CONFIG                                                                   \
    {                                                                                 \
        .name = "i2c2",                                                               \
        .Instance = I2C2,                                                             \
        .irq_type = I2C2_IRQn,                                                        \
        .pin_scl = {.pin_AFx = BSP_I2C2_SCL_PIN_AFx, .pin_name = BSP_I2C2_SCL_PIN},   \
        .pin_sda = {.pin_AFx = BSP_I2C2_SDA_PIN_AFx, .pin_name = BSP_I2C2_SDA_PIN},   \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* I2C2_CONFIG */
#endif /* BSP_USING_I2C2 */

#if defined(BSP_USING_I3C3)
#ifndef I3C3_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 3U)
#define I3C3_CONFIG                                                                                                     \
    {                                                                                                                   \
        .name = "i3c3",                                                                                                 \
        .Instance = I3C3,                                                                                               \
        .irq_type = I3C3_IRQn,                                                                                          \
        .pin_scl = {.pin_AFx = BSP_I3C3_SCL_PIN_AFx, .pin_AFx = BSP_I3C3_SCL_PIN_AFx,  .pin_name = BSP_I3C3_SCL_PIN},   \
        .pin_sda = {.pin_AFx = BSP_I3C3_SDA_PIN_AFx, .pin_AFx = BSP_I3C3_SDA_PIN_AFx,  .pin_name = BSP_I3C3_SDA_PIN},   \
    }
#else
#define I3C3_CONFIG                                                                   \
    {                                                                                 \
        .name = "i3c3",                                                               \
        .Instance = I3C3,                                                             \
        .irq_type = I3C3_IRQn,                                                        \
        .pin_scl = {.pin_AFx = BSP_I3C3_SCL_PIN_AFx, .pin_name = BSP_I3C3_SCL_PIN},   \
        .pin_sda = {.pin_AFx = BSP_I3C3_SDA_PIN_AFx, .pin_name = BSP_I3C3_SDA_PIN},   \
    }
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* I3C3_CONFIG */
#endif /* BSP_USING_I3C3 */

#ifdef __cplusplus
}
#endif

#endif /* __I2C_CONFIG_H__ */
