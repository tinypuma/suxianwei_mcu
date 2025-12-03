/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-08     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "drv_common.h"
#include <port_h264dec.h>

#define DBG_TAG     "Miracast.h264dec"
#define DBG_LVL     DBG_LOG
#include <rtdbg.h>

#include "gc90x_shmemmanage.h"
#include "gc90x_shmemtransport.h"

#define POOL_SM_ID              0x68323634//"h264"

struct h264dec_pool_ctrl
{
    struct rt_semaphore sem;
};
static struct h264dec_pool_ctrl pool_ctrl;

void port_h264dec_send_pool(void *addr, uint32_t size)
{
    uint8_t buf[12] = {0};
    WriteUint32_BigEndian(&buf[0], POOL_SM_ID);
    WriteUint32_BigEndian(&buf[4], (uint32_t)addr);
    WriteUint32_BigEndian(&buf[8], size);
    int32_t ret = HAL_SharedRAM_Send_NormalMsg(0, buf, sizeof(buf));
    if(ret < 0)
    {
        LOG_E("send shared memory message failed.");
    }
    else
    {
        //LOG_D("send pool address is 0x%08X.", (uint32_t)addr);
    }
}

rt_err_t port_h264dec_open(void)
{
    uint8_t buf[12] = {0};
    WriteUint32_BigEndian(&buf[0], POOL_SM_ID);
    WriteUint32_BigEndian(&buf[4], 0xFFFFFFFE);
    int32_t ret = HAL_SharedRAM_Send_NormalMsg(0, buf, sizeof(buf));
    if(ret < 0)
    {
        LOG_E("send shared memory message failed.");
    }
    else
    {
        LOG_D("send pool start.");
    }
    rt_sem_take(&pool_ctrl.sem, RT_WAITING_FOREVER);
    LOG_D("h264dec open success.");
    return RT_EOK;
}

rt_err_t port_h264dec_close(void)
{
    uint8_t buf[12] = {0};
    WriteUint32_BigEndian(&buf[0], POOL_SM_ID);
    WriteUint32_BigEndian(&buf[4], 0xFFFFFFFF);
    int32_t ret = HAL_SharedRAM_Send_NormalMsg(0, buf, sizeof(buf));
    if(ret < 0)
    {
        LOG_E("send shared memory message failed.");
    }
    else
    {
        LOG_D("send pool end.");
    }
    rt_sem_take(&pool_ctrl.sem, RT_WAITING_FOREVER);
    LOG_D("h264dec close success.");
    return RT_EOK;
}

rt_err_t port_h264dec_input(rt_uint8_t data[], rt_uint32_t size)
{
    if(data == RT_NULL)
    {
        LOG_E("port_h264dec_input Invalid argument");
        return -RT_EINVAL;
    }
    LOG_D("h264dec input size:%d.", size);
    rt_uint32_t input_size = 0;
    rt_uint32_t index = 0;
    while(size > 0)
    {
        input_size = (size <= 1024 ? size : 1024);
        rt_memcpy((void *)(0x41000000), &data[index], input_size);
        port_h264dec_send_pool((void *)(0x41000000), input_size);
        rt_sem_take(&pool_ctrl.sem, RT_WAITING_FOREVER);
        size -= input_size;
        index += input_size;
    }
    LOG_D("h264dec input success.");
    return RT_EOK;
}

// cpu1 reference code
rt_err_t port_h264dec_release(void *addr)
{
    uint8_t buf[8] = {0};
    WriteUint32_BigEndian(&buf[0], POOL_SM_ID);
    WriteUint32_BigEndian(&buf[4], (uint32_t)addr);
    int32_t ret = HAL_SharedRAM_Send_NormalMsg(0, buf, sizeof(buf));
    if(ret < 0)
    {
        LOG_E("send shared memory message failed.");
    }
    else
    {
        LOG_D("send pool address is 0x%08X.", (uint32_t)addr);
    }
}

static void thread_entry(void* parameter)
{
    rt_mq_t mq = parameter;
    uint32_t id = 0;
    uint32_t addr = 0;
    uint8_t buffer[8];
    rt_err_t ret;

    while(1)
    {
        if(mq)
        {
            ret = (rt_err_t)rt_mq_recv(mq, buffer, sizeof(buffer), RT_WAITING_FOREVER);
#if RT_VER_NUM >= 0x50001
            if ((rt_ssize_t)ret == sizeof(buffer))
            {
                ret = RT_EOK;
            }
#endif
            if (ret == RT_EOK)
            {
                //LOG_D("recv a resp package.");
                id = ReadUint32_BigEndian(&buffer[0]);
                addr = ReadUint32_BigEndian(&buffer[4]);
                if(id == POOL_SM_ID)
                {
                    rt_sem_release(&pool_ctrl.sem);
                    //LOG_D("release a semphore.");
                }
            } else {
                LOG_E("mq recv error");
            }
        } else {
            LOG_E("parameter is null");
            rt_thread_mdelay(1000);
        }
    }
}
#define THREAD_PRIORITY    16
#define THREAD_STACK_SIZE  1024
#define THREAD_TIMESLICE   5
int port_h264dec_init(void)
{
    rt_mq_t mq = RT_NULL;
    rt_sem_init(&pool_ctrl.sem, "psem", 0, RT_IPC_FLAG_PRIO);
    mq = HAL_SharedRAM_Get_MQPtr(0);
    if(mq == RT_NULL)
    {
        LOG_E("Shared Memory mq is null");
        return -RT_EEMPTY;
    }

    rt_thread_t tid = rt_thread_create("th_sm", thread_entry, mq, THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    if(tid)
    {
        rt_thread_startup(tid);
    } else {
        LOG_E("tid create failed!");
    }
}
INIT_PREV_EXPORT(port_h264dec_init);
