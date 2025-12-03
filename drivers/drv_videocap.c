/*
 * Copyright (c) 2006-2021, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-12-09     huyt         the first version
 */
#include "drv_videocap.h"

#ifdef RT_USING_VIDEOCAP

#define LOG_TAG         "drv.videocap"
#define DBG_LVL         DRV_VIDEOCAP_DEBUG_LVL
#include <rtdbg.h>


struct rt_dev_videocap
{
    struct rt_device dev;
    VIDEOCAP_HandleTypeDef hvideocap;
};
static struct rt_dev_videocap dev_videocap0;

static rt_err_t  videocap_init(rt_device_t dev)
{
    struct rt_dev_videocap *dev_videocap = rt_container_of(dev, struct rt_dev_videocap, dev);
    VIDEOCAP_HandleTypeDef *hvideocap = &dev_videocap->hvideocap;
    if(HAL_VIDEOCAP_Init(hvideocap) == HAL_OK)
    {
        return RT_ERROR;
    }
    return RT_EOK;
}

static rt_err_t  videocap_open(rt_device_t dev, rt_uint16_t oflag)
{
    struct rt_dev_videocap *dev_videocap = rt_container_of(dev, struct rt_dev_videocap, dev);
    VIDEOCAP_HandleTypeDef *hvideocap = &dev_videocap->hvideocap;
    HAL_VIDEOCAP_Start(hvideocap);
    return RT_EOK;
}

static rt_err_t  videocap_close(rt_device_t dev)
{
    struct rt_dev_videocap *dev_videocap = rt_container_of(dev, struct rt_dev_videocap, dev);
    VIDEOCAP_HandleTypeDef *hvideocap = &dev_videocap->hvideocap;
    HAL_VIDEOCAP_Disable(hvideocap);
    return RT_EOK;
}

static rt_size_t videocap_read(rt_device_t dev, rt_off_t pos, void *buffer, rt_size_t size)
{
    return RT_EOK;
}

static rt_size_t videocap_write(rt_device_t dev, rt_off_t pos, const void *buffer, rt_size_t size)
{
    return RT_EOK;
}

static rt_err_t videocap_control(rt_device_t dev, int cmd, void *args)
{
    struct rt_dev_videocap *dev_videocap = rt_container_of(dev, struct rt_dev_videocap, dev);
    VIDEOCAP_HandleTypeDef *hvideocap = &dev_videocap->hvideocap;
    switch(cmd)
    {
    case RT_VIDEOCAP_CMD_SET_BASEADDR:
        if(HAL_VIDEOCAP_SetBaseAddress(hvideocap, (*(uint32_t *)args)) != HAL_OK)
        {
            return RT_ERROR;
        }
        break;
    case RT_VIDEOCAP_CMD_SET_SAMPLEMODE:
        HAL_VIDEOCAP_SetSampleMode(hvideocap, (VIDEOCAP_SampleMode_Enum)(*(uint32_t *)args));
        break;
    case RT_VIDEOCAP_CMD_GET_PARAM:
    {
        uint16_t Height = 0;
        uint16_t Width = 0;
        HAL_VIDEOCAP_GetParam(hvideocap, &Height, &Width);
        *(uint32_t *)args = ((uint32_t)Height << 16) & 0xFFFF0000;
        *(uint32_t *)args |= ((uint32_t)Width) & 0x0000FFFF;
    }break;
    default:
        return RT_ERROR;
    }
    return RT_EOK;
}

int rt_hw_videocap_init(void)
{
    rt_err_t retVal;
    rt_device_t dev = &dev_videocap0.dev;
    VIDEOCAP_HandleTypeDef *hvideocap = &dev_videocap0.hvideocap;
    dev->type    = RT_Device_Class_VideoCap;

    hvideocap->Instance = DRV_VIDEOCAP_INSTANCE;
    /* BT656_InitStruct members value */
    hvideocap->Init.ColorBit = DRV_VIDEOCAP_CONFIG_ColorBit;
    hvideocap->Init.CaptureMode = DRV_VIDEOCAP_CONFIG_CaptureMode;
    hvideocap->Init.DvpMode = DRV_VIDEOCAP_CONFIG_DvpMode;
    hvideocap->Init.YUVQuantization = DRV_VIDEOCAP_CONFIG_YUVQuantization;
    hvideocap->Init.FieldSampleMode = DRV_VIDEOCAP_CONFIG_FieldSampleMode;
    hvideocap->Init.DE_Pol = DRV_VIDEOCAP_CONFIG_DE_Pol;
    hvideocap->Init.HS_Pol = DRV_VIDEOCAP_CONFIG_HS_Pol;
    hvideocap->Init.VS_Pol = DRV_VIDEOCAP_CONFIG_VS_Pol;
    hvideocap->Init.DownscaleSample = DRV_VIDEOCAP_CONFIG_DownscaleSample;
    hvideocap->Init.MaxAddrSize = DRV_VIDEOCAP_CONFIG_MaxAddrSize;
    hvideocap->Init.CH0FieldBaseAddr = DRV_VIDEOCAP_CONFIG_CH0FieldBaseAddr;
    hvideocap->Init.FrameNumCnt = DRV_VIDEOCAP_CONFIG_FrameNumberCount;
    hvideocap->Init.MaxADCFrameNum = DRV_VIDEOCAP_CONFIG_MaxADCFrameNumber;
    /* register rtc device */
#ifdef RT_USING_DEVICE_OPS
    dev->ops     = RT_NULL;
#else
    dev->init    = videocap_init;
    dev->open    = videocap_open;
    dev->close   = videocap_close;
    dev->read    = videocap_read;
    dev->write   = videocap_write;
    dev->control = videocap_control;
#endif
    rt_device_register(dev, "videocap", RT_DEVICE_FLAG_RDWR);
    /* 初始化 VIDEOCAP 设备 */
    retVal = rt_device_init(dev);
    return retVal;
}
//INIT_DEVICE_EXPORT(rt_hw_videocap_init);
#endif
