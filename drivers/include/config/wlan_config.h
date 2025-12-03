/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-05-15     huyt       the first version
 */
#ifndef __WLAN_CONFIG_H__
#define __WLAN_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif

#define DRV_WLAN_DEBUG_LVL          DBG_INFO

#define DRV_WLAN_AT_CLIENT          (1U)
#define DRV_WLAN_SDIO               (2U)
#define DRV_WLAN_TYPE               DRV_WLAN_SDIO

#ifdef __cplusplus
}
#endif

#endif /* __WLAN_CONFIG_H__ */
