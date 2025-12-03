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

#define DBG_TAG     "T.wlan.tcp.s"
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
#define TEST_PORT               10015
#define TEST_BUFSZ              1024
#define TEST_RECV_LEN           4
static const char *send_data = "Hello Test TCP Server";


int sample_tcp_server(int argc, char *argv[])
{
    int ret, i;
    char *recv_data;
    struct hostent *host;
    int sock_server = -1, sock_client = -1, bytes_received;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(struct sockaddr);
    recv_data = rt_calloc(1, TEST_BUFSZ);
    if (recv_data == RT_NULL)
    {
        LOG_I("No memory");
        goto __exit;
    }

    /* 创建一个socket，类型是SOCKET_STREAM，TCP 协议 */
    if ((sock_server = socket(TEST_SIN_FAMILY, SOCK_STREAM, 0)) < 0)
    {
        LOG_I("Socket error");
        goto __exit;
    }
    /* 打印网络接口的名称和IP地址 */
    LOG_I("netif: %s local ip: %s", netdev_default->name, inet_ntoa(netdev_default->ip_addr.addr));
    /* 初始化本地的服务端地址 */
    server_addr.sin_family = TEST_SIN_FAMILY;
    server_addr.sin_port = htons(TEST_PORT);
    server_addr.sin_addr.s_addr = netdev_default->ip_addr.addr;
    rt_memset(&(server_addr.sin_zero), 0, sizeof(server_addr.sin_zero));

    if(bind(sock_server, (struct sockaddr*)&server_addr, addr_len) < 0)
    {
        LOG_I("bind fail!");
        goto __exit;
    }
    LOG_I("bind success");

    /* 监听 */
    if(listen(sock_server, 3) == -1)//3--指定同时能处理的最大连接要求，通常为 10 或者 5。 最大值可设至 128
    {
        LOG_I("listen fail!");
        goto __exit;
    }
    LOG_I("listen [%s:%d] success", inet_ntoa(server_addr.sin_addr.s_addr), htons(server_addr.sin_port));

    //等待连接---TCP通信服务器端使用
    sock_client = accept(sock_server,(struct sockaddr*)&client_addr, &addr_len);//连接成功后返回新的套接字描述符专门用于与建立的客户端进行通信
    if(sock_client == -1)
    {
        LOG_I("accept fail!");
        goto __exit;
    }
    LOG_I("accept success");
    LOG_I("clifd = %d", sock_client);
    LOG_I("client ip:%s", inet_ntoa(client_addr.sin_addr));
    LOG_I("client port:%d", ntohs(client_addr.sin_port));

    while(1)
    {
        LOG_I("If return, please send \"quit\"");
        /* 接收并打印响应的数据 */
        memset(recv_data, 0, TEST_BUFSZ);
        bytes_received = recv(sock_client, recv_data, TEST_BUFSZ - 1, 0);
        if (bytes_received <= 0)
        {
            LOG_I("received error, close the socket.");
            goto __exit;
        }
        LOG_I("recv [%s:%d] recv_data:%s", inet_ntoa(client_addr.sin_addr), htons(client_addr.sin_port), recv_data);
        if(strcmp(recv_data, "quit") == 0)
        {
            break;
        }
        /* 发送数据到 socket 连接 */
        ret = send(sock_client, send_data, strlen(send_data), 0);
        if (ret <= 0)
        {
            LOG_I("send error, close the socket.");
            goto __exit;
        }
        LOG_I("send success");
    }

__exit:
    if (recv_data)
        rt_free(recv_data);
    if (sock_server >= 0)
        closesocket(sock_server);
    if (sock_client >= 0)
        closesocket(sock_client);
    return RT_EOK;
}
/* 导出到 msh 命令列表中 */
MSH_CMD_EXPORT(sample_tcp_server, tcp server test);
#endif /* RT_USING_WIFI */
