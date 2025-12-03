/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-08-19     huyt        the first version
 */
#ifndef __MMALLOC_H__
#define __MMALLOC_H__

#ifdef __cplusplus
 extern "C" {
#endif
#include "gc9005_hal_ccm.h"
#include "stdint.h"

#define HAL_MMALLOC_ENABLED

#ifndef CACHE_LINE_SIZE
#define CACHE_LINE_SIZE                         (64UL)
#endif

#define _STATIC_MEMORY_BLOCK_COUNT              (64UL)
#define _STATIC_MEMORY_ALIGNED_SIZE             CACHE_LINE_SIZE
#define _STATIC_MEMORY_BUFF_SIZE                (_STATIC_MEMORY_ALIGNED_SIZE*_STATIC_MEMORY_BLOCK_COUNT)/* 单位：字节（byte） */

void* mmalloc(unsigned int size);
void mfree(void* addr);

#ifdef __cplusplus
}
#endif

#endif /* __MMALLOC_H__ */
