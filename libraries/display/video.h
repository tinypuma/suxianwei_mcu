/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2023-07-05     huyt       the first version
 */
#ifndef LIBRARIES_DSI_VIDEO_H_
#define LIBRARIES_DSI_VIDEO_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>
#include <string.h>


struct videomode {// 独立的 显示设备属性描述结构体， 可以从设备树节点display_timming上自动生成
    unsigned long pixelclock;   /* 画面额定刷新频率Hz */
    uint32_t hactive;           /*LCD横轴分辨率*/
    uint32_t hfront_porch;      /*HFP的长度*/
    uint32_t hback_porch;       /* HBP的长度 */
    uint32_t hsync_len;         /* HSYNC的长度 */

    uint32_t vactive;           /* LCD的竖轴分辨率 */
    uint32_t vfront_porch;      /* VFP的HSYNC个数 */
    uint32_t vback_porch;       /* VBP的HSYNC个数 */
    uint32_t vsync_len;         /* VSYNC的HSYNC个数 */
//    enum display_flags flags; /* display flags */
};


#endif /* LIBRARIES_DSI_VIDEO_H_ */
