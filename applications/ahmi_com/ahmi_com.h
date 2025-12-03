/*
 * Copyright (c) 2018-2024, Trorsionway Development Team
 *
 * SPDX-License-Identifier: MIT
 *
 * Change Logs:
 * Date           Author            Notes
 * 2024-01-05     ChengBingBing     the first version
 */
#ifndef __AHMI_COM_H__
#define __AHMI_COM_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "rtthread.h"
#include "gc90xx.h"

typedef struct
{
    uint8_t         u8VerisonValid;             // 0: disable, 1: enable
    uint8_t         u8VerifyType;               // 0: disable, 1: crc, 2: checksum
} AHCOM_tstConfig;

void AHCOM_vInit( void );


#ifdef __cplusplus
}
#endif

#endif  /* __AHMI_COM_H__ */
