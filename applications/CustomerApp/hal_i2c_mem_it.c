/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-10     huyt         the first version
 * 2024-10-09     szm          the second version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "gc90xx.h"

//中断模式: 0x00仅主发送   0x01仅主接收
#define TEST_I2Cx_MEM_IT_MODE   0x01

/* 外设及引脚配置 */
#define TEST_I2C_INSTANCE                   I2C2
#define TEST_I2C_IRQN                       I2C2_IRQn
#define TEST_I2C_SCL_PORT                   GPIOB
#define TEST_I2C_SDA_PORT                   GPIOB
#define TEST_I2C_SCL_PIN                    GPIO_PIN_10
#define TEST_I2C_SDA_PIN                    GPIO_PIN_11
#define TEST_I2C_SCL_AF                     (uint32_t)GPIO_AF2
#define TEST_I2C_SDA_AF                     (uint32_t)GPIO_AF2

/* 访问长度 & 从机地址*/
#define PAGE_SIZE                           8
#define Addr_Dest                           0x50    //从机地址
#define Addr_DEST_MEMREG                    0x02    //从机内部寄存器地址
#define Addr_Self                           0x56

static I2C_HandleTypeDef hi2c = {0};
static uint8_t IICTxTmpBuf[32] = {0};
static uint8_t IICRxTmpBuf[32] = {0};
static uint8_t MasterTx_done_flg = 1;
static uint8_t MasterRx_done_flg = 1;

static void TEST_I2C_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_I2C_IRQHandler(&hi2c);

    /* leave interrupt */
    rt_interrupt_leave();
}

/** @brief iic transmit complete callback
  * @param hi2c: i2c handle
  * @retval none
  */
static void TEST_I2CTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == TEST_I2C_INSTANCE)
    {
        MasterTx_done_flg = 1;
    }
}

/** @brief iic receive complete callback
  * @param hi2c: i2c handle
  * @retval none
  */
static void TEST_I2CRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == TEST_I2C_INSTANCE)
    {
        /* 若使用USB转I2C工具，需要再调试模式下查看运行状态，
         * 当USB工具配置为从机模式时，
         * 主机访问数据速度远大于USB工具回数据的速度，从而上位机工具崩溃
         * 使用eeprom或其他实际硬件时，无此影响 */
        HAL_I2C_Mem_Read_IT(hi2c, Addr_Dest, Addr_DEST_MEMREG, I2C_MEMADD_SIZE_8BIT, IICTxTmpBuf, PAGE_SIZE);
    }
}

/** @brief iic error callback
  * @param hi2c: i2c handle
  * @retval none
  */
static void TEST_I2CErrorCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == TEST_I2C_INSTANCE)
    {

    }
}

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
    hi2c.Init.rx_fifo_threshold = 0;
    HAL_I2C_Init(&hi2c);

    HAL_I2C_RegisterCallback(&hi2c, HAL_I2C_MEM_TX_COMPLETE_CB_ID, TEST_I2CTxCpltCallback);
    HAL_I2C_RegisterCallback(&hi2c, HAL_I2C_MEM_RX_COMPLETE_CB_ID, TEST_I2CRxCpltCallback);
    HAL_I2C_RegisterCallback(&hi2c, HAL_I2C_ERROR_CB_ID, TEST_I2CErrorCallback);
    ECLIC_Register_IRQ(TEST_I2C_IRQN, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 0, TEST_I2C_IRQHandler);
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
#if (TEST_I2Cx_MEM_IT_MODE == 0x00)
        if(MasterTx_done_flg == 1)
        {
            MasterTx_done_flg = 0;
            HAL_I2C_Mem_Write_IT(&hi2c, Addr_Dest, Addr_DEST_MEMREG, I2C_MEMADD_SIZE_8BIT, IICTxTmpBuf, PAGE_SIZE);
        }
#else
        //上电运行一次
        if (MasterRx_done_flg == 1)
        {
            MasterRx_done_flg = 0;
            HAL_I2C_Mem_Read_IT(&hi2c, Addr_Dest, Addr_DEST_MEMREG, I2C_MEMADD_SIZE_8BIT, IICTxTmpBuf, PAGE_SIZE);
        }
#endif
        rt_thread_mdelay(500);
    }
}

/* 线程创建参数 */
#define THREAD_PRIORITY    16
#define THREAD_STACK_SIZE  2048
#define THREAD_TIMESLICE   5
rt_align(RT_ALIGN_SIZE)
static rt_uint8_t thread_stack[THREAD_STACK_SIZE];
static struct rt_thread tid_i2c_mem;
int create_hal_i2c_mem_it_init(void)
{
    rt_thread_init(&tid_i2c_mem, "hal_i2c_mem", create_hal_i2c_mem_entry, NULL, thread_stack,
                   THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    rt_thread_startup(&tid_i2c_mem);

    return 0;
}
INIT_APP_EXPORT(create_hal_i2c_mem_it_init);
