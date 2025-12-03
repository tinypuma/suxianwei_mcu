/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-31     huyt       the first version
 */
#include "lwip/netif.h"
#include "ifaddrs.h"


void freeifaddrs(struct ifaddrs *ifap)
{
    if(ifap)
        rt_free(ifap);
}
int getifaddrs(struct ifaddrs **ifap)
{
    struct netif *netif;
    int count = 0;
    // 分配一个初始的ifaddrs数组（这里为了简化，我们假设知道网络接口的数量）
    // 在实际应用中，你可能需要使用动态内存分配
    *ifap = rt_malloc(sizeof(struct ifaddrs)); // 假设NUM_NETWORK_INTERFACES已知

    NETIF_FOREACH(netif)
    {
        fill_ifaddrs(netif, &(*ifap)[count++]);
    }

    return 0; // 成功
}




