/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-27     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "drv_common.h"
#include "dfs_fs.h"
#include "dfs_posix.h"

#define DBG_TAG     "T.sample.aacdec"
#define DBG_LVL     DBG_INFO
#include <rtdbg.h>

#include "aacdecoder_lib.h"
#include "wavreader.h"
#include "sha1.h"

#include "port_audio.h"

#define THREAD_PRIORITY    16
#define THREAD_STACK_SIZE  102400
#define THREAD_TIMESLICE   5

static void thread_entry(void* parameter)
{
#define DECODE_SIZE         (8 * 2048 * sizeof(INT_PCM))
#define FILE_READ_SIZE      1024
    int read_size = 0;
    int frameCnt = 0;
    unsigned int valid = 0;
    unsigned int offset = 0;
    FILE *m_fd = NULL;
    HANDLE_AACDECODER decoder = NULL;
    unsigned char *read_data = RT_NULL;
    unsigned char *decoder_buffer = RT_NULL;
    unsigned int decoder_buffer_size = DECODE_SIZE;
    if(parameter == NULL)
    {
        goto error;
    }
    read_data = (unsigned char *)rt_malloc(FILE_READ_SIZE);
    if(read_data == RT_NULL)
    {
        goto error;
    }
    decoder_buffer = (unsigned char *)rt_malloc(DECODE_SIZE);
    if(decoder_buffer == RT_NULL)
    {
        goto error;
    }

    decoder = aacDecoder_Open(TT_MP4_ADTS, 1);
    if (!decoder) {
        LOG_E("Failed to open AAC decoder");
        goto error;
    }
    aacDecoder_SetParam(decoder, AAC_CONCEAL_METHOD, 1);
    aacDecoder_SetParam(decoder, AAC_PCM_LIMITER_ENABLE, 0);
    LOG_I("aacfile: %s", parameter);
    m_fd = fopen(parameter, "rb");
    if (m_fd == NULL)
    {
        LOG_E("open %s file failed.", parameter);
        goto error;
    }
    offset = 0;
    while(!feof(m_fd))
    {
        read_size = fread(read_data + offset, 1, FILE_READ_SIZE - offset, m_fd);
        if (read_size <= 0) {
           break;
        }
        {
            AAC_DECODER_ERROR err;
            CStreamInfo *info;
            UINT buffer_size;
            struct caps_pcm pcm;
            uint8_t *ptr;
            ptr = read_data;
            do {
                valid = buffer_size = read_size;
                err = aacDecoder_Fill(decoder, (UCHAR**) &ptr, &buffer_size, &valid);
                ptr += buffer_size - valid;
                read_size -= buffer_size - valid;
                if (err == AAC_DEC_NOT_ENOUGH_BITS)
                    continue;
                if (err != AAC_DEC_OK)
                    break;
                err = aacDecoder_DecodeFrame(decoder, (INT_PCM *) decoder_buffer, decoder_buffer_size / sizeof(INT_PCM), 0);
                if (!ptr && err != AAC_DEC_OK)
                    break;
                if (err == AAC_DEC_NOT_ENOUGH_BITS)
                    continue;
                if (err != AAC_DEC_OK) {
                    LOG_E("Decoding failed\n");
                    break;
                }
                info = aacDecoder_GetStreamInfo(decoder);
                if(info != NULL)
                {
                    LOG_D("\n");
                    LOG_D("-------------------- frameCnt:%d ", frameCnt);
                    LOG_D("-------------------- frameSize:%d ", info->frameSize);//输出解码数据大小
                    LOG_D("-------------------- sampleRate:%d ", info->sampleRate);//输出解码后采样率
                    LOG_D("-------------------- numChannels:%d ", info->numChannels);//通道数
                    LOG_D("-------------------- aacSampleRate:%d ", info->aacSampleRate);//输入aac数据采样率
                    LOG_D("\n");
                    pcm.buff = decoder_buffer;
                    pcm.config.samplerate = info->sampleRate;
                    pcm.config.channels = info->numChannels;
                    pcm.config.samplebits = 16;
                    pcm.length = info->numChannels * info->frameSize;
                    if(frameCnt == 0)
                    {
                        port_play_audio_pcm_open(&pcm);
                    }
                    port_play_audio_pcm_start(&pcm);
                    frameCnt++;
                }
            } while (read_size > 0);
        }
        offset = valid;
        if(valid > 0)
        {
            memmove(read_data, &read_data[FILE_READ_SIZE-valid], valid);
        }
    }
    port_play_audio_close();
    aacDecoder_Close(decoder);
error:
    if (read_data)
        rt_free(read_data);
    if (decoder_buffer)
        rt_free(decoder_buffer);
    if (m_fd)
        fclose(m_fd);
    rt_thread_delete(rt_thread_self());
    return;
}

int play_aac(int argc, char *argv[])
{
    if(argc < 2)
    {
        LOG_E("argv is invalid");
        return 0;
    }
    rt_thread_t tid = rt_thread_create("th_aac", thread_entry, argv[1], THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    if(tid)
    {
        rt_thread_startup(tid);
    } else {
        LOG_E("tid create failed!");
    }
    return 0;
}
MSH_CMD_EXPORT(play_aac, play audio aac.);
