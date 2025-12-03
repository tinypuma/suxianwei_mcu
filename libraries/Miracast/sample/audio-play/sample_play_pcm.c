/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-24     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "drv_common.h"
#include <dfs_posix.h>

#define DBG_TAG     "T.sample.pcm"
#define DBG_LVL     DBG_INFO
#include <rtdbg.h>

#include "port_audio.h"

#define BUFSZ   1024
#define SOUND_DEVICE_NAME    "sound0"   /* Audio 设备名称 */
static rt_device_t snd_dev = RT_NULL;   /* Audio 设备句柄 */

#include "sample_pcm_dat.h"
int play_pcm_buff(int argc, char *argv[])
{
    LOG_I("play audio pcm buff.");
    struct caps_pcm pcm;
    pcm.config.samplerate = 16000;
    pcm.config.channels = 1;
    pcm.config.samplebits = 16;
    port_play_audio_pcm_open(&pcm);
    pcm.buff = (rt_uint8_t *)get_audio_pcm_addr();
    pcm.length = get_audio_pcm_size();
    port_play_audio_pcm_start(&pcm);
    port_play_audio_close();
}
MSH_CMD_EXPORT(play_pcm_buff, play audio pcm.);

int play_pcm(int argc, char *argv[])
{
    if(argc < 2)
    {
        LOG_E("argv is invalid");
        return 0;
    }
    LOG_I("play audio pcm file:%s.", argv[1]);
    FILE *m_fd = NULL;

    m_fd = fopen(argv[1], "rb");
    if (m_fd == NULL)
    {
        LOG_E("open %s file failed.", argv[1]);
        goto error;
    }
    unsigned int decsize = 2048 * 16;
    unsigned char *decdata = (unsigned char *)rt_malloc(decsize);
    if(decdata == RT_NULL)
    {
        LOG_E("no memory");
        goto error;
    }
    int frameCnt = 0;
    struct caps_pcm pcm;
    pcm.config.samplerate = 16000;
    pcm.config.channels = 1;
    pcm.config.samplebits = 16;
    port_play_audio_pcm_open(&pcm);
    do {
        int len = fread(decdata, 1, decsize, m_fd);
        if (len <= 0) {
            LOG_D("file end");
           break;
        }
        pcm.buff = decdata;
        pcm.length = len;
        port_play_audio_pcm_start(&pcm);
    } while (1);
    port_play_audio_close();
    if (decdata)
        free(decdata);
    if (m_fd)
        fclose(m_fd);
error:
    LOG_I("play pcm complate.");
}
MSH_CMD_EXPORT(play_pcm, play audio pcm.);
