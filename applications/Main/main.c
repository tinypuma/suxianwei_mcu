/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-04-15     huyt         first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "gc90xx_hal.h"
#include "main.h"

#define DBG_TAG     "main"
#define DBG_LVL     DBG_LOG
#include <rtdbg.h>


int main(int argc, char *argv[])
{
#ifdef CONFIG_DDR_SIZE_VERIFY_ENABLE
    DDR_Size_Verify();
#endif

#ifdef CONFIG_USER_CUSTOMER_APP_ENABLE
    CustApp_vInitEnterance();
#endif

#ifdef CONFIG_USER_WDT_ENABLE
    WDG_CPU0_Init();
#endif /* CONFIG_USER_WDT_ENABLE */

#ifdef CONFIG_USER_RTC_CALIBRATE_ENABLE
    HWTimer_10ms_Init();
#endif

    while(1)
    {
        rt_thread_mdelay(1000);
    }

    return RT_EOK;
}
/******************** end of file *******************/
