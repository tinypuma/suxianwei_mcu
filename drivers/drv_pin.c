/*
 * Copyright (c) 2006-2020, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author            Notes
 * 2022-07-22     huyt              first version
 */
#include "drv_pin.h"

#ifdef RT_USING_PIN

#define DBG_TAG     "drv.pin"
#define DBG_LVL     DRV_PIN_DEBUG_LVL
#include <rtdbg.h>

/* gc90xx pin driver */
struct rthw_pin
{
    GPIO_TypeDef *port;
    IRQn_Type irq_type;
    struct rt_pin_irq_hdr tab[DRV_PIN_PORT_FAMILY_COUNT];
};
struct pin_map
{
    struct rthw_pin *pin;
    rt_uint32_t index;
};

#if(defined BSP_USING_GPIOA || \
    defined BSP_USING_GPIOB || \
    defined BSP_USING_GPIOC || \
    defined BSP_USING_GPIOD)
enum
{
#ifdef BSP_USING_GPIOA
    GPIOA_INDEX,
#endif
#ifdef BSP_USING_GPIOB
    GPIOB_INDEX,
#endif
#ifdef BSP_USING_GPIOC
    GPIOC_INDEX,
#endif
#ifdef BSP_USING_GPIOD
    GPIOD_INDEX,
#endif
};

static struct rthw_pin pin_obj[] =
{
#ifdef BSP_USING_GPIOA
    GPIOA_CONFIG,
#endif
#ifdef BSP_USING_GPIOB
    GPIOB_CONFIG,
#endif
#ifdef BSP_USING_GPIOC
    GPIOC_CONFIG,
#endif
#ifdef BSP_USING_GPIOD
    GPIOD_CONFIG,
#endif
};
#endif

static int up_char(char * c)
{
    if ((*c >= 'a') && (*c <= 'z'))
    {
        *c = *c - 32;
    }
    return 0;
}

rt_err_t get_pin_by_name(const char* pin_name, GPIO_TypeDef **port, uint32_t *pin)
{
    int pin_num = atoi((char*) &pin_name[2]);
    char port_name = pin_name[1];
    if(pin_num > 31)
    {
        return -RT_EINVAL;
    }
    up_char(&port_name);
    switch (port_name)
    {
        case 'A':
            *port = DRV_GPIOA_PORT;
            break;
        case 'B':
            *port = DRV_GPIOB_PORT;
            break;
        case 'C':
            *port = DRV_GPIOC_PORT;
            break;
        case 'D':
            *port = DRV_GPIOD_PORT;
            break;
        default:
            return -RT_EINVAL;
    }
    *pin = (GPIO_PIN_0 << pin_num);
    return RT_EOK;
}

#if defined(BSP_USING_GPIOA)
static void DRV_GPIOA_EXTI_IRQHandler(void)
{
    rt_interrupt_enter();
    uint32_t int_flag = HAL_GPIO_GetInterruptStatus(pin_obj[GPIOA_INDEX].port, GPIO_PIN_ALL);
    for (uint32_t i = 0; i < 32; ++i)
    {
        if((int_flag >> i) & 0x1U)
        {
            if(pin_obj[GPIOA_INDEX].tab[i].hdr != NULL)
            {
                pin_obj[GPIOA_INDEX].tab[i].hdr(pin_obj[GPIOA_INDEX].tab[i].args);
            }
        }
    }
    HAL_GPIO_ClearInterruptFlag(pin_obj[GPIOA_INDEX].port, GPIO_PIN_ALL);
    rt_interrupt_leave();
}
#endif /* BSP_USING_GPIOA */

#if defined(BSP_USING_GPIOB)
static void DRV_GPIOB_EXTI_IRQHandler(void)
{
    rt_interrupt_enter();
    uint32_t int_flag = HAL_GPIO_GetInterruptStatus(pin_obj[GPIOB_INDEX].port, GPIO_PIN_ALL);
    for (uint32_t i = 0; i < 32; ++i)
    {
        if((int_flag >> i) & 0x1U)
        {
            if(pin_obj[GPIOB_INDEX].tab[i].hdr != NULL)
            {
                pin_obj[GPIOB_INDEX].tab[i].hdr(pin_obj[GPIOB_INDEX].tab[i].args);
            }
        }
    }
    HAL_GPIO_ClearInterruptFlag(pin_obj[GPIOB_INDEX].port, GPIO_PIN_ALL);
    rt_interrupt_leave();
}
#endif /* BSP_USING_GPIOB */

#if defined(BSP_USING_GPIOC)
static void DRV_GPIOC_EXTI_IRQHandler(void)
{
    rt_interrupt_enter();
    uint32_t int_flag = HAL_GPIO_GetInterruptStatus(pin_obj[GPIOC_INDEX].port, GPIO_PIN_ALL);
    for (uint32_t i = 0; i < 32; ++i)
    {
        if((int_flag >> i) & 0x1U)
        {
            if(pin_obj[GPIOC_INDEX].tab[i].hdr != NULL)
            {
                pin_obj[GPIOC_INDEX].tab[i].hdr(pin_obj[GPIOC_INDEX].tab[i].args);
            }
        }
    }
    HAL_GPIO_ClearInterruptFlag(pin_obj[GPIOC_INDEX].port, GPIO_PIN_ALL);
    rt_interrupt_leave();
}
#endif /* BSP_USING_GPIOC */

#if defined(BSP_USING_GPIOD)
static void DRV_GPIOD_EXTI_IRQHandler(void)
{
    rt_interrupt_enter();
    uint32_t int_flag = HAL_GPIO_GetInterruptStatus(pin_obj[GPIOD_INDEX].port, GPIO_PIN_ALL);
    for (uint32_t i = 0; i < 32; ++i)
    {
        if((int_flag >> i) & 0x1U)
        {
            if(pin_obj[GPIOD_INDEX].tab[i].hdr != NULL)
            {
                pin_obj[GPIOD_INDEX].tab[i].hdr(pin_obj[GPIOD_INDEX].tab[i].args);
            }
        }
    }
    HAL_GPIO_ClearInterruptFlag(pin_obj[GPIOD_INDEX].port, GPIO_PIN_ALL);
    rt_interrupt_leave();
}
#endif /* BSP_USING_GPIOD */

static rt_bool_t get_pin(struct rthw_pin *hw_pin, rt_base_t pin, struct pin_map *map)
{
    rt_uint32_t index = pin / DRV_PIN_PORT_FAMILY_COUNT;
#if(defined BSP_USING_GPIOA || \
    defined BSP_USING_GPIOB || \
    defined BSP_USING_GPIOC || \
    defined BSP_USING_GPIOD)
    if(index >= (sizeof(pin_obj)/sizeof(struct rthw_pin)))
    {
        return FALSE;
    }
#endif
    map->index = pin % DRV_PIN_PORT_FAMILY_COUNT;
    map->pin = &hw_pin[index];
    return TRUE;
}

static void drv_pin_write(rt_device_t device, rt_base_t pin, rt_uint8_t value)
{
    struct pin_map map;
    if (get_pin(device->user_data, pin, &map) == FALSE)
    {
        LOG_E("write error");
        return;
    }
    HAL_GPIO_WritePin(map.pin->port, map.pin->tab[map.index].pin, value == 0 ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

static rt_ssize_t drv_pin_read(rt_device_t device, rt_base_t pin)
{
    rt_size_t value;
    struct pin_map map;
    if (get_pin(device->user_data, pin, &map) == FALSE)
    {
        LOG_E("read error");
        return 0;
    }
    return (HAL_GPIO_ReadPin(map.pin->port, map.pin->tab[map.index].pin) == GPIO_PIN_RESET ? 0: 1);
}

static void drv_pin_mode(rt_device_t device, rt_base_t pin, rt_uint8_t mode)
{
    rt_uint32_t pin_mode;
    GPIO_InitTypeDef GPIO_InitStruct;
    struct pin_map map;
    if (get_pin(device->user_data, pin, &map) == FALSE)
    {
        LOG_E("read error");
        return;
    }

    HAL_GPIO_StructInit(&GPIO_InitStruct);

    /* Configure GPIO_InitStructure */
    GPIO_InitStruct.Pin = map.pin->tab[map.index].pin;

    if (mode == PIN_MODE_OUTPUT)
    {
        /* output setting */
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
    }
    else if (mode == PIN_MODE_INPUT)
    {
        /* input setting: not pull. */
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
    }
    else if (mode == PIN_MODE_INPUT_PULLUP)
    {
        /* input setting: pull up. */
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull = GPIO_PULLUP;
    }
    else if (mode == PIN_MODE_INPUT_PULLDOWN)
    {
        /* input setting: pull down. */
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull = GPIO_PULLDOWN;
    }
    else if (mode == PIN_MODE_OUTPUT_OD)
    {
        /* output setting: od. */
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
    }
    HAL_GPIO_Init(map.pin->port, &GPIO_InitStruct);
}

static rt_err_t drv_pin_attach_irq(struct rt_device *device, rt_base_t pin, rt_uint8_t mode, void (*hdr)(void *args), void *args)
{
    struct pin_map map;
    if (get_pin(device->user_data, pin, &map) == FALSE)
    {
        LOG_E("read error");
        return -RT_EINVAL;
    }
    map.pin->tab[map.index].mode = mode;
    map.pin->tab[map.index].hdr = hdr;
    map.pin->tab[map.index].args = args;
    return RT_EOK;
}

static rt_err_t drv_pin_dettach_irq(struct rt_device *device, rt_base_t pin)
{
    struct pin_map map;
    if (get_pin(device->user_data, pin, &map) == FALSE)
    {
        LOG_E("read error");
        return -RT_EINVAL;
    }
    map.pin->tab[map.index].hdr = 0;
    map.pin->tab[map.index].args = 0;
    return RT_EOK;
}

static rt_err_t drv_pin_irq_enable(struct rt_device *device, rt_base_t pin, rt_uint8_t enabled)
{
    exti_trig_type_enum trigger_mode = EXTI_TRIG_NONE;
    GPIO_InitTypeDef GPIO_InitStruct;
    struct pin_map map;
    if (get_pin(device->user_data, pin, &map) == FALSE)
    {
        LOG_E("read error");
        return -RT_EINVAL;
    }
    HAL_GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    /* Configure GPIO_InitStructure */
    GPIO_InitStruct.Pin = map.pin->tab[map.index].pin;
    switch (map.pin->tab[map.index].mode)
    {
    case PIN_IRQ_MODE_RISING:
        GPIO_InitStruct.Mode |= GPIO_MODE_IT_RISING;
        break;
    case PIN_IRQ_MODE_FALLING:
        GPIO_InitStruct.Mode |= GPIO_MODE_IT_FALLING;
        break;
    case PIN_IRQ_MODE_RISING_FALLING:
        GPIO_InitStruct.Mode |= GPIO_MODE_IT_RISING_FALLING;
        break;
    case PIN_IRQ_MODE_HIGH_LEVEL:
        GPIO_InitStruct.Mode |= GPIO_MODE_IT_HIGH;
        break;
    case PIN_IRQ_MODE_LOW_LEVEL:
        GPIO_InitStruct.Mode |= GPIO_MODE_IT_LOW;
        break;
    default:
        return RT_EINVAL;
    }
    if (enabled == PIN_IRQ_ENABLE)
    {
        HAL_GPIO_SetInterrupt(map.pin->port, &GPIO_InitStruct, ENABLE);
    }
    else if (enabled == PIN_IRQ_DISABLE)
    {
        HAL_GPIO_SetInterrupt(map.pin->port, &GPIO_InitStruct, DISABLE);
    }
    else
    {
        return -RT_ENOSYS;
    }
    return RT_EOK;
}
rt_base_t drv_pin_get(const char *name)
{
    rt_base_t pin = 0;
    int pin_num = atoi((char*) &name[2]);
    char port_name = name[1];
    if(pin_num > 31)
    {
        LOG_E("%s:name is invalid argument", __FUNCTION__);
        return 0;
    }
    struct pin_map map;
    if (get_pin(pin_obj, pin_num, &map) == FALSE)
    {
        LOG_E("pin get error");
        return 0;
    }
    up_char(&port_name);
    switch (port_name)
    {
        case 'A':
            pin = pin_num;
            break;
        case 'B':
            pin = pin_num + DRV_PIN_PORT_FAMILY_COUNT;
            break;
        case 'C':
            pin = pin_num + DRV_PIN_PORT_FAMILY_COUNT*2;
            break;
        case 'D':
            pin = pin_num + DRV_PIN_PORT_FAMILY_COUNT*3;
            break;
        default:
            LOG_E("%s:name is invalid argument", __FUNCTION__);
            break;
    }
    return pin;
}
const static struct rt_pin_ops ops =
{
    .pin_mode       = drv_pin_mode,
    .pin_write      = drv_pin_write,
    .pin_read       = drv_pin_read,
    .pin_attach_irq = drv_pin_attach_irq,
    .pin_detach_irq = drv_pin_dettach_irq,
    .pin_irq_enable = drv_pin_irq_enable,
    .pin_get        = drv_pin_get,
};

int rt_hw_pin_init(void)
{
#ifdef BSP_USING_GPIOA
    ECLIC_Register_IRQ(pin_obj[GPIOA_INDEX].irq_type, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, DRV_GPIOA_EXTI_IRQHandler);
#endif
#ifdef BSP_USING_GPIOB
    ECLIC_Register_IRQ(pin_obj[GPIOB_INDEX].irq_type, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, DRV_GPIOB_EXTI_IRQHandler);
#endif
#ifdef BSP_USING_GPIOC
    ECLIC_Register_IRQ(pin_obj[GPIOC_INDEX].irq_type, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, DRV_GPIOC_EXTI_IRQHandler);
#endif
#ifdef BSP_USING_GPIOD
    ECLIC_Register_IRQ(pin_obj[GPIOD_INDEX].irq_type, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, DRV_GPIOD_EXTI_IRQHandler);
#endif
    //时钟使能-待实现
    return rt_device_pin_register("pin", &ops, pin_obj);
}
INIT_BOARD_EXPORT(rt_hw_pin_init);

#endif /* RT_USING_PIN */
