/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-11-26     huyt         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_CCM_MODULE_ENABLED

/**
    \brief   D-Cache Flush by address
    \details Flushs D-Cache for the given address
    \param[in]   addr    address (aligned to 32-byte boundary)
    \param[in]   dsize   size of memory block (in number of bytes)
*/
void ccm_FlushDCache_by_Addr(void *addr, int32_t dsize)
{
#if (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U))
    uint32_t op_addr = (uint32_t)addr;
    int32_t op_size = (int32_t)dsize;
    int32_t linesize = CACHE_LINE_SIZE;                /* in 90xx size of cache line is fixed to 64B (64 bytes) */

    __RV_CSR_WRITE(CCM_UBEGIN_ADDR, op_addr);
    while (op_size > 0)
    {
        __RV_CSR_WRITE(CCM_UCOMMAND, DCACHE_WB);
        op_addr += (uint32_t)(linesize/sizeof(uint32_t));
        op_size -= linesize;
    }
#else
    (void)addr;
    (void)dsize;
#endif/* (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)) */
}

/**
    \brief   D-Cache Invalidate by address
    \details Invalidates D-Cache for the given address
    \param[in]   addr    address (aligned to 32-byte boundary)
    \param[in]   dsize   size of memory block (in number of bytes)
*/
void ccm_InvalidateDCache_by_Addr(void *addr, int32_t dsize)
{
#if (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U))
    uint32_t op_addr = (uint32_t)addr;
    int32_t op_size = (int32_t)dsize;
    int32_t linesize = CACHE_LINE_SIZE;                /* in 90xx size of cache line is fixed to 64B (64 bytes) */

    __RV_CSR_WRITE(CCM_UBEGIN_ADDR, op_addr);
    while (op_size > 0)
    {
        __RV_CSR_WRITE(CCM_UCOMMAND, DCACHE_INVAL);
        op_addr += (uint32_t)(linesize/sizeof(uint32_t));
        op_size -= linesize;
    }
#else
    (void)addr;
    (void)dsize;
#endif/* (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)) */
}

/**
    \brief   D-Cache Flush and Invalidate by address
    \details Flush and Invalidates D-Cache for the given address
    \param[in]   addr    address (aligned to 32-byte boundary)
    \param[in]   dsize   size of memory block (in number of bytes)
*/
void ccm_FlushInvalidateDCache_by_Addr(void *addr, int32_t dsize)
{
#if (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U))
    uint32_t op_addr = (uint32_t)addr;
    int32_t op_size = (int32_t)dsize;
    int32_t linesize = CACHE_LINE_SIZE;                /* in 90xx size of cache line is fixed to 64B (64 bytes) */

    __RV_CSR_WRITE(CCM_UBEGIN_ADDR, op_addr);
    while (op_size > 0)
    {
        __RV_CSR_WRITE(CCM_UCOMMAND, DCACHE_WBINVAL);
        op_addr += (uint32_t)(linesize/sizeof(uint32_t));
        op_size -= linesize;
    }
#else
    (void)addr;
    (void)dsize;
#endif/* (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)) */
}

#endif /* HAL_CCM_MODULE_ENABLED */
