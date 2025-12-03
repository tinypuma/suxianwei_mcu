/**
  ******************************************************************************
  * @file    gc9005_hal_ccm.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-18
  * @brief   This file contains all the functions prototypes for the Dcache
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_CCM_H__
#define __GC9005_HAL_CCM_H__

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_CCM_MODULE_ENABLED

/* CCM(Cache Control and Mantainence) 
 */
#ifndef CACHE_LINE_SIZE
#define CACHE_LINE_SIZE         (64UL)
#endif /* CACHE_LINE_SIZE */

#define DMA_DATA_ALIGNMENT    __attribute__((aligned(CACHE_LINE_SIZE)))
/* === CCM CSR Registers === */
#define CCM_MBEGIN_ADDR         0x7CB
#define CCM_MCOMMAND            0x7CC
#define CCM_MDATA               0x7CD

#define CCM_SUEN                0x7CE
#define CCM_SBEGIN_ADDR         0x5CB
#define CCM_SCOMMAND            0x5CC
#define CCM_SDATA               0x5CD

#define CCM_UBEGIN_ADDR         0x4CB
#define CCM_UCOMMAND            0x4CC
#define CCM_UDATA               0x4CD
#define CCM_FPIPE               0x4CF

#define ICACHE_INVAL		    (0x08)
#define ICACHE_LOCK		        (0x0B)
#define ICACHE_UNLOCK		    (0x0C)
#define ICACHE_INVAL_ALL	    (0x0D)
#define DCACHE_INVAL		    (0x00)
#define DCACHE_WB		        (0x01)
#define DCACHE_WBINVAL		    (0x02)
#define DCACHE_LOCK		        (0x03)
#define DCACHE_UNLOCK		    (0x04)
#define DCACHE_INVAL_ALL	    (0x17)
#define DCACHE_WB_ALL		    (0x07)
#define DCACHE_WBINVAL_ALL	    (0x06)

#define DCacheFlushU()          __RV_CSR_READ_SET(CCM_UCOMMAND, DCACHE_WB_ALL)
#define DCacheFlushM()          __RV_CSR_READ_SET(CCM_MCOMMAND, DCACHE_WB_ALL)
#define DCacheFlushS()          __RV_CSR_READ_SET(CCM_SCOMMAND, DCACHE_WB_ALL)


/* ##########################  Cache functions  #################################### */
__STATIC_FORCEINLINE void ccm_EnableDCache(void)
{
#if (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U))
    EnableDCache();
#endif/* (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)) */
}

__STATIC_FORCEINLINE void ccm_DisableDCache(void)
{
#if (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U))
    DisableDCache();
#endif/* (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)) */
}

__STATIC_FORCEINLINE bool ccm_IsDCacheEnabled(void)
{
#if (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U))
    uint32_t tempcsr = __RV_CSR_READ(CSR_MCACHE_CTL);
    return ((tempcsr & CSR_MCACHE_CTL_DE) == CSR_MCACHE_CTL_DE);
#else
    return false;
#endif/* (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)) */
}

__STATIC_FORCEINLINE void ccm_FlushDCache(void)
{
#if (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U))
    __RV_CSR_WRITE(CCM_UCOMMAND, DCACHE_WB_ALL);
#endif/* (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)) */
}

__STATIC_FORCEINLINE void ccm_InvalidateDCache(void)
{
#if (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U))
    __RV_CSR_WRITE(CCM_UCOMMAND, DCACHE_INVAL_ALL);
#endif/* (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)) */
}

__STATIC_FORCEINLINE void ccm_FlushInvalidateDCache(void)
{
#if (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U))
    __RV_CSR_WRITE(CCM_UCOMMAND, DCACHE_WBINVAL_ALL);
#endif/* (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)) */
}

void ccm_FlushDCache_by_Addr(void *addr, int32_t dsize);
void ccm_InvalidateDCache_by_Addr(void *addr, int32_t dsize);
void ccm_FlushInvalidateDCache_by_Addr(void *addr, int32_t dsize);


#endif/* HAL_CCM_MODULE_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_CCM_H__ */
