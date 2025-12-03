/*
 * Copyright (c) 2006-2021, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-11-24     huyt         the first version
 */
#include "drv_can.h"

#ifdef RT_USING_CAN

#define DBG_TAG     "drv.can"
#define DBG_LVL     DRV_CAN_DEBUG_LVL
#include <rtdbg.h>

/* gc90xx can config class */
struct rthw_can_config
{
    const char *name;
    CAN_TypeDef *Instance;
    IRQn_Type irq_type;
    struct rthw_pin_config pin_tx;
    struct rthw_pin_config pin_rx;
};

/* gc90xx can driver */
struct rthw_can
{
    struct rt_can_device dev;
    CAN_HandleTypeDef handle;
    struct rthw_can_config *config;
    void *irq_handler;
};

#if(defined BSP_USING_CAN0 || \
    defined BSP_USING_CAN1)
enum
{
#ifdef BSP_USING_CAN0
    CAN0_INDEX,
#endif
#ifdef BSP_USING_CAN1
    CAN1_INDEX,
#endif
};
static struct rthw_can_config can_config[] =
{
#ifdef BSP_USING_CAN0
    CAN0_CONFIG,
#endif
#ifdef BSP_USING_CAN1
    CAN1_CONFIG,
#endif
};
struct rthw_can can_obj[sizeof(can_config) / sizeof(struct rthw_can_config)] = {0};
#endif

#ifdef BSP_USING_CAN0
/**
 * @brief This function handles CAN0 interrupts.
 */
static void DRV_CAN0_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_CAN_IRQHandler(&can_obj[CAN0_INDEX].handle);
    LOG_D("isr:0x%x\n", can_obj[CAN0_INDEX].handle.int_flag);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif // BSP_USING_CAN0

#ifdef BSP_USING_CAN1
/**
 * @brief This function handles CAN1 interrupts.
 */
static void DRV_CAN1_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_CAN_IRQHandler(&can_obj[CAN1_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif // BSP_USING_CAN1

/* gc90xx can irq handler array */
static void *can_irq_handler[] =
{
#ifdef BSP_USING_CAN0
    DRV_CAN0_IRQHandler,
#endif
#ifdef BSP_USING_CAN1
    DRV_CAN1_IRQHandler,
#endif
};
static void DRV_HAL_CAN_MspInit(CAN_HandleTypeDef *hcan)
{
    struct rthw_can *can = NULL;
    rt_err_t ret = RT_EOK;
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_TypeDef *port = NULL;
    uint32_t pin = 0;
    RT_ASSERT(hcan != RT_NULL);

    can = rt_container_of(hcan, struct rthw_can, handle);

    HAL_GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

    // CAN TX pin
    ret = get_pin_by_name(can->config->pin_tx.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
    GPIO_InitStruct.Alternate = (uint32_t)(can->config->pin_tx.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

    // CAN RX pin
    ret = get_pin_by_name(can->config->pin_rx.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
    GPIO_InitStruct.Alternate = (uint32_t)(can->config->pin_rx.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);
#ifdef BSP_USING_CAN0
    if(can == &can_obj[CAN0_INDEX])
    {
        HAL_RCC_ResetCAN0();
        __HAL_RCC_CAN0_CLK_ENABLE();
    }
#endif /* BSP_USING_CAN0 */
#ifdef BSP_USING_CAN1
    if(can == &can_obj[CAN1_INDEX])
    {
        HAL_RCC_ResetCAN1();
        __HAL_RCC_CAN1_CLK_ENABLE();
    }
#endif /* BSP_USING_CAN1 */
}
static void DRV_HAL_CAN_RxMsgCallback(CAN_HandleTypeDef *hcan)
{
    struct rthw_can *can = NULL;
    can = rt_container_of(hcan, struct rthw_can, handle);
    LOG_D("RC");
    rt_hw_can_isr(&can->dev, RT_CAN_EVENT_RX_IND);
}

static void DRV_HAL_CAN_TxCompleteCallback(CAN_HandleTypeDef *hcan)
{
    struct rthw_can *can = NULL;
    can = rt_container_of(hcan, struct rthw_can, handle);
    LOG_D("TC");
    rt_hw_can_isr(&can->dev, RT_CAN_EVENT_TX_DONE);
}

static void DRV_HAL_CAN_ErrorWarningLimitCallback(CAN_HandleTypeDef *hcan)
{
    struct rthw_can *can = NULL;
    can = rt_container_of(hcan, struct rthw_can, handle);
    SET_BIT(can->dev.status.errcode, 0x0100);
}

static void DRV_HAL_CAN_DataOverrunCallback(CAN_HandleTypeDef *hcan)
{
    struct rthw_can *can = NULL;
    can = rt_container_of(hcan, struct rthw_can, handle);
    rt_hw_can_isr(&can->dev, RT_CAN_EVENT_RXOF_IND);
}

static void DRV_HAL_CAN_WakeUpCallback(CAN_HandleTypeDef *hcan)
{
    UNUSED(hcan);
}

static void DRV_HAL_CAN_PassiveErrorCallback(CAN_HandleTypeDef *hcan)
{
    struct rthw_can *can = NULL;
    can = rt_container_of(hcan, struct rthw_can, handle);
    SET_BIT(can->dev.status.errcode, 0x0200);
}

static void DRV_HAL_CAN_ArbitrationLostCallback(CAN_HandleTypeDef *hcan)
{
    UNUSED(hcan);
}
static void DRV_HAL_CAN_ErrorCallback(CAN_HandleTypeDef *hcan)
{
    UNUSED(hcan);
}

static void DRV_HAL_CAN_BusErrorCallback(CAN_HandleTypeDef *hcan)
{
    struct rthw_can *can = NULL;
    can = rt_container_of(hcan, struct rthw_can, handle);
    rt_uint32_t errtype;
    errtype = hcan->Instance->ECC.reg;
    switch ((errtype & 0xC0) >> 6)
    {
    case RT_CAN_BUS_BIT_ERR:
        can->dev.status.biterrcnt++;
        break;
    case RT_CAN_BUS_FORMAT_ERR:
        can->dev.status.formaterrcnt++;
        break;
    case RT_CAN_BUS_STUFF_ERR:
        can->dev.status.bitpaderrcnt++;
        break;
    case RT_CAN_BUS_OTHER_ERR:
        can->dev.status.othererrcnt++;
        break;
    }
    can->dev.status.lasterrtype = errtype;
    can->dev.status.rcverrcnt = hcan->Instance->RXERR.reg;
    can->dev.status.snderrcnt = hcan->Instance->TXERR.reg;
    MODIFY_REG(can->dev.status.errcode, 0xFF, errtype);
    MODIFY_REG(can->dev.status.errcode, 0x0400, ((hcan->Instance->SR.reg & CAN_SR_BS_Msk) << 3));
}

static rt_err_t drv_configure(struct rt_can_device *can_dev,
                              struct can_configure *cfg)
{
    struct rthw_can *can = NULL;

    can = rt_container_of(can_dev, struct rthw_can, dev);
    RT_ASSERT(can_dev);
    RT_ASSERT(cfg != RT_NULL);

    LOG_D("config");
    HAL_CAN_RegisterCallback(&can->handle, HAL_CAN_MSPINIT_CB_ID, DRV_HAL_CAN_MspInit);
    if (HAL_CAN_Init(&can->handle) != HAL_OK)
    {
        LOG_E("can init err!");
        return -RT_ERROR;
    }
    HAL_CAN_RegisterCallback(&can->handle, HAL_CAN_RX_COMPLETE_CB_ID, DRV_HAL_CAN_RxMsgCallback);
    HAL_CAN_RegisterCallback(&can->handle, HAL_CAN_TX_COMPLETE_CB_ID, DRV_HAL_CAN_TxCompleteCallback);
    HAL_CAN_RegisterCallback(&can->handle, HAL_CAN_DATA_OVERRUN_CB_ID, DRV_HAL_CAN_DataOverrunCallback);
    HAL_CAN_RegisterCallback(&can->handle, HAL_CAN_PASSIVE_CB_ID, DRV_HAL_CAN_PassiveErrorCallback);
    HAL_CAN_RegisterCallback(&can->handle, HAL_CAN_ARB_LOST_CB_ID, DRV_HAL_CAN_ArbitrationLostCallback);
    HAL_CAN_RegisterCallback(&can->handle, HAL_CAN_BUS_ERROR_CB_ID, DRV_HAL_CAN_BusErrorCallback);
    HAL_CAN_RegisterCallback(&can->handle, HAL_CAN_ERROR_CB_ID, DRV_HAL_CAN_ErrorCallback);
    ECLIC_Register_IRQ(can->config->irq_type, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, can->irq_handler);
    return RT_EOK;
}

static rt_err_t drv_control(struct rt_can_device *can_dev, int cmd, void *arg)
{
    struct rthw_can *can = NULL;
    rt_uint32_t argval;

    can = rt_container_of(can_dev, struct rthw_can, dev);
    RT_ASSERT(can != RT_NULL);

    switch (cmd)
    {
        case RT_DEVICE_CTRL_CLR_INT:
        {
            LOG_D("ctrl[RT_DEVICE_CTRL_CLR_INT]: arg=0x%08X", arg);
            argval = (rt_uint32_t) arg;
            if (argval == RT_DEVICE_FLAG_INT_RX)
            {
            }
            else if (argval == RT_DEVICE_FLAG_INT_TX)
            {
            }
            else if (argval == RT_DEVICE_CAN_INT_ERR)
            {
            }
        }break;
        case RT_DEVICE_CTRL_SET_INT:
        {
            LOG_D("ctrl[RT_DEVICE_CTRL_SET_INT]: arg=0x%08X", arg);
            argval = (rt_uint32_t) arg;
            if (argval == RT_DEVICE_FLAG_INT_RX)
            {
                __HAL_CAN_IT_ENABLE(&can->handle, CAN_IT_RX_ENABLE);
            }
            else if (argval == RT_DEVICE_FLAG_INT_TX)
            {
                __HAL_CAN_IT_ENABLE(&can->handle, CAN_IT_TX_ENABLE);
            }
            else if (argval == RT_DEVICE_CAN_INT_ERR)
            {
                __HAL_CAN_IT_ENABLE(&can->handle, CAN_IT_ERR_ENABLE);
            }
        }break;
        case RT_CAN_CMD_SET_FILTER:
        {
            LOG_D("ctrl[RT_CAN_CMD_SET_FILTER]: arg=0x%08X\n", arg);
            struct rt_can_filter_config *pfilter_config;
            struct rt_can_filter_item *pitem;
            rt_uint32_t count;
            CAN_FilterTypeDef filter;

            pfilter_config = (struct rt_can_filter_config *)arg;
            if(pfilter_config == NULL || pfilter_config->items == NULL)
            {
                LOG_E("Invalid argument");
                return -RT_EINVAL;
            }
            count = pfilter_config->count;
            for (int i = 0; i < count && i < CAN_ACRAMR_NOCARE; ++i) {
                pitem = &pfilter_config->items[i];
                rt_uint32_t mask = pitem->mask;
                if(pitem->mode == 0)
                {
                    mask = ~mask;
                }
                filter.FilterBank = (pitem->hdr_bank == -1 ? CAN_ACRAMR_NOCARE : pitem->hdr_bank);//筛选器组
                filter.FilterMode = CAN_SingleFilter_Mode;
                if(pitem->ide == 0) {
                    filter.FilterIdHigh = CAN_GET_STD_ID_SGL_MSB(pitem->id, pitem->rtr);  //ID 高16位
                    filter.FilterIdLow = CAN_GET_STD_ID_SGL_LSB(pitem->id, pitem->rtr);   //ID 低16位
                    filter.FilterMaskIdHigh = CAN_GET_STD_MSK_SGL_MSB(mask, pitem->rtr);
                    filter.FilterMaskIdLow = CAN_GET_STD_MSK_SGL_LSB(mask, pitem->rtr);
                }
                else{
                    filter.FilterIdHigh = CAN_GET_EXT_ID_SGL_MSB(pitem->id, pitem->rtr);   //ID 高16位
                    filter.FilterIdLow = CAN_GET_EXT_ID_SGL_LSB(pitem->id, pitem->rtr);   //ID 低16位
                    filter.FilterMaskIdHigh = CAN_GET_EXT_MSK_SGL_MSB(mask, pitem->rtr);
                    filter.FilterMaskIdLow = CAN_GET_EXT_MSK_SGL_LSB(mask, pitem->rtr);
                }

                if(pfilter_config->actived) {
                    LOG_D("FilterId: %X", pitem->id);
                    LOG_D("FilterMaskId: %d", pitem->mask);
                    LOG_D("FilterBank: %d\n", filter.FilterBank);
                    if(HAL_CAN_ConfigFilter(&can->handle, &filter) != HAL_OK) {
                        LOG_E("can filter config fail");
                        return -RT_ERROR;
                    }
                }
                else {
                    LOG_E("not support");
                }
            }
        }break;
        case RT_CAN_CMD_SET_MODE:
        {
            argval = (rt_uint32_t) arg;
            switch(argval)
            {
            case RT_CAN_MODE_NORMAL:
                LOG_D("ctrl[RT_CAN_CMD_SET_MODE]: RT_CAN_MODE_NORMAL");
                argval = CAN_MODE_NORMAL;
                break;
            case RT_CAN_MODE_LISTEN:
                LOG_D("ctrl[RT_CAN_CMD_SET_MODE]: RT_CAN_MODE_LISTEN");
                argval = CAN_MODE_Listen_Only;
                break;
            case RT_CAN_MODE_LOOPBACK:
                LOG_D("ctrl[RT_CAN_CMD_SET_MODE]: RT_CAN_MODE_LOOPBACK");
                argval = CAN_MODE_LOOPBACK;
                break;
            case RT_CAN_MODE_LOOPBACKANLISTEN:
                LOG_D("ctrl[RT_CAN_CMD_SET_MODE]: RT_CAN_MODE_LOOPBACKANLISTEN");
                argval = CAN_MODE_Listen_Only | CAN_MODE_LOOPBACK;
                break;
            default: return -RT_ERROR;
            }
            can_dev->config.mode = (rt_uint32_t)arg;
            HAL_CAN_SetMode(&can->handle, argval);
        }break;
        case RT_CAN_CMD_SET_BAUD:
        {
            LOG_D("ctrl[RT_CAN_CMD_SET_BAUD]: arg=0x%08X", arg);
            CAN_Baudrate_Enum baudrate;
            argval = (rt_uint32_t) arg;
            switch(argval)
            {
            case CAN_1MBaud: baudrate = CAN_BaudRate_1000k;
                break;
            case CAN_800kBaud: baudrate = CAN_BaudRate_800k;
                break;
            case CAN_500kBaud: baudrate = CAN_BaudRate_500k;
                break;
            case CAN_250kBaud: baudrate = CAN_BaudRate_250k;
                break;
            case CAN_125kBaud: baudrate = CAN_BaudRate_125k;
                break;
            case CAN_100kBaud: baudrate = CAN_BaudRate_100k;
                break;
            case CAN_50kBaud: baudrate = CAN_BaudRate_50k;
                break;
            case CAN_20kBaud: baudrate = CAN_BaudRate_20k;
                break;
            case CAN_10kBaud: baudrate = CAN_BaudRate_10k;
                break;
            default: return -RT_ERROR;
            }
            can_dev->config.baud_rate = argval;
            if(HAL_CAN_SetBandrateAuto(&can->handle, baudrate) != HAL_OK)
            {
                return -RT_ERROR;
            }
        }break;
        case RT_CAN_CMD_SET_PRIV:
        {
            LOG_D("ctrl[RT_CAN_CMD_SET_PRIV]: not support!");
            argval = (rt_uint32_t) arg;
            if (argval != RT_CAN_MODE_PRIV ||
                argval != RT_CAN_MODE_NOPRIV)
            {
                return -RT_ERROR;
            }
        }break;
        case RT_CAN_CMD_GET_STATUS:
        {
            rt_uint32_t errtype;
            errtype = can->handle.Instance->ECC.reg;
            can_dev->status.rcverrcnt = errtype >> 24;
            can_dev->status.snderrcnt = (errtype >> 16 & 0xFF);
            can_dev->status.errcode = errtype & 0x07;
            if (arg != &can_dev->status)
            {
                rt_memcpy(arg, &can_dev->status, sizeof(can_dev->status));
            }
        }
        break;
    }
    return RT_EOK;
}

static rt_ssize_t drv_sendmsg(struct rt_can_device *can_dev, const void *buf, rt_uint32_t boxno)
{
    HAL_StatusTypeDef status;
    struct rthw_can *can = NULL;
    struct rt_can_msg *pmsg = (struct rt_can_msg *) buf;
    CAN_MsgTypeDef tx_msg;
    uint16_t index = 0;
    rt_base_t level;
    LOG_D("sendmsg: boxno=%d\n", boxno);
    can = rt_container_of(can_dev, struct rthw_can, dev);
    RT_ASSERT(can != RT_NULL);

    tx_msg.IDE = pmsg->ide;
    if(tx_msg.IDE == CAN_ID_STD)
    {
        tx_msg.StdId = pmsg->id;
    }
    else
    {
        tx_msg.ExtId = pmsg->id;
    }
    tx_msg.RTR = pmsg->rtr;
    tx_msg.DLC = pmsg->len;
    rt_memcpy(tx_msg.Data, pmsg->data, 8);
    status = HAL_CAN_TxMessage(&can->handle, &tx_msg, HAL_MAX_DELAY);//rt_tick_from_millisecond(1000)
    if(status != HAL_OK)
    {
        if(status == HAL_TIMEOUT)
        {
            return -RT_ETIMEOUT;
        }
        return -RT_ERROR;
    }
    return RT_EOK;
}

static rt_ssize_t drv_recvmsg(struct rt_can_device *can_dev, void *buf, rt_uint32_t boxno)
{
    HAL_StatusTypeDef status;
    struct rthw_can *can = NULL;
    struct rt_can_msg *pmsg = (struct rt_can_msg *) buf;
    CAN_MsgTypeDef rx_msg;
    uint16_t index = 0;
    rt_base_t level;
    LOG_D("recvmsg: boxno=%d", boxno);
    can = rt_container_of(can_dev, struct rthw_can, dev);
    RT_ASSERT(can != RT_NULL);

    if(HAL_CAN_GetRxMessage_IT(&can->handle, &rx_msg) != HAL_OK)
    {
        return -RT_ERROR;
    }
    pmsg->hdr_index = RT_NULL;
    pmsg->ide = rx_msg.IDE;
    if(rx_msg.IDE == CAN_ID_STD)
    {
        pmsg->id = rx_msg.StdId;
    }
    else
    {
        pmsg->id = rx_msg.ExtId;
    }
    pmsg->id = rx_msg.StdId;
    pmsg->rtr = rx_msg.RTR;
    pmsg->len = rx_msg.DLC;
    rt_memcpy(pmsg->data, rx_msg.Data, 8);
    return RT_EOK;
}

static const struct rt_can_ops can_ops =
{
    .configure = drv_configure,
    .control   = drv_control,
    .sendmsg   = drv_sendmsg,
    .recvmsg   = drv_recvmsg,
};

int rt_hw_can_init(void)
{
#if(defined BSP_USING_CAN0 || \
    defined BSP_USING_CAN1)
    rt_size_t obj_num;
    struct rthw_can *can = NULL;
    struct can_configure config = CANDEFAULTCONFIG;
    config.privmode = 0;
    config.ticks = 1000;
    config.sndboxnumber = 1;//must be set 1, send box only one

#ifdef RT_CAN_USING_HDR
    config.maxhdr = 28;
#endif

    obj_num = sizeof(can_obj) / sizeof(struct rthw_can);
    rt_memset(can_obj, 0, sizeof(can_obj));
    for (int index = 0; index < obj_num; index++)
    {
        can = &can_obj[index];
        can->config = &can_config[index];
        can->irq_handler = can_irq_handler[index];
        can->handle.Instance = can->config->Instance;
        HAL_CAN_StructInit(&can->handle);
        /* config param */
        can->handle.Init.Mode = DRV_CAN_MODE_DEFAULT;
        can->handle.Init.BaudRate = DRV_CAN_BAUDRATE_DEFAULT;

        can->dev.ops = &can_ops;
        rt_memcpy(&can->dev.config, &config, sizeof(struct can_configure));
        /* register can device */
        rt_hw_can_register(&can->dev, can->config->name, can->dev.ops, can);
        LOG_I("device [%s] registered", can->config->name);
    }
#endif
    return RT_EOK;
}
INIT_DEVICE_EXPORT(rt_hw_can_init);
#endif/*RT_USING_CAN*/
