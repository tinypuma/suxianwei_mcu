/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-05-16     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "drv_common.h"

#define DBG_TAG     "T.wlan.tcp.c"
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
#define TEST_IPADDR             "192.168.3.13"// Remote ip
#define TEST_PORT               10012
#define TEST_BUFSZ              1024
#define TEST_RECV_LEN           4
static const char *send_data = "Hello Test TCP Client";

int sample_tcp_client(int argc, char *argv[])
{
    int ret, i;
    char *recv_data;
    struct hostent *host;
    int sock = -1, bytes_received;
    struct sockaddr_in server_addr;
    struct sockaddr_in addr;
    socklen_t addr_len = sizeof(struct sockaddr_in);
    LOG_I("tcp client test:\n");
    recv_data = rt_calloc(1, TEST_BUFSZ);
    if (recv_data == RT_NULL)
    {
        LOG_I("No memory");
        goto __exit;
    }
    /* 打印网络接口的名称和IP地址 */
    LOG_I("netif: %s local ip: %s", netdev_default->name, inet_ntoa(netdev_default->ip_addr.addr));
    /* 创建一个socket，类型是SOCKET_STREAM，TCP 协议 */
    if ((sock = socket(TEST_SIN_FAMILY, SOCK_STREAM, 0)) < 0)
    {
        LOG_I("Socket error");
        goto __exit;
    }

    /* 初始化预连接的服务端地址 */
    server_addr.sin_family = TEST_SIN_FAMILY;
    server_addr.sin_port = htons(TEST_PORT);
    server_addr.sin_addr.s_addr = inet_addr(TEST_IPADDR);
    rt_memset(&(server_addr.sin_zero), 0, sizeof(server_addr.sin_zero));
    LOG_I("tcp connect remote ip:"TEST_IPADDR"  port:%d", TEST_PORT);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(struct sockaddr)) < 0)
    {
        LOG_I("Connect fail!\n");
        goto __exit;
    }

    // 获取本地地址
    if (getsockname(sock, (struct sockaddr *)&addr, &addr_len) == -1)
    {
        LOG_I("getsockname error");
        goto __exit;
    }
    LOG_I("Get Local IP: %s, port: %d", inet_ntoa(addr.sin_addr), htons(addr.sin_port));
    // 获取远程地址
    if (getpeername(sock, (struct sockaddr *)&addr, &addr_len) == -1)
    {
        LOG_I("getpeername error");
        goto __exit;
    }
    LOG_I("Get Remote IP: %s, port: %d", inet_ntoa(addr.sin_addr), htons(addr.sin_port));

    while(1)
    {
        /* 发送数据到 socket 连接 */
        ret = send(sock, send_data, strlen(send_data), 0);
        if (ret <= 0)
        {
            LOG_I("send error, close the socket.");
            goto __exit;
        }
        LOG_I("send success");
        LOG_I("If return, please send \"quit\"");

        /* 接收并打印响应的数据，使用加密数据传输 */
        memset(recv_data, 0, TEST_BUFSZ);
        bytes_received = recv(sock, recv_data, TEST_BUFSZ - 1, 0);
        if (bytes_received <= 0)
        {
            LOG_I("received error,close the socket.\n");
            goto __exit;
        }
        LOG_I("recv [%s:%d] recv_data:%s", inet_ntoa(server_addr.sin_addr), htons(server_addr.sin_port), recv_data);
        if(strcmp(recv_data, "quit") == 0)
        {
            break;
        }
    }

__exit:
    if (recv_data)
        rt_free(recv_data);
    if (sock >= 0)
        closesocket(sock);
    return RT_EOK;
}
MSH_CMD_EXPORT(sample_tcp_client, tcp client test.);
#endif /* RT_USING_WIFI */
