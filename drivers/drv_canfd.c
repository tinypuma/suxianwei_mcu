/*
 * Copyright (c) 2006-2021, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-11-24     huyt         the first version
 */
#include "drv_canfd.h"

#ifdef RT_CAN_USING_CANFD

#define DBG_TAG     "drv.canfd"
#define DBG_LVL     DRV_CANFD_DEBUG_LVL
#include <rtdbg.h>

/* gc90xx canfd config class */
struct rthw_canfd_config
{
    const char *name;
    CANFD_TypeDef *Instance;
    IRQn_Type irq_type;
    struct rthw_pin_config pin_tx;
    struct rthw_pin_config pin_rx;
};

/* gc90xx canfd driver */
struct rthw_canfd
{
    struct rt_can_device dev;
    CANFD_HandleTypeDef handle;
    struct rthw_canfd_config *config;
    rt_uint32_t rx_stb_index;
    rt_uint32_t tx_stb_index;
    struct rt_ringbuffer *rb_tx;
    void *irq_handler;
};

#if(defined BSP_USING_CANFD0 || \
    defined BSP_USING_CANFD1)
enum
{
#ifdef BSP_USING_CANFD0
    CANFD0_INDEX,
#endif
#ifdef BSP_USING_CANFD1
    CANFD1_INDEX,
#endif
};
static struct rthw_canfd_config canfd_config[] =
{
#ifdef BSP_USING_CANFD0
    CANFD0_CONFIG,
#endif
#ifdef BSP_USING_CANFD1
    CANFD1_CONFIG,
#endif
};
struct rthw_canfd canfd_obj[sizeof(canfd_config) / sizeof(struct rthw_canfd_config)] = {0};
#endif

#ifdef BSP_USING_CANFD0
/**
 * @brief This function handles CANFD0 interrupts.
 */
static void DRV_CANFD0_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_CANFD_IRQHandler(&canfd_obj[CANFD0_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif // BSP_USING_CANFD0

#ifdef BSP_USING_CANFD1
/**
 * @brief This function handles CANFD1 interrupts.
 */
static void DRV_CANFD1_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_CANFD_IRQHandler(&canfd_obj[CANFD1_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif // BSP_USING_CANFD1

/* gc90xx canfd irq handler array */
static void *canfd_irq_handler[] =
{
#ifdef BSP_USING_CANFD0
    DRV_CANFD0_IRQHandler,
#endif /* BSP_USING_CANFD0 */
#ifdef BSP_USING_CANFD1
    DRV_CANFD1_IRQHandler,
#endif /* BSP_USING_CANFD0 */
};

#if(defined BSP_USING_CANFD0 || defined BSP_USING_CANFD1)
static void DRV_HAL_CANFD_MspInit(CANFD_HandleTypeDef *hcanfd)
{
    struct rthw_canfd *canfd = NULL;
    rt_err_t ret = RT_EOK;
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_TypeDef *port = NULL;
    uint32_t pin = 0;
    RT_ASSERT(hcanfd != RT_NULL);

    canfd = rt_container_of(hcanfd, struct rthw_canfd, handle);

    HAL_GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

    // CANFD TX pin
    ret = get_pin_by_name(canfd->config->pin_tx.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
    GPIO_InitStruct.Alternate = (uint32_t)(canfd->config->pin_tx.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

    // CANFD RX pin
    ret = get_pin_by_name(canfd->config->pin_rx.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
    GPIO_InitStruct.Alternate = (uint32_t)(canfd->config->pin_rx.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

#ifdef BSP_USING_CANFD0
    if(canfd == &canfd_obj[CANFD0_INDEX])
    {
        __HAL_RCC_CANFD0_SET_PRES(hcanfd->Init.Prescaler);
        __HAL_RCC_CANFD0_FD_ENABLE();
        __HAL_RCC_CANFD0_CLK_ENABLE();
    }
#endif /* BSP_USING_CANFD0 */
#ifdef BSP_USING_CANFD1
    if(canfd == &canfd_obj[CANFD1_INDEX])
    {
        __HAL_RCC_CANFD1_SET_PRES(hcanfd->Init.Prescaler);
        __HAL_RCC_CANFD1_FD_ENABLE();
        __HAL_RCC_CANFD1_CLK_ENABLE();
    }
#endif /* BSP_USING_CANFD1 */
}
static void DRV_HAL_CANFD_RxMsgCallback(CANFD_HandleTypeDef *hcanfd)
{
    struct rthw_canfd *canfd = NULL;
    rt_uint8_t slots = 0;
    canfd = rt_container_of(hcanfd, struct rthw_canfd, handle);
    slots = ((canfd->rx_stb_index % canfd->dev.config.sndboxnumber));
    canfd->rx_stb_index++;
    LOG_D("RX%d\n", slots);
    rt_hw_can_isr(&canfd->dev, (slots << 8 | RT_CAN_EVENT_RX_IND));
}

static void DRV_HAL_CANFD_RxBuffOverrunCallback(CANFD_HandleTypeDef *hcanfd)
{
    struct rthw_canfd *canfd = NULL;
    canfd = rt_container_of(hcanfd, struct rthw_canfd, handle);
    LOG_E("RX overrun\n");
    rt_hw_can_isr(&canfd->dev, RT_CAN_EVENT_RXOF_IND);
}

static void DRV_HAL_CANFD_RxBuffFullCallback(CANFD_HandleTypeDef *hcanfd)
{
    UNUSED(hcanfd);
}

static void DRV_HAL_CANFD_RxBuffAlmostFullCallback(CANFD_HandleTypeDef *hcanfd)
{
    UNUSED(hcanfd);
}

static void DRV_HAL_CANFD_TxPriClptCallback(CANFD_HandleTypeDef *hcanfd)
{
    struct rthw_canfd *canfd = NULL;
    rt_uint8_t slots = 0;
    canfd = rt_container_of(hcanfd, struct rthw_canfd, handle);
    if(rt_ringbuffer_getchar(canfd->rb_tx, &slots) == 0)
    {
        LOG_E("ringbuffer get err");
    }
//    slots = ((canfd->tx_stb_index % canfd->dev.config.sndboxnumber));
//    canfd->tx_stb_index++;
    LOG_D("TP%d\n", slots);
    rt_hw_can_isr(&canfd->dev, (slots << 8) | RT_CAN_EVENT_TX_DONE);
}

static void DRV_HAL_CANFD_TxSecClptCallback(CANFD_HandleTypeDef *hcanfd)
{
    struct rthw_canfd *canfd = NULL;
    rt_uint8_t slots = 0;
    canfd = rt_container_of(hcanfd, struct rthw_canfd, handle);
    if(rt_ringbuffer_getchar(canfd->rb_tx, &slots) == 0)
    {
        LOG_E("ringbuffer get err");
    }
//    slots = ((canfd->tx_stb_index % canfd->dev.config.sndboxnumber));
//    canfd->tx_stb_index++;
    LOG_D("TS%d\n", slots);
    rt_hw_can_isr(&canfd->dev, (slots << 8) | RT_CAN_EVENT_TX_DONE);
}

static void DRV_HAL_CANFD_ErrorCallback(CANFD_HandleTypeDef *hcanfd)
{
    struct rthw_canfd *canfd = NULL;
    struct rt_can_device *dev = NULL;
    canfd = rt_container_of(hcanfd, struct rthw_canfd, handle);
    dev = &canfd->dev;
    SET_BIT(dev->status.errcode, 0x0100);
}

static void DRV_HAL_CANFD_AbortCallback(CANFD_HandleTypeDef *hcanfd)
{
    UNUSED(hcanfd);
}

static void DRV_HAL_CANFD_PassiveErrorCallback(CANFD_HandleTypeDef *hcanfd)
{
    struct rthw_canfd *canfd = NULL;
    struct rt_can_device *dev = NULL;
    canfd = rt_container_of(hcanfd, struct rthw_canfd, handle);
    dev = &canfd->dev;
    LOG_E("passive err");
    SET_BIT(dev->status.errcode, 0x0200);
}

static void DRV_HAL_CANFD_ArbitrationLostCallback(CANFD_HandleTypeDef *hcanfd)
{
    UNUSED(hcanfd);
}

static void DRV_HAL_CANFD_BusErrorCallback(CANFD_HandleTypeDef *hcanfd)
{
    struct rthw_canfd *canfd = NULL;
    struct rt_can_device *dev = NULL;
    canfd = rt_container_of(hcanfd, struct rthw_canfd, handle);
    dev = &canfd->dev;
    rt_uint32_t errtype = hcanfd->Instance->TECNT_RECNT_TDC_EALCAP.bits.EALCAP;
    switch ((errtype & 0xE0) << 3)
    {
    case RT_CANFD_BUS_BIT_ERR:
        dev->status.biterrcnt++;
        LOG_E("bus bit err");
        break;
    case RT_CANFD_BUS_FORMAT_ERR:
        dev->status.formaterrcnt++;
        LOG_E("bus format err");
        break;
    case RT_CAN_BUS_STUFF_ERR:
        dev->status.bitpaderrcnt++;
        LOG_E("bus stuff err");
        break;
    case RT_CANFD_BUS_ACK_ERR:
        dev->status.ackerrcnt++;
        LOG_E("bus ack err");
        break;
    case RT_CANFD_BUS_CRC_ERR:
        dev->status.crcerrcnt++;
        LOG_E("bus crc err");
        break;
    case RT_CAN_BUS_OTHER_ERR:
        dev->status.othererrcnt++;
        LOG_E("bus other err");
        break;
    default:
        LOG_E("bus err type not described");
        break;
    }
    dev->status.lasterrtype = errtype;
    dev->status.rcverrcnt = hcanfd->Instance->TECNT_RECNT_TDC_EALCAP.bits.RECNT;
    dev->status.snderrcnt = hcanfd->Instance->TECNT_RECNT_TDC_EALCAP.bits.TECNT;
    MODIFY_REG(dev->status.errcode, 0xFF, errtype);
    MODIFY_REG(dev->status.errcode, 0x0400, ((hcanfd->Instance->RCTRL_TCTRL_TCMD_CFGSTAT.value & CANFD_BUSOFF) << 10));
}
#endif//(defined BSP_USING_CANFD0 || defined BSP_USING_CANFD1)

static rt_err_t drv_configure(struct rt_can_device *can_dev,
                              struct can_configure *cfg)
{
#if(defined BSP_USING_CANFD0 || \
    defined BSP_USING_CANFD1)
    struct rthw_canfd *canfd = NULL;

    RT_ASSERT(can_dev != RT_NULL);
    RT_ASSERT(cfg != RT_NULL);

    canfd = rt_container_of(can_dev, struct rthw_canfd, dev);
    RT_ASSERT(canfd != RT_NULL);

    LOG_I("dev[%s] configure", can_dev->parent.parent.name);
    HAL_CANFD_RegisterCallback(&canfd->handle, HAL_CANFD_MSPINIT_CB_ID, DRV_HAL_CANFD_MspInit);

    if (HAL_CANFD_Init(&canfd->handle) != HAL_OK)
    {
        LOG_E("canfd init err!");
        return -RT_ERROR;
    }
    HAL_CANFD_RegisterCallback(&canfd->handle, HAL_CANFD_ABORT_CB_ID, DRV_HAL_CANFD_AbortCallback);
    HAL_CANFD_RegisterCallback(&canfd->handle, HAL_CANFD_ERROR_CB_ID, DRV_HAL_CANFD_ErrorCallback);
    HAL_CANFD_RegisterCallback(&canfd->handle, HAL_CANFD_TX_SEC_COMPLETE_CB_ID, DRV_HAL_CANFD_TxSecClptCallback);
    HAL_CANFD_RegisterCallback(&canfd->handle, HAL_CANFD_TX_PRI_COMPLETE_CB_ID, DRV_HAL_CANFD_TxPriClptCallback);
    HAL_CANFD_RegisterCallback(&canfd->handle, HAL_CANFD_RX_BUFF_ALMOST_FULL_CB_ID, DRV_HAL_CANFD_RxBuffAlmostFullCallback);
    HAL_CANFD_RegisterCallback(&canfd->handle, HAL_CANFD_RX_BUFF_FULL_CB_ID, DRV_HAL_CANFD_RxBuffFullCallback);
    HAL_CANFD_RegisterCallback(&canfd->handle, HAL_CANFD_RX_OVERRUN_CB_ID, DRV_HAL_CANFD_RxBuffOverrunCallback);
    HAL_CANFD_RegisterCallback(&canfd->handle, HAL_CANFD_RX_MSG_CB_ID, DRV_HAL_CANFD_RxMsgCallback);
    HAL_CANFD_RegisterCallback(&canfd->handle, HAL_CANFD_PASSIVE_ERROR_CB_ID, DRV_HAL_CANFD_PassiveErrorCallback);
    HAL_CANFD_RegisterCallback(&canfd->handle, HAL_CANFD_ARB_LOST_CB_ID, DRV_HAL_CANFD_ArbitrationLostCallback);
    HAL_CANFD_RegisterCallback(&canfd->handle, HAL_CANFD_BUS_ERROR_CB_ID, DRV_HAL_CANFD_BusErrorCallback);
    HAL_CANFD_AutoReTxCtrl(&canfd->handle, CANFD_TBSEL_PTB, false);
    HAL_CANFD_AutoReTxCtrl(&canfd->handle, CANFD_TBSEL_STB, false);
    ECLIC_Register_IRQ(canfd->config->irq_type, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, canfd->irq_handler);
#endif
    return RT_EOK;
}

static rt_err_t drv_control(struct rt_can_device *can_dev, int cmd, void *arg)
{
    struct rthw_canfd *canfd = NULL;
    rt_uint32_t argval;
    RT_ASSERT(can_dev != RT_NULL);

    canfd = rt_container_of(can_dev, struct rthw_canfd, dev);
    RT_ASSERT(canfd != RT_NULL);
    LOG_I("dev[%s] control, cmd = 0x%X", can_dev->parent.parent.name, cmd);

    switch (cmd)
    {
        case RT_DEVICE_CTRL_CLR_INT:
        {
            LOG_D("ctrl[RT_DEVICE_CTRL_CLR_INT]: arg=0x%08X", arg);
            argval = (rt_uint32_t) arg;
            if (argval == RT_DEVICE_FLAG_INT_RX)
            {
                HAL_CANFD_IT_Disable(&canfd->handle, CANFD_IT_RAFIE | CANFD_IT_RFIE | CANFD_IT_ROIE | CANFD_IT_RIE);
            }
            else if (argval == RT_DEVICE_FLAG_INT_TX)
            {
                HAL_CANFD_IT_Disable(&canfd->handle, CANFD_IT_TSIE | CANFD_IT_TPIE);
            }
            else if (argval == RT_DEVICE_CAN_INT_ERR)
            {
                HAL_CANFD_IT_Disable(&canfd->handle, CANFD_IT_EIE | CANFD_IT_BEIE | CANFD_IT_ALIE | CANFD_IT_EPIE);
            }
        }break;
        case RT_DEVICE_CTRL_SET_INT:
        {
            LOG_D("ctrl[RT_DEVICE_CTRL_SET_INT]: arg=0x%08X", arg);
            argval = (rt_uint32_t)arg;
            //HAL_CANFD_IT_Enable(&canfd->handle, CANFD_IT_ALL);
            if (argval == RT_DEVICE_FLAG_INT_RX)
            {
                HAL_CANFD_IT_Enable(&canfd->handle, CANFD_IT_RAFIE | CANFD_IT_RFIE | CANFD_IT_ROIE | CANFD_IT_RIE);
            }
            else if (argval == RT_DEVICE_FLAG_INT_TX)
            {
                HAL_CANFD_IT_Enable(&canfd->handle, CANFD_IT_TSIE | CANFD_IT_TPIE);
            }
            else if (argval == RT_DEVICE_CAN_INT_ERR)
            {
                HAL_CANFD_IT_Enable(&canfd->handle, CANFD_IT_EIE | CANFD_IT_BEIE | CANFD_IT_ALIE | CANFD_IT_EPIE);
            }
        }break;
        case RT_CAN_CMD_SET_FILTER:
        {
            LOG_D("ctrl[RT_CAN_CMD_SET_FILTER]: arg=0x%08X\n", arg);

            struct rt_can_filter_config *pfilter_config;
            struct rt_can_filter_item *pitem;
            rt_uint32_t count;
            CANFD_FilterTypeDef filter;

            pfilter_config = (struct rt_can_filter_config *)arg;
            if(pfilter_config == NULL || pfilter_config->items == NULL)
            {
                LOG_E("Invalid argument");
                return -RT_EINVAL;
            }
            count = pfilter_config->count;
            for (int i = 0; i < count && i < CANFD_ACRAMR_NOCARE; ++i) {
                pitem = &pfilter_config->items[i];
                rt_uint32_t mask = pitem->mask;
                if(pitem->mode == 1)
                {
                    mask = ~(pitem->mask);
                }
                filter.FilterId = pitem->id;
                filter.FilterMaskId = mask;
                filter.FilterBank = (pitem->hdr_bank == -1 ? CANFD_ACRAMR_NOCARE : pitem->hdr_bank);
                if(pitem->ide && pitem->rtr) {
                    filter.FilterMode = CANFD_Filter_STD_EXT;
                }
                else if (pitem->rtr) {
                    filter.FilterMode = CANFD_Filter_STD;
                }
                else if (pitem->ide) {
                    filter.FilterMode = CANFD_Filter_EXT;
                }
                else {
                    filter.FilterMode = CANFD_Filter_STD;
                }
                if(pfilter_config->actived) {
                    LOG_D("FilterId: %X", filter.FilterId);
                    LOG_D("FilterMaskId: %d", filter.FilterMaskId);
                    LOG_D("FilterBank: %d\n", filter.FilterBank);
                    if(HAL_CANFD_ConfigFilter(&canfd->handle, &filter) != HAL_OK) {
                        LOG_E("can filter config fail");
                        return -RT_ERROR;
                    }
                }
                else {
                    HAL_CANFD_DisableFilter(&canfd->handle, &filter);
                }
            }
            can_dev->hdr = RT_NULL;
        }break;
        case RT_CAN_CMD_SET_MODE:
        {
            rt_uint16_t mode = (rt_uint16_t)((rt_uint32_t)arg & 0xFFFF);
            rt_uint16_t iso_mode = (rt_uint16_t)(((rt_uint32_t)arg >> 16) & 0xFFFF);
            switch(mode)
            {
            case RT_CAN_MODE_NORMAL:
                LOG_D("ctrl[RT_CAN_CMD_SET_MODE]: RT_CAN_MODE_NORMAL");
                can_dev->config.mode = RT_CAN_MODE_NORMAL;
                argval = CANFD_Mode_Normal;
                break;
            case RT_CAN_MODE_LISTEN:
                LOG_D("ctrl[RT_CAN_CMD_SET_MODE]: RT_CAN_MODE_LISTEN");
                can_dev->config.mode = RT_CAN_MODE_LISTEN;
                argval = CANFD_Mode_Listen_Only;
                break;
            case RT_CAN_MODE_LOOPBACK:
                LOG_D("ctrl[RT_CAN_CMD_SET_MODE]: RT_CAN_MODE_LOOPBACK");
                can_dev->config.mode = RT_CAN_MODE_LOOPBACK;
                argval = CANFD_Mode_LoopbackInternal;
                break;
            case RT_CAN_MODE_LOOPBACKANLISTEN:
                LOG_D("ctrl[RT_CAN_CMD_SET_MODE]: RT_CAN_MODE_LOOPBACKANLISTEN");
                can_dev->config.mode = RT_CAN_MODE_LOOPBACKANLISTEN;
                argval = CANFD_Mode_Listen_Only | CANFD_Mode_LoopbackInternal;
                break;
            default: return -RT_ERROR;
            }
            HAL_CANFD_SetISOMode(&canfd->handle, iso_mode == 0 ? CANFD_DISABLE : CANFD_ENABLE);
            HAL_CANFD_SetMode(&canfd->handle, argval);
        }break;
        case RT_CAN_CMD_SET_BAUD_FD:
        {
            LOG_D("ctrl[RT_CAN_CMD_SET_BAUD_FD]: arg=0x%08X", arg);
            CANFD_Baudrate_Enum baudrate_slow;
            CANFD_Baudrate_Enum baudrate_fast;
            argval = (rt_uint32_t) arg;
            switch(argval & 0xFFFF)
            {
            case CANFD_250kBaud: baudrate_slow = CANFD_BAUDRATE_250kbps;
                break;
            case CANFD_500kBaud: baudrate_slow = CANFD_BAUDRATE_500kbps;
                break;
            case CANFD_833kBaud: baudrate_slow = CANFD_BAUDRATE_833kbps;
                break;
            case CANFD_1MBaud: baudrate_slow = CANFD_BAUDRATE_1mbps;
                break;
            default: return -RT_ERROR;
            }
            switch((argval >> 16) & 0xFFFF)
            {
                case CANFD_500kBaud: baudrate_fast = CANFD_BAUDRATE_500kbps;
                    break;
                case CANFD_833kBaud: baudrate_fast = CANFD_BAUDRATE_833kbps;
                    break;
                case CANFD_1MBaud: baudrate_fast = CANFD_BAUDRATE_1mbps;
                    break;
                case CANFD_1538kBaud: baudrate_fast = CANFD_BAUDRATE_1538kbps;
                    break;
                case CANFD_2MBaud: baudrate_fast = CANFD_BAUDRATE_2mbps;
                    break;
                case CANFD_3077kBaud: baudrate_fast = CANFD_BAUDRATE_3077kbps;
                    break;
                case CANFD_4MBaud: baudrate_fast = CANFD_BAUDRATE_4mbps;
                    break;
                case CANFD_5MBaud: baudrate_fast = CANFD_BAUDRATE_5mbps;
                    break;
                case CANFD_6667kBaud: baudrate_fast = CANFD_BAUDRATE_6667kbps;
                    break;
                case CANFD_8MBaud: baudrate_fast = CANFD_BAUDRATE_8mbps;
                    break;
                case CANFD_10MBaud: baudrate_fast = CANFD_BAUDRATE_10mbps;
                    break;
                default: return -RT_ERROR;
            }
            if (baudrate_slow != canfd->handle.Init.Baudrate_slow ||
                baudrate_fast != canfd->handle.Init.Baudrate_fast)
            {
                can_dev->config.baud_rate = argval;
                HAL_CANFD_SetBaudrateAuto(&canfd->handle, baudrate_slow, baudrate_fast);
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
            LOG_D("ctrl[RT_CAN_CMD_GET_STATUS]: arg=0x%08X", arg);
            rt_uint32_t errtype;
            errtype = canfd->handle.Instance->TECNT_RECNT_TDC_EALCAP.value;
            can_dev->status.rcverrcnt = (errtype >> 24) & 0xFF;
            can_dev->status.snderrcnt = (errtype >> 16) & 0xFF;
            can_dev->status.errcode = errtype & 0xE0;
            if (arg != &can_dev->status)
            {
                rt_memcpy(arg, &can_dev->status, sizeof(can_dev->status));
            }
            LOG_I("isren:%08X", canfd->handle.Instance->LIMIT_ERRINT_RTIF_RTIE);
            LOG_I("rcverrcnt: %d, snderrcnt: %d, errcode: %d", can_dev->status.rcverrcnt, can_dev->status.snderrcnt, can_dev->status.errcode);
        }break;
    }
    return RT_EOK;
}

static rt_ssize_t drv_sendmsg(struct rt_can_device *can_dev, const void *buf, rt_uint32_t boxno)
{
    struct rthw_canfd *canfd = NULL;
    struct rt_can_msg *pmsg = (struct rt_can_msg *) buf;
    CANFD_MsgTypeDef tx_msg;
    canfd = rt_container_of(can_dev, struct rthw_canfd, dev);
    RT_ASSERT(canfd != RT_NULL);

    tx_msg.IDE = pmsg->ide;
    if(tx_msg.IDE == CANFD_ID_STD)
    {
        tx_msg.StdId = pmsg->id;
        tx_msg.ExtId = 0;
    }
    else
    {
        tx_msg.StdId = 0;
        tx_msg.ExtId = pmsg->id;
    }
    if(pmsg->len <= 8)
    {
        tx_msg.DLC = pmsg->len;
    } else if (pmsg->len <= 12) {
        tx_msg.DLC = CANFD_DLC_12;
    } else if (pmsg->len <= 16) {
        tx_msg.DLC = CANFD_DLC_16;
    } else if (pmsg->len <= 20) {
        tx_msg.DLC = CANFD_DLC_20;
    } else if (pmsg->len <= 24) {
        tx_msg.DLC = CANFD_DLC_24;
    } else if (pmsg->len <= 32) {
        tx_msg.DLC = CANFD_DLC_32;
    } else if (pmsg->len <= 48) {
        tx_msg.DLC = CANFD_DLC_48;
    } else if (pmsg->len <= 64) {
        tx_msg.DLC = CANFD_DLC_64;
    } else {
        tx_msg.DLC = CANFD_DLC_64;
    }
    tx_msg.RTR = pmsg->rtr;
    tx_msg.BRS = pmsg->brs;
    tx_msg.FDF = pmsg->fd_frame;
    rt_memcpy(tx_msg.Data, pmsg->data, pmsg->len);
    canfd->tx_stb_index = boxno;
    if(rt_ringbuffer_putchar(canfd->rb_tx, boxno) == 0)
    {
        LOG_E("ringbuffer put err");
    }
    if(boxno != (DRV_CANFD_STB_SLOTS + DRV_CANFD_PTB_SLOTS - 1))
    {
        if(HAL_CANFD_AddTxMessage(&canfd->handle, &tx_msg) != HAL_OK)
        {
            LOG_E("add mesg err");
            return -RT_ERROR;
        }
    } else {
        if(HAL_CANFD_TxPrimaryMessage(&canfd->handle, &tx_msg, 100) != HAL_OK)
        {
            LOG_E("add pri mesg err");
            return -RT_ERROR;
        }
    }
    LOG_I("dev[%s] sendmsg, boxno=%d", can_dev->parent.parent.name, boxno);

    return RT_EOK;
}

static rt_ssize_t drv_recvmsg(struct rt_can_device *can_dev, void *buf, rt_uint32_t boxno)
{
    HAL_StatusTypeDef status;
    struct rthw_canfd *canfd = NULL;
    struct rt_can_msg *pmsg = (struct rt_can_msg *) buf;
    CANFD_MsgTypeDef rx_msg;
    canfd = rt_container_of(can_dev, struct rthw_canfd, dev);
    RT_ASSERT(canfd != RT_NULL);

    if(HAL_CANFD_GetRxMessage_IT(&canfd->handle, &rx_msg) != HAL_OK)
    {
        LOG_E("get mesg err");
        return -RT_ERROR;
    }
    pmsg->hdr_index = RT_NULL;
    pmsg->ide = rx_msg.IDE;
    if(rx_msg.IDE == CANFD_ID_STD)
    {
        pmsg->id = rx_msg.StdId;
    }
    else if(rx_msg.IDE == CANFD_ID_EXT)
    {
        pmsg->id = rx_msg.ExtId;
    }
    pmsg->fd_frame = rx_msg.FDF;
    pmsg->rtr = rx_msg.RTR;
    if(rx_msg.DLC <= CANFD_DLC_8)
    {
        pmsg->len = rx_msg.DLC;
    } else {
        switch (rx_msg.DLC) {
        case CANFD_DLC_12:
            pmsg->len = 12;
            break;
        case CANFD_DLC_16:
            pmsg->len = 16;
            break;
        case CANFD_DLC_20:
            pmsg->len = 20;
            break;
        case CANFD_DLC_24:
            pmsg->len = 24;
            break;
        case CANFD_DLC_32:
            pmsg->len = 32;
            break;
        case CANFD_DLC_48:
            pmsg->len = 48;
        case CANFD_DLC_64:
            pmsg->len = 64;
            break;
        default:
            pmsg->len = 8;
            break;
        }
    }
    rt_memcpy(pmsg->data, rx_msg.Data, pmsg->len);
    LOG_D("dev[%s] recvmsg, boxno=%d", can->parent.parent.name, boxno);
    return RT_EOK;
}

static const struct rt_can_ops can_ops =
{
    .configure = drv_configure,
    .control   = drv_control,
    .sendmsg   = drv_sendmsg,
    .recvmsg   = drv_recvmsg,
};

int rt_hw_canfd_init(void)
{
#if(defined BSP_USING_CANFD0 || \
    defined BSP_USING_CANFD1)
    rt_size_t obj_num;
    struct rthw_canfd *canfd = NULL;
    struct can_configure config = CANDEFAULTCONFIG;
    config.privmode = 0;
    config.ticks = 5000;
    config.sndboxnumber = BSP_CANFD_STB_SLOTS;//STB_SLOTS 10
#ifdef RT_CAN_USING_HDR
    config.maxhdr = 28;
#endif

    obj_num = sizeof(canfd_obj) / sizeof(struct rthw_canfd);
    rt_memset(canfd_obj, 0, sizeof(canfd_obj));
    for (int index = 0; index < obj_num; index++)
    {
        canfd = &canfd_obj[index];
        canfd->config = &canfd_config[index];
        canfd->irq_handler = canfd_irq_handler[index];
        canfd->handle.Instance = canfd->config->Instance;
        HAL_CANFD_StructInit(&canfd->handle);
        /* config param */
        canfd->handle.Init.Mode          = DRV_CANFD_MODE_DEFAULT;
        canfd->handle.Init.ISO_En        = DRV_CANFD_ISO_EN_DEFAULT;
        canfd->handle.Init.Prescaler     = DRV_CANFD_PRESCALER_DEFAULT;
        canfd->handle.Init.Baudrate_slow = DRV_CANFD_BAUDRATE_SLOW_DEFAULT;
        canfd->handle.Init.Baudrate_fast = DRV_CANFD_BAUDRATE_FAST_DEFAULT;

        canfd->dev.ops = &can_ops;
        rt_memcpy(&canfd->dev.config, &config, sizeof(struct can_configure));
        canfd->rb_tx = rt_ringbuffer_create(16);
        RT_ASSERT(canfd->rb_tx != NULL);
        /* register can device */
        rt_hw_can_register(&canfd->dev, canfd->config->name, &can_ops, canfd);
        LOG_I("device [%s] registered", canfd->config->name);
    }
#endif
    return RT_EOK;
}
INIT_DEVICE_EXPORT(rt_hw_canfd_init);

#endif/*RT_CAN_USING_CANFD*/
