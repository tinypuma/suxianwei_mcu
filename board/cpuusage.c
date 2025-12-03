/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-05-10     huyt       the first version
 */
#include <rthw.h>
#include "cpuusage.h"

#define DBG_TAG "CPU"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

#ifdef CONFIG_USER_CPUUSAGE_ENABLE

#ifdef RT_USING_HOOK
    #if(defined RT_USING_IDLE_HOOK)
    static void cpu_usage_idle_hook(void);
    #endif /* RT_USING_IDLE_HOOK */
    static void cpu_usage_scheduler_hook(struct rt_thread *from, struct rt_thread *to);
#endif /* RT_USING_HOOK */

void cpu_usage_init(void)
{
#ifdef RT_USING_HOOK
#if(defined RT_USING_IDLE_HOOK)
    /* 设置空闲线程回调函数 */
    rt_thread_idle_sethook(cpu_usage_idle_hook);
#endif
#if(defined CPUUSAGE_USE_GPIO_SINGLE && CPUUSAGE_USE_GPIO_SINGLE == 1U)
    rt_scheduler_sethook(cpu_usage_scheduler_hook);
#endif
#endif
}

#ifdef RT_USING_HOOK
#if(defined RT_USING_IDLE_HOOK)
#define CPU_USAGE_CALC_TICK    1000  // 计算周期
#define CPU_USAGE_LOOP        10

static rt_uint8_t  cpu_usage_major = 0, cpu_usage_minor= 0;
static rt_uint32_t total_count = 0;
void cpu_usage_get(rt_uint8_t *major, rt_uint8_t *minor)
{
    RT_ASSERT(major != RT_NULL);
    RT_ASSERT(minor != RT_NULL);

    *major = cpu_usage_major;
    *minor = cpu_usage_minor;
}
static void cpu_usage_idle_hook(void)
{
    rt_tick_t tick;
    rt_uint32_t count;
    volatile rt_uint32_t loop;

    if (total_count == 0) {
        /* get total count */
        rt_enter_critical();
        tick = rt_tick_get();
        while (rt_tick_get() - tick < CPU_USAGE_CALC_TICK) {
            total_count ++;
            loop = 0;
            while (loop < CPU_USAGE_LOOP) loop ++;
        }
        rt_exit_critical();
    }

    count = 0;
    /* get CPU usage */
    tick = rt_tick_get();
    while (rt_tick_get() - tick < CPU_USAGE_CALC_TICK) {
        count ++;
        loop  = 0;
    while (loop < CPU_USAGE_LOOP) loop ++;
    }

    /* calculate major and minor */
    if (count < total_count) {
        count = total_count - count;
        cpu_usage_major = (count * 100) / total_count;
        cpu_usage_minor = ((count * 100) % total_count) * 100 / total_count;
    } else {
        total_count = count;

        /* no CPU usage */
        cpu_usage_major = 0;
        cpu_usage_minor = 0;
    }
}
#endif /* RT_USING_IDLE_HOOK */

static volatile char test_name[RT_NAME_MAX] = {"main"};

#if(defined CPUUSAGE_USE_GPIO_SINGLE && CPUUSAGE_USE_GPIO_SINGLE == 1U)
static void cpu_usage_scheduler_hook(struct rt_thread *from, struct rt_thread *to)
{
    uint32_t length = rt_strlen((char *)test_name);

    *((volatile unsigned int *)(CPUUSAGE_THREAD_SWITCH_SINGLE_PIN_ADDR)) = \
            (*((volatile unsigned int *)(CPUUSAGE_THREAD_SWITCH_SINGLE_PIN_ADDR)) & 0x1) ^ 1;
    length = (length > RT_NAME_MAX ? RT_NAME_MAX : length);
    if(rt_memcmp(to->name, (const char *)test_name, length) == 0)
    {
        *((volatile unsigned int *)(CPUUSAGE_DST_THREAD_SWITCH_SINGLE_PIN_ADDR)) = 1;
    }
    else if(rt_memcmp(from->name, (const char *)test_name, length) == 0)
    {
        *((volatile unsigned int *)(CPUUSAGE_DST_THREAD_SWITCH_SINGLE_PIN_ADDR)) = 0;
    }
}
#endif /* USE_GPIO_SINGLE */

#if(defined RT_USING_IDLE_HOOK)
int cpu_usage(int argc, char *argv[])
{
    rt_uint8_t major, minor;
    // 获取 CPU 利用率
    cpu_usage_get(&major, &minor);

    LOG_I("cpu usage: %d.%d %%\r\n", major, minor);
    return 0;
}
MSH_CMD_EXPORT(cpu_usage, cpu usage);
#endif /* RT_USING_IDLE_HOOK */

int setname(int argc, char *argv[])
{
    uint32_t length = rt_strlen(argv[1]);
    length = (length > RT_NAME_MAX ? RT_NAME_MAX : length);
    rt_memset((char *)test_name, 0, RT_NAME_MAX);
    rt_strncpy((char *)test_name, argv[1], length);
    LOG_I("setname:%s", test_name);
    return 0;
}
MSH_CMD_EXPORT(setname, set name);
#endif /* RT_USING_HOOK */
#endif /* CONFIG_USER_CPUUSAGE_ENABLE */
