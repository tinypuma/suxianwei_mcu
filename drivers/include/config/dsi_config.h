/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-11-03     huyt         the first version
 */
#ifndef __DSI_CONFIG_H__
#define __DSI_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif

#define DRV_DSI_DEBUG_LVL             DBG_INFO

//#define RT_USING_MIPI_DPHY

#define DSI_HOST_BASE           MIPI_HOST_BASE
#define DSI_DPHY_BASE           MIPI_DPHY_BASE
#define DSI_DATA_BASE           MIPI_DATA_CONVERT_BASE
#define DSI_DEV_ID              0x1
#define DSI_DATA_HS2LP          120
#define DSI_DATA_LP2HS          500
#define DSI_CLK_HS2LP           4
#define DSI_CLK_LP2HS           15
#define DSI_MAX_RD_TIME         8000
#define DSI_INT0_MASK           0xffffffff
#define DSI_INT1_MASK           0xffffffff

#define DSI_IRQ0                0
#define DSI_IRQ1                0

#define DSI_PHY_FREQ            500000
#define DSI_PHY_DPI_CLK_DIV     500000
#define DSI_ESC_CLK             20000

#define DSI_PHY_SPEC_TIM_MODE   0
#define DSI_VIDEO_LP_CMD_EN     0
#define DSI_HPORCH_LP_DISABLE   0

#ifdef __cplusplus
}
#endif

#endif /* __DSI_CONFIG_H__ */
