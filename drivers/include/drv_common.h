/*
 * Copyright (c) 2006-2018, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2018-11-7      SummerGift   first version
 */
#ifndef __DRV_COMMON_H__
#define __DRV_COMMON_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include <rtdevice.h>
#include <rthw.h>
#include <stdlib.h>
#include <board.h>
#include "drv_config.h"
#include "drv_dma.h"

void _Error_Handler(char *s, int num);

#ifndef Error_Handler
#define Error_Handler() _Error_Handler(__FILE__, __LINE__)
#endif


#define GET_PIN(PORTx, PIN) (rt_base_t)((rt_base_t)((PORTx)-'A')*32+(PIN))

rt_err_t get_pin_by_name(const char* pin_name, GPIO_TypeDef **port, uint32_t *pin);

struct rthw_pin_config
{
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    uint32_t pin_AFM;
#endif
    uint32_t pin_AFx;
    const char *pin_name;
};



#ifdef __cplusplus
}
#endif

#endif /* __DRV_COMMON_H__ */
