/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-29     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <finsh.h>

#define LOG_TAG    "mg.demo.server"
#define DBG_LVL     DBG_LOG
#include <rtdbg.h>

#include <sys/socket.h>
//#include <netdb.h>
//#include <arpa/inet.h>
//#include <netdev.h>

void udp_mulicast_entry(void *param)
{
    // 多播 IP 地址
    char muticast_addr[16] = "239.255.0.1";
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if(sock < 0) {
        rt_kprintf("socket failed!\n");
        return;
    }

    struct sockaddr_in local_addr;
    local_addr.sin_family = AF_INET;
    local_addr.sin_addr.s_addr = htonl(INADDR_ANY); /*<! 待与 socket 绑定的本地网络接口 IP */
    local_addr.sin_port = htons(8888); /*<! 待与 socket 绑定的本地端口号 */

    // 将 Socket 与本地某网络接口绑定
    int ret = bind(sock, (struct sockaddr*)&local_addr, sizeof(local_addr));
    if(ret < 0) {
        rt_kprintf(" bind error!\n ");
    }

    // 多播地址结构体
    struct ip_mreq mreq;
    mreq.imr_multiaddr.s_addr=inet_addr(muticast_addr); /*<! 多播组 IP 地址设置 */
    mreq.imr_interface.s_addr = htonl(INADDR_ANY); /*<! 待加入多播组的 IP 地址 */

    // 添加多播组成员（该语句之前，socket 只与 某单播IP地址相关联 执行该语句后 将与多播地址相关联）
    ret = setsockopt(sock, IPPROTO_IP, IP_ADD_MEMBERSHIP, &mreq, sizeof(mreq));
    if(ret < 0)
    {
        rt_kprintf("setsockopt failed !");
        return;
    }
    else
    {
        rt_kprintf("setsockopt success\n");
    }
    char buf[2048];
    int length=0;
    struct sockaddr_in sender;
    int sender_len = sizeof(sender);
    while(1)
    {
        rt_memset(buf, 0, sizeof(buf));
        length = recvfrom(sock, buf, sizeof(buf), 0, (struct sockaddr*)&sender, (socklen_t *)&sender_len);
        buf[length]='\0';
        rt_kprintf("%s %d : %s\n", inet_ntoa(sender.sin_addr), ntohs(sender.sin_port), buf);
    }
    setsockopt(sock, IPPROTO_IP, IP_DROP_MEMBERSHIP, &mreq, sizeof(mreq));
    closesocket(sock);
}

static void sample_udp_mulicast(uint8_t argc, char **argv)
{
    static rt_bool_t init_ok = RT_FALSE;

    if (init_ok) {
        LOG_I("already start Lwip mDNS Demo\n");
        return;
    }

    rt_thread_t th = rt_thread_create("lwip_mdns", udp_mulicast_entry, NULL, 4096, 19, 25);
    if (th) {
        rt_thread_startup(th);
        init_ok = RT_TRUE;
    }
}
MSH_CMD_EXPORT(sample_udp_mulicast, a udp muticast recv sample);

