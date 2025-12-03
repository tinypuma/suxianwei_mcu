/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-24     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "drv_common.h"
#include <dfs_posix.h>

#define DBG_TAG     "T.sample.pcm"
#define DBG_LVL     DBG_LOG
#include <rtdbg.h>

#include "port_h264dec.h"

#define THREAD_PRIORITY    16
#define THREAD_STACK_SIZE  102400
#define THREAD_TIMESLICE   5


static void thread_entry(void* parameter)
{
    if(parameter == RT_NULL)
    {
        LOG_E("parameter is invalid");
        return;
    }

    LOG_I("h264 file:%s.", (char *)parameter);

    FILE *m_fd = NULL;
    int len = 0;
    rt_err_t ret = RT_EOK;
    rt_uint32_t count = 0;

    m_fd = fopen(parameter, "rb");
    if (m_fd == NULL)
    {
        LOG_E("open %s file failed.", (char *)parameter);
        goto error;
    }

    unsigned int decsize = 1024*10;
    unsigned char *decdata = (unsigned char *)rt_malloc(decsize);
    if(decdata == RT_NULL)
    {
        LOG_E("decdata is null.");
        goto error;
    }
    port_h264dec_open();

    while(1) {
        len = fread(decdata, 1, decsize, m_fd);
        if (len <= 0) {
            LOG_D("file end");
           break;
        }

        port_h264dec_input(decdata, len);
    }


error:
    if (decdata)
        rt_free(decdata);
    if (m_fd)
        fclose(m_fd);
    port_h264dec_close();
    LOG_I("h264 dec test complate.");

    rt_thread_delete(rt_thread_self());
    return;
}
int sample_h264dec(int argc, char *argv[])
{
    if(argc < 2)
    {
        LOG_E("argv is invalid");
        return 0;
    }
    rt_thread_t tid = rt_thread_create("th_h264dec", thread_entry, argv[1], THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    if(tid)
    {
        rt_thread_startup(tid);
    } else {
        LOG_E("tid create failed!");
    }
    return 0;
}
MSH_CMD_EXPORT(sample_h264dec, h264 dec test.);

