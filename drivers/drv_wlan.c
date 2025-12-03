/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2023-12-15     huyt       the first version
 */
#include "drv_wlan.h"

#ifdef RT_USING_WIFI

#define LOG_TAG         "drv.wlan"
#define DBG_LVL         DRV_WLAN_DEBUG_LVL
#include <rtdbg.h>


#ifdef LIB_USING_WIFI_HUGEIC
const struct rt_wlan_dev_ops wlan_ops = {
    .wlan_init            = hgic_txw9xx_init,
    .wlan_mode            = hgic_txw9xx_set_mode,
    .wlan_scan            = hgic_txw9xx_scan,
    .wlan_join            = hgic_txw9xx_join,
    .wlan_softap          = hgic_txw9xx_softap,
    .wlan_disconnect      = hgic_txw9xx_disconnect,
    .wlan_ap_stop         = hgic_txw9xx_ap_stop,
    .wlan_ap_deauth       = hgic_txw9xx_ap_deauth,
    .wlan_scan_stop       = hgic_txw9xx_scan_stop,
    .wlan_get_rssi        = hgic_txw9xx_get_rssi,
    .wlan_set_powersave   = hgic_txw9xx_set_powersave,
    .wlan_get_powersave   = hgic_txw9xx_get_powersave,
    .wlan_cfg_promisc     = hgic_txw9xx_cfg_promisc,
    .wlan_cfg_filter      = hgic_txw9xx_cfg_filter,
    .wlan_cfg_mgnt_filter = hgic_txw9xx_cfg_mgnt_filter,
    .wlan_set_channel     = hgic_txw9xx_set_channel,
    .wlan_get_channel     = hgic_txw9xx_get_channel,
    .wlan_set_country     = hgic_txw9xx_set_country,
    .wlan_get_country     = hgic_txw9xx_get_country,
    .wlan_set_mac         = hgic_txw9xx_set_mac,
    .wlan_get_mac         = hgic_txw9xx_get_mac,
    .wlan_recv            = hgic_txw9xx_recv,
    .wlan_send            = hgic_txw9xx_send,
    .wlan_send_raw_frame  = hgic_txw9xx_send_raw_frame,
    .wlan_get_fast_info   = hgic_txw9xx_get_fast_info,
    .wlan_fast_connect    = hgic_txw9xx_fast_connect,
};
static struct rt_wlan_device wlan_sta;
static struct rt_wlan_device wlan_ap;

static int rt_dev_wlan_init(void)
{
#if(defined DRV_WLAN_TYPE && DRV_WLAN_TYPE == DRV_WLAN_SDIO)
    rt_memset(&wlan_sta, 0, sizeof(wlan_sta));
    wlan_sta.user_data = &wlan_sta;
    rt_wlan_dev_register(&wlan_sta, RT_WLAN_DEVICE_STA_NAME, &wlan_ops, RT_WLAN_FLAG_STA_ONLY, NULL);

    rt_memset(&wlan_ap, 0, sizeof(wlan_ap));
    wlan_ap.user_data = &wlan_ap;
    rt_wlan_dev_register(&wlan_ap, RT_WLAN_DEVICE_AP_NAME, &wlan_ops, RT_WLAN_FLAG_AP_ONLY, NULL);
#elif(defined DRV_WLAN_TYPE && DRV_WLAN_TYPE == DRV_WLAN_AT_CLIENT)
    struct at_device *at_client_dev = at_device_get_by_name(AT_DEVICE_NAMETYPE_CLIENT, DRV_WLAN_AT_DEIVCE_NAME);
    at_client_dev->user_data2 = &wlan_sta;
    rt_wlan_dev_register(&wlan_sta, DRV_WLAN_NAME, &wlan_ops, RT_WLAN_FLAG_STA_ONLY, at_client_dev);
#endif /* DRV_WLAN_TYPE */
    return 0;
}
INIT_COMPONENT_EXPORT(rt_dev_wlan_init);
#endif /* LIB_USING_WIFI_HUGEIC */
#endif /* RT_USING_WIFI */
