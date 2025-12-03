/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-09-19     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <drv_dma.h>
#include "gc90xx.h"

#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/ioctl.h>

#include <stdlib.h>
#include <stdio.h>

#define DBG_TAG         "T.DFS"
#define DBG_LVL         DBG_INFO
#include <rtdbg.h>


static int sample_dfs(int argc, char *argv[])
{
    const uint16_t size = 16;
    uint16_t data[size];
    uint32_t reg;

    rt_memset(data, 0, size*sizeof(uint16_t));
    int fd = open("/dev/adc0", O_RDWR, 0);

    read(fd, data, 16);

    mmap(NULL, sizeof(struct rt_adc_device), PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);
//    ioctl(fd, 0, &reg);

    LOG_I("data[%d]:", size);
    for (int i = 0; i < size; ++i) {
        rt_kprintf("0x%04x, ", data[i]);
    }
}
MSH_CMD_EXPORT(sample_dfs, test dfs.);
