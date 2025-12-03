/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-08-04     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <drv_dma.h>
#include "gc90xx.h"

#define DBG_TAG         "T.SPI.DEV"
#define DBG_LVL         DBG_INFO
#include <rtdbg.h>

#define TEST_DATA_LENGTH    63
static uint8_t s_count = 0;
static struct rt_spi_device dev0 = {.bus = NULL};
static struct rt_spi_device dev1 = {.bus = NULL};
static rt_event_t evt = NULL;
rt_align(64) static uint8_t tx_data[64];
rt_align(64) static uint8_t rx_data[64];

static void slaver_entry(void *param)
{
    rt_ssize_t size = 0;
    LOG_I("slaver_entry");
    rt_event_send(evt, 0x0001);
    size = rt_spi_transfer(&dev0, NULL, rx_data, TEST_DATA_LENGTH);
    if(size != TEST_DATA_LENGTH)
    {
        LOG_E("dev[%s] transfer error", dev0.bus->parent.parent.name);
        goto __exit;
    }
    LOG_I("dev[%s] transfer done,size:%d", dev0.bus->parent.parent.name, size);
    LOG_I("s_count: %02X", s_count);
    for (int i = 0; i < TEST_DATA_LENGTH; ++i) {
        LOG_I("rx_data[%d]:%02X", i, rx_data[i]);
        tx_data[i] = (++s_count);
        rx_data[i] = 0;
    }
    rt_event_send(evt, 0x0001);

    size = rt_spi_transfer(&dev0, tx_data, NULL, TEST_DATA_LENGTH);
    if(size != TEST_DATA_LENGTH)
    {
        LOG_E("dev[%s] transfer error", dev0.bus->parent.parent.name);
        goto __exit;
    }
    LOG_I("dev[%s] transfer done,size:%d", dev0.bus->parent.parent.name, size);
__exit:
    LOG_I("thread  exit");
    rt_thread_delete(rt_thread_self());
}
int test_spi_dev(int argc, char *argv[])
{
    rt_ssize_t size = 0;
    rt_err_t error = RT_EOK;
    rt_uint32_t recved;
    static rt_bool_t __init_flag = RT_FALSE;
    if(__init_flag == RT_FALSE)
    {
        __init_flag = RT_TRUE;
        /*----spi0-----------------------------------------------------------------------*/
        error = rt_spi_bus_attach_device_cspin(&dev0, "s0", "spi0", PIN_NONE, NULL);
        if(error != RT_EOK)
        {
            LOG_E("attach fail");
            goto __exit;
        }
        dev0.config.data_width = 8;
        dev0.config.mode = RT_SPI_SLAVE | RT_SPI_MODE_3 | RT_SPI_MSB;
        dev0.config.max_hz = 1000;
        //rt_spi_take_bus(&dev0);
        //rt_spi_configure(&dev0, &cfg);
        /*----spi1-----------------------------------------------------------------------*/
        error = rt_spi_bus_attach_device_cspin(&dev1, "s1", "spi1", PIN_NONE, NULL);
        if(error != RT_EOK)
        {
            LOG_E("attach fail");
            goto __exit;
        }
        dev1.config.data_width = 8;
        dev1.config.mode = RT_SPI_MASTER | RT_SPI_MODE_3 | RT_SPI_MSB;
        dev1.config.max_hz = 1000;
        //rt_spi_take_bus(&dev1);
        //rt_spi_configure(&dev1, &cfg);
        evt = rt_event_create("spi", RT_IPC_FLAG_FIFO);
    }
    LOG_I("s_count: %02X", s_count);
    for (int i = 0; i < TEST_DATA_LENGTH; ++i) {
        tx_data[i] = (++s_count);
        rx_data[i] = 0;
    }

    rt_thread_t thread = rt_thread_create("spi_slaver", slaver_entry, NULL, 2048, 18, 5);
    if (thread) {
        rt_thread_startup(thread);
    }

    error = rt_event_recv(evt, 0x01, RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR, rt_tick_from_millisecond(2000), &recved);
    if(error != RT_EOK)
    {
        LOG_E("evt recv timeout");
        goto __exit;
    }
    rt_thread_mdelay(500);
    size = rt_spi_transfer(&dev1, tx_data, NULL, TEST_DATA_LENGTH);
    if(size != TEST_DATA_LENGTH)
    {
        LOG_E("dev[%s] transfer error", dev1.bus->parent.parent.name);
        goto __exit;
    }
    LOG_I("dev[%s] transfer done,size:%d", dev1.bus->parent.parent.name, size);

    error = rt_event_recv(evt, 0x01, RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR, rt_tick_from_millisecond(2000), &recved);
    if(error != RT_EOK)
    {
        LOG_E("evt recv timeout");
        goto __exit;
    }
    rt_thread_mdelay(500);
    size = rt_spi_transfer(&dev1, NULL, rx_data, TEST_DATA_LENGTH);
    if(size != TEST_DATA_LENGTH)
    {
        LOG_E("dev[%s] transfer error", dev1.bus->parent.parent.name);
        goto __exit;
    }
    LOG_I("dev[%s] transfer done,size:%d", dev1.bus->parent.parent.name, size);
    for (int i = 0; i < TEST_DATA_LENGTH; ++i) {
        LOG_I("rx_data[%d]:%02X", i, rx_data[i]);
        tx_data[i] = (++s_count);
        rx_data[i] = 0;
    }
__exit:
    LOG_I("exit");
    return error;
}
MSH_CMD_EXPORT(test_spi_dev, test spi dev.);
