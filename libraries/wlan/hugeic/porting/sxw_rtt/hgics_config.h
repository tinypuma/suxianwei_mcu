/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-04-23     huyt       the first version
 */
#ifndef _HGICS_CONFIG_H_
#define _HGICS_CONFIG_H_

#if(defined HGICS_SDIO_DEVICE_ID_4002)
#define HGICS_DEVICE_ID_SEL    HGIC_DEVICE_PRODUCT_4002
#elif(defined HGICS_SDIO_DEVICE_ID_4104)
#define HGICS_DEVICE_ID_SEL    HGIC_DEVICE_PRODUCT_4104
#elif(defined HGICS_SDIO_DEVICE_ID_8400)
#define HGICS_DEVICE_ID_SEL    HGIC_DEVICE_PRODUCT_8400
#elif(defined HGICS_SDIO_DEVICE_ID_8410)
#define HGICS_DEVICE_ID_SEL    HGIC_DEVICE_PRODUCT_8410
#elif(defined HGICS_SDIO_DEVICE_ID_8000)
#define HGICS_DEVICE_ID_SEL    HGIC_DEVICE_PRODUCT_8000
#endif

#define HGICS_IF_NAME               "w0"
#define HGICS_P2P_NAME              "w0"//"p2p-dev-w0"
#define HGICS_SDIO_CLOCK_HZ         50000000
#define HGICS_TIMEOUT_MS_MIN        5

#endif /* _HGICS_CONFIG_H_ */
