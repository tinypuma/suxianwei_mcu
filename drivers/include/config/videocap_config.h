/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-12-09     huyt         the first version
 */
#ifndef __VIDEOCAP_CONFIG_H__
#define __VIDEOCAP_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif

#define DRV_VIDEOCAP_DEBUG_LVL                  DBG_INFO

#ifdef BSP_USING_VIDEOCAP
#define DRV_VIDEOCAP_INSTANCE                   VIDEOCAP
#define DRV_VIDEOCAP_CONFIG_ColorBit            VIDEOCAP_COLOR_16BIT
#define DRV_VIDEOCAP_CONFIG_CaptureMode         VIDEOCAP_Mode_Normal
#define DRV_VIDEOCAP_CONFIG_DvpMode             VIDEOCAP_DVP_YUV422
#define DRV_VIDEOCAP_CONFIG_YUVQuantization     VIDEOCAP_YUV_FullRange
#define DRV_VIDEOCAP_CONFIG_FieldSampleMode     VIDEOCAP_Sample_ODD_Filed
#define DRV_VIDEOCAP_CONFIG_DE_Pol              VIDEOCAP_DE_Pol_High
#define DRV_VIDEOCAP_CONFIG_HS_Pol              VIDEOCAP_HS_Pol_High
#define DRV_VIDEOCAP_CONFIG_VS_Pol              VIDEOCAP_VS_Pol_High
#define DRV_VIDEOCAP_CONFIG_DownscaleSample     VIDEOCAP_DownSample_Disable
#define DRV_VIDEOCAP_CONFIG_MaxAddrSize         0
#define DRV_VIDEOCAP_CONFIG_CH0FieldBaseAddr    0
#define DRV_VIDEOCAP_CONFIG_FrameNumberCount    0
#define DRV_VIDEOCAP_CONFIG_MaxADCFrameNumber   0
#endif

#ifdef __cplusplus
}
#endif

#endif /* __VIDEOCAP_CONFIG_H__ */
