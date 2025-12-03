/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-18     mazy         the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <gc90xx_hal_def.h>
#include "rtc_calibrate.h"
#include "gc90x_shmemtransport.h"

#define DBG_TAG     "tim_10ms"
#define DBG_LVL     DBG_INFO
#include <rtdbg.h>


#define HWTIMER_DEV_NAME   "timer5"


/* 定时器超时回调函数 */
static rt_err_t timeout_cb(rt_device_t dev, rt_size_t size)
{
    static int timer_10ms_cnt = 0;

    timer_10ms_cnt += 1;

    if((timer_10ms_cnt % 10) == 0)
    {
        if(Get_RTC_CalibrateStatus() == 0)
        {
            RTC_Calibrate_Period100ms();
        }
    }

    SHMEM_Timer();

    return 0;
}

rt_err_t HWTimer_10ms_Init(void)
{
    rt_err_t ret = RT_EOK;
    rt_hwtimerval_t timeout_s;      /* 定时器超时值 */
    rt_device_t hw_dev = RT_NULL;   /* 定时器设备句柄 */
    rt_hwtimer_mode_t mode;         /* 定时器模式 */

    /* 查找定时器设备 */
    hw_dev = rt_device_find(HWTIMER_DEV_NAME);
    if (hw_dev == RT_NULL)
    {
        LOG_E("hwtimer sample run failed! can't find %s device!", HWTIMER_DEV_NAME);
        return RT_ERROR;
    }

    /* 以读写方式打开设备 */
    ret = rt_device_open(hw_dev, RT_DEVICE_OFLAG_RDWR);
    if (ret != RT_EOK)
    {
        LOG_E("open %s device failed!", HWTIMER_DEV_NAME);
        return ret;
    }

    /* 设置超时回调函数 */
    rt_device_set_rx_indicate(hw_dev, timeout_cb);

    /* 设置模式为周期性定时器 */
    mode = HWTIMER_MODE_PERIOD;
    ret = rt_device_control(hw_dev, HWTIMER_CTRL_MODE_SET, &mode);
    if (ret != RT_EOK)
    {
        LOG_E("set mode failed! ret is :%d", ret);
        return ret;
    }

    /* 设置定时器超时值为10ms并启动定时器 */
    timeout_s.sec = 0;        /* 秒 */
    timeout_s.usec = 10*1000; /* 微秒 */
    if (rt_device_write(hw_dev, 0, &timeout_s, sizeof(timeout_s)) != sizeof(timeout_s))
    {
        LOG_E("set timeout value failed");
        return RT_ERROR;
    }

    return ret;
}
