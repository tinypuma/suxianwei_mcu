/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-12-04     huyt         the first version
 */
#ifndef __DRV_DSI_H__
#define __DRV_DSI_H__

#ifdef __cplusplus
 extern "C" {
#endif

#include "drv_common.h"
#include "dsi.h"

/* Exported types ------------------------------------------------------------*/


#define MIPI_DSI_MODE_VIDEO             0x00000001UL
#define MIPI_DSI_MODE_VIDEO_BURST       0x00000002UL
#define MIPI_DSI_MODE_VIDEO_SYNC_PULSE  0x00000004UL
#define MIPI_DSI_CLOCK_NON_CONTINUOUS   0x00000010UL



struct cam_csi_phy
{
    unsigned int grf_base;
    unsigned int csi_base;
    unsigned int data_en_bit;        // data lane enable bit;
    unsigned int bit_rate;           // Mbps/lane
    unsigned int phy_index;          // phy0,phy1
};

struct rt_dsi_device
{
    struct rt_device dev;
    struct gc90xx_dsi dsi;
    /* struct HAL_VIP_REG *vipReg; */
    struct cam_csi_phy csi_phy[2];
};
#define dev_to_dsi_dev(dev) \
    rt_container_of(dev, struct rt_dsi_device, dev)

#define encoder_to_dsi(encoder) \
    rt_container_of(encoder, struct gc90xx_dsi, encoder)
#define host_to_dsi(host) \
    rt_container_of(host, struct gc90xx_dsi, host)
#define connector_to_dsi(connector) \
    rt_container_of(connector, struct gc90xx_dsi, connector)

#ifdef __cplusplus
 }
#endif

#endif /* __DRV_DSI_H__ */
