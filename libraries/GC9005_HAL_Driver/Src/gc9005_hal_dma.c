/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-18     huyt         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_DMA_MODULE_ENABLED

#define HAL_TIMEOUT_DMA_ABORT    5U  /* 5 ms */
typedef struct
{
    __IO uint64_t ISR;   /*!< DMA interrupt status register */
    __IO uint64_t IFCR;  /*!< DMA interrupt flag clear register */
} DMA_Base_Registers;

/**
  * @brief  Check the param of DMAChannel_InitTypeDef structure
  * @param  DMAChannel_InitStruct Pointer to a DMAChannel_InitTypeDef structure that contains
  *               the configuration information for the specified DMA Stream.
  * @retval 0: Parameter is invalid  1: Parameter is effective
  */
static int DMA_ChannelCheckInitStruct(DMAChannel_InitTypeDef* DMAChannel_InitStruct)
{
    if(DMAChannel_InitStruct == NULL)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mChannel > DMA_NUM_CHANNELS)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mD_OutstandingRequestLimit > DMA_OUTSTANDING_REQUEST_LIMIT_MAX)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mS_OutstandingRequestLimit > DMA_OUTSTANDING_REQUEST_LIMIT_MAX)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mEnable > DMA_ENABLE)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mD_Peripheral > DMA_NUMBER_OF_HARDWARE_HS_INTERFACE)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mS_Peripheral > DMA_NUMBER_OF_HARDWARE_HS_INTERFACE)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mTransferType_FlowControl > DMA_TT_PER_TO_PER_DST)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mChannelPriority > DMA_MAX_CHANNEL_PRIORITY)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mDBurstLength > DMA_MAX_VALUE_OF_AXI_BURST_LEN)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mSBurstLength > DMA_MAX_VALUE_OF_AXI_BURST_LEN)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mDBurstLength_EN > 1)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mSBurstLength_EN > 1)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mNonPostedLastWrite_EN > 1)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mD_BurstTransactionLen > DMA_MAX_VALUE_OF_BURST_TRANSACTION_SIZE)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mS_BurstTransactionLen > DMA_MAX_VALUE_OF_BURST_TRANSACTION_SIZE)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mD_TransferWidth > DMA_TR_WIDTH_32bits)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mS_TransferWidth > DMA_TR_WIDTH_32bits)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mD_AddrInc > DMA_FIXED)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mS_AddrInc > DMA_FIXED)
    {
        return 0;
    }
    if(DMAChannel_InitStruct->mBlockSize > DMA_MAX_VALUE_OF_BLOCK_SIZE)
    {
        return 0;
    }
    return 1;
}

/**
  * @brief  reset DMA
  * @param  
  * @retval none
  */
void HAL_DMA_Reset(DMA_TypeDef *DMAx)
{
    DMAx->RESET |= DMA_RESET_DMAC_RST;
    while((DMAx->RESET & DMA_RESET_DMAC_RST) == DMA_RESET_DMAC_RST);
}

static void DMA_SetConfig(DMA_HandleTypeDef *hdma, uint64_t SrcAddress, uint64_t DstAddress, uint32_t DataLength);
static void DMA_Flush_Inval_DCache(DMA_HandleTypeDef *hdma, uint64_t SrcAddress, uint64_t DstAddress, uint32_t DataLength);
/**
  * @brief  Initialize the DMA struct to the specified
  *         parameters in the DMAChannel_InitTypeDef.
  * @param  DMAChannel_InitType Pointer to a DMAChannel_InitTypeDef structure that contains
  *               the configuration information for the specified DMA Stream.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_StructInit(DMAChannel_InitTypeDef* DMAChannel_InitType)
{
    if(DMAChannel_InitType == NULL)
    {
        return HAL_ERROR;
    }
    DMAChannel_InitType->mChannel = DMA_CHANNEL1;
    DMAChannel_InitType->mS_Address = 0;/*!< Specifies Source Address.             */
    DMAChannel_InitType->mD_Address = 0;/*!< Specifies Destination Address.        */
    DMAChannel_InitType->mBlockSize = 0;/*!<[1 ~ 1024]                             */
    DMAChannel_InitType->mD_TransferWidth = DMA_TR_WIDTH_8bits;
    DMAChannel_InitType->mS_TransferWidth = DMA_TR_WIDTH_8bits;
    DMAChannel_InitType->mD_BurstTransactionLen = DMA_DATA_ITEM_1;
    DMAChannel_InitType->mS_BurstTransactionLen = DMA_DATA_ITEM_1;
    DMAChannel_InitType->mDBurstLength = 0;/*!< [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH]*/
    DMAChannel_InitType->mSBurstLength = 0;
    DMAChannel_InitType->mDBurstLength_EN = DMA_DISABLE;
    DMAChannel_InitType->mSBurstLength_EN = DMA_DISABLE;
    DMAChannel_InitType->mD_AddrInc = DMA_FIXED;
    DMAChannel_InitType->mS_AddrInc = DMA_FIXED;
    DMAChannel_InitType->mNonPostedLastWrite_EN = DMA_DISABLE;
    DMAChannel_InitType->mChannelPriority = DMA_MIN_CHANNEL_PRIORITY;
    DMAChannel_InitType->mTransferType_FlowControl = DMA_TT_MEM_TO_MEM_DMAC;
    DMAChannel_InitType->mD_Peripheral = 0;
    DMAChannel_InitType->mS_Peripheral = 0;
    DMAChannel_InitType->mD_OutstandingRequestLimit = 4;
    DMAChannel_InitType->mS_OutstandingRequestLimit = 4;
    DMAChannel_InitType->mS_MultiBlk_Type = DMA_CONTIGUOUS;
    DMAChannel_InitType->mD_MultiBlk_Type = DMA_CONTIGUOUS;
    DMAChannel_InitType->mEnable = DMA_DISABLE;
    return HAL_OK;
}

/**
  * @brief  Initialize the DMA according to the specified
  *         parameters in the DMA_InitTypeDef and create the associated handle.
  * @param  hdma Pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA Stream.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_Init(DMA_HandleTypeDef *hdma)
{
    uint64_t tmp = 0;
    uint64_t u64S_MasterSelect = 0;
    uint64_t u64D_MasterSelect = 0;
    uint64_t u64S_SoftwareOrHardwareHandshaking = 0;
    uint64_t u64D_SoftwareOrHardwareHandshaking = 0;
    uint32_t tickstart = HAL_GetTick();

    /* Check the parameters */
    assert_param(IS_DMA_ALL_INSTANCE(hdma->Instance));

    /* enable DMA and Int. */
    hdma->Instance->CFG |= (DMA_CFG_INT_EN | DMA_CFG_DMAC_EN);
    /* clear the error interrupt requests*/
    hdma->Instance->C_INTCLEAR = 0;

    assert_param(DMA_ChannelCheckInitStruct(&(hdma->Init)));
    /* Allocate lock resource */
    __HAL_UNLOCK(hdma);

    /* Change DMA peripheral state */
    hdma->State = HAL_DMA_STATE_BUSY;

    /* Disable the peripheral */
    __HAL_DMA_CHX_DISABLE(hdma);

    /* Check if the DMA Stream is effectively disabled */
    while(__HAL_DMA_CHX_IS_ENABLE(hdma))
    {
        /* Check for the Timeout */
        if((HAL_GetTick() - tickstart) > HAL_TIMEOUT_DMA_ABORT)
        {
            /* Update error code */
            hdma->ErrorCode = HAL_DMA_ERROR_TIMEOUT;
            /* Change the DMA state */
            hdma->State = HAL_DMA_STATE_TIMEOUT;
            return HAL_TIMEOUT;
        }
    }
    if(hdma->Init.mEnable)
    {
        DMA_SetConfig(hdma, hdma->Init.mS_Address, hdma->Init.mD_Address, hdma->Init.mBlockSize);
    }

    switch(hdma->Init.mTransferType_FlowControl)
    {
    case DMA_TT_MEM_TO_MEM_DMAC:
        u64S_MasterSelect = DMA_AXIMaster1;
        u64D_MasterSelect = DMA_AXIMaster1;
        u64S_SoftwareOrHardwareHandshaking = DMA_SoftwareHandshaking;
        u64D_SoftwareOrHardwareHandshaking = DMA_SoftwareHandshaking;
        break;
    case DMA_TT_MEM_TO_PER_DMAC:
        u64S_MasterSelect = DMA_AXIMaster1;
        u64D_MasterSelect = DMA_AXIMaster2;
        u64S_SoftwareOrHardwareHandshaking = DMA_SoftwareHandshaking;
        u64D_SoftwareOrHardwareHandshaking = DMA_HardwareHandshaking;
        break;
    case DMA_TT_PER_TO_MEM_DMAC:
        u64S_MasterSelect = DMA_AXIMaster2;
        u64D_MasterSelect = DMA_AXIMaster1;
        u64S_SoftwareOrHardwareHandshaking = DMA_HardwareHandshaking;
        u64D_SoftwareOrHardwareHandshaking = DMA_SoftwareHandshaking;
        break;
    case DMA_TT_PER_TO_PER_DMAC:
        u64S_MasterSelect = DMA_AXIMaster2;
        u64D_MasterSelect = DMA_AXIMaster2;
        u64S_SoftwareOrHardwareHandshaking = DMA_HardwareHandshaking;
        u64D_SoftwareOrHardwareHandshaking = DMA_HardwareHandshaking;
        break;
    default:break;
    }

    tmp = 0;
    //set CTL
    tmp |= (hdma->Init.mDBurstLength_EN << DMA_CHx_CTL_AWLEN_EN_Pos);
    tmp |= (hdma->Init.mDBurstLength << DMA_CHx_CTL_AWLEN_Pos);
    tmp |= (hdma->Init.mSBurstLength_EN << DMA_CHx_CTL_ARLEN_EN_Pos);
    tmp |= (hdma->Init.mSBurstLength << DMA_CHx_CTL_ARLEN_Pos);
    tmp |= (hdma->Init.mNonPostedLastWrite_EN << DMA_CHx_CTL_NonPosted_LastWrite_En_Pos);
    tmp |= (hdma->Init.mS_BurstTransactionLen << DMA_CHx_CTL_SRC_MSIZE_Pos);
    tmp |= (hdma->Init.mD_BurstTransactionLen << DMA_CHx_CTL_DST_MSIZE_Pos);
    tmp |= (hdma->Init.mS_TransferWidth << DMA_CHx_CTL_SRC_TR_WIDTH_Pos);
    tmp |= (hdma->Init.mD_TransferWidth << DMA_CHx_CTL_DST_TR_WIDTH_Pos);
    tmp |= (hdma->Init.mS_AddrInc << DMA_CHx_CTL_SINC_Pos);
    tmp |= (hdma->Init.mD_AddrInc << DMA_CHx_CTL_DINC_Pos);
    tmp |= (u64S_MasterSelect << DMA_CHx_CTL_SMS_Pos);
    tmp |= (u64D_MasterSelect << DMA_CHx_CTL_DMS_Pos);
    hdma->Instance->CH[hdma->Init.mChannel].CTL = tmp;

    tmp = 0;
    //set CFG2
    tmp |= (hdma->Init.mS_OutstandingRequestLimit << DMA_CHx_CFG2_SRC_OSR_LMT_Pos);
    tmp |= (hdma->Init.mD_OutstandingRequestLimit << DMA_CHx_CFG2_DST_OSR_LMT_Pos);
    tmp |= (hdma->Init.mChannelPriority << DMA_CHx_CFG2_CH_PRIOR_Pos);
    tmp |= (u64S_SoftwareOrHardwareHandshaking << DMA_CHx_CFG2_HS_SEL_SRC_Pos);
    tmp |= (u64D_SoftwareOrHardwareHandshaking << DMA_CHx_CFG2_HS_SEL_DST_Pos);
    tmp |= (hdma->Init.mTransferType_FlowControl << DMA_CHx_CFG2_TT_FC_Pos);
    tmp |= (hdma->Init.mS_Peripheral << DMA_CHx_CFG2_SRC_PER_Pos);
    tmp |= (hdma->Init.mD_Peripheral << DMA_CHx_CFG2_DST_PER_Pos);
    hdma->Instance->CH[hdma->Init.mChannel].CFG2 = tmp;
    tmp = 0;
    hdma->Instance->CH[hdma->Init.mChannel].AXIID = tmp;

//    hdma->Instance->C_INTSTATUS_EN = 0;
//    hdma->Instance->C_INTSIGNAL_EN = 0;
    __HAL_DMA_CHX_DISABLE_IT(hdma, DMA_CH_INT_ALL);
    /* Clear all interrupt flags */
    __HAL_DMA_CHX_CLEAR_ALL_IT_FLAG(hdma);
    /* enable channel. */
    if(hdma->Init.mEnable)
    {
        __HAL_DMA_CHX_ENABLE(hdma);
        /* Initialize the error code */
        hdma->ErrorCode = HAL_DMA_ERROR_NONE;
        /* Initialize the DMA state */
        hdma->State = HAL_DMA_STATE_BUSY;
    }
    else
    {
        __HAL_DMA_CHX_DISABLE(hdma);
        /* Initialize the error code */
        hdma->ErrorCode = HAL_DMA_ERROR_NONE;
        /* Initialize the DMA state */
        hdma->State = HAL_DMA_STATE_READY;
    }

    return HAL_OK;
}

/**
  * @brief  DeInitializes the DMA peripheral
  * @param  hdma pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA Stream.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_DeInit(DMA_HandleTypeDef *hdma)
{
    /* Check the parameters */
    assert_param(IS_DMA_ALL_INSTANCE(hdma->Instance));
    /* Check the DMA peripheral state */
    if(hdma->State == HAL_DMA_STATE_BUSY)
    {
        /* Return error status */
        return HAL_BUSY;
    }

    /* Check the parameters */
    assert_param(IS_DMA_STREAM_ALL_INSTANCE(hdma->Instance));

    /* Reset DMA Streamx Source address register */
    hdma->Instance->CH[hdma->Init.mChannel].SAR = 0U;
    /* Reset DMA Streamx Destination address register */
    hdma->Instance->CH[hdma->Init.mChannel].DAR = 0U;
    /* Reset DMA Streamx block-size register */
    hdma->Instance->CH[hdma->Init.mChannel].BLOCK_TS = 0U;
    hdma->Instance->CH[hdma->Init.mChannel].CTL = 0U;
    hdma->Instance->CH[hdma->Init.mChannel].CFG2 = 0U;
    hdma->Instance->CH[hdma->Init.mChannel].SWHSSRC = 0U;
    hdma->Instance->CH[hdma->Init.mChannel].SWHSDST = 0U;
    hdma->Instance->CH[hdma->Init.mChannel].AXIID = 0U;
    hdma->Instance->CH[hdma->Init.mChannel].SSTATAR = 0U;
    hdma->Instance->CH[hdma->Init.mChannel].DSTATAR = 0U;
    hdma->Instance->CH[hdma->Init.mChannel].INTSTATUS_EN |= 0xFFFFFFFFFFFFFFFFUL;
    hdma->Instance->CH[hdma->Init.mChannel].INTSIGNAL_EN |= 0xFFFFFFFFFFFFFFFFUL;
    hdma->Instance->CH[hdma->Init.mChannel].INTCLEAR = hdma->Instance->INTSTATUS;

    /* Clean all callbacks */
    hdma->XferCpltCallback = NULL;
    hdma->XferHalfCpltCallback = NULL;
    hdma->XferM1CpltCallback = NULL;
    hdma->XferM1HalfCpltCallback = NULL;
    hdma->XferErrorCallback = NULL;
    hdma->XferAbortCallback = NULL;

    /* Reset the error code */
    hdma->ErrorCode = HAL_DMA_ERROR_NONE;
    /* Reset the DMA state */
    hdma->State = HAL_DMA_STATE_RESET;
    /* Release Lock */
    __HAL_UNLOCK(hdma);

    return HAL_OK;
}

/**
  * @brief  Sets the DMA Transfer parameter.
  * @param  hdma       pointer to a DMA_HandleTypeDef structure that contains
  *                     the configuration information for the specified DMA Stream.
  * @param  SrcAddress The source memory Buffer address
  * @param  DstAddress The destination memory Buffer address
  * @param  DataLength The number programmed into BLOCK_TS field indicates the total number of data of width CHx_CTL.SRC_TR_WIDTH
  *                     to be transferred in a DMA block transfer
  * @retval HAL status
  */
static void DMA_SetConfig(DMA_HandleTypeDef *hdma, uint64_t SrcAddress, uint64_t DstAddress, uint32_t DataLength)
{
    hdma->Init.mS_Address = SrcAddress;
    hdma->Init.mD_Address = DstAddress;
    hdma->Init.mBlockSize = DataLength;
    /* set source address. */
    hdma->Instance->CH[hdma->Init.mChannel].SAR = SrcAddress;

    /* set destination address. */
    hdma->Instance->CH[hdma->Init.mChannel].DAR = DstAddress;

    /* set transfer size. Block Transfer Size = BLOCK_TS+1 */
    hdma->Instance->CH[hdma->Init.mChannel].BLOCK_TS = (DataLength > 1 ? DataLength - 1 : 0);
}

static uint32_t dma_pow(uint32_t data, uint16_t power)
{
    uint32_t retVal = 1;
    if(data == 0)
    {
        return 0;
    }
    if(power == 0)
    {
        return 1;
    }
    for (int i = 0; i < power; ++i )
    {
        retVal *= power;
    }
    return retVal*data;
}

static uint32_t DMA_Get_Buff_Length(uint64_t Width, uint32_t DataLength)
{
    switch(Width)
    {
    case DMA_TR_WIDTH_16bits:
        DataLength *= 2;
        break;
    case DMA_TR_WIDTH_32bits:
        DataLength *= 4;
        break;
    case DMA_TR_WIDTH_64bits:
        DataLength *= 8;
        break;
    case DMA_TR_WIDTH_128bits:
        DataLength *= 16;
        break;
    case DMA_TR_WIDTH_256bits:
        DataLength *= 32;
        break;
    case DMA_TR_WIDTH_512bits:
        DataLength *= 64;
        break;
    default: break;
    }
    return DataLength;
}

static void DMA_Flush_Inval_DCache(DMA_HandleTypeDef *hdma, uint64_t SrcAddress, uint64_t DstAddress, uint32_t DataLength)
{
    uint32_t *DCache_op_addr = NULL;
#if (defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U))
    if(hdma->Init.mTransferType_FlowControl == DMA_TT_MEM_TO_MEM_DMAC)
    {
        if(hdma->Init.mS_AddrInc == DMA_INCREMENTAL)
        {
            DCache_op_addr = (uint32_t *)(uint32_t)SrcAddress;
            /* Flush and invalidate Cache by addr */
            ccm_FlushInvalidateDCache_by_Addr(DCache_op_addr, DMA_Get_Buff_Length(hdma->Init.mS_TransferWidth, DataLength));
        }
        if(hdma->Init.mD_AddrInc == DMA_INCREMENTAL)
        {
            DCache_op_addr = (uint32_t *)(uint32_t)DstAddress;
            /* Flush and invalidate Cache by addr */
            ccm_FlushInvalidateDCache_by_Addr(DCache_op_addr, DMA_Get_Buff_Length(hdma->Init.mD_TransferWidth, DataLength));
        }
    }
    else if(hdma->Init.mTransferType_FlowControl == DMA_TT_MEM_TO_PER_DMAC)
    {
        if(hdma->Init.mS_AddrInc == DMA_INCREMENTAL)
        {
            DCache_op_addr = (uint32_t *)(uint32_t)SrcAddress;
            /* Flush and invalidate Cache by addr */
            ccm_FlushInvalidateDCache_by_Addr(DCache_op_addr, DMA_Get_Buff_Length(hdma->Init.mS_TransferWidth, DataLength));
        }
    }
    else if(hdma->Init.mTransferType_FlowControl == DMA_TT_PER_TO_MEM_DMAC)
    {
        if(hdma->Init.mD_AddrInc == DMA_INCREMENTAL)
        {
            DCache_op_addr = (uint32_t *)(uint32_t)DstAddress;
            /* Flush and invalidate Cache by addr */
            ccm_FlushInvalidateDCache_by_Addr(DCache_op_addr, DMA_Get_Buff_Length(hdma->Init.mD_TransferWidth, DataLength));
        }
    }
#endif
}

/**
  * @brief  Starts the DMA Transfer.
  * @param  hdma       pointer to a DMA_HandleTypeDef structure that contains
  *                     the configuration information for the specified DMA Stream.
  * @param  SrcAddress The source memory Buffer address
  * @param  DstAddress The destination memory Buffer address
  * @param  DataLength The length of data to be transferred from source to destination
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_Start(DMA_HandleTypeDef *hdma, uint64_t SrcAddress, uint64_t DstAddress, uint32_t DataLength)
{
    HAL_StatusTypeDef status = HAL_OK;

    /* Check the parameters */
    assert_param(IS_DMA_ALL_INSTANCE(hdma->Instance));
    assert_param(IS_DMA_BUFFER_SIZE(DataLength));

    /* Process locked */
    __HAL_LOCK(hdma);

    if(HAL_DMA_STATE_READY == hdma->State)
    {
        /* Change DMA peripheral state */
        hdma->State = HAL_DMA_STATE_BUSY;

        /* Initialize the error code */
        hdma->ErrorCode = HAL_DMA_ERROR_NONE;

        /* Configure the source, destination address and the data length */
        DMA_SetConfig(hdma, SrcAddress, DstAddress, DataLength);

#if(defined DMA_FLUSH_INVALIDATE_DCACHE_ALL_EN && DMA_FLUSH_INVALIDATE_DCACHE_ALL_EN)
        ccm_FlushInvalidateDCache();
#else
        /* Flush and Invalidate Cache */
        DMA_Flush_Inval_DCache(hdma, SrcAddress, DstAddress, DataLength);
#endif
        /* Enable the Peripheral */
        __HAL_DMA_CHX_ENABLE(hdma);
    }
    else
    {
        /* Process unlocked */
        __HAL_UNLOCK(hdma);

        /* Return error status */
        status = HAL_BUSY;
    }
    return status;
}

/**
  * @brief  Start the DMA Transfer with interrupt enabled.
  * @param  hdma       pointer to a DMA_HandleTypeDef structure that contains
  *                     the configuration information for the specified DMA Stream.
  * @param  SrcAddress The source memory Buffer address
  * @param  DstAddress The destination memory Buffer address
  * @param  DataLength The length of data to be transferred from source to destination
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_Start_IT(DMA_HandleTypeDef *hdma, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength)
{
    HAL_StatusTypeDef status = HAL_OK;
    /* Check the parameters */
    assert_param(IS_DMA_ALL_INSTANCE(hdma->Instance));
    assert_param(IS_DMA_BUFFER_SIZE(DataLength));

    /* Process locked */
    __HAL_LOCK(hdma);

    if(HAL_DMA_STATE_READY == hdma->State)
    {
        /* Change DMA peripheral state */
        hdma->State = HAL_DMA_STATE_BUSY;

        /* Initialize the error code */
        hdma->ErrorCode = HAL_DMA_ERROR_NONE;

        /* Configure the source, destination address and the data length */
        DMA_SetConfig(hdma, (uint64_t)SrcAddress, (uint64_t)DstAddress, DataLength);

        /* Clear all interrupt flags at correct offset within the register */
        __HAL_DMA_CHX_CLEAR_ALL_IT_FLAG(hdma);
        __HAL_DMA_CHX_ENABLE_IT(hdma, DMA_CH_INT_DMA_TFR_DONE | DMA_CH_INT_BLOCK_TFR_DONE);

        /* Flush and Invalidate Cache */
#if(defined DMA_FLUSH_INVALIDATE_DCACHE_ALL_EN && DMA_FLUSH_INVALIDATE_DCACHE_ALL_EN)
        ccm_FlushInvalidateDCache();
#else
        DMA_Flush_Inval_DCache(hdma, SrcAddress, DstAddress, DataLength);
#endif

        /* Enable the Peripheral */
        __HAL_DMA_CHX_ENABLE(hdma);
    }
    else
    {
        /* Process unlocked */
        __HAL_UNLOCK(hdma);

        /* Return error status */
        status = HAL_BUSY;
    }

    return status;
}

/**
  * @brief  Aborts the DMA Transfer.
  * @param  hdma   pointer to a DMA_HandleTypeDef structure that contains
  *                 the configuration information for the specified DMA Stream.
  *
  * @note  After disabling a DMA Stream, a check for wait until the DMA Stream is
  *        effectively disabled is added. If a Stream is disabled
  *        while a data transfer is ongoing, the current data will be transferred
  *        and the Stream will be effectively disabled only after the transfer of
  *        this single data is finished.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_Abort(DMA_HandleTypeDef *hdma)
{
    /* Check the parameters */
    assert_param(IS_DMA_ALL_INSTANCE(hdma->Instance));
    uint32_t tickstart = HAL_GetTick();

    if(hdma->State != HAL_DMA_STATE_BUSY)
    {
        hdma->ErrorCode = HAL_DMA_ERROR_NO_XFER;

        /* Process Unlocked */
        __HAL_UNLOCK(hdma);

        return HAL_ERROR;
    }
    else
    {
        /* Disable all the transfer interrupts */
        hdma->Instance->CH[hdma->Init.mChannel].INTSTATUS_EN  = 0x0UL;
        //错误中断失能
        if(__HAL_DMA_CHX_GET_IT_FLAG(hdma, DMA_CH_INT_CH_ABORTED))
        {
            hdma->Instance->CH[hdma->Init.mChannel].INTCLEAR &= ~(DMA_CHx_INTCLEAR_CH_ABORTED_IntStat);
        }

        /* Disable the stream */
        __HAL_DMA_CHX_DISABLE(hdma);

        /* Check if the DMA Stream is effectively disabled */
        while(__HAL_DMA_CHX_IS_ENABLE(hdma))
        {
            /* Check for the Timeout */
            if((HAL_GetTick() - tickstart) > HAL_TIMEOUT_DMA_ABORT)
            {
                /* Update error code */
                hdma->ErrorCode = HAL_DMA_ERROR_TIMEOUT;

                /* Process Unlocked */
                __HAL_UNLOCK(hdma);

                /* Change the DMA state */
                hdma->State = HAL_DMA_STATE_TIMEOUT;

                return HAL_TIMEOUT;
            }
        }

        /* Clear all interrupt flags at correct offset within the register */
        hdma->Instance->CH[hdma->Init.mChannel].INTCLEAR = 0;

        /* Process Unlocked */
        __HAL_UNLOCK(hdma);

        /* Change the DMA state*/
        hdma->State = HAL_DMA_STATE_READY;
    }
    return HAL_OK;
}

/**
  * @brief  Aborts the DMA Transfer in Interrupt mode.
  * @param  hdma   pointer to a DMA_HandleTypeDef structure that contains
  *                 the configuration information for the specified DMA Stream.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_Abort_IT(DMA_HandleTypeDef *hdma)
{
    /* Check the parameters */
    assert_param(IS_DMA_ALL_INSTANCE(hdma->Instance));
    if(hdma->State != HAL_DMA_STATE_BUSY)
    {
        hdma->ErrorCode = HAL_DMA_ERROR_NO_XFER;
        return HAL_ERROR;
    }
    else
    {
        hdma->State = HAL_DMA_STATE_ABORT;
        /* Disable all the transfer interrupts */
        hdma->Instance->CH[hdma->Init.mChannel].INTSTATUS_EN  = 0x0UL;
        //错误中断失能
        if(__HAL_DMA_CHX_GET_IT_FLAG(hdma, DMA_CH_INT_CH_ABORTED))
        {
            hdma->Instance->CH[hdma->Init.mChannel].INTCLEAR &= ~(DMA_CHx_INTCLEAR_CH_ABORTED_IntStat);
        }
        /* Disable the stream */
        __HAL_DMA_CHX_DISABLE(hdma);
        /* Check if the DMA Stream is effectively disabled */
        while(__HAL_DMA_CHX_IS_ENABLE(hdma));
        /* Clear all interrupt flags at correct offset within the register */
        hdma->Instance->CH[hdma->Init.mChannel].INTCLEAR = 0;
        /* Change the DMA state*/
        hdma->State = HAL_DMA_STATE_READY;
        /* Process Unlocked */
        __HAL_UNLOCK(hdma);
    }
    return HAL_OK;
}

/**
  * @brief  Register callbacks
  * @param  hdma                 pointer to a DMA_HandleTypeDef structure that contains
  *                               the configuration information for the specified DMA Stream.
  * @param  CallbackID           User Callback identifer
  *                               a DMA_HandleTypeDef structure as parameter.
  * @param  pCallback            pointer to private callbacsk function which has pointer to
  *                               a DMA_HandleTypeDef structure as parameter.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_RegisterCallback(DMA_HandleTypeDef *hdma, HAL_DMA_CallbackIDTypeDef CallbackID, void (* pCallback)(DMA_HandleTypeDef *_hdma))
{
    HAL_StatusTypeDef status = HAL_OK;
    /* Check the parameters */
    assert_param(IS_DMA_ALL_INSTANCE(hdma->Instance));

    /* Process locked */
    __HAL_LOCK(hdma);

    if(HAL_DMA_STATE_READY == hdma->State)
    {
        switch (CallbackID)
        {
        case  HAL_DMA_XFER_CPLT_CB_ID:
            hdma->XferCpltCallback = pCallback;
            break;

        case  HAL_DMA_XFER_HALFCPLT_CB_ID:
            hdma->XferHalfCpltCallback = pCallback;
            break;

        case  HAL_DMA_XFER_M1CPLT_CB_ID:
            hdma->XferM1CpltCallback = pCallback;
            break;

        case  HAL_DMA_XFER_M1HALFCPLT_CB_ID:
            hdma->XferM1HalfCpltCallback = pCallback;
            break;

        case  HAL_DMA_XFER_ERROR_CB_ID:
            hdma->XferErrorCallback = pCallback;
            break;

        case  HAL_DMA_XFER_ABORT_CB_ID:
            hdma->XferAbortCallback = pCallback;
            break;

        default:
            break;
        }
    }
    else
    {
        /* Return error status */
        status =  HAL_ERROR;
    }

    /* Release Lock */
    __HAL_UNLOCK(hdma);

    return status;
}

/**
  * @brief  UnRegister callbacks
  * @param  hdma                 pointer to a DMA_HandleTypeDef structure that contains
  *                               the configuration information for the specified DMA Stream.
  * @param  CallbackID           User Callback identifer
  *                               a HAL_DMA_CallbackIDTypeDef ENUM as parameter.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DMA_UnRegisterCallback(DMA_HandleTypeDef *hdma, HAL_DMA_CallbackIDTypeDef CallbackID)
{
    HAL_StatusTypeDef status = HAL_OK;
    /* Check the parameters */
    assert_param(IS_DMA_ALL_INSTANCE(hdma->Instance));

    /* Process locked */
    __HAL_LOCK(hdma);

    if(HAL_DMA_STATE_READY == hdma->State)
    {
        switch (CallbackID)
        {
        case  HAL_DMA_XFER_CPLT_CB_ID:
            hdma->XferCpltCallback = NULL;
            break;

        case  HAL_DMA_XFER_HALFCPLT_CB_ID:
            hdma->XferHalfCpltCallback = NULL;
            break;

        case  HAL_DMA_XFER_M1CPLT_CB_ID:
            hdma->XferM1CpltCallback = NULL;
            break;

        case  HAL_DMA_XFER_M1HALFCPLT_CB_ID:
            hdma->XferM1HalfCpltCallback = NULL;
            break;

        case  HAL_DMA_XFER_ERROR_CB_ID:
            hdma->XferErrorCallback = NULL;
            break;

        case  HAL_DMA_XFER_ABORT_CB_ID:
            hdma->XferAbortCallback = NULL;
            break;

        case   HAL_DMA_XFER_ALL_CB_ID:
            hdma->XferCpltCallback = NULL;
            hdma->XferHalfCpltCallback = NULL;
            hdma->XferM1CpltCallback = NULL;
            hdma->XferM1HalfCpltCallback = NULL;
            hdma->XferErrorCallback = NULL;
            hdma->XferAbortCallback = NULL;
            break;

        default:
            status = HAL_ERROR;
            break;
        }
    }
    else
    {
        status = HAL_ERROR;
    }

    /* Release Lock */
    __HAL_UNLOCK(hdma);

    return status;
}

/**
  * @brief  Returns the DMA state.
  * @param  hdma pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA Stream.
  * @retval HAL state
  */
HAL_DMA_StateTypeDef HAL_DMA_GetState(DMA_HandleTypeDef *hdma)
{
    /* Check the parameters */
    assert_param(IS_DMA_ALL_INSTANCE(hdma->Instance));
    return hdma->State;
}

/**
  * @brief  Return the DMA error code
  * @param  hdma  pointer to a DMA_HandleTypeDef structure that contains
  *              the configuration information for the specified DMA Stream.
  * @retval DMA Error Code
  */
uint32_t HAL_DMA_GetError(DMA_HandleTypeDef *hdma)
{
    /* Check the parameters */
    assert_param(IS_DMA_ALL_INSTANCE(hdma->Instance));
    return hdma->ErrorCode;
}
__WEAK void HAL_DMA_TxCpltCallback(DMA_HandleTypeDef * hdma)
{
    UNUSED(hdma);
}

/**
  * @brief  Handles DMA interrupt request.
  * @param  hdma pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA Stream.
  * @retval None
  */
void HAL_DMA_IRQHandler(DMA_HandleTypeDef *hdma)
{
    __IO uint32_t count = 0U;
    uint32_t tmpisr = hdma->Instance->INTSTATUS;
    /* Transfer Error Interrupt management **************************************/
    /* FIFO Error Interrupt management ******************************************/
    /* Direct Mode Error Interrupt management ***********************************/
    /* Transfer Complete Interrupt management ***********************************/
    if((__HAL_DMA_CHX_GET_IT_SOURCE(hdma, DMA_CH_INT_DMA_TFR_DONE) != RESET && __HAL_DMA_CHX_GET_IT_FLAG(hdma, DMA_CH_INT_DMA_TFR_DONE) != RESET)
    || (__HAL_DMA_CHX_GET_IT_SOURCE(hdma, DMA_CH_INT_BLOCK_TFR_DONE) != RESET && __HAL_DMA_CHX_GET_IT_FLAG(hdma, DMA_CH_INT_BLOCK_TFR_DONE) != RESET))
    {
        /* Disable the stream */
        __HAL_DMA_CHX_DISABLE(hdma);
        /* Clear the transfer complete flag */
        __HAL_DMA_CHX_CLEAR_IT_FLAG(hdma, DMA_CH_INT_DMA_TFR_DONE);
        __HAL_DMA_CHX_CLEAR_IT_FLAG(hdma, DMA_CH_INT_BLOCK_TFR_DONE);
        if(HAL_DMA_STATE_ABORT == hdma->State)
        {
            /* Disable all the transfer interrupts */
            __HAL_DMA_CHX_CLEAR_ALL_IT_FLAG(hdma);
            /* Process Unlocked */
            __HAL_UNLOCK(hdma);
            /* Change the DMA state */
            hdma->State = HAL_DMA_STATE_READY;
            if(hdma->XferAbortCallback != NULL)
            {
                hdma->XferAbortCallback(hdma);
            }
            return;
        }
        /* Process Unlocked */
        __HAL_UNLOCK(hdma);
        /* Change the DMA state */
        hdma->State = HAL_DMA_STATE_READY;
        if(hdma->XferCpltCallback != NULL)
        {
            /* Transfer complete callback */
            hdma->XferCpltCallback(hdma);
        }
    }

//    for(int i=0; i<1000; i++)
//    {
//        __NOP();
//    }

    /* manage error case */
    if(hdma->ErrorCode != HAL_DMA_ERROR_NONE)
    {
        if((hdma->ErrorCode & HAL_DMA_ERROR_TE) != RESET)
        {
            hdma->State = HAL_DMA_STATE_ABORT;

            /* Disable the stream */
            __HAL_DMA_CHX_DISABLE(hdma);

            /* Process Unlocked */
            __HAL_UNLOCK(hdma);

            /* Change the DMA state */
            hdma->State = HAL_DMA_STATE_READY;
        }

        if(hdma->XferErrorCallback != NULL)
        {
            /* Transfer error callback */
            hdma->XferErrorCallback(hdma);
        }
    }
}

#endif /* HAL_DMA_MODULE_ENABLED */
