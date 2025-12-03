/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-05-10     huyt       the first version
 */

#ifndef __CPUUSAGE_H__
#define __CPUUSAGE_H__
#include <rtthread.h>
#include <rthw.h>

#define CPUUSAGE_USE_GPIO_SINGLE                    (0U)
#define CPUUSAGE_THREAD_SWITCH_SINGLE_PIN_ADDR      (0x40203000UL+4*2)// PA2
#define CPUUSAGE_DST_THREAD_SWITCH_SINGLE_PIN_ADDR  (0x40203000UL+4*3)// PA3
/* 获取 cpu 利用率 */
void cpu_usage_init(void);
void cpu_usage_get(rt_uint8_t *major, rt_uint8_t *minor);




#endif /* __CPUUSAGE_H__ */
