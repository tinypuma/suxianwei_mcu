/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-11-23     mazy         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_H264PP_MODULE_ENABLED

/** @addtogroup gc9005_HAL_Driver
  * @{
  */

/** @defgroup H264PP H264PP
  * @brief H264PP HAL module driver
  * @{
  */


HAL_StatusTypeDef HAL_H264PP_StructInit(H264PP_InitTypeDef *h264PP_InitStruct,
        uint32_t baseAddr, uint16_t height, uint16_t width, uint32_t destAddr)
{
    h264PP_InitStruct->dataBaseAddr = baseAddr;
    h264PP_InitStruct->picHeight = height;
    h264PP_InitStruct->picWidth = width;
    h264PP_InitStruct->dataDestAddr = destAddr;
    h264PP_InitStruct->tileXSize = 8;
    h264PP_InitStruct->tileYSize = 4;
    h264PP_InitStruct->totalTileNumX = (h264PP_InitStruct->picWidth) / (h264PP_InitStruct->tileXSize);
    h264PP_InitStruct->totalTileNumY = (h264PP_InitStruct->picHeight) / (h264PP_InitStruct->tileYSize);
    h264PP_InitStruct->totalTileNum = (h264PP_InitStruct->totalTileNumX) * (h264PP_InitStruct->totalTileNumY);
    h264PP_InitStruct->offsetPerTile = 8 * 4;
    h264PP_InitStruct->total_y_size = (h264PP_InitStruct->picWidth) * (h264PP_InitStruct->picHeight);
    h264PP_InitStruct->offsetPerLine = h264PP_InitStruct->picWidth * 4;
    h264PP_InitStruct->tileSize = 8 * 4;

    return HAL_OK;
}

/**
  * @brief  Set H264PP register yuv data address.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @param  addr The yuv data address.
  * @retval None
  */
static HAL_StatusTypeDef H264PP_YUV_Address_Set(H264PP_HandleTypeDef *h264pp, uint32_t addr)
{
    __HAL_LOCK(h264pp);

    WRITE_REG(h264pp->Instance->H264_DATA_BASE_ADDR, addr);

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Set the H264PP data destiny address register.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @param  addr The rgba data address.
  * @retval HAL status
  */
static HAL_StatusTypeDef H264PP_Dest_Address_Set(H264PP_HandleTypeDef *h264pp, uint32_t addr)
{
    __HAL_LOCK(h264pp);

    WRITE_REG(h264pp->Instance->H264_DATA_DEST_ADDR, addr);

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Set the H264PP height_width register width parameter.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @param  width Picture width.
  * @retval HAL status
  */
static HAL_StatusTypeDef H264PP_Pic_Width_Set(H264PP_HandleTypeDef *h264pp, uint16_t width)
{
    __HAL_LOCK(h264pp);

    CLEAR_BIT(h264pp->Instance->H264_HEIGHT_WIDTH, H264_WIDTH_Msk);
    SET_BIT(h264pp->Instance->H264_HEIGHT_WIDTH, (((uint32_t)width << H264_WIDTH_Pos) & H264_WIDTH_Msk));

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Set the H264PP height_width register height parameter.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @param  width Picture height.
  * @retval HAL status
  */
static HAL_StatusTypeDef H264PP_Pic_Height_Set(H264PP_HandleTypeDef *h264pp, uint16_t height)
{
    __HAL_LOCK(h264pp);

    CLEAR_BIT(h264pp->Instance->H264_HEIGHT_WIDTH, H264_HEIGHT_Msk);
    SET_BIT(h264pp->Instance->H264_HEIGHT_WIDTH, (((uint32_t)height << H264_HEIGHT_Pos) & H264_HEIGHT_Msk));

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Set the H264PP tile_x_y_size register tile x size parameter.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @param  size Tile x size.
  * @retval HAL status
  */
static HAL_StatusTypeDef H264PP_Tile_X_Set(H264PP_HandleTypeDef *h264pp, uint16_t size)
{
    __HAL_LOCK(h264pp);

    CLEAR_BIT(h264pp->Instance->TILE_X_Y_SIZE, H264_TILE_X_Msk);
    SET_BIT(h264pp->Instance->TILE_X_Y_SIZE, (((uint32_t)size << H264_TILE_X_Pos) & H264_TILE_X_Msk));

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Set the H264PP tile_x_y_size register tile y size parameter.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @param  size Tile y size.
  * @retval HAL status
  */
static HAL_StatusTypeDef H264PP_Tile_Y_Set(H264PP_HandleTypeDef *h264pp, uint16_t size)
{
    __HAL_LOCK(h264pp);

    CLEAR_BIT(h264pp->Instance->TILE_X_Y_SIZE, H264_TILE_Y_Msk);
    SET_BIT(h264pp->Instance->TILE_X_Y_SIZE, (((uint32_t)size << H264_TILE_Y_Pos) & H264_TILE_Y_Msk));

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Set the H264PP total_tile_num_x_y register total tile num x parameter.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @param  num Total tile number.
  * @retval HAL status
  */
static HAL_StatusTypeDef H264PP_Total_Tile_Num_X_Set(H264PP_HandleTypeDef *h264pp, uint16_t num)
{
    __HAL_LOCK(h264pp);

    CLEAR_BIT(h264pp->Instance->TOTAL_TILE_NUM_X_Y, H264_TILE_NUM_X_Msk);
    SET_BIT(h264pp->Instance->TOTAL_TILE_NUM_X_Y, (((uint32_t)num << H264_TILE_NUM_X_Pos) & H264_TILE_NUM_X_Msk));

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Set the H264PP total_tile_num_x_y register total num y parameter.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @param  num Total tile y size.
  * @retval HAL status
  */
static HAL_StatusTypeDef H264PP_Total_Tile_Num_Y_Set(H264PP_HandleTypeDef *h264pp, uint16_t num)
{
    __HAL_LOCK(h264pp);

    CLEAR_BIT(h264pp->Instance->TOTAL_TILE_NUM_X_Y, H264_TILE_NUM_Y_Msk);
    SET_BIT(h264pp->Instance->TOTAL_TILE_NUM_X_Y, (((uint32_t)num << H264_TILE_NUM_Y_Pos) & H264_TILE_NUM_Y_Msk));

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Set the H264PP total_tile_num register.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @param  num Total tile number.
  * @retval HAL status
  */
static HAL_StatusTypeDef H264PP_Total_Tile_Num_Set(H264PP_HandleTypeDef *h264pp, uint32_t num)
{
    __HAL_LOCK(h264pp);

    WRITE_REG(h264pp->Instance->TOTAL_TILE_NUM, num);

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Set the H264PP offset_per_tile register.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @param  offset
  * @retval HAL status
  */
static HAL_StatusTypeDef H264PP_Offset_Per_Tile_Set(H264PP_HandleTypeDef *h264pp, uint32_t offset)
{
    __HAL_LOCK(h264pp);

    WRITE_REG(h264pp->Instance->OFFSET_PER_TILE, offset);

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Set the H264PP total_y_size register.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @param  size The yuv's y data size
  * @retval HAL status
  */
static HAL_StatusTypeDef H264PP_Total_Y_Size_Set(H264PP_HandleTypeDef *h264pp, uint32_t size)
{
    __HAL_LOCK(h264pp);

    WRITE_REG(h264pp->Instance->TOTAL_Y_SIZE, size);

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Set the H264PP offset_per_line register.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @param  offset
  * @retval HAL status
  */
static HAL_StatusTypeDef H264PP_Offset_Per_Line_Set(H264PP_HandleTypeDef *h264pp, uint32_t offset)
{
    __HAL_LOCK(h264pp);

    WRITE_REG(h264pp->Instance->OFFSET_PER_LINE, offset);

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Set the H264PP tile size register.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @param  size Tile size.
  * @retval HAL status
  */
static HAL_StatusTypeDef H264PP_Tile_Size_Set(H264PP_HandleTypeDef *h264pp, uint32_t size)
{
    __HAL_LOCK(h264pp);

    WRITE_REG(h264pp->Instance->TILE_SIZE, size);

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  start the H264PP compress, set control register bit0.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_H264PP_Compress_Start(H264PP_HandleTypeDef *h264pp)
{
    __HAL_LOCK(h264pp);

    //如果视频较小，则启动PP后很短时间就能处理完毕，完毕后start位就被硬件立即置为零，而Done位又必须在start为1时方能正常清零
    //如果Done位没有正常清零，则开启中断使能就会立即进入中断处理函数，此时PP可能并未处理完毕，进而代码执行就会变得异常
    //为保证Done位能够正常清零，所以在启动PP后立即进行Done位清零处理
    uint32_t level;
    level = __RV_CSR_READ_CLEAR(CSR_MSTATUS, MSTATUS_MIE);
    __HAL_H264PP_COMPRESS_ENABLE(h264pp);
    h264pp->Instance->DONE = 0;
    __RV_CSR_WRITE(CSR_MSTATUS, level);

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  stop the H264PP compress, clear control register bit0.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_H264PP_Compress_Stop(H264PP_HandleTypeDef *h264pp)
{
    __HAL_LOCK(h264pp);

    __HAL_H264PP_COMPRESS_DISABLE(h264pp);

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Clear the H264PP compress done register bit0.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_H264PP_Clear_Compress_Done(H264PP_HandleTypeDef *h264pp)
{
    __HAL_LOCK(h264pp);

    CLEAR_BIT(h264pp->Instance->DONE, H264_DONE_Msk);

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Set the H264PP interrupt enable register bit0.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_H264PP_Compress_Done_IT(H264PP_HandleTypeDef *h264pp)
{
    __HAL_LOCK(h264pp);

    __HAL_H264PP_ENABLE_IT(h264pp);

    __HAL_UNLOCK(h264pp);

    return HAL_OK;
}

/**
  * @brief  Clear the H264PP interrupt enable register bit0.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_H264PP_Clear_Compress_Done_IT(H264PP_HandleTypeDef *h264pp)
{
    //没有加锁和解锁操作，目的是防止驱动代码bug导致此函数从加锁判断代码直接返回，
    //此时中断无法失能会导致代码一直进中断
    __HAL_H264PP_DISABLE_IT(h264pp);

    return HAL_OK;
}

/**
  * @brief  Get the H264PP compress done register bit0.
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure.
  * @retval HAL status
  */
H264PP_COMPRESS_STA HAL_H264PP_Get_Compress_Sta(H264PP_HandleTypeDef *h264pp)
{
    __HAL_LOCK(h264pp);

    if(0 == READ_BIT(h264pp->Instance->DONE, H264_DONE_Msk))
    {
        __HAL_UNLOCK(h264pp);

        return H264PP_COMPRESS_INIT_OR_RUNNING;
    }
    else
    {
        __HAL_UNLOCK(h264pp);

        return H264PP_COMPRESS_DONE;
    }
}

/**
  * @brief  Initializes the H264PP according to the specified parameters
  * @param  h264pp Pointer to a H264PP_HandleTypeDef structure that contains
  *                the configuration information for the specified H264PP.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_H264PP_Init(H264PP_HandleTypeDef *h264pp)
{
    /* Check the H264PP handle allocation */
    if (h264pp == NULL)
    {
        return HAL_ERROR;
    }

    /* Disable the selected H264PP peripheral */
    HAL_H264PP_Compress_Stop(h264pp);

    H264PP_YUV_Address_Set(h264pp, h264pp->Init.dataBaseAddr);

    H264PP_Dest_Address_Set(h264pp, h264pp->Init.dataDestAddr);

    H264PP_Pic_Width_Set(h264pp, h264pp->Init.picWidth);

    H264PP_Pic_Height_Set(h264pp, h264pp->Init.picHeight);

    H264PP_Tile_X_Set(h264pp, h264pp->Init.tileXSize);

    H264PP_Tile_Y_Set(h264pp, h264pp->Init.tileYSize);

    H264PP_Total_Tile_Num_X_Set(h264pp, h264pp->Init.totalTileNumX);

    H264PP_Total_Tile_Num_Y_Set(h264pp, h264pp->Init.totalTileNumY);

    H264PP_Total_Tile_Num_Set(h264pp, h264pp->Init.totalTileNum);

    H264PP_Offset_Per_Tile_Set(h264pp, h264pp->Init.offsetPerTile);

    H264PP_Total_Y_Size_Set(h264pp, h264pp->Init.total_y_size);

    H264PP_Offset_Per_Line_Set(h264pp, h264pp->Init.offsetPerLine);

    H264PP_Tile_Size_Set(h264pp, h264pp->Init.tileSize);

    return HAL_OK;
}

#endif /* HAL_H264PP_MODULE_ENABLED */
