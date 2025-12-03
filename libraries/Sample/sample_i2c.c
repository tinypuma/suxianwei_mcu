/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-08-06     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <drv_dma.h>
#include "gc90xx.h"

#define DBG_TAG         "T.I2C"
#define DBG_LVL         DBG_INFO
#include <rtdbg.h>

static rt_sem_t dynamic_sem = RT_NULL;
#define USE_SEM_FLAG  1

static I2C_HandleTypeDef hi2c0 = {.Instance = I2C0};
static I2C_HandleTypeDef hi2c1 = {.Instance = I2C1};

static void TEST_I2C1_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_I2C_IRQHandler(&hi2c1);

    /* leave interrupt */
    rt_interrupt_leave();
}
static void TEST_HAL_I2C_MspInit(I2C_HandleTypeDef *hi2c)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    HAL_GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    if(hi2c->Instance == I2C0)
    {
        __HAL_RCC_I2C0_CLK_ENABLE();
        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF3;
        GPIO_InitStruct.Pin = GPIO_PIN_4 | GPIO_PIN_5;
        HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
    }
    else if(hi2c->Instance == I2C1)
    {
        __HAL_RCC_I2C1_CLK_ENABLE();
        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
        GPIO_InitStruct.Pin = GPIO_PIN_18 | GPIO_PIN_19;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    }
}
static void TEST_HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
#if(USE_SEM_FLAG)
    rt_sem_release(dynamic_sem);
#endif
}
static void TEST_HAL_I2C_MasterRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
#if(USE_SEM_FLAG)
    rt_sem_release(dynamic_sem);
#endif
}
static void TEST_HAL_I2C_SlaverTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
#if(USE_SEM_FLAG)
    rt_sem_release(dynamic_sem);
#endif
}
static void TEST_HAL_I2C_SlaverRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
#if(USE_SEM_FLAG)
    rt_sem_release(dynamic_sem);
#endif
}
static void TEST_HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
}
#define Addr_Self0  0x55
#define Addr_Self  0x56
#define Addr_Dest  0x57
static uint8_t TX_Buff[32] = {0x32, 0x33, 0x34, 0x35};
#define TEST_MODE  2//0-Master TX    1-Master RX   2-Slave TX    3-Slave RX

int test_i2c(int argc, char *argv[])
{
    rt_err_t result = 0;

    /* 创建一个动态信号量，初始值是 0 */
    dynamic_sem = rt_sem_create("dsem", 0, RT_IPC_FLAG_PRIO);
    if (dynamic_sem == RT_NULL)
    {
        while(1)
        {
            rt_kprintf("create dynamic semaphore failed.\n");
        }
    }
    else
    {
        rt_kprintf("create done. dynamic semaphore value = 0.\n");
    }

    HAL_I2C_StructInit(&hi2c1);
    hi2c1.Init.OwnAddress1 = Addr_Self;
    hi2c1.Init.OwnAddress2 = Addr_Self0;
    HAL_I2C_RegisterCallback(&hi2c1, HAL_I2C_MSPINIT_CB_ID, TEST_HAL_I2C_MspInit);
    HAL_I2C_Init(&hi2c1);
    HAL_I2C_RegisterCallback(&hi2c1, HAL_I2C_MASTER_TX_COMPLETE_CB_ID, TEST_HAL_I2C_MasterTxCpltCallback);
    HAL_I2C_RegisterCallback(&hi2c1, HAL_I2C_MASTER_RX_COMPLETE_CB_ID, TEST_HAL_I2C_MasterRxCpltCallback);
    HAL_I2C_RegisterCallback(&hi2c1, HAL_I2C_SLAVE_TX_COMPLETE_CB_ID, TEST_HAL_I2C_SlaverTxCpltCallback);
    HAL_I2C_RegisterCallback(&hi2c1, HAL_I2C_SLAVE_RX_COMPLETE_CB_ID, TEST_HAL_I2C_SlaverRxCpltCallback);
    HAL_I2C_RegisterCallback(&hi2c1, HAL_I2C_ERROR_CB_ID, TEST_HAL_I2C_ErrorCallback);
    ECLIC_Register_IRQ(I2C1_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, TEST_I2C1_IRQHandler);

    while(1)
    {
#if(TEST_MODE == 0)
        HAL_I2C_Master_Transmit_IT(&hi2c1, Addr_Dest, TX_Buff, 4);
#if(USE_SEM_FLAG)
        /* 永久方式等待信号量，获取到信号量 */
        result = rt_sem_take(dynamic_sem, RT_WAITING_FOREVER);
        if (result != RT_EOK)
        {
            rt_kprintf("take a dynamic semaphore, failed.\n");
            rt_sem_delete(dynamic_sem);
            return;
        }
        else
        {
            rt_kprintf("take a dynamic semaphore.\n");
            rt_kprintf("I2C Master TX buff:{%x, %x, %x, %x}\n", TX_Buff[0], TX_Buff[1], TX_Buff[2], TX_Buff[3]);
        }
#endif
#elif(TEST_MODE == 1)
        HAL_I2C_Master_Receive_IT(&hi2c1, Addr_Dest, TX_Buff, 16);
#if(USE_SEM_FLAG)
        /* 永久方式等待信号量，获取到信号量 */
        result = rt_sem_take(dynamic_sem, RT_WAITING_FOREVER);
        if (result != RT_EOK)
        {
            rt_kprintf("take a dynamic semaphore, failed.\n");
            rt_sem_delete(dynamic_sem);
            return;
        }
        else
        {
            rt_kprintf("take a dynamic semaphore.\n");
            rt_kprintf("I2C Master RX buff:{%x, %x, %x, %x}\n", TX_Buff[0], TX_Buff[1], TX_Buff[2], TX_Buff[3]);
        }
#endif
#elif(TEST_MODE == 2)
        HAL_I2C_Slave_Transmit_IT(&hi2c1, TX_Buff, 4);
#if(USE_SEM_FLAG)
        /* 永久方式等待信号量，获取到信号量 */
        result = rt_sem_take(dynamic_sem, RT_WAITING_FOREVER);
        if (result != RT_EOK)
        {
            rt_kprintf("take a dynamic semaphore, failed.\n");
            rt_sem_delete(dynamic_sem);
            return 0;
        }
        else
        {
            rt_kprintf("take a dynamic semaphore.\n");
            rt_kprintf("I2C Slave TX buff:{%x, %x, %x, %x}\n", TX_Buff[0], TX_Buff[1], TX_Buff[2], TX_Buff[3]);
        }
#endif
#else
        HAL_I2C_Slave_Receive_IT(&hi2c1, TX_Buff, 4);
#if(USE_SEM_FLAG)
        /* 永久方式等待信号量，获取到信号量 */
        result = rt_sem_take(dynamic_sem, RT_WAITING_FOREVER);
        if (result != RT_EOK)
        {
            rt_kprintf("take a dynamic semaphore, failed.\n");
            rt_sem_delete(dynamic_sem);
            return;
        }
        else
        {
            rt_kprintf("take a dynamic semaphore.\n");
            rt_kprintf("I2C Slave RX buff:{%x, %x, %x, %x}\n", TX_Buff[0], TX_Buff[1], TX_Buff[2], TX_Buff[3]);
        }
#endif
#endif
    }
    return 0;
}
MSH_CMD_EXPORT(test_i2c, test i2c in mode interrupt.);
