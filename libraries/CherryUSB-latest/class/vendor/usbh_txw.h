#ifndef _USBH_TXW_H
#define _USBH_TXW_H

#include "usb_txw.h"

struct usbh_txw {
    struct usbh_hubport *hport;

    uint8_t intf; /* interface number */
    struct usbh_urb urbin;
    struct usbh_urb urbout;
    usbh_pipe_t bulkin;  /* Bulk IN endpoint */
    usbh_pipe_t bulkout; /* Bulk OUT endpoint */
};

#endif
