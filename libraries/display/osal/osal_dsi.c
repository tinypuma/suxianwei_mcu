/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2023-07-05     huyt       the first version
 */
#include "osal/osal_dsi.h"

rt_err_t osal_mutex_init(osal_mutex *mutex)
{
    return rt_mutex_init(mutex, "dsi", RT_IPC_FLAG_PRIO);
}
rt_err_t osal_mutex_lock(osal_mutex *mutex)
{
    return rt_mutex_take(mutex, RT_WAITING_FOREVER);
}
rt_err_t osal_mutex_unlock(osal_mutex *mutex)
{
    return rt_mutex_release(mutex);
}


