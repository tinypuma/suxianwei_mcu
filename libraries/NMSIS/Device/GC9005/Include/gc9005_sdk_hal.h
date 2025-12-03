/**
  ******************************************************************************
  * @file    gc9005_sdk_hal.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-18
  * @brief   This file contains all the functions prototypes for the SDK
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_SDK_HAL_H__
#define __GC9005_SDK_HAL_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#define SOC_DEBUG_UART          UART0

#ifndef NUCLEI_BANNER
#define NUCLEI_BANNER           1
#endif

#ifndef DOWNLOAD_MODE
#define DOWNLOAD_MODE           DOWNLOAD_MODE_FLASHXIP
#define DOWNLOAD_MODE_STRING    "FLASHXIP"
#endif

#ifdef __cplusplus
}
#endif
#endif /* __GC9005_SDK_HAL_H__ */
