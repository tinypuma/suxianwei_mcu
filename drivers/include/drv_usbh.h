/*
 * Copyright (c) 2006-2018, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-12-30     mazy         first version
 */
#ifndef __DRV_USBH_H_
#define __DRV_USBH_H_

#ifdef __cplusplus
 extern "C" {
#endif

#include "drv_common.h"
#ifdef RT_USING_USB_HOST
#include "usbh_core.h"

#ifdef LIB_CHERRYUSB_HOST_MSC
#include "usbh_msc.h"
struct usbh_msc *msc_dev_probe(uint32_t timeOutCnt);
#endif

#ifdef LIB_CHERRYUSB_HOST_RNDIS
#include "usbh_rndis.h"
struct usbh_rndis *rndis_dev_probe(uint32_t timeOutCnt);
#endif

#ifdef LIB_CHERRYUSB_HOST_CDC
#include "usbh_cdc_acm.h"
struct usbh_cdc_acm *cdc_dev_probe(uint32_t timeOutCnt);
#endif

#ifdef LIB_CHERRYUSB_HOST_TXW
#include "usbh_txw.h"
struct usbh_txw *txw_dev_probe(uint32_t timeOutCnt);
#endif

#define USB_HOST_DEVICE "usbh"

#endif /* RT_USING_USB_HOST */

#ifdef __cplusplus
 }
#endif

#endif /* __DRV_USBH_H_ */
