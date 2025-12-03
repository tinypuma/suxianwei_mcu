/*
 * Copyright (c) 2006-2021, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-11-24     huyt         the first version
 */
#include "drv_adc.h"

#ifdef RT_USING_ADC

#define DBG_TAG     "drv.adc"
#define DBG_LVL     DRV_ADC_DEBUG_LVL
#include <rtdbg.h>

/* gc90xx adc config class */
struct rthw_adc_config
{
    const char *name;
    ADC_TypeDef *Instance;
    IRQn_Type irq_type;
};

/* gc90xx adc driver */
struct rthw_adc
{
    struct rt_adc_device dev;
    ADC_HandleTypeDef handle;
    struct rthw_adc_config *config;
    void *irq_handler;
#if(defined DRV_ADC_USING_IT && DRV_ADC_USING_IT == 1U)
    struct rt_event evt;
    uint16_t value;
#endif
    rt_uint16_t init_flag;
    rt_uint16_t id;
};

#if defined(BSP_USING_ADC0) || defined(BSP_USING_ADC1)
enum
{
#ifdef BSP_USING_ADC0
    ADC0_INDEX,
#endif
#ifdef BSP_USING_ADC1
    ADC1_INDEX,
#endif
};

static struct rthw_adc_config adc_config[] =
{
#ifdef BSP_USING_ADC0
    ADC0_CONFIG,
#endif

#ifdef BSP_USING_ADC1
    ADC1_CONFIG,
#endif

};
static struct rthw_adc adc_obj[sizeof(adc_config) / sizeof(struct rthw_adc_config)];
#endif /* defined(BSP_USING_ADC0) || defined(BSP_USING_ADC1) */

#ifdef BSP_USING_ADC0
/**
 * @brief This function handles ADC0 interrupts.
 */
static void DRV_ADC0_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_ADC_IRQHandler(&adc_obj[ADC0_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif // BSP_USING_ADC0

#ifdef BSP_USING_ADC1
/**
 * @brief This function handles ADC1 interrupts.
 */
static void DRV_ADC1_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_ADC_IRQHandler(&adc_obj[ADC1_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif // BSP_USING_ADC1

/* gc90xx adc irq handler array */
static void *adc_irq_handler[] =
{
#ifdef BSP_USING_ADC0
    DRV_ADC0_IRQHandler,
#endif /* BSP_USING_ADC0 */
#ifdef BSP_USING_ADC1
    DRV_ADC1_IRQHandler,
#endif /* BSP_USING_ADC1 */
};

static void DRV_HAL_ADC_MspInitCallback(ADC_HandleTypeDef* hadc)
{
    struct rthw_adc *adc = NULL;
    RT_ASSERT(hadc != RT_NULL);

    adc = rt_container_of(hadc, struct rthw_adc, handle);
    RT_ASSERT(adc != RT_NULL);
    if(adc->id == 0)
    {
        HAL_RCC_SetADC0PreDiv(APBtoADC_PRE_DIV2);
    } else {
        HAL_RCC_SetADC1PreDiv(APBtoADC_PRE_DIV2);
    }
}
static void DRV_HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
#if(defined DRV_ADC_USING_IT && DRV_ADC_USING_IT == 1U)
    struct rthw_adc *adc = NULL;
    RT_ASSERT(hadc != RT_NULL);

    adc = rt_container_of(hadc, struct rthw_adc, handle);
    RT_ASSERT(adc != RT_NULL);
    if(HAL_ADC_GetValue(hadc, (uint16_t *)&adc->value, 1) == 1)
    {
        rt_event_send(&adc->evt, 0x1);
    }
#else
    UNUSED(hadc);
#endif
}
static rt_err_t drv_enabled(struct rt_adc_device *device, rt_int8_t channel, rt_bool_t enabled)
{
    struct rthw_adc *adc = NULL;
    RT_ASSERT(device != RT_NULL);

    adc = rt_container_of(device, struct rthw_adc, dev);
    RT_ASSERT(adc != RT_NULL);

    if(adc->init_flag != 0xA5)
    {
        adc->init_flag = 0xA5;
        HAL_ADC_StructInit(&adc->handle);
        adc->handle.Init.Mode = ADC_CONVERT_SINGLE_MODE;
        adc->handle.Init.FullSize = 0;
        HAL_ADC_RegisterCallback(&adc->handle, HAL_ADC_MSPINIT_CB_ID, DRV_HAL_ADC_MspInitCallback);
        HAL_ADC_Init(&adc->handle);
        HAL_ADC_RegisterCallback(&adc->handle, HAL_ADC_CONVERSION_COMPLETE_CB_ID, DRV_HAL_ADC_ConvCpltCallback);
        ECLIC_Register_IRQ(adc->config->irq_type, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, adc->irq_handler);
    }
    if (enabled)
    {
        HAL_ADC_SetChannel(&adc->handle, channel);
    }
    else
    {
        __HAL_ADC_DISABLE(&adc->handle);
    }

    return RT_EOK;
}

static rt_err_t drv_convert(struct rt_adc_device *device, rt_int8_t channel, rt_uint32_t *value)
{
    if(value == RT_NULL || channel > DRV_ADC_CHANNEL_MAX)
    {
        return -RT_EINVAL;
    }
    struct rthw_adc *adc = RT_NULL;
    RT_ASSERT(device != RT_NULL);

    adc = rt_container_of(device, struct rthw_adc, dev);
    RT_ASSERT(adc != RT_NULL);

    HAL_ADC_SetChannel(&adc->handle, channel);

    /* start ADC */
    HAL_ADC_Start(&adc->handle);

    /* Wait for the ADC to convert */
    while(!__HAL_ADC_GET_DONE(&adc->handle))
    {
        rt_thread_delay(1);
    }

    /* get ADC value */
    HAL_ADC_GetValue(&adc->handle, (uint16_t *)value, 1);

    return RT_EOK;
}
rt_uint8_t drv_get_resolution(struct rt_adc_device *device)
{
    return DRV_ADC_RESOLUTION;
}
rt_int16_t drv_get_vref(struct rt_adc_device *device)
{
    return DRV_ADC_REFVOLTAGE_MV;
}

static const struct rt_adc_ops adc_ops =
{
    .enabled        = drv_enabled,
    .convert        = drv_convert,
    .get_resolution = drv_get_resolution,
    .get_vref       = drv_get_vref,
};

static int rt_hw_adc_init(void)
{
#if(defined BSP_USING_ADC0 || \
    defined BSP_USING_ADC1)
    rt_size_t obj_num;
    struct rthw_adc *adc = NULL;
    obj_num = sizeof(adc_obj) / sizeof(struct rthw_adc);
    rt_memset(adc_obj, 0, sizeof(adc_obj));

    for (int index = 0; index < obj_num; index++)
    {
        adc = &adc_obj[index];
        adc->id = index;
        adc->config = &adc_config[index];
        adc->irq_handler = adc_irq_handler[index];
        adc->handle.Instance = adc->config->Instance;
#if(defined DRV_ADC_USING_IT && DRV_ADC_USING_IT == 1U)
        rt_event_init(&adc->evt, "conv", RT_IPC_FLAG_PRIO);
#endif
        /* register ADC device */
        rt_hw_adc_register(&adc->dev, adc->config->name, &adc_ops, NULL);
        LOG_I("device [%s] registered", adc->config->name);
    }
#endif
    return RT_EOK;
}
INIT_DEVICE_EXPORT(rt_hw_adc_init);

#endif /* RT_USING_ADC */
