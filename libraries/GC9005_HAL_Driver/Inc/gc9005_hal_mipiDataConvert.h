/**
  ******************************************************************************
  * @file    gc9005_hal_mipiDataConvert.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-11-23
  * @brief   This file contains all the functions prototypes for the mipi
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_MIPIDATACONVERT_H__
#define __GC9005_HAL_MIPIDATACONVERT_H__

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_MIPI_MODULE_ENABLED


typedef struct
{
    __IO uint32_t Reg0;  //offset 0x00
}MIPIDataConvert_TypeDef;

#define GC_MIPIDataConvert ((MIPIDataConvert_TypeDef*)(0x50004000))

#endif /* HAL_MIPI_MODULE_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_MIPIDATACONVERT_H__ */
