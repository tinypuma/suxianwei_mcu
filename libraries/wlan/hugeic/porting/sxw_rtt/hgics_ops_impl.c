#include "../../hgic.h"
#include "os_porting.h"
#include <rtthread.h>
#include <string.h>
#include "utils/wpas_hapd.h"
#include <posix/stdlib.h>
#include "lwip/pbuf.h"

#define AUTH_MODE WPA_AUTH_WPA2_AES
#define REPLY_BUFF_SIZE (4096)
static unsigned char reply_buff[4096];

#define CONFIG_BUFF_SIZE                (1024)
#define REPLY_BUFF_SIZE                 (4096)
#define AP_INFO_BUFF_SIZE               (2048 * 10)
#define MAX_STA_COUNT                   (AP_INFO_BUFF_SIZE / 200)
#define STATE_STR_CUTDOWN_BUFFER_LEN    (1024)
#ifndef MAC2STR
#define MAC2STR(a) (a)[0]&0xff, (a)[1]&0xff, (a)[2]&0xff, (a)[3]&0xff, (a)[4]&0xff, (a)[5]&0xff
#define MACSTR "%02x:%02x:%02x:%02x:%02x:%02x"
#define COMPACT_MACSTR "%02x%02x%02x%02x%02x%02x"
#endif

#define HUGEIC_TXW801X_WIFI_TYPE 20
#define WIFI_EVT_QUEUE_SIZE 64

#ifdef NULL
#undef NULL
#define NULL 0
#endif

extern void hgics_recv_blenc_data(unsigned char *data, unsigned int len);
extern void hgics_proc_bt_data(char *data, int len);
extern void hgics_wpacli_set_ssid(char *ifname, char *ssid);
extern void hgics_wpacli_set_keymgmt(char *ifname, char *keymgmt);
extern int sys_get_ndev_addr(char *mac);

#include "wlan_dev.h"


typedef enum {
    WPA_AUTH_NONE = 0,
    WPA_AUTH_WPA1_TKIP,
    WPA_AUTH_WPA1_AES,
    WPA_AUTH_WPA2_TKIP,
    WPA_AUTH_WPA2_AES,
    WPA_AUTH_WPA2_TKIP_AES,
    WPA_AUTH_WPA3_SAE,
} WPA_AUTH_MODE;

#define MAX_ARGS 10
struct country_transform {
    char *type;
    int type_value;
};

#define COUNTRY_MAX     7
static struct country_transform country_trans[COUNTRY_MAX] = {
    {"China",       RT_COUNTRY_CHINA},
    {"US",          RT_COUNTRY_UNITED_STATES},
    {"UK",          RT_COUNTRY_UNITED_KINGDOM},
    {"Japan",       RT_COUNTRY_JAPAN},
    {"Canada",      RT_COUNTRY_CANADA},
    {"Australia",   RT_COUNTRY_AUSTRALIA},
    {"Israel",      RT_COUNTRY_ISRAEL},
};

struct umac_config {
    unsigned char  hg0[1024];
    unsigned char  hg1[1024];
};

struct ak_wlan_dev {
    struct of_driver *driver;
    struct sta_info *sta_info;      //connected sta info
    struct rt_ap_info *ap_info;     //connected ap info
    int rssi;                       //connected ap rssi

    int status;
    int msg_count;

//    struct list_head recv_list; // recv from atbm wifi
    void *priv_data;
};

struct wifi_state {
    unsigned int drv_inited;
    unsigned int connected;
    unsigned int mode;
    unsigned int listen_enable;
    unsigned char remote_mac[6];

    struct rt_wlan_device *dev;
    struct umac_config umac_cfg;
    rt_thread_t  event_task;
    rt_thread_t  p2p_task;
    struct rt_messagequeue eventq;
    struct rt_event evt_init;
    struct rt_semaphore sem_p2p;
    rt_uint8_t msg_pool[1024];/* 消息队列中用到的放置消息的内存池 */
};

struct hgic_wifi_event {
    unsigned int mode;
    unsigned int event;
    char ifname[32];
    char mac_addr[RT_WLAN_BSSID_MAX_LENGTH];
    unsigned char *data;
    unsigned int data_len;
};
static struct wifi_state g_wifi_state = {0};
#define GET_WIFI_STATE()    (&g_wifi_state)

static inline unsigned int __wifi_init_check(void)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    if(wifi->drv_inited == 0) {
        hgic_err("WIFI Driver not inited!\n");
    }
    return wifi->drv_inited;
}

static inline void __wifi_deinit_done(void)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    wifi->drv_inited = 0;
    wifi->dev = NULL;
}

int __wifi_get_netif_ready(void)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    if(wifi->dev == NULL) {
        hgic_err("wlan_dev not inited!\n");
        return 0;
    }
    if(wifi->dev->flags != 0) {
        return 1;
    }
    return 0;
}

static int hex2num(char c)
{
    if (c >= '0' && c <= '9')
    { return c - '0'; }
    if (c >= 'a' && c <= 'f')
    { return c - 'a' + 10; }
    if (c >= 'A' && c <= 'F')
    { return c - 'A' + 10; }
    return -1;
}

static void str2mac(char *dst, char *src)
{
    int i = 0;
    while (i < 6) {
        if (' ' == *src || ':' == *src || '"' == *src || '\'' == *src) {
            src++;
            continue;
        }
        *(dst + i) = ((hex2num(*src) << 4) | hex2num(*(src + 1)));
        i++;
        src += 2;
    }
}
long rt_thread_sleep(unsigned int tick)
{
    rt_thread_delay((rt_tick_t)tick);
}

void *hgics_configs_get()
{
    return (void *)ZALLOC(128);
}

void hgics_configs_put(void *conf)
{
    if (conf) {
        FREE(conf);
    }
}

#ifdef LIB_USING_WIFI_HUGEIC_WORK_P2P
static int hgic_connect_test(unsigned char *ifname, char *mac)
{
    unsigned char cmd[128];

    if(!ifname || !mac) {
        PRINTF("%s:Input param error!\n");
        return -1;
    }
    rt_memset(cmd, 0, sizeof(cmd));
    snprintf(cmd, 128, "P2P_CONNECT "MACSTR" pbc go_intent=1", MAC2STR(mac));
    hgic_dbg("\r\nConn cmd:%s\n", cmd);
    wpas_cli(ifname, cmd, reply_buff, REPLY_BUFF_SIZE);
    return 0;
}

static void p2p_listen_task(void *arg)
{
    struct wifi_state *wifi = (struct wifi_state *)arg;
    while(1)
    {
//        vTaskDelay(1000);
//        if(wifi->listen_enable) {
//            //wpas_cli(HGICS_P2P_NAME, "P2P_FLUSH", reply_buff, REPLY_BUFF_SIZE);
//            vTaskDelay(1000);
//            wpas_cli(HGICS_P2P_NAME, "p2p_listen", reply_buff, REPLY_BUFF_SIZE);
//            if(wifi->listen_enable == 2) {
//                vTaskDelay(2000);
//                hgic_connect_test(HGICS_P2P_NAME, wifi->remote_mac);
//            }
//        }
//        vTaskDelay(10000);
        rt_sem_take(&wifi->sem_p2p, RT_WAITING_FOREVER);
        hgic_connect_test(HGICS_P2P_NAME, wifi->remote_mac);
        vTaskDelay(100);
    }
}

static int p2p_listen_init(void)
{
    rt_err_t ret;
    struct wifi_state *wifi = GET_WIFI_STATE();

    ret = rt_sem_init(&wifi->sem_p2p, "sem_p2p", 0, RT_IPC_FLAG_PRIO);
    ASSERT(ret == RT_EOK);
    wifi->p2p_task = rt_thread_create("hgp2p", p2p_listen_task, wifi, 2048, 11, 1);
    ASSERT(wifi->p2p_task != RT_NULL);
    rt_thread_startup(wifi->p2p_task);
    wifi->listen_enable = 1;
    return 0;
}

#include "netdev_ipaddr.h"
int os_inet_aton(const char *cp, ip4_addr_t *addr)
{
    inet_aton(cp, addr);
}

const char *os_inet_ntop(int af, const void *src, char *dst, int32_t size)
{
    inet_ntop(af, src, dst, size);
}
#endif /* LIB_USING_WIFI_HUGEIC_WORK_P2P */

void user_set_io_call_back(int id)
{
    (void)id;
}
void user_call_back(void)
{
    hgic_dbg("user_call_back: tick:%d", rt_tick_get_millisecond());
}
void hgic_smac_event_cb(char * ifname, int event, int param1, int param2)
{
    rt_uint32_t len = 0;
    struct hgic_wifi_event *evt = NULL;
    struct wifi_state *wifi = GET_WIFI_STATE();
    evt = rt_malloc(sizeof(struct hgic_wifi_event));
    RT_ASSERT(evt != RT_NULL);
    evt->event = event;
    evt->mode = wifi->mode;
    switch (event) {
        case HGIC_EVENT_CONECTED:{
            hgic_dbg("%s:"MACSTR" Connected, mode:%s\n", __FUNCTION__, MAC2STR((char *)param1),
                                                        (evt->mode == RT_WLAN_STATION ? "STA" : "AP"));
            if(evt->mode == RT_WLAN_STATION)
            {
                len = rt_strlen(ifname);
                rt_strncpy(evt->ifname, ifname, len <= sizeof(evt->ifname) ? len : sizeof(evt->ifname));
                rt_sprintf(evt->mac_addr, MACSTR, MAC2STR((char *)param1));
            } else {
                //dhcps_init();
                goto __exit;
            }
        }break;
        case HGIC_EVENT_DISCONECTED:{
            hgic_dbg("Disconnected");
            if(evt->mode == RT_WLAN_STATION)
            {
                len = rt_strlen(ifname);
                rt_strncpy(evt->ifname, ifname, len <= sizeof(evt->ifname) ? len : sizeof(evt->ifname));
                rt_sprintf(evt->mac_addr, MACSTR, MAC2STR((char *)param1));
            }
        }break;
        case HGIC_EVENT_BLENC_DATA:{
            if(param2 > 0)
            {
                evt->data = MALLOC(param2);
                evt->data_len = param2;
                if(evt->data == NULL) {
                    hgic_err("Malloc failed!\n");
                    goto __exit;
                }
                memcpy(evt->data, (char *)param1, param2);
            } else {
                goto __exit;
            }
        }break;
        case HGIC_EVENT_P2P_GROUP_FAIL:{
            if(param1 != 0 && param2 > 0)
            {
                evt->data = MALLOC(param2);
                evt->data_len = param2;
                if(evt->data == NULL) {
                    hgic_err("Malloc failed!\n");
                    goto __exit;
                }
                memcpy(evt->data, (char *)param1, param2);
            } else {
                PRINTF("Event P2P: group failed, param1:%d, param2:%d\n", param1, param2);
                goto __exit;
            }
        }break;
        case HGIC_EVENT_P2P_INV_RECV:
        case HGIC_EVENT_P2P_DEV_LOST:
        case HGIC_EVENT_P2P_GROUP_REMOVE:
        case HGIC_EVENT_P2P_GO_NEG_REQ:{
            evt->data_len = 6;
            evt->data = MALLOC(evt->data_len);
            memcpy(evt->data, (char *)param1, evt->data_len);
        }break;
        default: goto __exit;
    }
    rt_mq_send(&wifi->eventq, evt, sizeof(struct hgic_wifi_event));
__exit:
    if(evt)
    {
        rt_free(evt);
    }
    return;
}

static void ap_assoc_indicate(unsigned char *sta_mac)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    struct rt_wlan_buff buff;
    struct rt_wlan_info sta_info;
    memset(&sta_info, 0, sizeof(struct rt_wlan_info));
    memcpy(sta_info.bssid, sta_mac, 6);
    buff.len = sizeof(sta_info);
    buff.data = (void *)&sta_info;
    hgic_dbg("Assoc with "MACSTR"\n", MAC2STR(sta_mac));
    rt_wlan_dev_indicate_event_handle(wifi->dev, RT_WLAN_DEV_EVT_AP_ASSOCIATED, &buff);
}

static void ap_disassoc_indicate(unsigned char *sta_mac)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    struct rt_wlan_buff buff;
    struct rt_wlan_info sta_info;
    memcpy(sta_info.bssid, sta_mac, 6);
    buff.len = sizeof(sta_info);
    buff.data = (void *)&sta_info;
    hgic_dbg("Disassoc with "MACSTR"\n", MAC2STR(sta_mac));
    rt_wlan_dev_indicate_event_handle(wifi->dev, RT_WLAN_DEV_EVT_AP_DISASSOCIATED, &buff);
}
void hgic_smac_init_cb(void *args)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    rt_event_send(&wifi->evt_init, 0x1);
    //rt_wlan_dev_indicate_event_handle(wifi->dev, RT_WLAN_DEV_EVT_INIT_DONE, NULL);
    hgic_dbg("hgics init done!\n");
}


static struct umac_config *sys_umaccfg_init(unsigned int auth_mode)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    struct umac_config *cfg = &wifi->umac_cfg;

    memset(cfg->hg0, 0, sizeof(cfg->hg0));
    if(wifi->mode == RT_WLAN_STATION) {
#ifndef LIB_USING_WIFI_HUGEIC_WORK_P2P
        strcpy(cfg->hg0, "update_config=1\n" \
           "network={\n" \
           "proto=WPA RSN\n"\
           "scan_ssid=1\n" \
           "ssid=\"HUAWEI-1B9HG9\"\n" \
           "key_mgmt=WPA-PSK\n" \
           "pairwise=CCMP TKIP\n" \
           "group=CCMP TKIP\n" \
           "psk=\"huyangtao\"\n" \
           "}\n");
#else
        strcpy(cfg->hg0, "update_config=1\n" \
               "pmf=1\n" \
               "device_name=SXW\n" \
               "device_type=8-0050F204-5\n" \
               "model_name=txw800\n" \
               "p2p_add_cli_chan=1\n" \
               "config_methods=push_button\n" \
               "update_config=1\n" \
               "eapol_version=1\n" \
               "p2p_go_ht40=1\n" \
               "p2p_go_intent=0\n" \
               "pmf=1\n" \
               "network={\n" \
               "proto=WPA RSN\n"\
               "ssid=\"HUAWEI--1B9HG9\"\n" \
               "key_mgmt=WPA-PSK\n" \
               "pairwise=CCMP TKIP\n" \
               "group=CCMP TKIP\n" \
               "psk=\"huyangtao\"\n" \
               "}\n");
#endif
    } else if (wifi->mode == RT_WLAN_AP) {
        rt_kprintf("AP:Auth_mode:%d\n", auth_mode);
        if (auth_mode == WPA_AUTH_NONE) {
            strcpy(cfg->hg0, "country_code=CN\n" \
               "ssid=JLRTOS_AP\n" \
               "channel=5\n" \
               "wpa=0\n" \
               "hw_mode=g\n"\
               "ieee80211n=1\n" \
               "ht_capab=\n"\
              );
        } else if (auth_mode == WPA_AUTH_WPA2_AES) {
            strcpy(cfg->hg0, "country_code=CN\n" \
               "ssid=JLRTOS_AP\n" \
               "channel=9\n" \
               "wpa=2\n" \
               "wpa_key_mgmt=WPA-PSK\n" \
               "wpa_pairwise=CCMP\n" \
               "wpa_passphrase=12345678\n"\
               "hw_mode=g\n"\
               "ieee80211n=1\n" \
               "ht_capab=\n"\
              );
        }  else if (auth_mode == WPA_AUTH_WPA3_SAE) {
           strcpy(cfg->hg0, "country_code=CN\n" \
               "ssid=JLRTOS_AP\n" \
               "channel=5\n" \
               "wpa=2\n" \
               "wpa_key_mgmt=SAE\n" \
               "wpa_pairwise=CCMP\n" \
               "sae_password=12345678\n" \
               "hw_mode=g\n"\
               "ieee80211n=1\n" \
               "ieee80211w=2\n" \
               "ht_capab=\n"\
			);
        } else if (auth_mode == WPA_AUTH_WPA2_TKIP_AES) {
            strcpy(cfg->hg0, "update_config=1\n" \
               "country_code=CN\n" \
               "ssid=akailos_ap\n" \
               "channel=5\n" \
               "wpa=2\n" \
               "wpa_key_mgmt=WPA-PSK\n" \
               "wpa_pairwise=CCMP TKIP\n" \
               "wpa_passphrase=12345678\n"\
               "hw_mode=g\n"\
               "ieee80211n=1\n" \
               "ht_capab=\n" \
            );
       } else {
            strcpy(cfg->hg0, "update_config=1\n" \
               "country_code=CN\n" \
               "ssid=hgic_bgn_test\n" \
               "channel=5\n" \
               "wpa=0\n" \
               "hw_mode=g\n"\
               "ieee80211n=1\n" \
               "ht_capab=\n"\
              );
        }
    } else {
        hgic_err("Unsupport mode:%d\n",wifi->mode);
    }
    return cfg;
}

struct umac_config *umac_configs(void)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    return &wifi->umac_cfg;
}

int sys_save_umaccfg(struct umac_config *cfg)
{
    (void)cfg;//do nothing
    return 0;
}

static void sta_connect_fail(void)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    wifi->connected = 0;
	rt_wlan_dev_indicate_event_handle(wifi->dev, RT_WLAN_DEV_EVT_CONNECT_FAIL, NULL);
}

static void wifi_discon_report(void)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    wifi->connected = 0;
    rt_wlan_dev_indicate_event_handle(wifi->dev, RT_WLAN_DEV_EVT_DISCONNECT, NULL);
}

static void ap_stop_indicate(void)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    rt_wlan_dev_indicate_event_handle(wifi->dev, RT_WLAN_DEV_EVT_AP_STOP, NULL);
}

static void wifi_key_error_indicate(void)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    struct rt_wlan_buff buff;
    int reason=(1UL << 4);
    buff.len = sizeof(reason);
	buff.data = (void *)&reason;
    wifi->connected = 0;
    rt_wlan_dev_indicate_event_handle(wifi->dev, RT_WLAN_DEV_EVT_CONNECT_FAIL, &buff);
}

int hgic_txw9xx_get_status(char *ifname, char *pstatus, int buff_len)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    char *buff = NULL;
    if(!__wifi_init_check())
        return -1;

    buff = MALLOC(REPLY_BUFF_SIZE);
    if(buff == NULL) {
        hgic_err("Malloc buffer failed!\n");
        return -2;
    }
    memset(buff, 0, REPLY_BUFF_SIZE);

    if(wifi->mode == RT_WLAN_AP)
        hgics_hapdcli_get_status(ifname, buff, REPLY_BUFF_SIZE);
    else 
        hgics_wpacli_get_status(ifname, buff, REPLY_BUFF_SIZE);
    if(pstatus) {
        strncpy(pstatus, buff, (strlen(buff) > buff_len ? buff_len : strlen(buff)));
    }
    FREE(buff);
    return 0;
}

/*
STATUS FORMART:

bssid=5c:de:34:79:4e:35
freq=2452
ssid=akoswpa2
id=0
mode=station
wifi_generation=4
pairwise_cipher=CCMP
group_cipher=CCMP
key_mgmt=WPA2-PSK
wpa_state=COMPLETED
ip_address=$PO
address=d8:83:32:c1:0c:58

*/
static int str_parse_wifi_state(const char *buff, struct rt_wlan_info *info)
{
    char *pdata   = NULL;
    char *elem_buf = NULL;
    char *ptemp = NULL;
    
    if(buff == NULL || info == NULL || strlen(buff) == 0) {
        hgic_err("Input param error!\n");
        return -1;
    }
    
    elem_buf = MALLOC(STATE_STR_CUTDOWN_BUFFER_LEN); 
    if(elem_buf == NULL) {
        hgic_err("Error,no memory!\n");
        return -1;
    } 
    memset(elem_buf,0,STATE_STR_CUTDOWN_BUFFER_LEN);
    
    pdata = strstr(buff, "bssid=");
    if(pdata) {
        hgics_str_cutdown(pdata, '\n', elem_buf, STATE_STR_CUTDOWN_BUFFER_LEN);
        if(strlen(elem_buf)){
            str2mac(info->bssid, elem_buf + 6);
            hgic_dbg("bssid:"MACSTR"\n",MAC2STR(info->bssid));//format:bssid=AP_MAC            
        }
    } 

    pdata = strstr(buff,"freq=");
    if(pdata){
        hgics_str_cutdown(pdata, '\n', elem_buf, STATE_STR_CUTDOWN_BUFFER_LEN); 
        if(strlen(elem_buf)){
            info->channel = atoi(elem_buf+5);//format:freq=2412...
            hgic_dbg("channel:%d\n",info->channel);
        }
    }
    
    ptemp = pdata;
    if(ptemp) {
        pdata = strstr(ptemp ,"ssid=");
        if(pdata){
            hgics_str_cutdown(pdata, '\n', elem_buf, STATE_STR_CUTDOWN_BUFFER_LEN);
            if(strlen(elem_buf)){
                strncpy(info->ssid.val, elem_buf + 5,
                    strlen(elem_buf + 5) > sizeof(info->ssid.val) ? 
                    sizeof(info->ssid.val) : strlen(elem_buf + 5));
                info->ssid.len = strlen(info->ssid.val);//format:ssid=anyka_ap        
                hgic_dbg("ssid:%s,len:%d\n",info->ssid.val,info->ssid.len);
            }
        }        
    }
  
    FREE(elem_buf);
    return 0;
}

static void wifi_connected_report(void)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    unsigned char *result_buff = NULL;
    struct rt_wlan_buff buff = {0};
    struct rt_wlan_info info = {0};
    
    result_buff = MALLOC(4096);
    if(!result_buff) {
        hgic_err("malloc buff failed!\n");
        return;
    }
    memset(result_buff,0,4096);
    hgics_wpacli_get_status(HGICS_IF_NAME, result_buff, 4096);

    memset(&info,0,sizeof(struct rt_wlan_info));
    hgics_wpacli_get_status(HGICS_IF_NAME, result_buff, 4096);
    str_parse_wifi_state(result_buff, &info);

    buff.data = &info;
    buff.len = sizeof(struct rt_wlan_info);
    wifi->connected = 1;
    rt_wlan_dev_indicate_event_handle(wifi->dev, RT_WLAN_DEV_EVT_CONNECT, &buff);
    FREE(result_buff);
}

static void hgic_wifi_event_task(void *usrdata)
{
    struct wifi_state *wifi = (struct wifi_state *)usrdata;
    struct hgic_wifi_event evt;
    rt_err_t ret;

    while(1)
    {
        memset(&evt, sizeof(struct hgic_wifi_event), 0);
        ret = (rt_err_t)rt_mq_recv(&wifi->eventq, (void *)&evt, sizeof(struct hgic_wifi_event), RT_WAITING_FOREVER);
#if RT_VER_NUM >= 0x50001
        if ((rt_ssize_t)ret == sizeof(struct hgic_wifi_event))
        {
            ret = RT_EOK;
        }
#endif
        if (ret != RT_EOK) {
            hgic_err("recv error!\n");
            continue;
        }
        switch(evt.event)
        {
            case HGIC_EVENT_CONECTED:{
                if(evt.mode == RT_WLAN_STATION) {
                    hgic_dbg("STA MODE:%s Connected! bssid:["MACSTR"]\r\n", evt.ifname, MAC2STR((char *)evt.mac_addr));
                    wifi_connected_report();
                } else if(evt.mode == RT_WLAN_AP) {
                    hgic_dbg("AP MODE:STA %s Connected! bssid:["MACSTR"]\r\n", evt.ifname, MAC2STR((char *)evt.mac_addr));
                    ap_assoc_indicate(evt.mac_addr);
                } else {
                    hgic_err("Unknow state:%d\n", evt.mode);
                }
            }break;
            case HGIC_EVENT_DISCONECTED:{
                if(evt.mode == RT_WLAN_STATION) {
                    rt_kprintf("STA MODE:disconnected!\r\n");
                    if(wifi->connected != 1){
				        sta_connect_fail();
			        } else {
				        wifi_discon_report();
			        }                  
                } else if(evt.mode == RT_WLAN_AP) {
                    rt_kprintf("AP MODE:disconnected!\r\n");
                    ap_disassoc_indicate(evt.mac_addr);
                } else {
                    hgic_err("Unknow state:%d\n", evt.mode);
                }
            }break;
            case HGIC_EVENT_CONECT_START:{
                rt_kprintf("STA MODE:start connectting ...\r\n");
            }break;
            case HGIC_EVENT_BLENC_DATA:{
                hgics_recv_blenc_data(evt.data, evt.data_len);
                if(evt.data) {
                    FREE(evt.data);
                }
            }break;
            case HGIC_EVENT_SCAN_DONE:{
            }break;
            case HGIC_EVENT_P2P_INV_RECV:{
                PRINTF("Event P2P: Recv invitation ["MACSTR"]\n", MAC2STR((char *)evt.data));
                memcpy(wifi->remote_mac, evt.data, evt.data_len);
                rt_sem_release(&wifi->sem_p2p);
            }break;
            case HGIC_EVENT_P2P_DEV_LOST:{
                PRINTF("Event P2P: Recv p2p dev lost ["MACSTR"]\n", MAC2STR((char *)evt.data));
            }break;
            case HGIC_EVENT_P2P_GROUP_REMOVE:{
                PRINTF("Event P2P: group remove ["MACSTR"]\n", MAC2STR((char *)evt.data));
            }break;
            case HGIC_EVENT_P2P_GO_NEG_REQ:{
                PRINTF("Event P2P: Recv GO nega req ["MACSTR"]\n", MAC2STR((char *)evt.data));
                memcpy(wifi->remote_mac, evt.data, evt.data_len);
                rt_sem_release(&wifi->sem_p2p);
            }break;
            case HGIC_EVENT_P2P_GROUP_FAIL:{
                PRINTF("Event P2P: group failed, reason [%s]\n", (char *)evt.data);
            }break;
            default:
                hgic_dbg("Recv unknow event:%d\n", evt.event);
                break;
        }
    }
}
#define THREAD_PRIORITY         25
#define THREAD_STACK_SIZE       2048
#define THREAD_TIMESLICE        5
static int hgic_wifi_init(void)
{
    int ret = 0;
    rt_err_t result;
    struct wifi_state *wifi = GET_WIFI_STATE();
    /* 初始化消息队列 */
    result = rt_mq_init(&wifi->eventq,
                        "mqt",
                        &wifi->msg_pool[0],      /* 内存池指向 msg_pool */
                        sizeof(struct hgic_wifi_event), /* 每个消息的大小 */
                        sizeof(wifi->msg_pool),  /* 内存池的大小是 msg_pool 的大小 */
                        RT_IPC_FLAG_PRIO);              /* 如果有多个线程等待，优先级大小的方法分配消息 */
    ASSERT(result == RT_EOK);

    rt_event_init(&wifi->evt_init, "evt_init", RT_IPC_FLAG_PRIO);

    wifi->event_task = rt_thread_create("wifi_evt",
                                        hgic_wifi_event_task, wifi,
                                        THREAD_STACK_SIZE,
                                        THREAD_PRIORITY, THREAD_TIMESLICE);
    ASSERT(wifi->event_task != RT_NULL);
    rt_thread_startup(wifi->event_task);
    return 0;
}

rt_err_t hgic_txw9xx_init(struct rt_wlan_device *wlan)
{
    rt_err_t ret = RT_EOK;
    rt_uint32_t recved = 0;
    struct wifi_state *wifi = GET_WIFI_STATE();
	hgic_dbg("***hugeic wifi probe start***\n");
    if(wlan == RT_NULL)
    {
        hgic_dbg("Invalid parameter!\n");
        return -RT_EINVAL;
    }
    if(!__wifi_init_check()) {
        hgic_dbg("Enter, for RT-Thread,%s,%s\n",__DATE__,__TIME__);
        hgic_param_ifname("w%d");               // set driver parameter: ifname, the default ifname is hg%d.
        hgic_param_initcb(hgic_smac_init_cb);   // set driver parameter: init callback.
        hgic_param_eventcb(hgic_smac_event_cb); // set driver parameter: event callback.

        hgics_init();                           // init hgics driver core lib.
        hgic_wifi_init();

        wifi->dev = wlan;
        wifi->drv_inited = 1;
        rt_event_recv(&wifi->evt_init, 0xFFFFFFFF, RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR, RT_WAITING_FOREVER, &recved);
        hgic_dbg("Leave\n");
    } else {
        hgic_dbg("Already inited!\n");
    }
    return ret;
}
/*----ble interface--------------------------------------------------------------------------*/
extern int hgic_blenc_init(void);
extern int hgics_blenc_test(int mode, int adv_interval);
extern int hgic_iwpriv_blenc_set_devaddr(char *ifname, char *addr);
extern int hgic_iwpriv_blenc_set_advdata(char *ifname, char *adv_data, int len);
extern int hgic_iwpriv_blenc_set_scanresp(char *ifname, char *scan_resp, int len);
extern int hgic_iwpriv_blenc_set_adv_interval(char *ifname, int interval);
extern int hgic_iwpriv_blenc_start_adv(char *ifname, int start);
extern int hgic_iwpriv_blenc_start(char *ifname, int start, int channel);
static void hgic_txw9xx_ble(void)
{
    int ret = 0;
    hgic_dbg("***config ble***\n");
    hgic_blenc_init();
    int mode = 2; /*1:广播配网，2:广播配网,支持扫描, 3: BLE协议连接配网*/
    /* Advertising_Data and Scan_Response Format: [length,Type,Data...]
     * Document: BLE_Assigned_Numbers.pdf, Section 2.3,  Common Data Types.
     * You can modify the data or add more data in adv_data and scan_resp.
     **/
    /*
          * 广播数据 和 扫描响应数据 的填充格式：[长度,类型,数据...]
          * 类型定义列表 请查阅文档《BLE_Assigned_Numbers.pdf》, 章节：2.3 , Common Data Types.
          * 根据应用需求，可以修改或新增填充数据。
     */
    /***************************************************************************************************************************/
    /* 广播数据 Advertising_Data */
    unsigned char adv_data[] = {
    /*Length  Type   Data */
    0x02, 0x01, 0x06,
    /* type 0x01: Flags. document: Core_Specification_Supplement.pdf, Part A, Section 1.3 */
    /* 类型 0x01: 广播标识，各个bit的含义请查阅文档：Core_Specification_Supplement.pdf, Part A, Section 1.3 */
    /*Length  Type   Data */
    0x03, 0x02, 0x01, 0xA2, /* uuid 0x2A01 */
    /* type 0x02: Incomplete List of 16­bit Service Class UUIDs. document:Core_Specification_Supplement.pdf, Part A, Section 1.1 */
    /* 类型 0x02: 16bit UUID列表：对应到ATT Table里面定义的UUID.查阅文档: Core_Specification_Supplement.pdf, Part A, Section 1.1 */
    /*Length  Type   Data */
    0x14, 0x16, 0x01,0xA2,0x01,0x6B,
                0x65,0x79,0x79,0x66,
                0x67,0x35,0x79,0x33,
                0x34,0x79,0x71,0x78,
                0x71,0x67,0x64
    /* type 0x16: Service Data - 16 bit UUID. document:Core_Specification_Supplement.pdf, Part A, Section 1.11 */
    /* 类型 0x16: 16bit UUID的服务数据. 查阅文档:Core_Specification_Supplement.pdf, Part A, Section 1.11 */
    };
    /***************************************************************************************************************************/
    /* 扫描响应数据 Scan_Response Data */
    unsigned char scan_resp[] = {
    /*Length  Type   Data */
    0x04, 0x09, 'T','X','W', /* the name is "SSS" */
    /* type 0x09: Complete Local Name. document: Core_Specification_Supplement.pdf, Part A, Section 1.2 */
    /* 类型 0x09: 设备名称. 查阅文档：Core_Specification_Supplement.pdf, Part A, Section 1.2 */
    /*Length  Type   Data */
    0x19, 0xFF, 0xD0,0x07,0x01,0x03,
                0x00,0x00,0x0C,0x00,
                0x88,0xD1,0xC4,0x89,
                0x2B,0x56,0x7D,0xE5,
                0x65,0xAC,0xA1,0x3F,
                0x09,0x1C,0x43,0x92
    /* type 0xFF: Manufacturer Specific Data. */
    /* 类型 0xFF: 厂家自定义数据. */
    };
    /***************************************************************************************************************************/
    /* 设置广播数据     | Config the Advertising Data*/
    ret = hgic_iwpriv_blenc_set_advdata(HGICS_IF_NAME, adv_data, sizeof(adv_data));
    if(ret != 0)
    {
        hgic_err("blenc set advdata error\n");
    }
    /* 设置扫描响应数据 | Config the Scan Response Data*/
    ret = hgic_iwpriv_blenc_set_scanresp(HGICS_IF_NAME, scan_resp, sizeof(scan_resp));
    if(ret != 0)
    {
        hgic_err("blenc set scanresp error\n");
    }
    /* 打开广播功能     | Enable Advertising Function */
    ret = hgic_iwpriv_blenc_start_adv(HGICS_IF_NAME, 1);
    if(ret != 0)
    {
        hgic_err("blenc start adv error\n");
    }
    /* 启动进入BLE模式     |  Start BLE with work mode x*/
    ret = hgic_iwpriv_blenc_start(HGICS_IF_NAME, mode, 38);
    if(ret != 0)
    {
        hgic_err("blenc start error\n");
    }
    hgic_dbg("start hugeic blenc test,mode:%d\n", mode);
}
rt_err_t hgic_txw9xx_set_mode(struct rt_wlan_device *wlan, rt_wlan_mode_t mode)
{
    int ret = RT_EOK;
    struct wifi_state *wifi = GET_WIFI_STATE();
    hgic_dbg("***Set mode:%d***\n", mode);
    if(wlan == RT_NULL || (mode != RT_WLAN_AP && mode != RT_WLAN_STATION))
    {
        hgic_dbg("Invalid parameter!\n");
        return -RT_EINVAL;
    }
    if(!__wifi_init_check()) {
        return -RT_ERROR;
    }
    wifi->mode = mode;
    if (mode == RT_WLAN_AP) {
        ret = hapd_init();
        if(ret != RT_EOK) {
            hgic_err("Wifi app Hostadp init error,mode:%d\n", mode);
            return ret;
        }
    } else if (mode == RT_WLAN_STATION) {
        ret = wpas_init();
        if(ret != RT_EOK) {
            hgic_err("Wifi app Wpa_supplicant init error,mode:%d\n", mode);
            return ret;
        }
    }

    sys_umaccfg_init(WPA_AUTH_NONE);

    if (mode == RT_WLAN_AP) {
        ret = hapd_start(HGICS_IF_NAME);
        if(ret != RT_EOK) {
            hgic_err("Wifi app Hostadp start error,mode:%d\n", mode);
            return ret;
        }
    } else if (mode == RT_WLAN_STATION) {
        ret = wpas_start(HGICS_IF_NAME);
        if(ret != RT_EOK) {
            hgic_err("Wifi app Wpa_supplicant %s start error,mode:%d\n", HGICS_IF_NAME, mode);
            return ret;
        }
#ifdef HUGEIC_BLENC_STA_EN
        hgic_txw9xx_ble();
#endif
#ifdef LIB_USING_WIFI_HUGEIC_WORK_P2P //P2P TEST
        vTaskDelay(1000);
        wpas_cli(HGICS_P2P_NAME, "set wifi_display 1", reply_buff, REPLY_BUFF_SIZE);
        //wpas_cli(HGICS_P2P_NAME, "set config_methods virtual_push_button physical_display keypad", reply_buff, REPLY_BUFF_SIZE);
        wpas_cli(HGICS_P2P_NAME, "set p2p_listen_reg_class 81", reply_buff, REPLY_BUFF_SIZE);
        wpas_cli(HGICS_P2P_NAME, "set p2p_oper_reg_class 115", reply_buff, REPLY_BUFF_SIZE);
        wpas_cli(HGICS_P2P_NAME, "set p2p_go_ht40 1", reply_buff, REPLY_BUFF_SIZE);
        wpas_cli(HGICS_P2P_NAME, "set p2p_oper_channel 6", reply_buff, REPLY_BUFF_SIZE);
        wpas_cli(HGICS_P2P_NAME, "WFD_SUBELEM_SET 0 00060051022a012c", reply_buff, REPLY_BUFF_SIZE);
        wpas_cli(HGICS_P2P_NAME, "set manufacturer hugeic", reply_buff, REPLY_BUFF_SIZE);
        wpas_cli(HGICS_P2P_NAME, "set p2p_listen_channel 6", reply_buff, REPLY_BUFF_SIZE);
        wpas_cli(HGICS_P2P_NAME, "set p2p_go_intent 1", reply_buff, REPLY_BUFF_SIZE);
        wpas_cli(HGICS_P2P_NAME, "set persistent_reconnect 1", reply_buff, REPLY_BUFF_SIZE);
        vTaskDelay(1000);
        //wpas_cli(HGICS_P2P_NAME, "wps_pbc", reply_buff, REPLY_BUFF_SIZE);
        //vTaskDelay(5000);
        wpas_cli(HGICS_P2P_NAME, "P2P_FLUSH", reply_buff, REPLY_BUFF_SIZE);
        wpas_cli(HGICS_P2P_NAME, "p2p_listen 7200", reply_buff, REPLY_BUFF_SIZE);
        p2p_listen_init();
#endif /* LIB_USING_WIFI_HUGEIC_WORK_P2P */
    }
    hgic_dbg("Leave\n");
    return ret;
}
static void str_get_matches(const char * str, const char * format, ...)
{
    va_list args;
    va_start (args, format);
    vsscanf (str, format, args);
    va_end (args);
}
static char *str_get_line(const char *src_str, char dst_str[])
{
    char *ptr = NULL;
    uint32_t len = rt_strlen(src_str);
    if(src_str == NULL || dst_str == NULL)
    {
        return RT_NULL;
    }
    for (int i = 0; i < len; ++i) {
        if(src_str[i] != '\n')
        {
            dst_str[i] = src_str[i];
        }else {
            dst_str[i] = '\0';
            break;
        }
    }
    return dst_str;
}
static int scan_info_handle(const char *str)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    char *ptr = (char *)str;
    char *ptr_line = (char *)str;
    struct rt_wlan_info info;
    struct rt_wlan_buff buff_send;
    char line[128];
    if(str == NULL)
    {
        return -RT_EINVAL;
    }
    //rt_kprintf("str:\n%s\n", str);

    buff_send.data = &info;
    buff_send.len = sizeof(struct rt_wlan_info);
    ptr_line = str_get_line(ptr, line);
    ptr = rt_strstr(ptr, "\n");
    while(ptr && *(ptr+1) != '\0' &&
         ((uint32_t)ptr) < ((uint32_t)&str[AP_INFO_BUFF_SIZE-1]))
    {
        rt_memset(&info, 0, sizeof(struct rt_wlan_info));
        ptr += 1;// '\n'
        ptr_line = str_get_line(ptr, line);
        if(ptr_line == RT_NULL) {
            break;
        }
        // bssid
        str_get_matches(ptr, "%02x:%02x:%02x:%02x:%02x:%02x",
                &info.bssid[0],
                &info.bssid[1],
                &info.bssid[2],
                &info.bssid[3],
                &info.bssid[4],
                &info.bssid[5]);
        ptr = rt_strstr(ptr, "\t");
        ptr += 1;// '\t'
        // frequency
        str_get_matches(ptr, "%d\t", &info.datarate);
        info.datarate *= 1000;
        ptr = rt_strstr(ptr, "\t");
        ptr += 1;// '\t'
        // rssi -- signal level
        str_get_matches(ptr, "%d\t", &info.rssi);
        ptr = rt_strstr(ptr, "\t");
        ptr += 1;// '\t'
        // flags
        if(rt_strstr(line, "WPA-PSK-CCMP")) {
            info.security |= WPA_SECURITY;
        }
        if(rt_strstr(line, "WPA2-PSK-CCMP")) {
            info.security |= WPA2_SECURITY;
        }
        if(rt_strstr(line, "TKIP")) {
            info.security |= TKIP_ENABLED;
        }
        if(rt_strstr(ptr, "[ESS]")) {
            info.security |= AES_ENABLED;
        }
//        if(rt_strstr(ptr, "[UTF-8]"))
//        {
//        }
        ptr = rt_strstr(ptr, "\t");
        ptr += 1;// '\t'
        // ssid
        if(*ptr != '\n') {
            str_get_matches(ptr, "%s\n", info.ssid.val);
        } else {
            rt_strncpy(info.ssid.val, "***", 3);
        }
        info.ssid.len = rt_strlen(info.ssid.val);
        // channel
        info.channel = 0;
        // band
        info.band = RT_802_11_BAND_UNKNOWN;
        // hidden
        info.hidden = 0;
        rt_wlan_dev_indicate_event_handle(wifi->dev, RT_WLAN_DEV_EVT_SCAN_REPORT, &buff_send);
        ptr = rt_strstr(ptr, "\n");
    }
    rt_wlan_dev_indicate_event_handle(wifi->dev, RT_WLAN_DEV_EVT_SCAN_DONE, RT_NULL);
    return RT_EOK;
}

/*
"bssid / frequency / signal level / flags / ssid\n\
a2:2a:b5:2d:2f:c2\t2412\t183\t[WPA2-PSK-CCMP][ESS][UTF-8]\tHUAWEI-1B9HG9\n\
a2:2a:b5:2d:2f:d0\t2412\t183\t[WPA2-PSK-CCMP][ESS][UTF-8]\tHUAWEI-1B9HG9_Wi-Fi5\n\
a4:1a:3a:56:96:d0\t2412\t178\t[WPA-PSK-CCMP][WPA2-PSK-CCMP][ESS]\txtycido\n\
ae:1a:3a:56:96:d0\t2412\t177\t[WPA-PSK-CCMP][WPA2-PSK-CCMP][ESS]\t\n\
50:d2:f5:6d:5d:fb\t2412\t169\t[WPA-PSK-CCMP+TKIP][WPA2-PSK-CCMP+TKIP][ESS]\t28-1403\n\
14:57:9f:2c:9f:70\t2422\t172\t[WPA-PSK-CCMP+TKIP][WPA2-PSK-CCMP+TKIP][ESS]\tChinaNet-Cq3Y\n"
*/

rt_err_t hgic_txw9xx_scan(struct rt_wlan_device *wlan, struct rt_scan_info *scan_info)
{
    int ret = RT_EOK;
    struct wifi_state *wifi = GET_WIFI_STATE();
    char *buff = NULL;
    char cmd[128];
    int i = 0;
    struct hgic_wifi_event evt;
    hgic_dbg("Use default scan...\n");

    if(!__wifi_init_check()){
       return -RT_ERROR;
    }
    buff = MALLOC(AP_INFO_BUFF_SIZE);
    if(buff == NULL) {
        hgic_err("Malloc buffer failed!\n");
        return -RT_ENOMEM;
    }
    memset(buff, 0, AP_INFO_BUFF_SIZE);
    if(scan_info) {
        memset(cmd, 0, sizeof(cmd));
        hgic_dbg("Scan freq:%d - %d\n", scan_info->channel_min, scan_info->channel_max);

        if(scan_info->ssid.val != NULL && scan_info->ssid.len != 0) {
            snprintf(cmd, 128, "SCAN ssid=\"%s\"", scan_info->ssid.val);
            hgic_dbg("Set scan cmd:%s\n", cmd);
            wpas_cli(HGICS_IF_NAME, cmd, buff, AP_INFO_BUFF_SIZE);
        } else {
            wpas_cli(HGICS_IF_NAME, "SCAN", buff, AP_INFO_BUFF_SIZE);
        }
    } else {
        wpas_cli(HGICS_IF_NAME, "SCAN", buff, AP_INFO_BUFF_SIZE);
    }
    os_sleep_ms(1000);
    wpas_cli(HGICS_IF_NAME, "SCAN_RESULTS", buff, AP_INFO_BUFF_SIZE);
    scan_info_handle(buff);
    FREE(buff);
    return RT_EOK;
}

rt_err_t hgic_txw9xx_join(struct rt_wlan_device *wlan, struct rt_sta_info *sta_info)
{
    if(!__wifi_init_check()) {
       return -RT_ERROR;
    }
    if(wlan == NULL || sta_info == NULL) {
        hgic_err("Invalid param!\n");
        return -RT_EINVAL;
    }

    hgics_wpacli_set_ssid(HGICS_IF_NAME, sta_info->ssid.val);
    if(sta_info->security || sta_info->key.len != 0) {
        hgic_dbg("Security ssid %s,key:%s\n",sta_info->ssid.val, sta_info->key.val);
        hgics_wpacli_set_keymgmt(HGICS_IF_NAME, "WPA-PSK");
        hgics_wpacli_set_psk(HGICS_IF_NAME, sta_info->key.val);
    } else {
        hgic_dbg("Non security ssid:%s,key:%s\n",sta_info->ssid.val, sta_info->key.val);
        hgics_wpacli_set_keymgmt(HGICS_IF_NAME, "NONE");
    }
    hgics_wpacli_disable_network(HGICS_IF_NAME);
    hgics_wpacli_enable_network(HGICS_IF_NAME);

    return RT_EOK;
}

static int hgic_wifi_modify_config(char *ifname, struct umac_config *conf, char *cmd)
{
//    int left = 0;

    if(conf == NULL || cmd == NULL || ifname == NULL) {
        hgic_err("Input param error!\n");
        return -1;
    }
    if(strcmp(conf->hg0, cmd) == 0) {
        hgic_dbg("cmd [%s] already exist!\n",cmd);
        return 0;
    }
    if(strlen(cmd) > sizeof(conf->hg0) - strlen(conf->hg0)) {
        hgic_err("No enought buffer!\n");
        return -1;
    }
//    left = strlen(conf->hg0);
//    strcpy(&conf->hg0[left], cmd);
    strcat(conf->hg0, cmd);
    //hgic_dbg("Modify conf:%s\n", conf->hg0);
    return 0;
}

rt_err_t hgic_txw9xx_softap(struct rt_wlan_device *wlan, struct rt_ap_info *ap_info)
{
    int ret = RT_EOK;
    struct wifi_state *wifi = GET_WIFI_STATE();
    unsigned char ap_addr[12] = {0};
    struct rt_wlan_buff buff = {0};
    struct umac_config *conf = NULL;
    char *cmd = NULL;
    char *out = NULL;

    hgic_dbg("softap start!\n");
    if(!__wifi_init_check()) {
        return -RT_ERROR;
    }
    cmd = MALLOC(CONFIG_BUFF_SIZE);
    if(cmd == NULL) {
        hgic_err("ERROR:No memory!\n");
        return -RT_ENOMEM;
    }
    memset(cmd, 0, CONFIG_BUFF_SIZE);

    out = MALLOC(CONFIG_BUFF_SIZE);
    if(out == NULL) {
        hgic_err("ERROR:No memory!\n");
        return -RT_ENOMEM;
    }
    memset(out, 0, CONFIG_BUFF_SIZE);

    conf = umac_configs();
    if(conf == NULL) {
        hgic_err("ERROR:No memory!\n");
        return -RT_ENOMEM;
    }

    if(ap_info->security || ap_info->key.len != 0) {
        hgic_dbg("Security ssid %s,key:%s\n", ap_info->ssid.val, ap_info->key.val);

        hgic_wifi_modify_config(HGICS_IF_NAME, conf, "wpa_key_mgmt=WPA-PSK\n");
        hgic_wifi_modify_config(HGICS_IF_NAME, conf, "wpa_pairwise=CCMP\n");
        memset(cmd, 0, CONFIG_BUFF_SIZE);
        snprintf(cmd, CONFIG_BUFF_SIZE, "ssid=%s\n", ap_info->ssid.val);
        hgic_wifi_modify_config(HGICS_IF_NAME, conf, cmd);
        memset(cmd, 0, CONFIG_BUFF_SIZE);
        snprintf(cmd, CONFIG_BUFF_SIZE, "wpa_passphrase=%s\n", ap_info->key.val);
        hgic_wifi_modify_config(HGICS_IF_NAME, conf, cmd);
    } else {
        hgic_dbg("Non security ssid:%s,key:%s\n", ap_info->ssid.val, ap_info->key.val);
        memset(cmd, 0, CONFIG_BUFF_SIZE);
        memset(conf->hg0, 0, sizeof(conf->hg0));
        snprintf(cmd, CONFIG_BUFF_SIZE, "country_code=CN\n" \
               "ssid=%s\n" \
               "channel=5\n" \
               "wpa=0\n" \
               "hw_mode=g\n"\
               "ieee80211n=1\n" \
               "ht_capab=\n", ap_info->ssid.val);
        strcpy(conf->hg0,cmd);
    }
    //rt_kprintf("\n\nconf->hg0:%s\n\n", conf->hg0);
    ret = hgics_hapdcli_update_config(HGICS_IF_NAME, out, CONFIG_BUFF_SIZE);
    if(ret < 0) {
        hgic_err("update umac config failed,ret:%d\n",ret);
    }
//    memcpy(ap_addr, ap_info->ip_addr, sizeof(ap_info->ip_addr));
//    memcpy(ap_addr + sizeof(ap_info->ip_addr), ap_info->mask, sizeof(ap_info->mask));
//    memcpy(ap_addr + sizeof(ap_info->ip_addr) + sizeof(ap_info->mask), ap_info->gateway, sizeof(ap_info->gateway));
//    buff.data = (void *)ap_addr;
//    buff.len = sizeof(ap_addr);
    rt_wlan_dev_indicate_event_handle(wifi->dev, RT_WLAN_DEV_EVT_AP_START, &buff);

    FREE(cmd);
    FREE(out);
    return RT_EOK;
}

rt_err_t hgic_txw9xx_disconnect(struct rt_wlan_device *wlan)
{
    if(!__wifi_init_check()) {
        return -RT_ERROR;
    }
    hgics_wpacli_disable_network(HGICS_IF_NAME);
    return RT_EOK;
}

rt_err_t hgic_txw9xx_ap_stop(struct rt_wlan_device *wlan)
{
    if(!__wifi_init_check()) {
        return -RT_ERROR;
    }
    hgics_hapdcli_stop_ap(HGICS_IF_NAME);
    return RT_EOK;
}

rt_err_t hgic_txw9xx_ap_deauth(struct rt_wlan_device *wlan, unsigned char mac[])
{
    char buff[128];
    if(!__wifi_init_check()) {
        return -RT_ERROR;
    }
    hgics_hapdcli_deauth(HGICS_IF_NAME);
    return RT_EOK;
}

rt_err_t hgic_txw9xx_scan_stop(struct rt_wlan_device *wlan)
{
    if(!__wifi_init_check()) {
        return -RT_ERROR;
    }
    hgics_wpacli_cancel_scan(HGICS_IF_NAME);
    return RT_EOK;
}

int hgic_txw9xx_get_rssi(struct rt_wlan_device *wlan)
{
    struct rt_wlan_info info = {0};
    if(!__wifi_init_check()) {
        return -RT_ERROR;
    }
    return hgics_wpacli_get_rssi(HGICS_IF_NAME);
}

rt_err_t hgic_txw9xx_set_powersave(struct rt_wlan_device *wlan, int level)
{
    (void *)wlan;
    (void *)level;
    hgic_err("Not support!\n");
    return -RT_ERROR;
}

int hgic_txw9xx_get_powersave(struct rt_wlan_device *wlan)
{
    (void *)wlan;
    hgic_err("Not support!\n");
    return -RT_ERROR;
}

rt_err_t hgic_txw9xx_cfg_promisc(struct rt_wlan_device *wlan, rt_bool_t start)
{
    (void *)wlan;
    (void *)start;
    hgic_err("Not support!\n");
    return -RT_ERROR;
}

rt_err_t hgic_txw9xx_cfg_filter(struct rt_wlan_device *wlan, struct rt_wlan_filter *filter)
{
    (void *)wlan;
    (void *)filter;
    hgic_err("Not support!\n");
    return -RT_ERROR;
}

rt_err_t hgic_txw9xx_cfg_mgnt_filter(struct rt_wlan_device *wlan, rt_bool_t start)
{
    (void *)wlan;
    (void *)start;
    hgic_err("Not support!\n");
    return -RT_ERROR;
}

rt_err_t hgic_txw9xx_set_channel(struct rt_wlan_device *wlan, int channel)
{
    struct umac_config *conf = NULL;
    char chan[32] = {0};
    char cmd[128] = {0};
    char out[128] = {0};
    if(!__wifi_init_check()) {
        return -RT_ERROR;
    }

    conf = umac_configs();
    if(conf == NULL) {
        hgic_err("ERROR:No memory!\n");
        return -RT_EEMPTY;
    }

    memset(cmd, 0, sizeof(cmd));
    memset(out, 0, sizeof(out));
    itoa(channel, chan, 10);
    snprintf(cmd, sizeof(cmd), "channel=%s\n", chan);
    hgic_wifi_modify_config(HGICS_IF_NAME, conf, cmd);
    return hgics_hapdcli_update_config(HGICS_IF_NAME, out, sizeof(out));
}

int hgic_txw9xx_get_channel(struct rt_wlan_device *wlan)
{
    if(!__wifi_init_check()) {
        return -RT_ERROR;
    }
    hgic_err("Not support!\n");
    hgic_dbg("Use for blenc sta test...\n");
    return -RT_ERROR;
}

rt_err_t hgic_txw9xx_set_country(struct rt_wlan_device *wlan, rt_country_code_t country_code)
{
    char *country_str = NULL;
    if(!__wifi_init_check()) {
        return -RT_ERROR;
    }
    for(int i = 0; i < COUNTRY_MAX; i++) {
        if(country_code == country_trans[i].type_value) {
            country_str = country_trans[i].type;
        }
    }
    if(country_str == NULL) {
        hgic_err("country code %d not found!\n");
        return -RT_EINVAL;
    }
    hgics_wpacli_set_country(HGICS_IF_NAME, country_str);
    return RT_EOK;
}

rt_country_code_t hgic_txw9xx_get_country(struct rt_wlan_device *wlan)
{
    (void *)wlan;
    rt_country_code_t country_code = RT_COUNTRY_UNKNOWN;
    char country[64];

    memset(country, 0, sizeof(country));
    hgics_wpacli_get_country(HGICS_IF_NAME, country, sizeof(country));

    for(int i = 0; i < COUNTRY_MAX; i++) {
        if(strcmp(country,country_trans[i].type) == 0) {
            country_code = country_trans[i].type_value;
        }
    }
    return country_code;
}

rt_err_t hgic_txw9xx_set_mac(struct rt_wlan_device *wlan, rt_uint8_t mac[])
{
    (void *)wlan;
    (void *)mac;
    hgic_err("Not support!\n");
    return -RT_ERROR;
}

rt_err_t hgic_txw9xx_get_mac(struct rt_wlan_device *wlan, rt_uint8_t mac[])
{
    (void *)wlan;
    return (rt_err_t)sys_get_ndev_addr(mac);
}

int hgic_txw9xx_recv(struct rt_wlan_device *wlan, void *buff, int len)
{
    (void *)wlan;
    (void *)buff;
    (void *)len;
    hgic_err("Not support!\n");
    return -RT_ERROR;
}

extern void wifi_send_pbuf(struct pbuf *pbuf);
extern void wifi_send_buff(void *buff, int len);
int hgic_txw9xx_send(struct rt_wlan_device *wlan, void *buff, int len)
{
    struct wifi_state *wifi = GET_WIFI_STATE();
    if(wlan == NULL || buff == NULL || len == 0) {
        hgic_err("Invalid param!\n");
        return -RT_EINVAL;
    }
    if(wlan->flags != 0)
    {
        //struct pbuf *p = (struct pbuf *)buff;
        //wifi_send_pbuf(p);
        wifi_send_buff(buff, len);
    }
    return RT_EOK;
}

int hgic_txw9xx_send_raw_frame(struct rt_wlan_device *wlan, void *buff, int len)
{
    (void *)wlan;
    (void *)buff;
    (void *)len;
    hgic_err("Not support!\n");
    return -RT_ERROR;
}

int hgic_txw9xx_get_fast_info(void *data)
{
    (void *)data;
    hgic_err("Not support!\n");
    return -RT_ERROR;
}

rt_err_t hgic_txw9xx_fast_connect(void *data, rt_int32_t len)
{
    (void *)data;
    (void *)len;
    hgic_err("Not support!\n");
    return -RT_ERROR;
}
