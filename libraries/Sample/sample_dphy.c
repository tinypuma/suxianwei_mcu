/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-08-01     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <drv_dma.h>
#include "gc90xx.h"
#include "delay.h"

#define DBG_TAG         "T.DPHY"
#define DBG_LVL         DBG_INFO
#include <rtdbg.h>

int sample_dphy(int argc, char *argv[])
{
    rt_kprintf("sample_dphy\n");

    phy_pin_ch1_all_line_disable();

    rt_kprintf("exit\n");
}
MSH_CMD_EXPORT(sample_dphy, test dphy.);

