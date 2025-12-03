/*
 * Copyright (c) 2006-2021, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-24     huyt        the first version
 */
#include "drv_i2c.h"

#ifdef RT_USING_I2C

#define DBG_TAG                 "drv.i2c"
#define DBG_LVL                 DRV_I2C_DEBUG_LVL
#include <rtdbg.h>

/* gc90xx i2c config class */
struct rthw_i2c_config
{
    const char *name;
    I2C_TypeDef *Instance;
    IRQn_Type irq_type;
#ifdef BSP_I2C_USING_DMA
    struct dma_config *dma_tx;      // TX DMA配置信息
    struct dma_config *dma_rx;      // RX DMA配置信息
#endif
    struct rthw_pin_config pin_scl;
    struct rthw_pin_config pin_sda;
};

/* gc90xx i2c driver */
struct rthw_i2c
{
    struct rt_i2c_bus_device device;
    I2C_HandleTypeDef handle;
    struct rthw_i2c_config *config;
    void *irq_handler;
    rt_uint16_t dma_flag;
    rt_uint8_t init_flag;
    rt_uint8_t id;
#ifdef BSP_I2C_USING_DMA
    struct
    {
        DMA_HandleTypeDef handle;   // HAL 库外设 DMA 句柄对象
    } dma_tx;
    struct
    {
        DMA_HandleTypeDef handle;   // HAL 库外设 DMA 句柄对象
    } dma_rx;
#endif
};

#if(defined BSP_USING_I2C0 || \
    defined BSP_USING_I2C1 || \
    defined BSP_USING_I2C2 || \
    defined BSP_USING_I2C3)
enum
{
#ifdef BSP_USING_I2C0
    I2C0_INDEX,
#endif
#ifdef BSP_USING_I2C1
    I2C1_INDEX,
#endif
#ifdef BSP_USING_I2C2
    I2C2_INDEX,
#endif
#ifdef BSP_USING_I2C3
    I2C3_INDEX,
#endif
};
static struct rthw_i2c_config i2c_config[] =
{
#ifdef BSP_USING_I2C0
    I2C0_CONFIG,
#endif
#ifdef BSP_USING_I2C1
    I2C1_CONFIG,
#endif
#ifdef BSP_USING_I2C2
    I2C2_CONFIG,
#endif
#ifdef BSP_USING_I2C3
    I2C3_CONFIG,
#endif
};
struct rthw_i2c i2c_obj[sizeof(i2c_config) / sizeof(struct rthw_i2c_config)] = {0};

#ifdef BSP_USING_I2C0
static void DRV_I2C0_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();
    HAL_I2C_IRQHandler(&i2c_obj[I2C0_INDEX].handle);
    /* leave interrupt */
    rt_interrupt_leave();
}
#endif /* BSP_USING_I2C0 */

#ifdef BSP_USING_I2C1
static void DRV_I2C1_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();
    HAL_I2C_IRQHandler(&i2c_obj[I2C1_INDEX].handle);
    /* leave interrupt */
    rt_interrupt_leave();
}
#endif /* BSP_USING_I2C1 */

#ifdef BSP_USING_I2C2
static void DRV_I2C2_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();
    HAL_I2C_IRQHandler(&i2c_obj[I2C2_INDEX].handle);
    /* leave interrupt */
    rt_interrupt_leave();
}
#endif /* BSP_USING_I2C2 */

#ifdef BSP_USING_I2C3
static void DRV_I2C3_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();
    HAL_I2C_IRQHandler(&i2c_obj[I2C3_INDEX].handle);
    /* leave interrupt */
    rt_interrupt_leave();
}
#endif /* BSP_USING_I2C3 */

/* gc90xx i2c irq handler array */
static void *i2c_irq_handler[] =
{
#ifdef BSP_USING_I2C0
    DRV_I2C0_IRQHandler,
#endif
#ifdef BSP_USING_I2C1
    DRV_I2C1_IRQHandler,
#endif
#ifdef BSP_USING_I2C2
    DRV_I2C2_IRQHandler,
#endif
#ifdef BSP_USING_I2C3
    DRV_I2C3_IRQHandler,
#endif
};
#endif /* BSP_USING_I2C0 || BSP_USING_I2C1 || BSP_USING_I2C2 || BSP_USING_I2C3 */

static void DRV_HAL_I2C_MspInit(I2C_HandleTypeDef *hi2c)
{
    struct rthw_i2c *i2c = NULL;
    rt_err_t ret = RT_EOK;
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_TypeDef *port = NULL;
    uint32_t pin = 0;
    RT_ASSERT(hi2c != RT_NULL);

    i2c = rt_container_of(hi2c, struct rthw_i2c, handle);

    HAL_GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

    // I2C SCL pin
    ret = get_pin_by_name(i2c->config->pin_scl.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
    GPIO_InitStruct.Alternate = (uint32_t)(i2c->config->pin_scl.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

    // I2C SDA pin
    ret = get_pin_by_name(i2c->config->pin_sda.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
    GPIO_InitStruct.Alternate = (uint32_t)(i2c->config->pin_sda.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

#ifdef BSP_USING_I2C0
    if(i2c == &i2c_obj[I2C0_INDEX])
    {
        __HAL_RCC_I2C0_CLK_ENABLE();
    }
#endif /* BSP_USING_I2C0 */
#ifdef BSP_USING_I2C1
    if(i2c == &i2c_obj[I2C1_INDEX])
    {
        __HAL_RCC_I2C1_CLK_ENABLE();
    }
#endif /* BSP_USING_I2C1 */
#ifdef BSP_USING_I2C2
    if(i2c == &i2c_obj[I2C2_INDEX])
    {
        __HAL_RCC_I2C2_CLK_ENABLE();
    }
#endif /* BSP_USING_I2C2 */
#ifdef BSP_USING_I2C3
    if(i2c == &i2c_obj[I2C3_INDEX])
    {
        __HAL_RCC_I2C3_CLK_ENABLE();
    }
#endif /* BSP_USING_I2C3 */
}
static rt_ssize_t drv_i2c_master_xfer(struct rt_i2c_bus_device *bus,
                              struct rt_i2c_msg         msgs[],
                              rt_uint32_t               num)
{
    struct rt_i2c_msg *msg;
    struct rt_i2c_bit_ops *ops = (struct rt_i2c_bit_ops *)bus->priv;
    rt_size_t ret = 0;
    HAL_StatusTypeDef state = HAL_OK;
    rt_uint16_t ignore_nack;
    struct rthw_i2c *i2c = rt_container_of(bus, struct rthw_i2c, device);
    I2C_HandleTypeDef *hi2c = &i2c->handle;

    LOG_D("dev[%s] send start condition (master)", i2c->config->name);
    for (int i = 0; i < num; i++)
    {
        msg = &msgs[i];
        ignore_nack = msg->flags & RT_I2C_IGNORE_NACK;
        if (!(msg->flags & RT_I2C_NO_START))
        {
//            ret = (rt_int32_t)HAL_I2C_IsDeviceReady(hi2c, msg->addr, 1, 1000);
//            if ((ret != RT_EOK) && !ignore_nack)
//            {
//                LOG_D("receive NACK from device addr 0x%02x msg %d",
//                        msgs[i].addr, i);
//                goto out;
//            }
        }
        if (msg->flags & RT_I2C_RD)
        {
            state = HAL_I2C_Master_Receive(hi2c, msg->addr, msg->buf, msg->len, rt_tick_from_millisecond(i2c->device.timeout));
            if(state == HAL_OK)
            {
                LOG_D("master read %d byte%s", msg->len, msg->len == 1 ? "" : "s");
            }
            else
            {
                goto out;
            }
        }
        else
        {
            state = HAL_I2C_Master_Transmit(hi2c, msg->addr, msg->buf, msg->len, rt_tick_from_millisecond(i2c->device.timeout));
            if(state == HAL_OK)
            {
                LOG_D("master write %d byte%s", msg->len, msg->len == 1 ? "" : "s");
            }
            else
            {
                goto out;
            }
        }
        ret++;
    }
out:
    LOG_D("send stop condition");
    return ret;
}

static rt_ssize_t drv_i2c_slave_xfer(struct rt_i2c_bus_device *bus,
                              struct rt_i2c_msg         msgs[],
                              rt_uint32_t               num)
{
    struct rt_i2c_msg *msg;
    struct rt_i2c_bit_ops *ops = (struct rt_i2c_bit_ops *)bus->priv;
    rt_size_t ret = 0;
    HAL_StatusTypeDef state = HAL_OK;
    struct rthw_i2c *i2c = rt_container_of(bus, struct rthw_i2c, device);
    I2C_HandleTypeDef *hi2c = &i2c->handle;


    LOG_D("dev[%s] send start condition (slaver)", i2c->config->name);
    for (int i = 0; i < num; i++)
    {
        msg = &msgs[i];
        if (msg->flags & RT_I2C_RD)
        {
            state = HAL_I2C_Slave_Receive(hi2c, msg->buf, msg->len, rt_tick_from_millisecond(i2c->device.timeout));
            if(state == HAL_OK)
            {
                LOG_D("slave read %d byte%s", msg->len, msg->len == 1 ? "" : "s");
            }
            else
            {
                goto out;
            }
        }
        else
        {
            state = HAL_I2C_Slave_Transmit(hi2c, msg->buf, msg->len, rt_tick_from_millisecond(i2c->device.timeout));
            if(state == HAL_OK)
            {
                LOG_D("slave write %d byte%s", msg->len, msg->len == 1 ? "" : "s");
            }
            else
            {
                goto out;
            }
        }
        ret++;
    }
out:
    LOG_D("send stop condition");
    return ret;
}

static rt_err_t drv_i2c_bus_control(struct rt_i2c_bus_device *bus, int cmd, void *args)
{
    rt_err_t ret = RT_EOK;
    struct rthw_i2c *i2c = NULL;
    i2c = rt_container_of(bus, struct rthw_i2c, device);

    switch (cmd) {
    case RT_I2C_DEV_CTRL_INIT:
        LOG_D("dev[%s] ctrl[RT_I2C_DEV_CTRL_INIT]", i2c->config->name);
        HAL_I2C_RegisterCallback(&i2c->handle, HAL_I2C_MSPINIT_CB_ID, DRV_HAL_I2C_MspInit);
        HAL_I2C_Init(&i2c->handle);
        ECLIC_Register_IRQ(i2c->config->irq_type, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, i2c->irq_handler);
        break;
    case RT_I2C_DEV_CTRL_10BIT:
        LOG_D("dev[%s] ctrl[RT_I2C_DEV_CTRL_10BIT]", i2c->config->name);
        i2c->handle.Init.AddressMode = I2C_AddrMode_10BIT;
        HAL_I2C_AddrMode_Select(&i2c->handle, I2C_AddrMode_10BIT);
        break;
    case RT_I2C_DEV_CTRL_ADDR:
        RT_ASSERT(args != RT_NULL);
        i2c->handle.Init.OwnAddress1 = (*(rt_uint32_t *)args) & 0x3FF;
        LOG_D("dev[%s] ctrl[RT_I2C_DEV_CTRL_ADDR] addr:0x%03X", i2c->config->name, i2c->handle.Init.OwnAddress1);
        HAL_I2C_SetAddress(&i2c->handle, i2c->handle.Init.OwnAddress1);
        break;
    case RT_I2C_DEV_CTRL_TIMEOUT:
        RT_ASSERT(args != RT_NULL);
        i2c->device.timeout = *(rt_uint32_t *)args;
        LOG_D("dev[%s] ctrl[RT_I2C_DEV_CTRL_TIMEOUT] timeout:%d ms", i2c->config->name, rt_tick_from_millisecond(i2c->device.timeout));
        break;
//    case RT_I2C_DEV_CTRL_RW:
//        break;
    case RT_I2C_DEV_CTRL_CLK:{
        RT_ASSERT(args != RT_NULL);
        if(IS_I2C_SPEED(*(rt_uint32_t *)args))
        {
            i2c->handle.Init.Speed = *(rt_uint32_t *)args;
            LOG_D("dev[%s] ctrl[RT_I2C_DEV_CTRL_CLK] speed:%d", i2c->config->name, i2c->handle.Init.Speed);
        }
        else {
            LOG_E("Invalid argument");
            ret = -RT_EINVAL;
        }
    }break;
//    case RT_I2C_DEV_CTRL_UNLOCK:
//        break;
//    case RT_I2C_DEV_CTRL_GET_STATE:
//        break;
//    case RT_I2C_DEV_CTRL_GET_MODE:
//        break;
    case RT_I2C_DEV_CTRL_GET_ERROR:
        RT_ASSERT(args != RT_NULL);
        *(rt_uint32_t *)args = i2c->handle.ErrorCode;
        break;
    default:
        LOG_E("not support cmd:0x%x", cmd);
        ret = -RT_EINVAL;
        break;
    }
    return ret;
}

static const struct rt_i2c_bus_device_ops ops =
{
    .master_xfer     = drv_i2c_master_xfer,
    .slave_xfer      = drv_i2c_slave_xfer,
    .i2c_bus_control = drv_i2c_bus_control
};

int rt_hw_i2c_init(void)
{
#if(defined BSP_USING_I2C0 || \
    defined BSP_USING_I2C1 || \
    defined BSP_USING_I2C2 || \
    defined BSP_USING_I2C3)
    rt_size_t obj_num;
    struct rthw_i2c *i2c = NULL;

    obj_num = sizeof(i2c_obj) / sizeof(struct rthw_i2c);
    rt_memset(i2c_obj, 0, sizeof(i2c_obj));
    for (int index = 0; index < obj_num; index++)
    {
        i2c = &i2c_obj[index];
        i2c->config = &i2c_config[index];
        i2c->irq_handler = i2c_irq_handler[index];
        i2c->handle.Instance = i2c->config->Instance;
        i2c->device.ops = &ops;
        i2c->device.timeout = DRV_I2C_TIMEOUT_MS;
        HAL_I2C_StructInit(&i2c->handle);
        rt_i2c_bus_device_register(&i2c->device, i2c->config->name);
    }
#endif
    return RT_EOK;
}
INIT_DEVICE_EXPORT(rt_hw_i2c_init);

#endif
