#include "rtdef.h"
#include <stdio.h>
#include "rtthread.h"
#include "lwip/netif.h"
#include "hgic.h"

extern void set_if(char *netif_name, char *ip_addr, char *gw_addr, char *nm_addr);

extern int hgic_iwpriv_open_dev(char *ifname);
extern int hgic_iwpriv_get_conn_state(char *ifname);
extern int hgic_iwpriv_set_chan_list(char *ifname, unsigned short *chan_list, int chan_count);
extern int hgic_iwpriv_set_ssid(char *ifname, char *ssid);
extern int hgic_iwpriv_set_bss_bw(char *ifname, int bss_bw);
extern int hgic_iwpriv_set_mode(char *ifname, char *mode);
extern int hgic_iwpriv_set_paired_stas(char *ifname, char *paired_stas);
extern int hgic_iwpriv_set_pairing(char *ifname, int pair_number);
extern int hgic_iwpriv_set_beacon_int(char *ifname, int beacon_int);
extern int hgic_iwpriv_set_radio_onoff(char *ifname, int off);
extern int hgic_iwpriv_set_join_group(char *ifname, char *mcast_addr, int aid);
extern int hgic_iwpriv_set_keymgmt(char *ifname, char *key_mgmt);
extern int hgic_iwpriv_set_wpapsk(char *ifname, char *wpa_psk);
extern int hgic_iwpriv_get_wpa_psk(char *ifname, char *buff, int size);
extern int hgic_iwpriv_get_ssid(char *ifname, char *buff, int size);
extern int hgic_iwpriv_get_fwinfo(char *ifname, struct hgic_fw_info *fwinfo);
extern int hgic_iwpriv_get_bss_bw(char *ifname);
extern int hgic_iwpriv_get_chan_list(char *ifname, char *buff, int size);
extern int hgic_iwpriv_sleep(char *ifname, int sleep_type, unsigned int sleep_ms);

static void hgic_fmac_event_cb(char *ifname, int event, int param1, int param2)
{
    switch (event) {
        case HGIC_EVENT_CONECT_START:
            rt_kprintf("start connectting ...\r\n");
            break;
        case HGIC_EVENT_CONECTED:
            rt_kprintf("connected!\r\n");
            break;
        case HGIC_EVENT_DISCONECTED:
            rt_kprintf("disconnected!\r\n");
            break;
        case HGIC_EVENT_PAIR_START:
            rt_kprintf("start pairing ...\r\n");
            break;
        case HGIC_EVENT_PAIR_SUCCESS:
            rt_kprintf("pairing success!\r\n");
            break;
        case HGIC_EVENT_PAIR_DONE:
            rt_kprintf("pairing done! %d stas\r\n", param2);
            break;
        case HGIC_EVENT_SIGNAL:
            //rt_kprintf("rssi:%d\r\n", args);
            break;
        case HGIC_EVENT_TX_BITRATE:
            //rt_kprintf("estimate max tx bitrate:%d\r\n", param1);
            break;
        default:
            break;
    }
}

static void hgic_fmac_init_cb(void *args)
{
    int i = 0;
    rt_kprintf("hgicf init done!\r\n");
#ifdef HW_LOS
    netif_set_addr(netif_find("w0"),"10.10.10.230", "10.10.10.3", "255.255.255.0");
#else
    set_if("w0", "10.10.10.230", "10.10.10.3", "255.255.255.0");
#endif
    netif_set_up(netif_find("w0"));

    //get connected statues.
    rt_kprintf("w0 is %s\r\n",
           hgic_iwpriv_get_conn_state("w0") == 1 ?
           "connected" :
           "disconnect");

    /*set parameters.*/
    //set channel list.
    unsigned short chan_list[16] = { 9080, 9160, 9240};
    hgic_iwpriv_set_chan_list("w0", chan_list, 3);

    //set ssid.
    char *ssid = "ah_test_ssid4";
    hgic_iwpriv_set_ssid("w0", ssid);

    //set bss bw: 8M
    hgic_iwpriv_set_bss_bw("w0", 8);

    //set work mode: sta
    char *wk_mode = "sta";
    hgic_iwpriv_set_mode("w0", wk_mode);

    //set key mgmt
    char *key_mgmt = "WPA-PSK";
    hgic_iwpriv_set_keymgmt("w0", key_mgmt);

    //set key psk
    char *key_psk = "fddd3a11341a88698e567c544f7f85ef8dc30d68a8d02d1e290df480021c2a4a";
    hgic_iwpriv_set_wpapsk("w0", key_psk);
    
    //open device, start connecting.
    hgic_iwpriv_open_dev("w0");

#if 0
    //start pairing.
    hgicf_cmd("w0", HGIC_CMD_PAIRING, 1, 0);
    //stop pairting.
    hgicf_cmd("w0", HGIC_CMD_PAIRING, 0, 0);
#endif
    char psk[64+1];
    memset(psk, 0, sizeof(psk));
    hgic_iwpriv_get_wpa_psk("w0", psk, 64);
    rt_kprintf("get psk:%s\r\n", psk);
    
    char ssid2[32+1];
    memset(ssid2, 0, sizeof(ssid2));
    hgic_iwpriv_get_ssid("w0", ssid2, 32);
    rt_kprintf("get ssid:%s\r\n", ssid2);

    struct hgic_fw_info info;
    hgic_iwpriv_get_fwinfo("w0", &info);
    rt_kprintf("fw version:%d\r\n", info.svn_version);

    rt_kprintf("get bss_bw:%d\r\n", hgic_iwpriv_get_bss_bw("w0"));

    memset(chan_list, 0, sizeof(chan_list));
    int chan_cnt = hgic_iwpriv_get_chan_list("w0", (char *)chan_list, 16);
    rt_kprintf("chan list:%d\r\n", chan_cnt);
    
    for(i=0;i<chan_cnt;i++)
        rt_kprintf("chan%d:%d\r\n", i, chan_list[i]);
    
}

void hgicf_test(void)
{
    hgic_param_ifname("w%d");             // set driver parameter: ifname, the default ifname is hg%d.
    hgic_param_initcb(hgic_fmac_init_cb); // set driver parameter: init callback.
    hgic_param_eventcb(hgic_fmac_event_cb); // set driver parameter: event callback.
    //hgic_param_iftest(2);
//    hgicf_init();      // init hgicf driver core lib.
    
//    hgic_sdio_init();  // init hgic sdio driver.
}

#if defined(SXW_RTT)
MSH_CMD_EXPORT(hgicf_test, hgicf_test);
FINSH_FUNCTION_EXPORT(hgicf_test, hgicf_test);
#endif

void hgicf_sleep(void)
{
    rt_kprintf("hgicf_sleep enter ...\n");
    rt_kprintf("connect state:%d\r\n", hgic_iwpriv_get_conn_state("w0"));
    hgic_iwpriv_sleep("w0", 1, 0);
    rt_kprintf("hgicf_sleep leave ...\n");
}

#if defined(SXW_RTT)
MSH_CMD_EXPORT(hgicf_sleep, hgicf_sleep);
FINSH_FUNCTION_EXPORT(hgicf_sleep, hgicf_sleep);
#endif

void hgicf_wakeup(void)
{
    rt_kprintf("hgicf_wakeup enter ...\n");
    hgic_iwpriv_sleep("w0", 0, 0);
    rt_kprintf("hgicf_wakeup leave ...\n");
}

#if defined(SXW_RTT)
MSH_CMD_EXPORT(hgicf_wakeup, hgicf_wakeup);
FINSH_FUNCTION_EXPORT(hgicf_wakeup, hgicf_wakeup);
#endif


