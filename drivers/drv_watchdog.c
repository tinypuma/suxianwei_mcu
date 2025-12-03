/*
 * Copyright (c) 2006-2021, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-12-6      hth          first version
 */
#include "drv_watchdog.h"

#ifdef RT_USING_WDT

#define DBG_TAG                 "drv.watchdog"
#define DBG_LVL                 DRV_WATCHDOG_DEBUG_LVL
#include <rtdbg.h>

#if(!defined(BSP_USING_IWDG))
    #error "Please define BSP_USING_IWDG"
#endif

/* gc90xx iwdg config class */
struct rthw_iwdg_config
{
    const char *name;
    IWDG_TypeDef *Instance;
    IRQn_Type irq_type;
};

/* gc90xx iwdg driver */
struct rthw_iwdg
{
    struct rt_watchdog_device dev;
    IWDG_HandleTypeDef handle;
    struct rthw_iwdg_config *config;
    void (*callback)(rt_device_t dev);
};

#ifdef BSP_USING_IWDG
enum
{
    IWDG_INDEX,
};

static struct rthw_iwdg_config iwdg_config[] =
{
    IWDG_CONFIG,
};
struct rthw_iwdg iwdg_obj[sizeof(iwdg_config) / sizeof(struct rthw_iwdg_config)] = {0};
#endif /* BSP_USING_IWDG */

static void DRV_WDG_CPU0_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_IWDG_Refresh(&iwdg_obj[IWDG_INDEX].handle);
    if(iwdg_obj[IWDG_INDEX].callback)
    {
        iwdg_obj[IWDG_INDEX].callback(&iwdg_obj[IWDG_INDEX].dev.parent);
    }

    /* leave interrupt */
    rt_interrupt_leave();
}
rt_err_t drv_iwdg_init(rt_watchdog_t *wdt)
{
    struct rthw_iwdg *iwdg = NULL;
    RT_ASSERT(wdt);

    iwdg = rt_container_of(wdt, struct rthw_iwdg, dev);
    HAL_WDT_StructInit(&iwdg->handle);
    ECLIC_Register_IRQ(iwdg->config->irq_type, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 0, DRV_WDG_CPU0_IRQHandler);
}

static rt_err_t iwdt_set_timeout(IWDG_HandleTypeDef *hiwdt, uint32_t ms)
{
    if(hiwdt == NULL || ms == 0)
    {
        return -RT_EINVAL;
    }
    uint64_t timeout = ms;
    timeout = timeout*1000*DRV_IWDT_LEI;
    if(timeout < 128000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_64K_CLOCKS;
    }
    else if(timeout >= 128000 && timeout < 256000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_128K_CLOCKS;
    }
    else if(timeout >= 256000 && timeout < 512000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_256K_CLOCKS;
    }
    else if(timeout >= 512000 && timeout < 1000000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_512K_CLOCKS;
    }
    else if(timeout >= 1000000 && timeout < 2000000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_1M_CLOCKS;
    }
    else if(timeout >= 2000000 && timeout < 4000000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_2M_CLOCKS;
    }
    else if(timeout >= 4000000 && timeout < 8000000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_4M_CLOCKS;
    }
    else if(timeout >= 8000000 && timeout < 16000000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_8M_CLOCKS;
    }
    else if(timeout >= 16000000 && timeout < 32000000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_16M_CLOCKS;
    }
    else if(timeout >= 32000000 && timeout < 64000000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_32M_CLOCKS;
    }
    else if(timeout >= 64000000 && timeout < 128000000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_64M_CLOCKS;
    }
    else if(timeout >= 128000000 && timeout < 256000000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_128M_CLOCKS;
    }
    else if(timeout >= 256000000 && timeout < 512000000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_256M_CLOCKS;
    }
    else if(timeout >= 512000000 && timeout < 1000000000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_512M_CLOCKS;
    }
    else if(timeout >= 1000000000 && timeout < 2000000000)
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_1G_CLOCKS;
    }
    else
    {
        hiwdt->Init.Counter = IWDT_TIMEOUT_2G_CLOCKS;
    }
    hiwdt->Init.ResetPulseLen = IWDT_PCLK_CYCLES_32;
    return RT_EOK;
}

static rt_err_t iwdt_get_timeout(IWDG_HandleTypeDef *hiwdt, uint32_t *ms)
{
    if(hiwdt == NULL || ms == 0)
    {
        return -RT_EINVAL;
    }
    uint32_t div = 1000*DRV_IWDT_LEI;
    uint32_t count = 0;
    switch (hiwdt->Init.Counter) {
    case IWDT_TIMEOUT_64K_CLOCKS:
        count = 64000;
        break;
    case IWDT_TIMEOUT_128K_CLOCKS:
        count = 128000;
        break;
    case IWDT_TIMEOUT_256K_CLOCKS:
        count = 256000;
        break;
    case IWDT_TIMEOUT_512K_CLOCKS:
        count = 512000;
        break;
    case IWDT_TIMEOUT_1M_CLOCKS:
        count = 1000000;
        break;
    case IWDT_TIMEOUT_2M_CLOCKS:
        count = 2000000;
        break;
    case IWDT_TIMEOUT_4M_CLOCKS:
        count = 4000000;
        break;
    case IWDT_TIMEOUT_8M_CLOCKS:
        count = 8000000;
        break;
    case IWDT_TIMEOUT_16M_CLOCKS:
        count = 16000000;
        break;
    case IWDT_TIMEOUT_32M_CLOCKS:
        count = 32000000;
        break;
    case IWDT_TIMEOUT_64M_CLOCKS:
        count = 64000000;
        break;
    case IWDT_TIMEOUT_128M_CLOCKS:
        count = 128000000;
        break;
    case IWDT_TIMEOUT_256M_CLOCKS:
        count = 256000000;
        break;
    case IWDT_TIMEOUT_512M_CLOCKS:
        count = 512000000;
        break;
    case IWDT_TIMEOUT_1G_CLOCKS:
        count = 1000000000;
        break;
    case IWDT_TIMEOUT_2G_CLOCKS:
        count = 2000000000;
        break;
    default:
        return -RT_EINVAL;
    }
    *ms = count/div;
    return RT_EOK;
}
rt_err_t drv_iwdg_control(rt_watchdog_t *wdt, int cmd, void *arg)
{
    rt_err_t ret = RT_EOK;
    struct rthw_iwdg *iwdg = NULL;
    RT_ASSERT(wdt);

    iwdg = rt_container_of(wdt, struct rthw_iwdg, dev);
    switch (cmd)
    {
        /* feed the watchdog */
        case RT_DEVICE_CTRL_WDT_KEEPALIVE:
        {
            if(HAL_IWDG_Refresh(&iwdg->handle) != HAL_OK)
            {
                LOG_E("watch dog keepalive fail.");
            }
            break;
        }
        /* set watchdog timeout */
        case RT_DEVICE_CTRL_WDT_SET_TIMEOUT:
        {
            RT_ASSERT(arg != RT_NULL);
            rt_uint32_t timeout = *(rt_uint32_t *)arg;
            if(timeout == 0)
            {
                LOG_E("Invalid argument");
                return -RT_EINVAL;
            }
            ret = iwdt_set_timeout(&iwdg->handle, timeout*1000);
            if(ret != RT_EOK)
            {
                LOG_E("set timeout err");
            }
            break;
        }
        case RT_DEVICE_CTRL_WDT_GET_TIMEOUT:
        {
            RT_ASSERT(arg != RT_NULL);
            ret = iwdt_get_timeout(&iwdg->handle, arg);
            if(ret != RT_EOK)
            {
                LOG_E("get timeout err");
            }
            *(rt_uint32_t *)arg /= 1000;
            break;
        }
        case RT_DEVICE_CTRL_WDT_GET_TIMELEFT:
        {
            RT_ASSERT(arg != RT_NULL);
            uint32_t timeout = 0;
            rt_uint32_t cur = 0;
            ret = iwdt_get_timeout(&iwdg->handle, &timeout);
            if(ret != RT_EOK)
            {
                LOG_E("get timeout err");
            }
            cur = HAL_WDT_GetCurrentCounterValue(&iwdg->handle);
            *(rt_uint32_t *)arg = (timeout - cur)/DRV_IWDT_LEI;
            break;
        }
        case RT_DEVICE_CTRL_WDT_START:
        {
            HAL_RCC_ResetWDG();
            if (HAL_IWDG_Init(&iwdg->handle) != HAL_OK)
            {
                LOG_E("wdt start failed.");
                return -RT_ERROR;
            }
            break;
        }
        case RT_DEVICE_CTRL_WDT_SET_ATUO:
        {
            LOG_D("set auto refresh");
            RT_ASSERT(arg != RT_NULL);
            if(*(rt_uint32_t *)arg == 0)
            {
                iwdg->handle.Init.ResponseMode = IWDT_RESET_MODE;
            } else {
                iwdg->handle.Init.ResponseMode = IWDT_INTERRUPT_MODE;
            }
            break;
        }
        case RT_DEVICE_CTRL_WDT_SET_CB:
        {
            LOG_D("set auto refresh callback");
            iwdg->callback = arg;
            break;
        }
        default:
        {
            LOG_W("This command is not supported.");
            ret = -RT_ERROR;
            break;
        }
    }
    return ret;
}
struct rt_watchdog_ops ops =
{
    .init = drv_iwdg_init,
    .control = drv_iwdg_control
};
int rt_hw_iwdt_init(void)
{
#if defined(BSP_USING_IWDT)
    rt_memset(iwdg_obj, 0, sizeof(iwdg_obj));
    struct rthw_iwdg *iwdg = &iwdg_obj[IWDG_INDEX];

    iwdg->config = &iwdg_config[IWDG_INDEX];
    iwdg->handle.Instance = iwdg->config->Instance;
    iwdg->dev.ops = &ops;
    rt_hw_watchdog_register(&iwdg->dev, iwdg->config->name, RT_DEVICE_FLAG_DEACTIVATE, RT_NULL);
#endif /* BSP_USING_IWDT */
    return RT_EOK;
}
INIT_BOARD_EXPORT(rt_hw_iwdt_init);

#endif /* RT_USING_WDT */
