#include "os_porting.h"
#include "usb.h"
#include "queue.h"
#include "drv_usbh.h"

#define KBUILD_MODNAME "hugeic_usb"

struct usb_device_id {
    rt_uint16_t idVendor;
    rt_uint16_t idProduct;
};

const struct usb_device_id hgic_usb_wdev_ids[] = {
#ifdef HGIC_WLAN_4001
    {USB_DEVICE(HGIC_VENDOR_ID, HGIC_WLAN_4001)},
#endif
#ifdef HGIC_WLAN_4002
    {USB_DEVICE(HGIC_VENDOR_ID, HGIC_WLAN_4002)},
#endif
#ifdef HGIC_WLAN_4102
    {USB_DEVICE(HGIC_VENDOR_ID, HGIC_WLAN_4102)},
#endif
#ifdef HGIC_WLAN_4103
    {USB_DEVICE(HGIC_VENDOR_ID, HGIC_WLAN_4103)},
#endif
#ifdef HGIC_WLAN_4104
    {USB_DEVICE(HGIC_VENDOR_ID, HGIC_WLAN_4104)},
#endif
#ifdef HGIC_WLAN_8400
    {USB_DEVICE(HGIC_VENDOR_ID, HGIC_WLAN_8400)},
#endif
#ifdef HGIC_WLAN_8410
    {USB_DEVICE(HGIC_VENDOR_ID, HGIC_WLAN_8410)},
#endif
#ifdef HGIC_WLAN_8000
    {USB_DEVICE(HGIC_VENDOR_ID, HGIC_WLAN_8000)},
#endif
    { /* end: all zeroes */             },
};

typedef void urb_t;
typedef void usb_device_t;
typedef void usb_interface_t;
typedef int (*reinit_callback)(void *bus);

#define HC_USB_PREALLOC_RXBUFF_MAX_NUM    128

struct hgic_usb {
    struct usbh_txw *usbh;
    struct usb_device_id *id;
    usbh_complete_callback_t in_cb;
    usbh_complete_callback_t out_cb;
    void *in_arg;
    void *out_arg;
    int in_status;
    int out_status;
    unsigned int status;
};

struct hc_os_usb {
    struct hgic_usb udev;
    void *intf;
    void *intf_data;
    volatile int init_flag;
    rt_thread_t urb_in_cb_task;
    rt_thread_t urb_out_cb_task;
    struct rt_semaphore out_sem;
    struct rt_semaphore in_sem;
};

enum hgic_usb_state {
    HGIC_USB_STATE_DISCONNECT,
    HGIC_USB_STATE_INITED,
    HGIC_USB_STATE_RUNNING,
};

#ifndef BIT
#define BIT(nr)         (1UL << (nr))
#endif

#define HGIC_USB_STATUS_STOP    BIT(0)
#define HGIC_USB_STATUS_ERR     BIT(1)

#define ENDPOINT_DIRENT_IN      1;
#define ENDPOINT_DIRENT_OUT     0;

#define HGIC_PKT_MAX_LEN (20*1024)

#ifndef hgic_dbg
#define hgic_dbg(fmt, ...) PRINTF("%s:%d::"fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#endif

#ifndef hgic_err
#define hgic_err(fmt, ...) PRINTF("%s:%d::"fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#endif

//extern void hgic_usb_disconnect(usb_device_t *dev);
//extern int hgic_wakeup_detect_timer(void *priv);
//extern void hgic_state_wakeup(void *arg);
extern int   hgic_usb_submit_rx_urbs(struct hgic_usb *usbdev);
extern void  hgic_state_remove(void *arg);
extern int   hgic_usb_stop(usb_device_t *dev);
extern void *hgic_usb_get_bus_priv(usb_device_t *dev);

static struct hc_os_usb g_hc_usb;

urb_t *sys_usb_alloc_urb(int iso_packets, int mem_flags)
{
    if (mem_flags) {// rx
        return &g_hc_usb.udev.usbh->urbin;
    } else {
        return &g_hc_usb.udev.usbh->urbout;
    }
//    struct usbh_urb *urb = NULL;
//    if(g_hc_usb.udev.usbh != NULL)
//    {
//        urb = MALLOC(sizeof(struct usbh_urb));
//        if(urb != NULL)
//        {
//            MEMSET(urb, 0, sizeof(struct usbh_urb));
//        }
//    } else {
//        hgic_dbg("dev is null");
//    }
//    return urb;
}

void sys_usb_free_urb(urb_t *urb)
{
    (void)(urb);
    return;
}

void sys_usb_kill_urb(urb_t *urb)
{
    (void)urb;
    return;
}

void sys_usb_unlink_urb(urb_t *urb)
{
    (void)urb;
    return;
}

static void hgic_print_hex(char *buf, int len)
{
    int i = 0;

    for (i = 0; i < len; i++) {
        if (i > 0 && i % 16 == 0) { PRINTF("\r\n"); }
        else if (i > 0 && i % 8 == 0) { PRINTF("  "); }
        PRINTF("%02x ", buf[i] & 0xff);
    }
    PRINTF("\r\n\r\n");
}



void usbh_in_complete_callback(void *arg, int nbytes)
{
    struct hc_os_usb *os_usb = (struct hc_os_usb *)arg;
    os_usb->udev.in_status = nbytes;
    rt_sem_release(&os_usb->in_sem);
}
void usbh_out_complete_callback(void *arg, int nbytes)
{
    struct hc_os_usb *os_usb = (struct hc_os_usb *)arg;
    os_usb->udev.out_status = nbytes;
    rt_sem_release(&os_usb->out_sem);
}
void sys_usb_fill_bulk_urb(urb_t *urb,
                           usb_device_t *dev,
                           usbh_pipe_t pipe,
                           void *transfer_buffer,
                           int buffer_length,
                           void *complete_fn,
                           void *context,
                           int flag)
{
    struct hc_os_usb *os_usb = rt_container_of(dev, struct hc_os_usb, udev);
    uint32_t timeout = 0;
    if(flag) {
        os_usb->udev.in_cb = complete_fn;
        os_usb->udev.in_arg = context;
        complete_fn = usbh_in_complete_callback;
    } else {
        os_usb->udev.out_cb = complete_fn;
        os_usb->udev.out_arg = context;
        complete_fn = usbh_out_complete_callback;
//        timeout = 3000;
    }
    usbh_bulk_urb_fill(urb, pipe, transfer_buffer, buffer_length, timeout, complete_fn, os_usb);
}

int sys_usb_submit_urb(urb_t *urb, int mem_flags)
{
    (void)mem_flags;
    return usbh_submit_urb(urb);
}

usbh_pipe_t sys_usb_sndbulkpipe(usb_device_t *dev, unsigned int endpoint)
{
    struct hc_os_usb *os_usb = rt_container_of(dev, struct hc_os_usb, udev);
    return os_usb->udev.usbh->bulkout;
}

usbh_pipe_t sys_usb_rcvbulkpipe(usb_device_t *dev, unsigned int endpoint)
{
    struct hc_os_usb *os_usb = rt_container_of(dev, struct hc_os_usb, udev);
    return os_usb->udev.usbh->bulkin;
}

usb_device_t *sys_interface_to_usbdev(usb_device_t *dev)
{
    struct hc_os_usb *os_usb = rt_container_of(dev, struct hc_os_usb, udev);
    return &os_usb->udev;
}

void *sys_usbdev_to_dev(usb_device_t *udev)
{
    return udev;
}

void sys_usb_set_intfdata(usb_device_t *dev, void *data)
{
//    hgic_dbg("set intf_data:%p!\n", data);
    struct hc_os_usb *os_usb = rt_container_of(dev, struct hc_os_usb, udev);
    os_usb->intf_data = data;
}

void *sys_usb_get_intfdata(usb_device_t *dev)
{
    struct hc_os_usb *os_usb = rt_container_of(dev, struct hc_os_usb, udev);
//    hgic_dbg("get intf_data:%p!\n", os_usb->intf_data);
    return os_usb->intf_data;
}

void *sys_usb_get_dev(usb_device_t *udev)
{
    return udev;
}

unsigned short usb_get_vendor(usb_device_id_t *id)
{
    struct usb_device_id *dev_id = (struct usb_device_id *)id;
    return dev_id->idVendor;
}

unsigned short usb_get_product(usb_device_id_t *id)
{
    struct usb_device_id *dev_id = (struct usb_device_id *)id;
    return dev_id->idProduct;
}

void hgic_usb_init_endpoint(void *udev, usb_interface_t *iface)
{
    (void)udev;
    (void)iface;
}

void *urb_get_context(urb_t *urb)
{
    struct usbh_urb *purb = (struct usbh_urb *)urb;
    if (purb == NULL) {
        hgic_err("Input param error!\n");
        return NULL;
    }
    return purb->arg;
}

//int urb_get_actual_length(urb_t *urb)
//{
//    struct usbh_urb *purb = (struct usbh_urb *)urb;
//    if (purb == NULL) {
//        hgic_err("Input param error!\n");
//        return 0;
//    }
//    return purb->actual_length;
//}

//int urb_get_status(urb_t *urb)
//{
//    struct usbh_urb *purb = (struct usbh_urb *)urb;
//    if (purb == NULL) {
//        hgic_err("Input param error!\n");
//        return -1;
//    }
//    return purb->errorcode;
//}

void urb_set_xfer_flags(urb_t *urb, unsigned int flags)
{
    struct usbh_urb *purb = (struct usbh_urb *)urb;
    purb->transfer_flags |= flags;
}

extern void hgic_usb_queue_init(usb_interface_t *intf);
static int hgic_usb_reinit(void *bus)
{
    struct hgic_usb *usbdev = &g_hc_usb.udev;
    int ret = 0;

    hgic_dbg("Wakeup,reinit...\n");
    hgic_usb_queue_init(usbdev);
    usbdev->usbh   =  txw_dev_probe(0);
    usbdev->status &= ~HGIC_USB_STATUS_STOP;
    usbdev->status &= ~HGIC_USB_STATUS_ERR;
    ret = hgic_usb_submit_rx_urbs(usbdev);
    hgic_dbg("<---Leave\n");
    return ret;
}

static int os_hgic_usb_probe(struct hgic_usb *dev, const struct usb_device_id *id)
{
    struct hc_os_usb *os_usb = rt_container_of(dev, struct hc_os_usb, udev);

    os_usb->udev.usbh = txw_dev_probe(0);
    if (os_usb->udev.usbh != NULL)
    {
        os_usb->udev.status |= (1 << HGIC_USB_STATE_RUNNING);
        return 0;
    }
    return -1;
}

static void os_hgic_usb_disconnect(struct hgic_usb *dev)
{
    struct hc_os_usb *os_usb = rt_container_of(dev, struct hc_os_usb, udev);
    int ret = 0;
    if (!os_usb) {
        return;
    }
    hgic_dbg("Disconnect hgusb:%p,intf_data:%p,%p\n", os_usb, os_usb->intf, dev);
    hgic_usb_stop(dev);
    dev->status &= ~(1 << HGIC_USB_STATE_RUNNING);
    dev->status |= (1 << HGIC_USB_STATE_DISCONNECT);
    hgic_state_remove(hgic_usb_get_bus_priv(dev));
    hgic_dbg("Leave\n");
}

//__attribute__((aligned(64))) static char _dma_rxbuff[2048];
unsigned char *hgic_usb_alloc_dma_rxbuff(unsigned int len, unsigned int flags)
{
    (void)flags;
    return MALLOC_ALIGN(len, 64);
}

void hgic_usb_free_dma_rxbuff(unsigned char *ptr)
{
    FREE_ALIGN(ptr);
}
#define THREAD_PRIORITY         25
#define THREAD_STACK_SIZE       2048
#define THREAD_TIMESLICE        5

static void usb_urb_in_cb_task(void *arg)
{
    struct hc_os_usb *hc_usb = arg;
    RT_ASSERT(hc_usb != NULL);
    while(1)
    {
        rt_sem_take(&hc_usb->in_sem, RT_WAITING_FOREVER);
        if(hc_usb->udev.in_cb)
        {
            hgic_dbg("urb in nbytes:%d\n", hc_usb->udev.in_status);
            hc_usb->udev.in_cb(hc_usb->udev.in_arg, hc_usb->udev.in_status);
        }
    }
}
static void usb_urb_out_cb_task(void *arg)
{
    struct hc_os_usb *hc_usb = arg;
    RT_ASSERT(hc_usb != NULL);
    while(1)
    {
        rt_sem_take(&hc_usb->out_sem, RT_WAITING_FOREVER);
        if(hc_usb->udev.out_cb)
        {
            hgic_dbg("urb out nbytes:%d\n", hc_usb->udev.out_status);
            hc_usb->udev.out_cb(hc_usb->udev.out_arg, hc_usb->udev.out_status);
        }
    }
}
extern int hgic_usb_probe(usb_interface_t *intf, const struct usb_device_id *id,reinit_callback cb);
int sys_usb_init(void)
{
    int ret = 0;
    struct hc_os_usb *hc_usb = &g_hc_usb;
    hgic_dbg("Enter\n");
    MEMSET(hc_usb, 0, sizeof(struct hc_os_usb));

    struct usbh_txw *usbh = NULL;
    rt_device_t dev = rt_device_find(USB_HOST_DEVICE);
    if (dev != RT_NULL && dev->type == RT_Device_Class_USBHost)
    {
        rt_device_init(dev);
    }
    usbh = txw_dev_probe(0);
    if (usbh != NULL)
    {
        hc_usb->udev.id = (struct usb_device_id *)&hgic_usb_wdev_ids[HGICS_DEVICE_ID_SEL];
        if(hc_usb->udev.id->idVendor != usbh->hport->device_desc.idVendor ||
           hc_usb->udev.id->idProduct != usbh->hport->device_desc.idProduct)
        {
            hgic_err("Device vendor and product  is not matched.\n");
            ret = -1;
        } else {
            hc_usb->udev.usbh = usbh;
            if(hc_usb->init_flag == 0)
            {
                rt_sem_init(&hc_usb->out_sem, "senout", 0, RT_IPC_FLAG_PRIO);
                rt_sem_init(&hc_usb->in_sem, "senin", 0, RT_IPC_FLAG_PRIO);
                hc_usb->urb_in_cb_task = rt_thread_create("urb_in",
                                                    usb_urb_in_cb_task, hc_usb,
                                                    THREAD_STACK_SIZE,
                                                    THREAD_PRIORITY, THREAD_TIMESLICE);
                ASSERT(hc_usb->urb_in_cb_task != RT_NULL);
                rt_thread_startup(hc_usb->urb_in_cb_task);

                hc_usb->urb_out_cb_task = rt_thread_create("urb_out",
                                                    usb_urb_out_cb_task, hc_usb,
                                                    THREAD_STACK_SIZE,
                                                    THREAD_PRIORITY, THREAD_TIMESLICE);
                ASSERT(hc_usb->urb_out_cb_task != RT_NULL);
                rt_thread_startup(hc_usb->urb_out_cb_task);
                hc_usb->init_flag = 1;
            }
//            {
//                int *transfer_buffer = MALLOC(20);
//                if(transfer_buffer)
//                {
//                    transfer_buffer[0] = 0xA55AA55A;
//                    transfer_buffer[1] = 0x11223344;
//                    transfer_buffer[2] = 0x11223344;
//                    transfer_buffer[3] = 0x11223344;
//                    transfer_buffer[4] = 0xA55AA55A;
//                }
//                void *urb = sys_usb_alloc_urb(0, 0);
//                sys_usb_fill_bulk_urb(urb, &hc_usb->udev, sys_usb_sndbulkpipe(&hc_usb->udev, 0), transfer_buffer, 20, 0, 0);
//                sys_usb_submit_urb(urb, 0);
//                sys_usb_free_urb(urb);
//                if(transfer_buffer)
//                {
//                    FREE(transfer_buffer);
//                }
//            }
            hgic_usb_probe((usb_interface_t *)&hc_usb->udev, (const struct usb_device_id *)hc_usb->udev.id, hgic_usb_reinit);
        }
    }

    hgic_dbg("Leave\n");
    return ret;
}

void sys_usb_exit(void)
{
    hgic_dbg("Enter\n");
    hgic_dbg("Leave\n");
}
