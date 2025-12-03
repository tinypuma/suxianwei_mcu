/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-08-01     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <drv_dma.h>
#include "gc90xx.h"
#include "delay.h"

#define DBG_TAG         "T.I2CBIT"
#define DBG_LVL         DBG_INFO
#include <rtdbg.h>

static rt_int32_t scl_status;
static void drv_set_sda(void *data, rt_int32_t state)
{
    HAL_GPIO_SetDir(GPIOC, GPIO_PIN_2, GPIO_DIR_OUTPUT);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_2, state == 0 ? GPIO_PIN_RESET : GPIO_PIN_SET);
}
static void drv_set_scl(void *data, rt_int32_t state)
{
    HAL_GPIO_SetDir(GPIOC, GPIO_PIN_0, GPIO_DIR_OUTPUT);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, state == 0 ? GPIO_PIN_RESET : GPIO_PIN_SET);
    scl_status = state;
}
static rt_int32_t drv_get_sda(void *data)
{
    HAL_GPIO_SetDir(GPIOC, GPIO_PIN_2, GPIO_DIR_INPUT);
    return (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_2) == GPIO_PIN_RESET ? 0: 1);
}
static rt_int32_t drv_get_scl(void *data)
{
    return scl_status;
//    HAL_GPIO_SetDir(GPIOC, GPIO_PIN_0, GPIO_DIR_INPUT);
//    return (HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_0) == GPIO_PIN_RESET ? 0: 1);
}

static void drv_udelay(rt_uint32_t us)
{
    udelay(us);
}
static void drv_pin_init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct_t = {0};
    HAL_GPIO_StructInit(&GPIO_InitStruct_t);

    GPIO_InitStruct_t.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct_t.Pull = GPIO_NOPULL;
    GPIO_InitStruct_t.Pin = GPIO_PIN_17 | GPIO_PIN_19;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct_t);
    // sda
    GPIO_InitStruct_t.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct_t.Pin = GPIO_PIN_2;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct_t);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_2, GPIO_PIN_SET);
    // scl
    GPIO_InitStruct_t.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct_t.Pin = GPIO_PIN_0;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct_t);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_SET);
    scl_status = 1;
}

struct rt_i2c_bus_device i2c_bit_bus;
struct rt_i2c_bit_ops ops =
{
    .set_sda  = drv_set_sda,
    .set_scl  = drv_set_scl,
    .get_sda  = drv_get_sda,
    .get_scl  = drv_get_scl,
    .udelay   = drv_udelay,
    .pin_init = drv_pin_init,
};

static uint8_t buff[16];
int test_i2c_bit(int argc, char *argv[])
{
    rt_kprintf("i2cbit test");
    ops.delay_us = 200;
    ops.timeout = 1000;
    i2c_bit_bus.priv = &ops;
    rt_i2c_bit_add_bus(&i2c_bit_bus, "i2cbit");
    for (int i = 0; i < sizeof(buff); ++i)
    {
        buff[i] = i+1;
    }
    struct rt_i2c_bus_device *dev = rt_i2c_bus_device_find("i2cbit");
    if(dev != NULL)
    {
        rt_kprintf("i2cbit test begin");
        for (int i = 0; i < 5; ++i) {
            rt_i2c_master_send(dev, 0x51, RT_I2C_WR, buff, sizeof(buff));
            rt_thread_mdelay(200);
        }
    }
    rt_kprintf("exit");
}
MSH_CMD_EXPORT(test_i2c_bit, test i2c in mode bit.);

