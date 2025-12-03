#include <rtthread.h>
#include <rtdevice.h>
#include "user_can.h"
#include <rtconfig_preinc.h>
/* 测试模式选择 */
#define TEST_CANx_MODE    0x12
//中断：TX 0x10  RX 0x11 TXRX 0x12

#define TEST_CAN_StdId_x             0x70             //标准帧ID
#define TEST_CAN_ExtId_x             0x1313           //拓展帧ID

#define TEST_CAN_ID_STD_EXT          RT_CAN_STDID    //RT_CAN_STDID 标准帧    RT_CAN_EXTID 拓展帧
#define TEST_CAN_RTR_x               RT_CAN_DTR      //RT_CAN_DTR   数据帧    RT_CAN_RTR   遥控帧
#define TEST_CAN_DLC_x               CAN_MSG_8BYTES  //数据段长度
#define TEST_CAN_RX_FIFOx            CAN_RX_FIFO0    //接收缓存FIFO
#define TEST_CAN_BUADRATE            CAN_250kBaud    //CAN通信波特率

#define CAN_DEV_NAME                 "can0"    /* CAN 设备名称, 通过rt-thread settings进行配置；取值范围：can0，can1 */
static rt_device_t can_dev;          /* CAN 设备句柄 */

static rt_size_t can_rx_call_cnt = 0;
static rt_size_t can_tx_call_cnt = 0;
/* 接收数据回调函数 */
static rt_err_t can_rx_call(rt_device_t dev, rt_size_t size)
{
    can_rx_call_cnt++;
    return RT_EOK;
}
/* 接收数据回调函数 */
static rt_err_t can_tx_call(rt_device_t dev, void *buffer)
{
    can_tx_call_cnt++;
    return RT_EOK;
}

void thread_rtdrv_can_entry(void* parameter)
{
    rt_err_t res;
    rt_size_t size;
    rt_thread_t thread;
    rt_uint32_t i = 0;
    rt_uint32_t flag = 0;

    struct rt_can_msg tx_msg = {0};
    struct rt_can_msg rx_msg = {0};

    rt_kprintf("Hello CAN driver test.\n");

    /* 查找 CAN 设备 */

    can_dev = rt_device_find(CAN_DEV_NAME);

    if (RT_NULL == can_dev)
    {
        rt_kprintf("find %s failed!\n", CAN_DEV_NAME);

        goto ERROR_RETURN;
    }
    rt_kprintf("device find ok.\n");

    /* 以中断接收及发送方式打开 CAN 设备 */
    res = rt_device_open(can_dev, RT_DEVICE_FLAG_INT_TX | RT_DEVICE_FLAG_INT_RX);
    RT_ASSERT(res == RT_EOK);
    rt_kprintf("device open ok.\n");

    /* 设置发送回调函数 */
    rt_device_set_tx_complete(can_dev, can_tx_call);  //需要确认组件是否需要支持？
    /* 设置接收回调函数 */
    rt_device_set_rx_indicate(can_dev, can_rx_call);

    /* 设置baudrate,can/canfd关键字是不一样的 */
    res = rt_device_control(can_dev, RT_CAN_CMD_SET_BAUD, (void *)(TEST_CAN_BUADRATE));
    /* 设置mode */
    res = rt_device_control(can_dev, RT_CAN_CMD_SET_MODE, (void *)RT_CAN_MODE_NORMAL);

#if TEST_CANx_MODE == 0x11 || TEST_CANx_MODE == 0x12    //过滤器不配置，read不能用
    /* 设置硬件过滤表 */
    struct rt_can_filter_item items[2];
    items[0].id = 0x78;
    items[0].ide = 0;
    items[0].rtr = 0;
    items[0].mode = 1;
    items[0].mask = 0xffffffff;
    items[0].hdr_bank = 0;      //选择过滤器组
    items[0].ind = RT_NULL;

    items[1].id = 0x1414;
    items[1].ide = 1;
    items[1].rtr = 0;
    items[1].mode = 1;
    items[1].mask = 0xffffffff;
    items[1].hdr_bank = 1;      //选择过滤器组
    items[1].ind = RT_NULL;

    struct rt_can_filter_config cfg = {2, 1, items};    //一共有10个过滤表

    res = rt_device_control(can_dev, RT_CAN_CMD_SET_FILTER, &cfg);
    RT_ASSERT(res == RT_EOK);
#endif
    rt_kprintf("device control ok.\n");

#if TEST_CANx_MODE == 0x10

#if TEST_CAN_ID_STD_EXT == RT_CAN_STDID
    tx_msg.id = TEST_CAN_StdId_x;           /* CAN ID, 标志格式 11 位，扩展格式 29 位 */
#elif TEST_CAN_ID_STD_EXT == RT_CAN_EXTID
    tx_msg.id = TEST_CAN_ExtId_x;           /* CAN ID, 标志格式 11 位，扩展格式 29 位 */
#endif
    tx_msg.ide  = TEST_CAN_ID_STD_EXT;          /* 扩展帧标识位 */
    tx_msg.rtr  = TEST_CAN_RTR_x;               /* 远程帧标识位 */
    tx_msg.rsv  = 0;                            /* 保留位 */
    tx_msg.len  = TEST_CAN_DLC_x;               /* 数据段长度 */
    tx_msg.priv = 0;                            /* 报文发送优先级 */
                                                   /* send box index select, 0-pri box, other-normal box, only useful if driver support pri mode */
    tx_msg.hdr_index = 0xFF;                    /* 硬件过滤表号 */
                                                /*Should be defined as:rx.FilterMatchIndex,which should be changed to rt_int32_t hdr_index : 8*/

    tx_msg.rxfifo   = TEST_CAN_RX_FIFOx;

    rt_uint8_t data[8];

    for (int i = 0; i < tx_msg.len; i++)
    {
        tx_msg.data[i] = i++;
    }

    rt_kprintf("device write ....\n");
    while(1)
    {
        /* 发送一帧 CAN/CANFD 数据 */
        size = rt_device_write(can_dev, 0, &tx_msg, sizeof(tx_msg));
        if (size == 0)
        {
            rt_kprintf("size=%d, tx ng\n",size);
            goto ERROR_RETURN;
        }
        else
        {
            rt_kprintf("size=%d, can_tx_call_cnt=%d, tx pass\n", size, can_tx_call_cnt);
        }
        rt_thread_mdelay(2000);
    }
#elif TEST_CANx_MODE == 0x11
    rt_kprintf("device read ....\n");

    while (1)
    {
        /* hdr 值为 - 1，表示直接从 uselist 链表读取数据 */
        rx_msg.hdr_index = -1;

        /* 从 CAN 读取一帧数据 */
        size = rt_device_read(can_dev, 0, &rx_msg, sizeof(rx_msg));

        if (size != 0)
        {
            flag = 0;
            rt_kprintf("size=%d, can_rx_call_cnt=%d,rx pass\n",size, can_rx_call_cnt);
            if(rx_msg.ide == RT_CAN_STDID)
            {
                rt_kprintf("StdId=%d IDE=%d RTR=%d DLC=%d\n",rx_msg.id  ,rx_msg.ide,rx_msg.rtr,rx_msg.len,);
            }
            else if(rx_msg.ide == RT_CAN_EXTID)
            {
                rt_kprintf("ExtId=%d IDE=%d RTR=%d DLC=%d\n",rx_msg.id  ,rx_msg.ide,rx_msg.rtr,rx_msg.len,);
            }
            else
            {

                rt_kprintf("size=%d,rx ng\n",size);
                goto ERROR_RETURN;
            }

            for(i = 0; i < rx_msg.len; i++)
            {
                rt_kprintf("rx_msg.Data[%d]=0x%x\n",i,rx_msg.data[i]);
            }
        }
        else
        {
            if(flag == 0)
            {
                flag = 1;
                rt_kprintf("size=%d, rx ng, wait next rx\n",size);
            }
        }
    }
#elif TEST_CANx_MODE == 0x12
    rt_kprintf("device read...write...\n");
    while (1)
    {
        /* hdr 值为 - 1，表示直接从 uselist 链表读取数据 */
        rx_msg.hdr_index = -1;

        /* 从 CAN 读取一帧数据 */
        size = rt_device_read(can_dev, 0, &rx_msg, sizeof(rx_msg));

        if (size != 0)
        {
            flag = 0;
            rt_kprintf("size=%d,rx pass\n",size);
            /* 发送一帧 CAN/CANFD 数据 */
            size = rt_device_write(can_dev, 0, &rx_msg, sizeof(rx_msg));
            if (size == 0)
            {
                rt_kprintf("size=%d, tx ng\n",size);
                goto ERROR_RETURN;
            }
            else
            {
                rt_kprintf("size=%d, can_rx_call_cnt=%d, can_tx_call_cnt=%d, tx pass\n", size, can_rx_call_cnt, can_tx_call_cnt);
            }
        }
        else
        {
            if(flag == 0)
            {
                flag = 1;
                rt_kprintf("size=%d,rx ng, wait next rx\n",size);
            }
        }
    }
#endif

ERROR_RETURN:
    rt_kprintf("can loopback test end!");
    while (1)
    {
        rt_thread_mdelay(2000);
    }
}

#define THREAD_PRIORITY    16
#define THREAD_STACK_SIZE  2046
#define THREAD_TIMESLICE   5

static rt_uint8_t thread_stack[THREAD_STACK_SIZE];
static struct rt_thread tid_rtdrv_can;

int rtdrv_can_sample(void)
{
    if(RT_EOK != rt_thread_init(&tid_rtdrv_can, "tid_rtdrv_can", thread_rtdrv_can_entry, NULL, thread_stack, THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE))
    {
        rt_kprintf("rt_thread_init tid_rtdrv_can err\n");
        return -1;
    }
    else {
        rt_thread_startup(&tid_rtdrv_can);
    }

    return 0;
}

//INIT_APP_EXPORT(rtdrv_can_sample);

