/*
 * Copyright (c) 2006-2020, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-12-21     mazy         first version
 */
#include "drv_usbh.h"

#define DBG_TAG     "drv.usbh"
#define DBG_LVL     DRV_USBH_DEBUG_LVL
#include <rtdbg.h>

#ifdef RT_USING_USB_HOST
#if(!(defined BSP_USING_USB1_1) && !(defined BSP_USING_USB2_0))
#error "Please define BSP_USING_USB1_1 or BSP_USING_USB2_0"
#endif

struct rt_device usbh_dev;
volatile uint32_t g_USBIsStatusFlag = 0U;

#ifdef LIB_CHERRYUSB_HOST_MSC
struct usbh_msc *msc_dev_probe(uint32_t timeOutCnt)
{
    struct usbh_msc *msc_class = NULL;
    char devName[9] = "/dev/sda";
    uint32_t count = 0;

    while(1)
    {
        msc_class = (struct usbh_msc *)usbh_find_class_instance(devName);
        if (msc_class != NULL)
        {
            return msc_class;
        }

        devName[7] += 1;
        if(devName[7] > 'z')  //registered msc device is /dev/sda.../dev/sdz
        {
            devName[7] = 'a';
            rt_thread_mdelay(10);
            count += 1;
        }

        if((timeOutCnt > 0) && (count >= timeOutCnt))
        {
            return NULL;
        }
    }
}
#endif /* LIB_CHERRYUSB_HOST_MSC */

#ifdef LIB_CHERRYUSB_HOST_RNDIS
struct usbh_rndis *rndis_dev_probe(uint32_t timeOutCnt)
{
    struct usbh_rndis *rndis_class = NULL;
    char devName[12] = "/dev/rndis";
    uint32_t count = 0;

    while(1)
    {
        rndis_class = (struct usbh_rndis *)usbh_find_class_instance(devName);
        if (rndis_class != NULL)
        {
            return rndis_class;
        }
        rt_thread_mdelay(100);
        count++;
        if((timeOutCnt > 0) && (count >= timeOutCnt))
        {
            return NULL;
        }
    }
}
#endif /* LIB_CHERRYUSB_HOST_RNDIS */

#ifdef LIB_CHERRYUSB_HOST_CDC
struct usbh_cdc_acm *cdc_dev_probe(uint32_t timeOutCnt)
{
    struct usbh_cdc_acm *cdc_class = NULL;
    char devName[16] = "/dev/ttyACM0";
    uint32_t count = 0;

    while(1)
    {
        cdc_class = (struct usbh_cdc_acm *)usbh_find_class_instance(devName);
        if (cdc_class != NULL)
        {
            return cdc_class;
        }

        devName[11] += 1;
        if(devName[11] > '9')  //registered msc device is /dev/sda.../dev/sdz
        {
            devName[7] = '0';
            rt_thread_mdelay(10);
            count += 1;
        }

        if((timeOutCnt > 0) && (count >= timeOutCnt))
        {
            return NULL;
        }
    }
}
#endif /* LIB_CHERRYUSB_HOST_RNDIS */

#ifdef LIB_CHERRYUSB_HOST_TXW
struct usbh_txw *txw_dev_probe(uint32_t timeOutCnt)
{
    struct usbh_txw *txw_class = NULL;
    uint32_t count = 0;

    while(1)
    {
        txw_class = (struct usbh_txw *)usbh_find_class_instance("/dev/txw");
        if (txw_class != NULL)
        {
            return txw_class;
        }
        rt_thread_mdelay(100);
        count++;
        if((timeOutCnt > 0) && (count >= timeOutCnt))
        {
            return NULL;
        }
    }
}
#endif /* LIB_CHERRYUSB_HOST_RNDIS */

void usb_hc_low_level_init(void)
{
    rt_err_t ret;
#ifdef BSP_USING_VBUS_EN_CTRL
    GPIO_TypeDef *port = NULL;
    uint32_t pin = 0;
    GPIO_InitTypeDef GPIO_InitStruct;

    HAL_GPIO_StructInit(&GPIO_InitStruct);
#ifdef BSP_USING_USB1_1
    // VBUS EN pin
    ret = get_pin_by_name(BSP_USB1_1_VBUS_EN_PIN, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);
    HAL_GPIO_WritePin(port, GPIO_InitStruct.Pin, GPIO_PIN_SET);
#endif /* BSP_USING_USB1_1 */
#ifdef BSP_USING_USB2_0
    // VBUS EN pin
    ret = get_pin_by_name(BSP_USB2_0_VBUS_EN_PIN, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);
    HAL_GPIO_WritePin(port, GPIO_InitStruct.Pin, GPIO_PIN_SET);
#endif /* BSP_USING_USB2_0 */
#endif /* BSP_USING_VBUS_EN_CTRL */

#ifdef BSP_USING_USB1_1
    ECLIC_Register_IRQ(USB_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 0, NULL);
    HAL_RCC_EnableUSB1CLK();
    HAL_RCC_ResetUSB1();
#endif
#ifdef BSP_USING_USB2_0
    ECLIC_Register_IRQ(MUSBHFSC_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 0, NULL);
    HAL_RCC_EnableUSB2CLK();
    HAL_RCC_ResetUSB2();
#endif
}

static rt_err_t musb_init(rt_device_t dev)
{
    usbh_initialize();
    return RT_EOK;
}

static rt_err_t musb_open(rt_device_t dev, rt_uint16_t oflag)
{
    LOG_D("musb open");
    return RT_EOK;
}

static rt_err_t musb_close(rt_device_t dev)
{
    LOG_D("musb close");
    return RT_EOK;
}

static rt_ssize_t musb_read(rt_device_t dev, rt_off_t pos, void *buffer, rt_size_t size)
{
    uint32_t readCnt = 0;
    const uint32_t readCntMax = 10;

    struct usbh_msc *msc_class = msc_dev_probe(100);
    if (msc_class == NULL)
    {
        LOG_E("do not find /dev/sd* device");
        return -1;
    }

    int ret = 0;
    while(readCnt < readCntMax)  //由于会出现读写失败的情况，因此需要确保读取数据的正确性
    {
        ret = usbh_msc_scsi_read10(msc_class, pos, buffer, size);
        if (ret < 0)
        {
            LOG_E("scsi_read10 error, ret:%d", ret);
            readCnt++;
        }
        else
        {
            break;
        }
    }

    if(ret < 0)
    {
        return ret;
    }

    return size;
}

static rt_ssize_t musb_write(rt_device_t dev, rt_off_t pos, const void *buffer, rt_size_t size)
{
    uint32_t writeCnt = 0;
    const uint32_t writeCntMax = 10;

    struct usbh_msc *msc_class = msc_dev_probe(100);
    if (msc_class == NULL)
    {
        LOG_E("do not find /dev/sd* device");
        return -1;
    }

    int ret = 0;
    while(writeCnt < writeCntMax)  //由于会出现读写失败的情况，因此需要确保写入数据的正确性
    {
        ret = usbh_msc_scsi_write10(msc_class, pos, buffer, (size / msc_class->blocksize) + 1);
        if (ret < 0)
        {
            LOG_E("scsi_write10 error, ret:%d", ret);
            writeCnt++;
        }
        else
        {
            break;
        }
    }

    if(ret < 0)
    {
        return ret;
    }

    return size;
}

static rt_err_t musb_control(rt_device_t dev, int cmd, void *args)
{
    struct rt_device_blk_geometry *pt = (struct rt_device_blk_geometry *)args;
    if(NULL == pt)
    {
        return RT_EOK;
    }

    struct usbh_msc *msc_class = msc_dev_probe(100);
    if (msc_class == NULL)
    {
        LOG_E("do not find /dev/sda");
        return -1;
    }

    pt->block_size = msc_class->blocksize;
    pt->bytes_per_sector = msc_class->blocksize;
    pt->sector_count = msc_class->blocknum;

    return RT_EOK;
}

int musb_usbh_register(void)
{
    rt_err_t res = -RT_ERROR;

    usbh_dev.type    = RT_Device_Class_USBHost;
    usbh_dev.init    = musb_init;
    usbh_dev.open    = musb_open;
    usbh_dev.close   = musb_close;
    usbh_dev.read    = musb_read;
    usbh_dev.write   = musb_write;
    usbh_dev.control = musb_control;

    res = rt_device_register(&usbh_dev, USB_HOST_DEVICE, RT_DEVICE_FLAG_DEACTIVATE);
    if (res != RT_EOK)
    {
        LOG_E("register msc device failed res = %d", res);
        return -RT_ERROR;
    }

    return RT_EOK;
}
INIT_DEVICE_EXPORT(musb_usbh_register);

int musb_usbh_unregister(void)
{
    rt_err_t res = -RT_ERROR;

    res = rt_device_unregister(&usbh_dev);
    if (res != RT_EOK)
    {
        LOG_E("unregister msc device failed res = %d", res);
        return -RT_ERROR;
    }

    return RT_EOK;
}

#include <dfs_fs.h>
static int mount_usb(int argc, char *argv[])
{
    struct usbh_msc *msc_class = NULL;
    rt_device_t usbh = rt_device_find(USB_HOST_DEVICE);
    if (usbh != RT_NULL && usbh->type == RT_Device_Class_USBHost)
    {
        rt_device_init(usbh);
    }
    msc_class = msc_dev_probe(0);
    if (msc_class != NULL)
    {
        if (dfs_mount(USB_HOST_DEVICE, "/", "elm", 0, 0) == 0)
        {
            LOG_I("Filesystem(usb) mount success!");
            return RT_EOK;
        } else {
            LOG_E("Failed to mount filesystem(usb)!");
        }
    } else {
        LOG_E("usb dev probe fail");
    }
    return -RT_ERROR;
}
MSH_CMD_EXPORT(mount_usb, mount the usb to filesystem);
#endif /* RT_USING_USB_HOST */
