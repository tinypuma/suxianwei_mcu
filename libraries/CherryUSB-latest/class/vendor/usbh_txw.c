#include "usbh_core.h"
#include "usbh_txw.h"

#define DEV_FORMAT "/dev/txw"

static int usbh_txw_connect(struct usbh_hubport *hport, uint8_t intf)
{
    struct usb_endpoint_descriptor *ep_desc;
    int ret;

    struct usbh_txw *txw_class = usb_malloc(sizeof(struct usbh_txw));
    if (txw_class == NULL) {
        USB_LOG_ERR("Fail to alloc txw_class\r\n");
        return -ENOMEM;
    }

    memset(txw_class, 0, sizeof(struct usbh_txw));

    txw_class->hport = hport;
    txw_class->intf = intf;

    hport->config.intf[intf].priv = txw_class;
    strncpy(hport->config.intf[intf].devname, DEV_FORMAT, CONFIG_USBHOST_DEV_NAMELEN);

    for (uint8_t i = 0; i < hport->config.intf[intf].altsetting[0].intf_desc.bNumEndpoints; i++) {
        ep_desc = &hport->config.intf[intf].altsetting[0].ep[i].ep_desc;
        if (ep_desc->bEndpointAddress & 0x80) {
            usbh_hport_activate_epx(&txw_class->bulkin, hport, ep_desc);
        } else {
            usbh_hport_activate_epx(&txw_class->bulkout, hport, ep_desc);
        }
    }
    return ret;
}


static int usbh_txw_disconnect(struct usbh_hubport *hport, uint8_t intf)
{
    int ret = 0;

    struct usbh_txw *txw_class = (struct usbh_txw *)hport->config.intf[intf].priv;

    if (txw_class) {
        if (txw_class->bulkin) {
            usbh_pipe_free(txw_class->bulkin);
        }

        if (txw_class->bulkout) {
            usbh_pipe_free(txw_class->bulkout);
        }

        usb_free(txw_class);

        USB_LOG_INFO("Unregister txw Class:%s\r\n", hport->config.intf[intf].devname);
        memset(hport->config.intf[intf].devname, 0, CONFIG_USBHOST_DEV_NAMELEN);

        hport->config.intf[intf].priv = NULL;
    }
    return ret;
}


static const struct usbh_class_driver txw_class_driver = {
    .driver_name = "txw",
    .connect = usbh_txw_connect,
    .disconnect = usbh_txw_disconnect
};

CLASS_INFO_DEFINE const struct usbh_class_info txw_class_info = {
    .match_flags = USB_CLASS_MATCH_VENDOR |
                   USB_CLASS_MATCH_PRODUCT |
                   USB_CLASS_MATCH_INTF_CLASS |
                   USB_CLASS_MATCH_INTF_SUBCLASS |
                   USB_CLASS_MATCH_INTF_PROTOCOL,
    .class = 0xFF,
    .subclass = 0xFF,
    .protocol = 0xFF,
    .vid = 0xA012, // idVendor
    .pid = 0x8000, // idProduct
    .class_driver = &txw_class_driver
};
