/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-27     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>

#define LOG_TAG    "T.lwip.mdns"
#define DBG_LVL     DBG_LOG
#include <rtdbg.h>
#include <finsh.h>

/* Includes ------------------------------------------------------------------*/
#include "lwip/opt.h"
#if LWIP_DHCP
#include "lwip/dhcp.h"
#endif
#include "lwip/sys.h"
#include "netif/ethernet.h"
#include "lwip/apps/mdns.h"
#include "web_server.h"

#if LWIP_MDNS_RESPONDER
static void srv_txt(struct mdns_service *service, void *txt_userdata)
{
    err_t res;
    LWIP_UNUSED_ARG(txt_userdata);

    res = mdns_resp_add_service_txtitem(service, "path=/", 6);
    LWIP_ERROR("mdns add service txt failed\n", (res == ERR_OK), return);
}
#endif

#if LWIP_MDNS_RESPONDER
static void mdns_report(struct netif* netif, u8_t result)
{
    if (result == MDNS_PROBING_SUCCESSFUL) {
        LWIP_PLATFORM_DIAG(("mdns status[netif %d]: MDNS_PROBING_SUCCESSFUL\n", netif->num));
    } else if (result == MDNS_PROBING_SUCCESSFUL) {
        LWIP_PLATFORM_DIAG(("mdns status[netif %d]: MDNS_PROBING_CONFLICT \n", netif->num));
    } else {
        LWIP_PLATFORM_DIAG(("mdns status[netif %d]: %d \n", netif->num, result));
    }
}
#endif

static void mdns_init(void)
{
    struct netif *netif = netif_find("w0");
    if(netif == RT_NULL)
    {
        LOG_I("netif is null");
        return;
    }
#if LWIP_MDNS_RESPONDER
    mdns_resp_register_name_result_cb(mdns_report);
    mdns_resp_init();
    mdns_resp_add_netif(netif, "lwip", 3600);
    mdns_resp_add_service(netif, "myweb", "_http", DNSSD_PROTO_TCP, 80, 3600, srv_txt, NULL);
#endif
}

void lwip_mdns_socket_entry(void *param)
{
    mdns_init();
    web_server_init();
    while(1)
    {
        rt_thread_mdelay(1000);
    }
__exit:
    rt_thread_delete(rt_thread_self());
}
static void sample_lwip_mdns(uint8_t argc, char **argv)
{
    static rt_bool_t init_ok = RT_FALSE;

    if (init_ok) {
        LOG_I("already start Lwip mDNS Demo\n");
        return;
    }

    rt_thread_t th = rt_thread_create("lwip_mdns", lwip_mdns_socket_entry, NULL, 4096, 19, 25);
    if (th) {
        rt_thread_startup(th);
        init_ok = RT_TRUE;
    }
}
MSH_CMD_EXPORT(sample_lwip_mdns, lwip mdns test);
