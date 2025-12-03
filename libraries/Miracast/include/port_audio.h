/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-25     huyt       the first version
 */
#ifndef __PORT_AUDIO_H__
#define __PORT_AUDIO_H__

// struct rt_audio_configure reference config
#define DEFAULT_AUDIO_CONFIG            \
{                                       \
    .samplerate = I2S_AUDIOFREQ_16K,    \
    .channels   = 1,                    \
    .samplebits = 16,                   \
}

/* PCM约束：
 * 存储：小端存储
 * 声道：单声道
 * 采样率：8K-11K-12K-16K-22K-32K-44K-48K-96K
 * 位宽：12bits-16bits-20bits-24bits-32bits
 * */
struct caps_pcm
{
    struct rt_audio_configure config;
    void *buff;
    rt_uint32_t length;
};

rt_err_t port_play_audio_pcm_open(struct caps_pcm *pcm);
rt_err_t port_play_audio_pcm_start(struct caps_pcm *pcm);
rt_err_t port_play_audio_close(void);


#endif /* __PORT_AUDIO_H__ */
