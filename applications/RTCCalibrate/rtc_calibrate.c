/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-26     mazy         the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <gc90xx_hal_def.h>

#define DBG_TAG     "rtc_cal"
#define DBG_LVL     DBG_INFO
#include <rtdbg.h>

static uint32_t gRTCCalibrateStatus = 0;

void RTC_Calibrate_Period100ms(void)
{
    static uint64_t sysClkCnt = 0, sysClkCntBak = 0;
    static uint32_t singleCalibrateCnt[3] = {0, 0 , 0};
    const uint32_t targetCnt_100ms = 2 * 3277;  //32.768KHZ 此处由于100ms中断一次所以使用3277

    sysClkCntBak = sysClkCnt;
    sysClkCnt = SysTimer_GetLoadValue();
    uint32_t cnt_100ms = (uint32_t)(sysClkCnt - sysClkCntBak);
    uint32_t val = (cnt_100ms > targetCnt_100ms) ? (cnt_100ms - targetCnt_100ms) : (targetCnt_100ms - cnt_100ms);

    if(val > 10)
    {
        if(++singleCalibrateCnt[0] >= 5)
        {
            singleCalibrateCnt[0] = 0;
            if(cnt_100ms < targetCnt_100ms)
            {
                if(PMU->ADJ_32K > (val / 10))
                {
                    PMU->ADJ_32K -= val / 10;
                }
            }
            else
            {
                if((PMU->ADJ_32K + (val / 10)) < 0x200)
                {
                    PMU->ADJ_32K += val / 10;
                }
            }
        }
    }
    else if(val > 5)
    {
        if(++singleCalibrateCnt[1] >= 5)
        {
            singleCalibrateCnt[1] = 0;
            if(cnt_100ms < targetCnt_100ms)
            {
                if(PMU->ADJ_32K > 1)
                {
                    PMU->ADJ_32K -= 1;
                }
            }
            else
            {
                if((PMU->ADJ_32K + 1) < 0x200)
                {
                    PMU->ADJ_32K += 1;
                }
            }
        }
    }
    else
    {
        if(++singleCalibrateCnt[2] >= 10)
        {
            singleCalibrateCnt[2] = 0;
            gRTCCalibrateStatus = 1;
        }
    }
}

uint32_t Get_RTC_CalibrateStatus(void)
{
    return gRTCCalibrateStatus;
}
