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
#include <dfs_posix.h>

#define DBG_TAG     "T.sample.wav"
#define DBG_LVL     DBG_LOG
#include <rtdbg.h>

#include "wavplayer.h"

int play_wav(int argc, char *argv[])
{
    if(argc < 2)
    {
        LOG_E("argv is invalid");
        return 0;
    }
    wavplayer_play(argv[1]);
}
MSH_CMD_EXPORT(play_wav, play audio wav.);
