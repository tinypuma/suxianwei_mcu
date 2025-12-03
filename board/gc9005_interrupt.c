/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-08-10     huyt         the first version
 */

#include "string.h"
#include "stdlib.h"
#include "drv_common.h"
#include "board.h"

void SHARE_MEMORY_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_SHARE_MEMORY_IRQHandler();

    /* leave interrupt */
    rt_interrupt_leave();
}
