/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-26     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "drv_common.h"
#include <port_audio.h>

#define DBG_TAG     "Miracast.audio"
#define DBG_LVL     DBG_INFO
#include <rtdbg.h>

#define BUFSZ   1024
#define SOUND_DEVICE_NAME    "sound0"   /* Audio 设备名称 */
static rt_device_t snd_dev = RT_NULL;   /* Audio 设备句柄 */

rt_err_t port_play_audio_pcm_open(struct caps_pcm *pcm)
{
    LOG_D("play audio pcm open.");
    struct rt_audio_caps caps = {0};
    rt_uint32_t index = 0;
    rt_uint32_t size = 0;
    rt_uint32_t size_send = 0;

    /* 根据设备名称查找 Audio 设备，获取设备句柄 */
    if(snd_dev == RT_NULL)
    {
        snd_dev = rt_device_find(SOUND_DEVICE_NAME);

        /* 以只写方式打开 Audio 播放设备 */
        rt_device_open(snd_dev, RT_DEVICE_OFLAG_WRONLY);
    }
    RT_ASSERT(snd_dev != RT_NULL);
    /* 设置采样率、通道、采样位数等音频参数信息 */
    caps.main_type               = AUDIO_TYPE_OUTPUT;       /* 输出类型（播放设备 ）*/
    caps.sub_type                = AUDIO_DSP_PARAM;         /* 设置所有音频参数信息 */
    caps.udata.config.samplerate = pcm->config.samplerate;  /* 采样率 */
    caps.udata.config.channels   = pcm->config.channels;    /* 采样通道 */
    caps.udata.config.samplebits = pcm->config.samplebits;  /* 采样位数 */
    rt_device_control(snd_dev, AUDIO_CTL_CONFIGURE, &caps);
    /* 设置音量 */
    caps.main_type               = AUDIO_TYPE_MIXER;        /* 混合类型（播放设备 ）*/
    caps.sub_type                = AUDIO_MIXER_VOLUME;      /* 设置音量 */
    caps.udata.value             = 50;                      /* 设置音量大小 */
    rt_device_control(snd_dev, AUDIO_CTL_CONFIGURE, &caps);

    LOG_I("play audio pcm open success.");
}
rt_err_t port_play_audio_pcm_start(struct caps_pcm *pcm)
{
    LOG_D("play audio pcm.");
    struct rt_audio_caps caps = {0};
    rt_uint32_t index = 0;
    rt_uint32_t size = 0;
    rt_uint32_t size_send = 0;

    /* 根据设备名称查找 Audio 设备，获取设备句柄 */
    if(snd_dev == RT_NULL || pcm == RT_NULL)
    {
        return -RT_ERROR;
    }

    /* 向 Audio 设备写入音频数据 */
    size = pcm->length;
    index = 0;
    LOG_D("pcm size:%d.", size);
    while(size > 0)
    {
        size_send = size > 4096 ? 4096 : size;
        rt_device_write(snd_dev, 0, &(((rt_uint8_t *)pcm->buff)[index]), size_send);
        size -= size_send;
        index += size_send;
        LOG_D("write a block.");
    }
    LOG_D("play audio pcm complate.");
}
rt_err_t port_play_audio_close(void)
{
    LOG_I("play audio pcm close.");
    if(snd_dev)
    {
        /* 关闭 Audio 设备 */
        rt_device_close(snd_dev);
        snd_dev = RT_NULL;
    }
}
