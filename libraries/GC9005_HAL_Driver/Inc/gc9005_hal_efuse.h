/**
  ******************************************************************************
  * @file    gc9005_hal_efuse.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-08
  * @brief   This file contains all the functions prototypes for the EFUSE
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_EFUSE_H__
#define __GC9005_HAL_EFUSE_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_EFUSE_MODULE_ENABLED

typedef struct
{
    __IO uint32_t data[32];
}EFuse_TypeDef;

#define GC_EFuse ((EFuse_TypeDef*)(0x40004000))

void HAL_EFuse_Write(EFuse_TypeDef *eFuse, uint32_t data,uint8_t addr);
uint32_t HAL_EFuse_Read(EFuse_TypeDef *eFuse, uint8_t addr);

#endif /* HAL_EFUSE_MODULE_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_EFUSE_H__ */
