/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-10     Administrator       the first version
 */
//特别说明：GC9005芯片GPIOA、GPIOB和GPIOC这三组引脚内部没有上拉，下拉功能
//          因此直接将芯片IO引出然后配置为输入模式，打开中断并进行上升沿、下降沿和高低电平的检测是不行的，
//          具体现象为中断频繁进入，与预期仅仅进入一次中断不符
//          因此硬件电路在进行设计时需要将配置为输入中断的IO进行外部上拉或者下拉处理

#include <rtthread.h>
#include <rtdevice.h>
#include "drv_common.h"
#include "board.h"

#define DBG_TAG     "T.GPIO.IT"
#define DBG_LVL     DBG_LOG
#include <rtdbg.h>

/*线程创建 ---start for*/
#define THREAD_PRIORITY    20
#define THREAD_STACK_SIZE  2048
#define THREAD_TIMESLICE   5

static struct rt_thread tid_hal_gpio;
static rt_uint8_t thread_stack[THREAD_STACK_SIZE];

static void mxhal_gpio_init(void);

static void INPUT_EXTI_FUN(void)
{
    rt_interrupt_enter();

    if(HAL_GPIO_GetInterruptStatus(GPIOB, GPIO_PIN_24))
    {
        HAL_GPIO_ClearInterruptFlag(GPIOB, GPIO_PIN_24);
        LOG_D("interrupt normal.");
    }

    rt_interrupt_leave();
}

static void mxhal_gpio_init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    HAL_GPIO_StructInit(&GPIO_InitStruct);

    //配置PB29为推完输出
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF0;
    GPIO_InitStruct.Pin = GPIO_PIN_29;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    //配置PB24为上升沿检测
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT | GPIO_MODE_IT_FALLING;
    GPIO_InitStruct.Pin = GPIO_PIN_24;
    HAL_GPIO_SetInterrupt(GPIOB, &GPIO_InitStruct, ENABLE);
    ECLIC_Register_IRQ(GPIOB_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 0, INPUT_EXTI_FUN);
}

static void hal_gpio_thread_entry(void* parameter)
{
    mxhal_gpio_init();

    while(1)
    {
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_29);
        rt_thread_mdelay(1000);
    }
}

int create_hal_gpio_thread(void)
{
    rt_thread_init(&tid_hal_gpio, "hal_gpio", hal_gpio_thread_entry, NULL, thread_stack,
                   THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    rt_thread_startup(&tid_hal_gpio);

    return 0;
}

int hal_gpio_impl(void)
{
    create_hal_gpio_thread();
}
//INIT_APP_EXPORT(hal_gpio_impl);
