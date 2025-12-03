/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2023-07-05     huyt       the first version
 */
#ifndef _OSAL_DSI_H_
#define _OSAL_DSI_H_

#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <stdbool.h>
#include <rtthread.h>
#include <rtdevice.h>
#include "rtservice.h"
#include <rtdef.h>

#ifdef cplusplus
extern C{
#endif

#define LIST_HEAD_INIT(name) { &(name), &(name) }
#define LIST_HEAD(name) rt_list_t name = LIST_HEAD_INIT(name)
#define INIT_LIST_HEAD(ptr) do { \
      (ptr)->next = (ptr); (ptr)->prev = (ptr); \
} while (0)


#define DRM_ERROR           osal_printf
#define osal_printf         rt_kprintf
#define osal_malloc         rt_malloc

typedef struct rt_device    osal_device;
typedef struct rt_mutex     osal_mutex;

rt_err_t osal_mutex_init(osal_mutex *mutex);
rt_err_t osal_mutex_lock(osal_mutex *mutex);
rt_err_t osal_mutex_unlock(osal_mutex *mutex);

#ifdef cplusplus
}
#endif

#endif /* _OSAL_DSI_H_ */
