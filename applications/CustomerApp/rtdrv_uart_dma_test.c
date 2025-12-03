/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-11-19     tinypuma       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "drv_common.h"

#define DBG_TAG "main"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

#define THREAD_PRIORITY    16
#define THREAD_STACK_SIZE  2048
#define THREAD_TIMESLICE   5

/* 可在此处修改需要控制的串口外设 */
//#define UART_NAME "uart5"
#define UART_NAME "uart4"

struct mq_msg
{
    rt_device_t dev;  //设备句柄
    rt_size_t size;  //接收数据的大小
};

static rt_uint8_t thread_stack[THREAD_STACK_SIZE];
static rt_device_t dev_uart;
static rt_mq_t uart_rx_mq;
static struct rt_thread tid_dev_uart;
static struct serial_configure config = RT_SERIAL_CONFIG_DEFAULT;

/**
  * @name       uart_rx_ind
  * @brief      串口回调处理
  * @param      rt_device_t dev， rt_size_t size
  * @retval     RT_EOK
  * @date       2024年7月11日15:31:19
  */
rt_err_t uart_rx_ind(rt_device_t dev, rt_size_t size)
{
    struct mq_msg msg;
    msg.dev = dev;
    msg.size = size;

    rt_mq_send(uart_rx_mq, &msg, sizeof(msg));

    return RT_EOK;
}

/**
  * @name       dev_uart_thread_entry
  * @brief      线程处理
  * @param      none
  * @retval     none
  * @date       2024年7月11日15:29:43
  */
void dev_uart_thread_entry(void *parameter)
{
    uint8_t buf[30];
    struct mq_msg msg;
    rt_size_t rx_len;

    while (1)
    {
        rt_memset(&msg, 0, sizeof(msg));
        rt_memset(&buf, 0, sizeof(buf));

        if (rt_mq_recv(uart_rx_mq, &msg, sizeof(msg), RT_WAITING_FOREVER) > RT_EOK)
        {
            rx_len = rt_device_read(msg.dev, 0, &buf, msg.size);
            rt_device_write(dev_uart, 0, &buf, rx_len);

            for (int i = 0; i < rx_len && i < sizeof(buf); ++i)
            {
                rt_kprintf("%#x, ", buf[i]);
            }
            rt_kprintf("\n");
        }
            rt_thread_delay(10);
    }
}

/**
  * @name       rtdrv_uart_dma_init
  * @brief      uart初始化与创建消息队列
  * @param      none
  * @retval     -1: rt_device_find err
  * @date       2024年7月11日15:27:49
  */
static int rtdrv_uart_dma_init(void)
{
    uart_rx_mq = rt_mq_create("uart_mq", 128, 8, RT_IPC_FLAG_FIFO);

    /* config uart: mode dma, uart_rx_ind */
    dev_uart = rt_device_find(UART_NAME); //查找UART设备

    if (dev_uart == RT_NULL)
    {
        rt_kprintf("rt_device_find uart err\n");
        return RT_ERROR;
    }

    rt_device_control(dev_uart, RT_DEVICE_CTRL_CONFIG, &config);
    rt_device_open(dev_uart, RT_DEVICE_FLAG_RDWR | RT_DEVICE_FLAG_DMA_RX);
    rt_device_set_rx_indicate(dev_uart, uart_rx_ind);

    return RT_TRUE;
}

/**
  * @name       rtdrv_uart_dma_impl && INIT_APP_EXPORT && create_rtdrv_uart_dma_tid
  * @brief      静态线程创建
  * @param      none
  * @retval     -1: rt_thread_init err
  * @date       2024年7月11日15:25:48
  */
int create_rtdrv_uart_dma_tid(void)
{
    rtdrv_uart_dma_init();

    rt_thread_init(&tid_dev_uart, "dev_uart_task", dev_uart_thread_entry, NULL, thread_stack,
            THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    rt_thread_startup(&tid_dev_uart);

    return 0;
}

int rtdrv_uart_dma_impl(void)
{
    create_rtdrv_uart_dma_tid();
}
INIT_APP_EXPORT(rtdrv_uart_dma_impl);
/******************** end of file *******************/
