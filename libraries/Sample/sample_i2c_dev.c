/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-09-29     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <drv_dma.h>
#include "gc90xx.h"

#define DBG_TAG         "T.I2C.DEV"
#define DBG_LVL         DBG_INFO
#include <rtdbg.h>

int test_i2c_dev(int argc, char *argv[])
{
    rt_ssize_t size = 0;
    rt_err_t error = RT_EOK;
    rt_uint32_t arg;
    struct rt_i2c_bus_device *i2c_bus;
    rt_uint8_t buff[16];
    /* 查找I2C总线设备，获取I2C总线设备句柄 */
    i2c_bus = (struct rt_i2c_bus_device *)rt_device_find("i2c0");
    assert_param(i2c_bus != RT_NULL);
    static rt_bool_t __init_flag = RT_FALSE;
    if(__init_flag == RT_FALSE)
    {
        arg = I2C_Speed_Standard;
        rt_i2c_control(i2c_bus, RT_I2C_DEV_CTRL_CLK, &arg);
        rt_i2c_control(i2c_bus, RT_I2C_DEV_CTRL_INIT, NULL);
    }

    for (int i = 0; i < sizeof(buff); ++i) {
        buff[i] = i+1;
    }
    /* 调用I2C设备接口传输数据 */
    if (rt_i2c_master_send(i2c_bus, 0x51, RT_I2C_WR, buff, sizeof(buff)) != sizeof(buff))
    {
        LOG_E("send failed");
    }
    for (int i = 0; i < sizeof(buff); ++i) {
        buff[i] = 0;
    }
    rt_thread_mdelay(500);
    if (rt_i2c_master_recv(i2c_bus, 0x51, RT_I2C_RD, buff, sizeof(buff)) == sizeof(buff))
    {
        LOG_I("recv data:");
        for (int i = 0; i < sizeof(buff); ++i) {
            rt_kprintf("%02x, ", buff[i]);
        }
        rt_kprintf("\r\n");
    } else {
        LOG_E("recv failed");
    }
__exit:
    LOG_I("exit");
    return error;
}
MSH_CMD_EXPORT(test_i2c_dev, test i2c dev.);
