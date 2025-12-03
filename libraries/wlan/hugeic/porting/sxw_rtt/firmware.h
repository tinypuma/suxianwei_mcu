/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-04-26     huyt       the first version
 */
#ifndef _FIRMWARE_H_
#define _FIRMWARE_H_
#include "hgics_config.h"
#include "rtconfig.h"



#if(defined HGICS_MODULE_TXW901)

#ifdef LIB_USING_WIFI_HUGEIC_SDIO
#include "txw901_sdio_v2.h"
#endif /* LIB_USING_WIFI_HUGEIC_SDIO */
#ifdef LIB_USING_WIFI_HUGEIC_USB
#include "txw901_usb_v2.h"
#endif /* LIB_USING_WIFI_HUGEIC_USB */

#else
static inline unsigned char* get_firmware_addr(void)
{
    return 0;
}
static inline unsigned int get_firmware_size(void)
{
    return 0;
}
#endif /* HGICS_MODULE_TXW901 */



#endif /* _FIRMWARE_H_ */
