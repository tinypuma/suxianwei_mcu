/**
  ******************************************************************************
  * @file    gc9005_hal_h264pp.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-11-23
  * @brief   This file contains all the functions prototypes for the H264PP
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_H264PP_H__
#define __GC9005_HAL_H264PP_H__

#ifdef __cplusplus
 extern "C" {
#endif
/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_H264PP_MODULE_ENABLED
 /** @defgroup H264PP_Configuration_Structure_definition H264PP Configuration Structure definition
   * @brief  H264PP Configuration Structure definition
   * @{
   */
typedef struct
{
    uint32_t     dataBaseAddr;   /*!< H264 decode output yuv data address      */
    uint16_t     picHeight;      /*!< H264 decode output picture height        */
    uint16_t     picWidth;       /*!< H264 decode output picture width         */
    uint32_t     dataDestAddr;   /*!< H264PP output rgb data address from yuv  */
    uint16_t     tileXSize;
    uint16_t     tileYSize;
    uint16_t     totalTileNumX;
    uint16_t     totalTileNumY;
    uint32_t     totalTileNum;
    uint32_t     offsetPerTile;
    uint32_t     total_y_size;
    uint32_t     offsetPerLine;
    uint32_t     tileSize;
} H264PP_InitTypeDef;

typedef enum
{
    H264PP_COMPRESS_INIT_OR_RUNNING = 0x0U,
    H264PP_COMPRESS_DONE,
}H264PP_COMPRESS_STA;

typedef struct __H264PP_HandleTypeDef
{
    H264PP_TypeDef             *Instance;      /*!< H264PP registers base address            */
    H264PP_InitTypeDef         Init;           /*!< H264PP communication parameters          */
    HAL_LockTypeDef            Lock;           /*!< H264PP locking object                    */
} H264PP_HandleTypeDef;

/** @brief  Enable or disable the H264PP.
   * @param  __HANDLE__ specifies the H264PP Handle.
   * @retval None
   */
#define __HAL_H264PP_COMPRESS_ENABLE(__HANDLE__)                SET_BIT((__HANDLE__)->Instance->CTRL, H264_COMPRESS_START)
#define __HAL_H264PP_COMPRESS_DISABLE(__HANDLE__)               CLEAR_BIT((__HANDLE__)->Instance->CTRL, H264_COMPRESS_START)

/** @brief  Set the H264PP quantify range.
  * @param  __HANDLE__ specifies the H264PP Handle.
  * @retval None
  */
#define __HAL_H264PP_FULL_RANGE(__HANDLE__)                     SET_BIT((__HANDLE__)->Instance->CTRL, H264_QUAN_FULL_RANGE)
#define __HAL_H264PP_LIMITED_RANGE(__HANDLE__)                  CLEAR_BIT((__HANDLE__)->Instance->CTRL, H264_QUAN_LIMITED_RANGE)

/** @brief  Set the H264PP cb cr order.
  * @param  __HANDLE__ specifies the H264PP Handle.
  * @retval None
  */
#define __HAL_H264PP_CB_LOW(__HANDLE__)                         SET_BIT((__HANDLE__)->Instance->CTRL, H264_CB_LOW)
#define __HAL_H264PP_CR_LOW(__HANDLE__)                         CLEAR_BIT((__HANDLE__)->Instance->CTRL, H264_CR_LOW)

 /** @brief  Enable or disable the specified H264PP interrupts.
   * @param  __HANDLE__ specifies the H264PP Handle.
   * @retval None
   */
#define __HAL_H264PP_ENABLE_IT(__HANDLE__)                      SET_BIT((__HANDLE__)->Instance->INTERRUPT_ENABLE, H264_INTERRUPT_ENABLE)
#define __HAL_H264PP_DISABLE_IT(__HANDLE__)                     CLEAR_BIT((__HANDLE__)->Instance->INTERRUPT_ENABLE, H264_INTERRUPT_ENABLE)

HAL_StatusTypeDef HAL_H264PP_StructInit(H264PP_InitTypeDef *h264PP_InitStruct,
        uint32_t baseAddr, uint16_t height, uint16_t width, uint32_t destAddr);
HAL_StatusTypeDef HAL_H264PP_Init(H264PP_HandleTypeDef *h264pp);

HAL_StatusTypeDef HAL_H264PP_Compress_Start(H264PP_HandleTypeDef *h264pp);
HAL_StatusTypeDef HAL_H264PP_Compress_Stop(H264PP_HandleTypeDef *h264pp);
HAL_StatusTypeDef HAL_H264PP_Clear_Compress_Done(H264PP_HandleTypeDef *h264pp);
HAL_StatusTypeDef HAL_H264PP_Compress_Done_IT(H264PP_HandleTypeDef *h264pp);
HAL_StatusTypeDef HAL_H264PP_Clear_Compress_Done_IT(H264PP_HandleTypeDef *h264pp);
H264PP_COMPRESS_STA HAL_H264PP_Get_Compress_Sta(H264PP_HandleTypeDef *h264pp);

#endif /* HAL_H264PP_MODULE_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_H264PP_H__ */
