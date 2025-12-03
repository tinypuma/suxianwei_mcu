/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-02     huyt       the first version
 */
#ifndef __RTC_CONFIG_H__
#define __RTC_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif

#define DRV_RTC_DEBUG_LVL       DBG_INFO

#if defined(BSP_USING_RTC)
#ifndef RTC_CONFIG
#define RTC_CONFIG                                                                 \
    {                                                                              \
        .name = "rtc",                                                             \
        .Instance = RTC,                                                           \
        .irq_type = RTC_IRQn,                                                      \
    }
#endif /* RTC_CONFIG */
#endif /* BSP_USING_RTC */


#ifdef __cplusplus
}
#endif

#endif /* __RTC_CONFIG_H__ */
