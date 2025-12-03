/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-01     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "drv_common.h"
#include "dfs_fs.h"
#include "dfs_posix.h"

#define DBG_TAG     "T.sample.aacenc"
#define DBG_LVL     DBG_INFO
#include <rtdbg.h>

#include "aacenc_lib.h"
#include "aacdecoder_lib.h"
#include "wavreader.h"
#include "sha1.h"

#include "port_audio.h"
#include "wavhdr.h"

#define THREAD_PRIORITY    16
#define THREAD_STACK_SIZE  102400
#define THREAD_TIMESLICE   5

int test_aac_enc(void)
{
    LOG_I("begin.");
    int bitrate = 16000;
    int ch;
    const char *infile, *outfile;
    FILE *in_fd = NULL;
    FILE *out_fd = NULL;
//    void *wav = NULL;
    int format, sample_rate, channels, bits_per_sample;
    int input_size;
    uint8_t* input_buf = RT_NULL;
    uint8_t* outbuf = RT_NULL;
    int16_t* convert_buf = RT_NULL;
    int aot = 2;
    int afterburner = 1;
    int eld_sbr = 0;
    int vbr = 0;
    HANDLE_AACENCODER handle = NULL;
    CHANNEL_MODE mode;
    AACENC_InfoStruct info = { 0 };
    bitrate = 16000;
    aot = 2;// MEPG-4 AAC LC
    afterburner = 1;
    eld_sbr = 0;
    vbr = 0;
    infile = "song.pcm";
    outfile = "songenc.aac";

    LOG_I("infile: %s.", infile);
    LOG_I("outfile: %s.", outfile);
//    wav = wav_read_open(infile);
//    if (!wav) {
//        LOG_E("Unable to open wav file %s\n", infile);
//        goto __exit;
//    }
    /* open file */
    in_fd = fopen(infile, "rb");
    if (in_fd == RT_NULL)
    {
        LOG_E("open file %s failed", infile);
        goto __exit;
    }
    struct wav_header header;
//    if(wavheader_read(&header, in_fd) != 0)
//    {
//        LOG_E("Bad wav file %s\n", infile);
//        goto __exit;
//    }
//    format = header.fmt_compression_code;
//    sample_rate = header.fmt_sample_rate;
//    bits_per_sample = header.fmt_bit_per_sample;
//    channels = header.fmt_channels;
    format = 1;
    sample_rate = 16000;
    bits_per_sample = 16;
    channels = 1;
//    if (!wav_get_header(wav, &format, &channels, &sample_rate, &bits_per_sample, NULL)) {
//        LOG_E("Bad wav file %s\n", infile);
//        goto __exit;
//    }
    if (format != 1) {
        LOG_E("Unsupported WAV format %d\n", format);
        goto __exit;
    }
    if (bits_per_sample != 16) {
        LOG_E("Unsupported WAV sample depth %d\n", bits_per_sample);
        goto __exit;
    }
    switch (channels) {
    case 1: mode = MODE_1;       break;
    case 2: mode = MODE_2;       break;
    case 3: mode = MODE_1_2;     break;
    case 4: mode = MODE_1_2_1;   break;
    case 5: mode = MODE_1_2_2;   break;
    case 6: mode = MODE_1_2_2_1; break;
    default:
        LOG_E("Unsupported WAV channels %d\n", channels);
        goto __exit;
    }
    if (aacEncOpen(&handle, 0, channels) != AACENC_OK) {
        LOG_E("Unable to open encoder\n");
        goto __exit;
    }
    if (aacEncoder_SetParam(handle, AACENC_AOT, aot) != AACENC_OK) {
        LOG_E("Unable to set the AOT\n");
        goto __exit;
    }
    if (aot == 39 && eld_sbr) {
        if (aacEncoder_SetParam(handle, AACENC_SBR_MODE, 1) != AACENC_OK) {
            LOG_E("Unable to set SBR mode for ELD\n");
            goto __exit;
        }
    }
    if (aacEncoder_SetParam(handle, AACENC_SAMPLERATE, sample_rate) != AACENC_OK) {
        LOG_E("Unable to set the sample rate\n");
        goto __exit;
    }
    if (aacEncoder_SetParam(handle, AACENC_CHANNELMODE, mode) != AACENC_OK) {
        LOG_E("Unable to set the channel mode\n");
        goto __exit;
    }
    if (aacEncoder_SetParam(handle, AACENC_CHANNELORDER, 1) != AACENC_OK) {
        LOG_E("Unable to set the wav channel order\n");
        goto __exit;
    }
    if (vbr) {
        if (aacEncoder_SetParam(handle, AACENC_BITRATEMODE, vbr) != AACENC_OK) {
            LOG_E("Unable to set the VBR bitrate mode\n");
            goto __exit;
        }
    } else {
        if (aacEncoder_SetParam(handle, AACENC_BITRATE, bitrate) != AACENC_OK) {
            LOG_E("Unable to set the bitrate\n");
            goto __exit;
        }
    }
    if (aacEncoder_SetParam(handle, AACENC_TRANSMUX, TT_MP4_ADTS) != AACENC_OK) {
        LOG_E("Unable to set the ADTS transmux\n");
        goto __exit;
    }
    if (aacEncoder_SetParam(handle, AACENC_AFTERBURNER, afterburner) != AACENC_OK) {
        LOG_E("Unable to set the afterburner mode\n");
        goto __exit;
    }
    if (aacEncEncode(handle, NULL, NULL, NULL, NULL) != AACENC_OK) {
        LOG_E("Unable to initialize the encoder\n");
        goto __exit;
    }
    if (aacEncInfo(handle, &info) != AACENC_OK) {
        LOG_E("Unable to get the encoder info\n");
        goto __exit;
    }

#define OUT_BUFF_SIZE       10240
    out_fd = fopen(outfile, "wb");
    if (!out_fd) {
        LOG_E("file %s open error", outfile);
        return 1;
    }

    input_size = channels*2*info.frameLength;
    input_buf = (uint8_t*) rt_malloc(input_size);
    if(input_buf == RT_NULL)
    {
        LOG_E("no memory");
        goto __exit;
    }
    convert_buf = (int16_t*) rt_malloc(input_size);
    if(convert_buf == RT_NULL)
    {
        LOG_E("no memory");
        goto __exit;
    }
    outbuf = rt_malloc(OUT_BUFF_SIZE);
    if(outbuf == RT_NULL)
    {
        LOG_E("no memory");
        goto __exit;
    }
    while (1) {
        AACENC_BufDesc in_buf = { 0 }, out_buf = { 0 };
        AACENC_InArgs in_args = { 0 };
        AACENC_OutArgs out_args = { 0 };
        int in_identifier = IN_AUDIO_DATA;
        int in_size, in_elem_size;
        int out_identifier = OUT_BITSTREAM_DATA;
        int out_size, out_elem_size;
        int read, i;
        void *in_ptr, *out_ptr;
        AACENC_ERROR err;

        read = fread(input_buf, 1, input_size, in_fd);
        if(read <= 0)
        {
            break;
        }
//        read = wav_read_data(wav, input_buf, input_size);
        for (i = 0; i < read/2; i++) {
            const uint8_t* in = &input_buf[2*i];
            convert_buf[i] = in[0] | (in[1] << 8);
        }
        in_ptr = convert_buf;
        in_size = read;
        in_elem_size = 2;

        in_args.numInSamples = read <= 0 ? -1 : read/2;
        in_buf.numBufs = 1;
        in_buf.bufs = &in_ptr;
        in_buf.bufferIdentifiers = &in_identifier;
        in_buf.bufSizes = &in_size;
        in_buf.bufElSizes = &in_elem_size;

        out_ptr = outbuf;
        out_size = OUT_BUFF_SIZE;
        out_elem_size = 1;
        out_buf.numBufs = 1;
        out_buf.bufs = &out_ptr;
        out_buf.bufferIdentifiers = &out_identifier;
        out_buf.bufSizes = &out_size;
        out_buf.bufElSizes = &out_elem_size;
        err = aacEncEncode(handle, &in_buf, &out_buf, &in_args, &out_args);
        if (err != AACENC_OK) {
            if (err == AACENC_ENCODE_EOF)
                break;
            LOG_E("Encoding failed\n");
            return 1;
        }
        if (out_args.numOutBytes == 0)
            continue;
        LOG_I("encode a frame, rd:%d enc:%d", input_size, out_args.numOutBytes);
        fwrite(outbuf, 1, out_args.numOutBytes, out_fd);
        fflush(out_fd);
    }
__exit:
    if(in_fd) {
        fclose(in_fd);
    }
    if(out_fd) {
        fclose(out_fd);
    }
//    if(wav) {
//        wav_read_close(wav);
//    }
    if(handle) {
        aacEncClose(&handle);
    }
    if(input_buf) {
        rt_free(input_buf);
    }
    if(convert_buf) {
        rt_free(convert_buf);
    }
    if(outbuf) {
        rt_free(outbuf);
    }
    LOG_I("encode complate");
    return 0;
}
static rt_thread_t tid;
extern void rt_thread_exit(void);
static void thread_entry(void* parameter)
{
    test_aac_enc();
    rt_thread_exit();
    return;
}

int aac_encoder_test(int argc, char *argv[])
{
    tid = rt_thread_create("th_aac", thread_entry, NULL, THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    if(tid)
    {
        rt_thread_startup(tid);
    } else {
        LOG_E("tid create failed!");
    }
    return 0;
}
MSH_CMD_EXPORT(aac_encoder_test, aac encoder test.);
