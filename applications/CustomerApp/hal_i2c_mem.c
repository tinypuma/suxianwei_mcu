/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-08-07     Administrator       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "drv_common.h"

//阻塞模式: 0x00仅主发送   0x01仅主接收
#define TEST_I2Cx_MEM_MODE   0x00



#define TEST_I2C_INSTANCE                   I2C2
#define TEST_I2C_IRQN                       I2C2_IRQn
#define TEST_I2C_SCL_PORT                   GPIOB
#define TEST_I2C_SDA_PORT                   GPIOB
#define TEST_I2C_SCL_PIN                    GPIO_PIN_10
#define TEST_I2C_SDA_PIN                    GPIO_PIN_11
#define TEST_I2C_SCL_AF                     (uint32_t)GPIO_AF2
#define TEST_I2C_SDA_AF                     (uint32_t)GPIO_AF2

#define Addr_DEST                           0x50
#define Addr_DEST_MEMREG                    0x02
#define PAGE_SIZE                           8       /* 页大小 */
#define Addr_Self                           0x56

static I2C_HandleTypeDef hi2c = {0};
static uint8_t IICTxTmpBuf[32] = {0};
static uint8_t IICRxTmpBuf[32] = {0};

static void i2c_mspinit(I2C_HandleTypeDef *hi2c)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    HAL_GPIO_StructInit(&GPIO_InitStruct);

    /* tx pin initialize */
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = TEST_I2C_SCL_AF;
    GPIO_InitStruct.Pin = TEST_I2C_SCL_PIN;
    HAL_GPIO_Init(TEST_I2C_SCL_PORT, &GPIO_InitStruct);

    /* rx pin initialize */
    GPIO_InitStruct.Alternate = TEST_I2C_SDA_AF;
    GPIO_InitStruct.Pin = TEST_I2C_SDA_PIN;
    HAL_GPIO_Init(TEST_I2C_SDA_PORT, &GPIO_InitStruct);
    __HAL_RCC_I2C2_CLK_ENABLE();
}

static uint8_t i2c_config(void)
{
    hi2c.Instance = TEST_I2C_INSTANCE;
    HAL_I2C_StructInit(&hi2c);
    HAL_I2C_RegisterCallback(&hi2c, HAL_I2C_MSPINIT_CB_ID, i2c_mspinit);
    hi2c.Init.OwnAddress1 = Addr_Self;
    hi2c.Init.OwnAddress2 = Addr_Self;
    hi2c.Init.rx_fifo_threshold = 0x0F;
    HAL_I2C_Init(&hi2c);
}

static void create_hal_i2c_mem_entry(void* parameter)
{
    //初始化IICTxTmpBuf
    for(uint8_t i = 0; i < sizeof(IICTxTmpBuf); i++)
    {
        IICTxTmpBuf[i] = i;
    }

    i2c_config();

    while(1)
    {
#if (TEST_I2Cx_MEM_MODE == 0x00)
        if(HAL_I2C_IsDeviceReady(&hi2c, Addr_DEST, 300, HAL_MAX_DELAY) != HAL_TIMEOUT)
        {
            HAL_I2C_Mem_Write(&hi2c, Addr_DEST, Addr_DEST_MEMREG, I2C_MEMADD_SIZE_8BIT, IICTxTmpBuf, PAGE_SIZE, 2000);
        }
#else
        if(HAL_I2C_IsDeviceReady(&hi2c, Addr_DEST, 300, HAL_MAX_DELAY) != HAL_TIMEOUT)
        {
            HAL_I2C_Mem_Read(&hi2c, Addr_DEST, Addr_DEST_MEMREG, I2C_MEMADD_SIZE_8BIT, IICRxTmpBuf, PAGE_SIZE, HAL_TIMEOUT);
        }
#endif
        rt_thread_mdelay(500);
    }
}

#define THREAD_PRIORITY    16
#define THREAD_STACK_SIZE  2048
#define THREAD_TIMESLICE   5
rt_align(RT_ALIGN_SIZE)
static rt_uint8_t thread_stack[THREAD_STACK_SIZE];
static struct rt_thread tid_hal_i2c;
int create_hal_i2c_mem_init(void)
{
    rt_thread_init(&tid_hal_i2c, "hal_i2c_mem", create_hal_i2c_mem_entry, NULL, thread_stack,
                   THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    rt_thread_startup(&tid_hal_i2c);

    return 0;
}

//INIT_APP_EXPORT(create_hal_i2c_mem_init);
