#include <rthw.h>
#include <rtdef.h>
#include <rtthread.h>
#include <lwipopts.h>

#include "lwip/netif.h"
#include "lwip/netifapi.h"
#include "netif/ethernetif.h"
#include "os_porting.h"

#ifndef hgic_dbg
#define hgic_dbg(fmt, ...) rt_kprintf("%s:%d::"fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#endif

#ifndef hgic_err
#define hgic_err(fmt, ...) rt_kprintf("%s:%d::"fmt, __FUNCTION__, __LINE__, ##__VA_ARGS__)
#endif

#ifndef MAC2STR
#define MAC2STR(a) (a)[0]&0xff, (a)[1]&0xff, (a)[2]&0xff, (a)[3]&0xff, (a)[4]&0xff, (a)[5]&0xff
#define MACSTR "%02x:%02x:%02x:%02x:%02x:%02x"
#define COMPACT_MACSTR "%02x%02x%02x%02x%02x%02x"
#endif

#define WIFIDEV_STATE_STOP      0
#define WIFIDEV_STATE_RUNNING   1

#define HGIC_WIFI_RXQ_SIZE 32

struct hgic_wifi {
    struct eth_device eth;
    unsigned int state;
    struct rt_mailbox  rxq;
    int rxq_pool[HGIC_WIFI_RXQ_SIZE];
    void *ndev;
};
static struct hgic_wifi *g_hgic_wifi = NULL;

struct hgic_netdev_scatter_data {
    void *addr;
    unsigned int size;
};

extern int net_device_open(void *dev);
extern int net_device_close(void *dev);
extern int net_device_get_addr(void *dev, char *addr);
extern int net_device_set_addr(void *dev, char *addr);
extern int net_device_xmit(void *dev, char *data, int len);
extern int net_device_xmit_scatter(void *dev, void *scat_info, int count, int total_len);
///////////////////////////////////////////////////////////////////////////////////////////////////
static rt_err_t hgic_wifi_send(struct netif *netif, struct pbuf *pbuf);

static rt_err_t wifi_netdev_open(rt_device_t dev, rt_uint16_t oflag)
{
    struct hgic_wifi *wifi = RT_NULL;
    struct eth_device *eth = RT_NULL;

    eth = rt_container_of(dev, struct eth_device, parent);
    wifi = rt_container_of(eth, struct hgic_wifi, eth);
    if (wifi == NULL) {
        hgic_err("Error,not inited!\n");
        return -1;
    }
    return net_device_open(wifi->ndev);
}
static rt_err_t wifi_netdev_close(rt_device_t dev)
{
    struct hgic_wifi *wifi = RT_NULL;
    struct eth_device *eth = RT_NULL;

    eth = rt_container_of(dev, struct eth_device, parent);
    wifi = rt_container_of(eth, struct hgic_wifi, eth);
    if (wifi == NULL) {
        hgic_err("Error,not inited!\n");
        return -1;
    }
    return net_device_close(wifi->ndev);
}
static rt_ssize_t wifi_netdev_read(rt_device_t dev, rt_off_t pos, void *buffer, rt_size_t size)
{
    int len = 0;
    struct pbuf *p = RT_NULL;
    struct hgic_wifi *wifi = RT_NULL;
    struct eth_device *eth = RT_NULL;

    eth = rt_container_of(dev, struct eth_device, parent);
    wifi = rt_container_of(eth, struct hgic_wifi, eth);
    if (wifi == NULL) {
        hgic_err("Error,not inited!\n");
        return 0;
    }

    if (rt_mb_recv(&wifi->rxq, (rt_base_t *)&p, 0) == RT_EOK) {
        len =  p->tot_len > size ? size : p->tot_len;
        if (len != pbuf_copy_partial(p, buffer, len, pos)) {
            rt_set_errno(-RT_EIO);
            return 0;
        }
        pbuf_free(p);
        return len;
    }
    rt_set_errno(-RT_ETIMEOUT);
    return 0;
}
static rt_ssize_t wifi_netdev_write(rt_device_t dev, rt_off_t pos, const void *buffer, rt_size_t size)
{
    int ret = 0;
    struct hgic_wifi *wifi = RT_NULL;
    struct eth_device *eth = RT_NULL;

    eth = rt_container_of(dev, struct eth_device, parent);
    wifi = rt_container_of(eth, struct hgic_wifi, eth);
    if (wifi == NULL) {
        hgic_err("Error,not inited!\n");
        return 0;
    }
    ret = net_device_xmit(wifi->ndev, (char *)buffer, size);
    if(ret) {
        rt_set_errno(-RT_ENOMEM);
    }
    return ret;
}
static rt_err_t wifi_netdev_ioctl(rt_device_t dev, int cmd, void *args)
{
    int ret = 0;
    struct hgic_wifi *wifi = RT_NULL;
    struct eth_device *eth = RT_NULL;

    eth = rt_container_of(dev, struct eth_device, parent);
    wifi = rt_container_of(eth, struct hgic_wifi, eth);
    if (wifi == NULL) {
        hgic_err("Error,not inited!\n");
        return -1;
    }
    switch (cmd) {
        case NIOCTL_GADDR:
            net_device_get_addr(wifi->ndev, args);
            break;
        default:
            break;
    }
    return ret;
}

static struct pbuf *wifi_netdev_rx(rt_device_t dev)
{
    struct pbuf *p = RT_NULL;
    struct hgic_wifi *wifi = RT_NULL;
    struct eth_device *eth = RT_NULL;

    eth = rt_container_of(dev, struct eth_device, parent);
    wifi = rt_container_of(eth, struct hgic_wifi, eth);
    if (wifi == NULL) {
        hgic_err("Error,not inited!\n");
        return RT_NULL;
    }
    if (rt_mb_recv(&wifi->rxq, (rt_ubase_t *)&p, 0) != RT_EOK) {
        return RT_NULL;
    }
    return p;
}
static rt_err_t wifi_netdev_tx(rt_device_t dev, struct pbuf* p)
{
    struct hgic_wifi *wifi = RT_NULL;
    struct eth_device *eth = RT_NULL;

    eth = rt_container_of(dev, struct eth_device, parent);
    wifi = rt_container_of(eth, struct hgic_wifi, eth);
    if (wifi == NULL) {
        hgic_err("Error,not inited!\n");
        return -1;
    }
    if (wifi->state != WIFIDEV_STATE_RUNNING) {
        hgic_err("Wifi not running!\n");
        return -EFAULT;
    }
    return hgic_wifi_send(eth->netif, p);
}

int sys_get_ndev_addr(char *mac)
{
    struct hgic_wifi *wifi = NULL;
    wifi = g_hgic_wifi;
    if (wifi == NULL) {
        hgic_err("Error,not inited!\n");
        return -1;
    }

    if (mac == NULL) {
        hgic_err("Input param error!\n");
        return -1;
    }
    net_device_get_addr(wifi->ndev, mac);
    return 0;
}
extern int __wifi_get_netif_ready(void);
void wifi_send_pbuf(struct pbuf *pbuf)
{
    struct hgic_wifi *wifi = NULL;
    struct hgic_netdev_scatter_data scatter_info[6];
    struct pbuf *p = NULL;
    unsigned int frag_num = 0;
    unsigned int copy_len = 0;
    int ret = 0;

    wifi = g_hgic_wifi;
    if (pbuf == NULL || pbuf->payload == NULL) {
        hgic_err("input param error!\n");
        return;
    }
    if (wifi == NULL) {
        hgic_err("Wifi not inited!\n");
        return;
    }
    if (wifi->state != WIFIDEV_STATE_RUNNING || __wifi_get_netif_ready() == 0) {
        hgic_err("Wifi not running!\n");
        return;
    }

//    rt_memset(&scatter_info, 0, sizeof(scatter_info));
    frag_num = 0;
    for (p = pbuf; p != NULL; p = p->next) {
        scatter_info[frag_num].addr = (void *)p->payload;
        scatter_info[frag_num].size = p->len;
        frag_num ++;
        copy_len += p->len;
        if (frag_num > (sizeof(scatter_info)/sizeof(scatter_info[0]))) {
            hgic_err("Too much fragment!\n");
            break;
        }
    }
    if (copy_len != pbuf->tot_len) {
        hgic_err("Copy error,please check!\n");
    }

    ret = net_device_xmit_scatter(wifi->ndev, (void *)&scatter_info, frag_num, pbuf->tot_len);
    if (ret < 0) {
        hgic_err("%s:Send to wifi failed,ret:%d\n", __FUNCTION__, ret);
    }
}
void wifi_send_buff(void *buff, int len)
{
    struct hgic_wifi *wifi = NULL;
//    struct hgic_netdev_scatter_data scatter_info;
//    struct hgic_netdev_scatter_data scatter_info[6];
//    struct pbuf *p = NULL;
//    unsigned int frag_num = 0;
    int ret = 0;

    wifi = g_hgic_wifi;
    if (buff == NULL) {
        hgic_err("input param error!\n");
        return;
    }
    if (wifi == NULL) {
        hgic_err("Wifi not inited!\n");
        return;
    }
    if (wifi->state != WIFIDEV_STATE_RUNNING || __wifi_get_netif_ready() == 0) {
        hgic_err("Wifi not running!\n");
        return;
    }

//    rt_memset(&scatter_info, 0, sizeof(scatter_info));
//    scatter_info[frag_num].addr = buff;
//    scatter_info[frag_num].size = len;
//    frag_num++;

    ret = net_device_xmit(wifi->ndev, buff, len);
//    ret = net_device_xmit_scatter(wifi->ndev, (void *)&scatter_info, frag_num, len);
    if (ret < 0) {
        hgic_err("%s:Send to wifi failed,ret:%d\n", __FUNCTION__, ret);
    }
}
void sys_netif_recv(void *priv, char *data, int len, void *buff_priv)
{
    struct hgic_wifi *wifi = NULL;
    struct pbuf *p = NULL;

    wifi = g_hgic_wifi;
    if (wifi == NULL || data == NULL || len == 0) {
        hgic_err("Input param error!\n");
        return;
    }
    if (wifi->state != WIFIDEV_STATE_RUNNING) {
        hgic_err("Wifi not running!\n");
        return;
    }
    p = pbuf_alloc(PBUF_LINK, len, PBUF_RAM);
    if (p) {
        pbuf_take(p, (rt_uint8_t *)data, len);
        if (rt_mb_send(&wifi->rxq, (rt_base_t)p) == RT_EOK) {
            eth_device_ready((struct eth_device *)wifi);
        } else {
            pbuf_free(p);
        }
    }
}

void *sys_netif_register(void *dev, char *name)
{
    int ret = 0;
    struct hgic_wifi *wifi = NULL;
    rt_device_t device = NULL;
    struct eth_device *eth = NULL;

    hgic_dbg("First time to init netif:%s\n", name);

    device = rt_device_find(name);
    if(device)
    {
        eth = rt_container_of(device, struct eth_device, parent);
        wifi = rt_container_of(eth, struct hgic_wifi, eth);
        return wifi;
    }

    wifi = rt_malloc(sizeof(struct hgic_wifi));
    if (!wifi) {
        hgic_err("Malloc failed!\n");
        return NULL;
    }
    rt_kprintf("malloc wifi addr:0x%08X\n", wifi);
    rt_memset(wifi, 0, sizeof(struct hgic_wifi));

    ret = rt_mb_init(&wifi->rxq, "wifi_rxq", &wifi->rxq_pool, HGIC_WIFI_RXQ_SIZE, RT_IPC_FLAG_FIFO);
    ASSERT(!ret);

    if(name[0] == 'w' && name[1] >= '0' && name[1] < '4')
    {
        g_hgic_wifi = wifi;
    }
    wifi->ndev = dev;
    eth = &wifi->eth;
#ifdef RT_USING_DEVICE_OPS
    eth->parent.ops     = &wifi_ops;
#else
    eth->parent.init    = NULL;
    eth->parent.open    = wifi_netdev_open;
    eth->parent.close   = wifi_netdev_close;
    eth->parent.read    = wifi_netdev_read;
    eth->parent.write   = wifi_netdev_write;
    eth->parent.control = wifi_netdev_ioctl;
#endif
    eth->eth_rx = wifi_netdev_rx;
    eth->eth_tx = wifi_netdev_tx;

    wifi->state = WIFIDEV_STATE_RUNNING;
    ret = eth_device_init(eth, name);
    RT_ASSERT(!ret);
    eth_device_linkchange(eth, RT_TRUE);
    netif_set_default(eth->netif);
    netif_set_up(eth->netif);
    netif_set_link_up(eth->netif);
    return wifi;
}

int sys_netif_unregister(void *priv)
{
    struct hgic_wifi *wifi = (struct hgic_wifi *)priv;
    if (wifi) {
        hgic_dbg("Unregister netdev:%s, free wifi addr:0x%08X\n", wifi->eth.parent.parent.name, wifi);
        wifi->state = WIFIDEV_STATE_STOP;
        rt_mb_detach(&wifi->rxq);
        eth_device_deinit(&wifi->eth);
        rt_free(wifi);
    }
    return 0;
}

static rt_err_t hgic_wifi_send(struct netif *netif, struct pbuf *pbuf)
{
    struct hgic_wifi *wifi = NULL;
    struct hgic_netdev_scatter_data scatter_info[10];
    struct pbuf *p = NULL;
    unsigned int frag_num = 0;
    unsigned int copy_len = 0;
    int ret = 0;

    if (netif == NULL || pbuf == NULL || pbuf->payload == NULL) {
        hgic_err("input param error!\n");
        return -1;
    }
    wifi = g_hgic_wifi;
    if (wifi == NULL) {
        hgic_err("Wifi not inited!\n");
        return -2;
    }
    if (wifi->state != WIFIDEV_STATE_RUNNING) {
        hgic_err("Wifi not running!\n");
        return -3;
    }

//    rt_memset(&scatter_info, 0, sizeof(scatter_info));
    for (p = pbuf, frag_num = 0; p != NULL; p = p->next) {
        scatter_info[frag_num].addr = (void *)p->payload;
        scatter_info[frag_num].size = p->len;
        frag_num ++;
        copy_len += p->len;
        if (frag_num > (sizeof(scatter_info) / sizeof(scatter_info[0]))) {
            hgic_err("Too much fragment!\n");
            break;
        }
    }
    if (copy_len != pbuf->tot_len) {
        hgic_err("Copy error,please check!\n");
        return -4;
    }

    ret = net_device_xmit_scatter(wifi->ndev, (void *)&scatter_info, frag_num, pbuf->tot_len);
    if (ret < 0) {
        hgic_err("%s:Send to wifi failed,ret:%d\n", __FUNCTION__, ret);
    }
    return 0;
}

#ifdef RT_USING_DEVICE_OPS
const static struct rt_device_ops wifi_ops = {
    NULL,
    wifi_netdev_open,
    wifi_netdev_close,
    wifi_netdev_read,
    wifi_netdev_write,
    wifi_netdev_ioctl
};
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////



