/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-03-28     huyt       the first version
 */
#ifndef _PORT_TXW9XX_H_
#define _PORT_TXW9XX_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifdef RT_USING_WIFI

rt_err_t hgic_txw9xx_init(struct rt_wlan_device *wlan);
rt_err_t hgic_txw9xx_set_mode(struct rt_wlan_device *wlan, rt_wlan_mode_t mode);
rt_err_t hgic_txw9xx_scan(struct rt_wlan_device *wlan, struct rt_scan_info *scan_info);
rt_err_t hgic_txw9xx_join(struct rt_wlan_device *wlan, struct rt_sta_info *sta_info);
rt_err_t hgic_txw9xx_softap(struct rt_wlan_device *wlan, struct rt_ap_info *ap_info);
rt_err_t hgic_txw9xx_disconnect(struct rt_wlan_device *wlan);
rt_err_t hgic_txw9xx_ap_stop(struct rt_wlan_device *wlan);
rt_err_t hgic_txw9xx_ap_deauth(struct rt_wlan_device *wlan, unsigned char mac[]);
rt_err_t hgic_txw9xx_scan_stop(struct rt_wlan_device *wlan);
int      hgic_txw9xx_get_rssi(struct rt_wlan_device *wlan);
rt_err_t hgic_txw9xx_set_powersave(struct rt_wlan_device *wlan, int level);
int      hgic_txw9xx_get_powersave(struct rt_wlan_device *wlan);
rt_err_t hgic_txw9xx_cfg_promisc(struct rt_wlan_device *wlan, rt_bool_t start);
rt_err_t hgic_txw9xx_cfg_filter(struct rt_wlan_device *wlan, struct rt_wlan_filter *filter);
rt_err_t hgic_txw9xx_cfg_mgnt_filter(struct rt_wlan_device *wlan, rt_bool_t start);
rt_err_t hgic_txw9xx_set_channel(struct rt_wlan_device *wlan, int channel);
int      hgic_txw9xx_get_channel(struct rt_wlan_device *wlan);
rt_err_t hgic_txw9xx_set_country(struct rt_wlan_device *wlan, rt_country_code_t country_code);
rt_country_code_t hgic_txw9xx_get_country(struct rt_wlan_device *wlan);
rt_err_t hgic_txw9xx_set_mac(struct rt_wlan_device *wlan, rt_uint8_t mac[]);
rt_err_t hgic_txw9xx_get_mac(struct rt_wlan_device *wlan, rt_uint8_t mac[]);
int      hgic_txw9xx_recv(struct rt_wlan_device *wlan, void *buff, int len);
int      hgic_txw9xx_send(struct rt_wlan_device *wlan, void *buff, int len);
int      hgic_txw9xx_send_raw_frame(struct rt_wlan_device *wlan, void *buff, int len);
int      hgic_txw9xx_get_fast_info(void *data);
rt_err_t hgic_txw9xx_fast_connect(void *data, rt_int32_t len);

#endif

#ifdef __cplusplus
}
#endif
#endif /* _PORT_TXW9XX_H_ */
