/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-21     huyt       the first version
 */
#include "drv_dma.h"

#define DBG_TAG     "drv.dma"
#define DBG_LVL     DRV_DMA_DEBUG_LVL
#include <rtdbg.h>

struct dma_node
{
    DMA_HandleTypeDef *handle;
    rt_list_t member;
};
static struct dma_node dma_head;

static void DRV_DMA_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    struct dma_node *ops;
    rt_list_t member;
    rt_list_for_each_entry(ops, &dma_head.member, member)
    {
        if(ops != RT_NULL && ops->handle != RT_NULL)
        {
            LOG_D("%08X", (uint32_t)ops->handle);
            HAL_DMA_IRQHandler(ops->handle);
        }
    }

    /* leave interrupt */
    rt_interrupt_leave();
}
rt_err_t rt_dma_node_register(DMA_HandleTypeDef *handle)
{
    struct dma_node *ops;
    rt_list_t member;
    rt_list_for_each_entry(ops, &dma_head.member, member)
    {
        if(ops != RT_NULL && ops->handle == handle)
        {
            return RT_EOK;
        }
    }
    struct dma_node *new_node = rt_malloc(sizeof(struct dma_node));
    if(new_node == RT_NULL)
    {
        LOG_E("malloc no memory");
        return -RT_ENOMEM;
    }
    new_node->handle = handle;
    rt_list_insert_after(&dma_head.member, &new_node->member);
    return RT_EOK;
}
rt_err_t rt_dma_node_detach(DMA_HandleTypeDef *handle)
{
    rt_list_t *pmember_del;
    rt_list_t *pmember;
    rt_list_for_each_safe(pmember_del, pmember, &dma_head.member)
    {
        struct dma_node *ops = rt_list_entry(pmember_del, typeof(struct dma_node), member);
        if(ops->handle == handle)
        {
            rt_list_remove(pmember_del);
            rt_free(ops);
            return RT_EOK;
        }
    }
    LOG_I("not find this node.");
    return RT_EOK;
}

int rt_hw_dma_init(void)
{
    rt_memset(&dma_head, 0, sizeof(struct dma_node));
    rt_list_init(&dma_head.member);
    HAL_DMA_Reset(DMA);
    ECLIC_Register_IRQ(DMA_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, DRV_DMA_IRQHandler);
}
