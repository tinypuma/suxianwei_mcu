/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-17     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>

#define DBG_TAG     "T.soft.workqueue"
#define DBG_LVL     DBG_LOG
#include <rtdbg.h>


static struct rt_work work1;
static int work1_data = 1;

static struct rt_work work2;
static int work2_data = 2;

static struct rt_work work_destroy;
static int work_destroy_data = -1;

static struct rt_workqueue *wq;
void work_func(struct rt_work *work, void *workdata)
{
    int data = *(int *)workdata;
    LOG_I("recv work data: %d\n", data);
    if(work == &work_destroy)
    {
        LOG_I("work destroy\n");
        rt_workqueue_destroy(wq);
    }
}

int rt_workqueue_test(int argc, char *argv[])
{
    LOG_I("rt_workqueue test.\n");

    wq = rt_workqueue_create("my_wq", 2048, 20);
    RT_ASSERT(wq);

    rt_work_init(&work1, work_func, &work1_data);
    rt_work_init(&work2, work_func, &work2_data);
    rt_work_init(&work_destroy, work_func, &work_destroy_data);

    rt_workqueue_submit_work(wq, &work1, 100);// 工作项延时提交1000 tick
    rt_workqueue_dowork(wq, &work2);
    rt_workqueue_submit_work(wq, &work_destroy, 1000);

    return 0;
}
MSH_CMD_EXPORT(rt_workqueue_test, rt_workqueue test.);
