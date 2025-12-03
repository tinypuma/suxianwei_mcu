/*
 * Copyright (c) 2006-2018, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2018-11-10     SummerGift   first version
 */
#ifndef __DRV_DMA_H_
#define __DRV_DMA_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "drv_common.h"

#define DMA_INSTANCE_TYPE              DMA_TypeDef

/* --------------------------  DMA   config  -------------------------- */
struct dma_config {
    DMA_INSTANCE_TYPE *Instance;
    IRQn_Type dma_irq;
    rt_uint32_t channel;
    rt_uint32_t S_Peripheral;
    rt_uint32_t D_Peripheral;
};

rt_err_t rt_dma_node_register(DMA_HandleTypeDef *handle);
rt_err_t rt_dma_node_detach(DMA_HandleTypeDef *handle);

#ifdef __cplusplus
}
#endif

#endif /*__DRV_DMA_H_ */
