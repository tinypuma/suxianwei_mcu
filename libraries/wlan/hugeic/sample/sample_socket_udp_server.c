/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2023-08-14     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "drv_common.h"

#define DBG_TAG     "T.wlan.udp.s"
#define DBG_LVL     DBG_LOG
#include <rtdbg.h>

#ifdef RT_USING_WIFI
#include <sys/socket.h>
#include <netdb.h>
#include <netdev.h>

#if(defined DRV_WLAN_TYPE && DRV_WLAN_TYPE == DRV_WLAN_AT_CLIENT)
#define TEST_SIN_FAMILY         AF_AT
#elif(defined DRV_WLAN_TYPE && DRV_WLAN_TYPE == DRV_WLAN_SDIO)
#define TEST_SIN_FAMILY         AF_INET
#else
#endif
#define TEST_IPADDR             "192.168.3.30"// Local ip
#define TEST_PORT               10014
#define TEST_BUFSZ              1024
#define TEST_RECV_LEN           4
static const char *send_data = "Hello Test UDP Server";

int sample_udp_server(int argc, char *argv[])
{
    int ret, i;
    char *recv_data;
    struct hostent *host;
    int sock = -1, bytes_received;
    socklen_t addr_len;
    struct sockaddr_in server_addr, client_addr;
    struct sockaddr_in addr;
    socklen_t socklen = sizeof(struct sockaddr);
    recv_data = rt_calloc(1, TEST_BUFSZ);
    if (recv_data == RT_NULL)
    {
        LOG_I("No memory");
        goto __exit;
    }

    /* 创建一个socket，类型是SOCKET_DGRAM，UDP 协议 */
    if ((sock = socket(TEST_SIN_FAMILY, SOCK_DGRAM, 0)) < 0)
    {
        LOG_I("Socket error");
        goto __exit;
    }

    /* 打印网络接口的名称和IP地址 */
    LOG_I("netif: %s local ip: %s", netdev_default->name, inet_ntoa(netdev_default->ip_addr.addr));
    /* 初始化预连接的服务端地址 */
    server_addr.sin_family = TEST_SIN_FAMILY;
    server_addr.sin_port = htons(TEST_PORT);
    server_addr.sin_addr.s_addr = netdev_default->ip_addr.addr;
    rt_memset(&(server_addr.sin_zero), 0, sizeof(server_addr.sin_zero));

    if(bind(sock, (struct sockaddr*)&server_addr, socklen) < 0)
    {
        LOG_I("bind fail!");
        goto __exit;
    }
    LOG_I("bind [%s:%d] success", inet_ntoa(server_addr.sin_addr.s_addr), htons(server_addr.sin_port));

    addr_len = sizeof(struct sockaddr);
    LOG_I("UDPServer Waiting for client on port %d...", TEST_PORT);
    // 获取本地地址
    if (getsockname(sock, (struct sockaddr *)&addr, &addr_len) == -1)
    {
        LOG_I("getsockname error");
        goto __exit;
    }
    LOG_I("Get Local IP: %s, port: %d", inet_ntoa(addr.sin_addr), htons(addr.sin_port));
    while(1)
    {
        LOG_I("If return, please send \"quit\"");
        /* 从sock中收取最大BUFSZ - 1字节数据 */
        rt_memset(recv_data, 0, TEST_BUFSZ);
        bytes_received = recvfrom(sock, recv_data, TEST_BUFSZ - 1, 0, (struct sockaddr *)&client_addr, &addr_len);/* UDP不同于TCP，它基本不会出现收取的数据失败的情况，除非设置了超时等待 */
        if (bytes_received <= 0)
        {
            LOG_I("received error, close the socket.");
            goto __exit;
        }
        LOG_I("recvfrom [%s:%d] recv_data:%s", inet_ntoa(client_addr.sin_addr), htons(client_addr.sin_port), recv_data);

        sendto(sock, send_data, rt_strlen(send_data), 0, (struct sockaddr *)&client_addr, sizeof(struct sockaddr));
        /* 如果接收数据是exit，退出 */
        if (rt_strcmp(recv_data, "quit") == 0)
        {
            break;
        }
        LOG_I("send success");
    }
__exit:
    if (recv_data)
        rt_free(recv_data);
    if (sock >= 0)
        closesocket(sock);
    return RT_EOK;
}
/* 导出到 msh 命令列表中 */
MSH_CMD_EXPORT(sample_udp_server, udp server test);
#endif /* RT_USING_WIFI */
