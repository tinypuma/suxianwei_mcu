/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-02     huyt       the first version
 */
#ifndef __WATCHDOG_CONFIG_H__
#define __WATCHDOG_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif


#define DRV_WATCHDOG_DEBUG_LVL               DBG_INFO

#if defined(BSP_USING_IWDG)
#ifndef IWDG_CONFIG
#define IWDG_CONFIG                                                                 \
    {                                                                               \
        .name = "iwdg",                                                             \
        .Instance = IWDG_CPU0,                                                      \
        .irq_type = WDG_CPU0_IRQn,                                                  \
    }
#endif /* IWDG_CONFIG */
#endif /* BSP_USING_IWDG */

#define DRV_IWDT_LEI     48//单位 MHz


#ifdef __cplusplus
}
#endif

#endif /* __WATCHDOG_CONFIG_H__ */
