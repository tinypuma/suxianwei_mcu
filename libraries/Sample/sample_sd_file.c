/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-08-01     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <drv_dma.h>
#include "gc90xx.h"
#include "stdio.h"

#define DBG_TAG         "T.SD.FILE"
#define DBG_LVL         DBG_INFO
#include <rtdbg.h>

#include "dfs_fs.h"
#include <unistd.h>

int test_sd_file(int argc, char *argv[])
{
    LOG_I("test sd file.");
    uint8_t *buff;
    buff = rt_malloc(4096);
    if(buff == NULL)
    {
        LOG_E("malloc failed.");
        goto __exit;
    }
    for (int i = 0; i < 4096; ++i) {
        buff[i] = i & 0xFF;
    }
    int fd = open("/main.c", O_CREAT | O_RDWR);//O_APPEND
    if (fd < 0)
    {
        LOG_E("open main.c file failed.");
        goto __exit;
    }
    lseek(fd, 0, SEEK_SET);
    write(fd, buff, 4096);
    fsync(fd);
    close(fd);
__exit:
    LOG_I("exit.");
    if(buff)
    {
        rt_free(buff);
    }
}
MSH_CMD_EXPORT(test_sd_file, test sd file.);
