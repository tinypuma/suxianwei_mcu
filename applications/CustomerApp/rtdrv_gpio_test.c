/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author        Notes
 * 2022-12-07     huyt          the first version
 * 2024-06-06     sunzhongming  the second version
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

#define THREAD_PRIORITY    16
#define THREAD_STACK_SIZE  1024
#define THREAD_TIMESLICE   5

static rt_uint8_t thread_stack[THREAD_STACK_SIZE];
static struct rt_thread tid_gpio;
static rt_base_t test_pin_output;
static rt_base_t test_pin_input;

static void mx_rt_pin_toggle(rt_base_t pin);
void mx_input_callback(void *args);

/**
  * @name       mx_rt_pin_toggle
  * @brief      IO口翻转函数
  * @param      rt_base_t pin
  * @retval     none
  * @date       2024-6-6 17:56:10
  */
static void mx_rt_pin_toggle(rt_base_t pin)
{
    static rt_uint8_t i = 1;
    i ^= 1;

    rt_pin_write(pin, i);
}

/**
  * @name       mx_input_callback
  * @brief      输入回调函数
  * @param      void *args
  * @retval     none
  * @date       2024-6-6 17:55:26
  */
void mx_input_callback(void *args)
{
    rt_kprintf("input_PB24\n");
}

/**
  * @name       thread_gpio_entry
  * @brief      线程处理
  * @param      void* parameter
  * @retval     none
  * @date       2024-6-6 17:58:49
  */
static void thread_gpio_entry(void* parameter)
{
    //配置PB29为推挽输出
    test_pin_output = rt_pin_get("PB29");
    rt_pin_mode(test_pin_output, PIN_MODE_OUTPUT);

    //配置PB24为上拉输入，注意GPIOB无上、下拉功能
    test_pin_input = rt_pin_get("PB24");
    rt_pin_mode(test_pin_input, PIN_MODE_INPUT);
    rt_pin_attach_irq(test_pin_input, PIN_IRQ_MODE_FALLING, mx_input_callback, NULL);
    rt_pin_irq_enable(test_pin_input, PIN_IRQ_ENABLE);

    while(1)
    {
        rt_kprintf("RT_GPIO_Test\n");
        mx_rt_pin_toggle(test_pin_output);
        rt_thread_delay(1000);
    }
}

/**
  * @name       rt_test_gpio_impl && INIT_APP_EXPORT
  * @brief      静态线程创建
  * @param      none
  * @retval     -1: rt_thread_init err
  * @date       2024-6-6 17:58:05
  */
int rtdrv_gpio_impl(void)
{
    if(RT_EOK != rt_thread_init(&tid_gpio, "tid_gpio", thread_gpio_entry, NULL, thread_stack, THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE))
    {
        rt_kprintf("rt_thread_init tid_gpio err\n");
        return -1;
    }
    else {
        rt_thread_startup(&tid_gpio);
    }

    return 0;
}
INIT_APP_EXPORT(rtdrv_gpio_impl);
