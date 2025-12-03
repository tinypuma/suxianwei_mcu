/**
  ******************************************************************************
  * @file    gc9005_hal_dma.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-08
  * @brief   This file contains all the functions prototypes for the DMA
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_DMA_H__
#define __GC9005_HAL_DMA_H__

#ifdef cplusplus
extern C{
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_DMA_MODULE_ENABLED

typedef struct
{
    uint64_t mChannel;                           /*!< Specifies the channel used for the specified stream.
                                                        This parameter can be a value of @ref DMA_Channel_selection <0~DMA_NUM_CHANNELS>*/
    uint64_t mS_Address;                         /*!< Specifies Source Address.             */
    uint64_t mD_Address;                         /*!< Specifies Destination Address.        */
    uint64_t mBlockSize;                         /*!< Specifies the Block Transfer Size.
                                                        DataLength The number programmed into BLOCK_TS field indicates the total number of data
                                                        of width this.mS_TransferWidth to be transferred in a DMA block transfer
                                                        This parameter can be a value of [1 ~ 1024] */
    uint64_t mS_TransferWidth;                   /*!< Specifies the Source data width.
                                                        This parameter can be a value of @ref enum DMA_TRANSFER_DAT_WIDTH_Enum */
    uint64_t mD_TransferWidth;                   /*!< Specifies the Destination data width.
                                                        This parameter can be a value of @ref enum DMA_TRANSFER_DAT_WIDTH_Enum */
    uint64_t mS_BurstTransactionLen;             /*!< Specifies the Source Burst Transaction Length.
                                                        This parameter can be a value of @ref enum DMA_BURST_MSIZE_Enum */
    uint64_t mD_BurstTransactionLen;             /*!< Specifies the Destination Burst Transaction Length.
                                                        This parameter can be a value of @ref enum DMA_BURST_MSIZE_Enum */
    uint64_t mSBurstLength_EN;                   /*!< Specifies the Source Burst Length Enable.
                                                        This parameter can be a value of @ref enum DMA_En_Enum */
    uint64_t mDBurstLength_EN;                   /*!< Specifies the Destination Burst Length Enable.
                                                        This parameter can be a value of @ref enum DMA_En_Enum */
    uint64_t mSBurstLength;                      /*!< Specifies the Source Burst Length.
                                                        This parameter can be a value of [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH] */
    uint64_t mDBurstLength;                      /*!< Specifies the Destination Burst Length.
                                                        This parameter can be a value of [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH] */
    uint64_t mS_AddrInc;                         /*!< Specifies the Source address register should be incremented or not.
                                                        This parameter can be a value of @ref enum DMA_Inc_Mode_Enum          */
    uint64_t mD_AddrInc;                         /*!< Specifies the Destination address register should be incremented or not.
                                                        This parameter can be a value of @ref enum DMA_Inc_Mode_Enum          */
    uint64_t mNonPostedLastWrite_EN;             /*!< Specifies Non Posted Last Write Enable，This bit decides whether posted writes can be used throughout the block transfer.
                                                        This parameter can be a value of @ref enum DMA_En_Enum          */
    uint64_t mChannelPriority;                   /*!< Specifies Channel Priority.
                                                        This parameter can be a value of [0 ~ DMAX_NUM_CHANNELS-1]          */
    uint64_t mTransferType_FlowControl;          /*!< Specifies Transfer Type and Flow Control.Flow Control can be assigned to the DW_axi_dmac, the source peripheral, or hte destination peripheral.
                                                        The following transfer types are supported.
                                                        ■ Memory to Memory
                                                        ■ Memory to Peripheral
                                                        ■ Peripheral to Memory
                                                        ■ Peripheral to Peripheral
                                                        This parameter can be a value of @ref enum DMA_TT_FC_Enum          */
    uint64_t mS_Peripheral;                      /*!< Specifies Assigns a hardware handshaking interface (0 - DMAX_NUM_HS_IF-1) to the source of Channelx if the
                                                        CHx_CFG.HS_SEL_SRC field is 0; otherwise, this field is ignored.
                                                        This parameter can be a value of [0 ~ DMAX_NUM_HS_IF]          */
    uint64_t mD_Peripheral;                      /*!< Specifies Assigns a hardware handshaking interface (0 - DMAX_NUM_HS_IF-1) to the destination of Channelx if the
                                                        CHx_CFG.HS_SEL_DST field is 0; otherwise, this field is ignored.
                                                        This parameter can be a value of @ref DMA_HS_selection          */
    uint64_t mS_OutstandingRequestLimit;         /*!< Specifies Source Outstanding Request Limit.
                                                        This parameter can be a value of @ref [0~DMA_OUTSTANDING_REQUEST_LIMIT_MAX]          */
    uint64_t mD_OutstandingRequestLimit;         /*!< Specifies Destination Outstanding Request Limit.
                                                        This parameter can be a value of @ref [0~DMA_OUTSTANDING_REQUEST_LIMIT_MAX]          */
    uint64_t mS_MultiBlk_Type;                   /*!< Specifies the Source Burst Length Enable.
                                                        This parameter can be a value of @ref enum DMA_MultiBlk_Enum */
    uint64_t mD_MultiBlk_Type;                   /*!< Specifies the Destination Burst Length Enable.
                                                        This parameter can be a value of @ref enum DMA_MultiBlk_Enum */
    uint64_t mEnable;                            /*!< This bit is used to enable the DW_axi_dmac Channel-x.
                                                        This parameter can be a value of @ref enum DMA_En_Enum          */
} DMAChannel_InitTypeDef;

/**
  * @brief  HAL DMA State structures definition
  */
typedef enum
{
    HAL_DMA_STATE_RESET             = 0x00U,  /*!< DMA not yet initialized or disabled */
    HAL_DMA_STATE_READY             = 0x01U,  /*!< DMA initialized and ready for use   */
    HAL_DMA_STATE_BUSY              = 0x02U,  /*!< DMA process is ongoing              */
    HAL_DMA_STATE_TIMEOUT           = 0x03U,  /*!< DMA timeout state                   */
    HAL_DMA_STATE_ERROR             = 0x04U,  /*!< DMA error state                     */
    HAL_DMA_STATE_ABORT             = 0x05U,  /*!< DMA Abort state                     */
}HAL_DMA_StateTypeDef;

#define DMA_MAX_VALUE_OF_AXI_BURST_LEN              (16)
#define DMA_MAX_VALUE_OF_BURST_TRANSACTION_SIZE     (0x03)

#define DMA_OUTSTANDING_REQUEST_LIMIT_MAX           (15)
enum DMA_En_Enum
{
    DMA_DISABLE = 0x0ULL,
    DMA_ENABLE = 0x1ULL,
};
enum DMA_MultiBlk_Enum
{
    DMA_CONTIGUOUS = 0x0ULL,
    DMA_RELOAD,
    DMA_SHADOW_REGISTER,
    DMA_LINKED_LIST,
};

//DINC select and SINC select
enum DMA_Inc_Mode_Enum
{
    DMA_INCREMENTAL = 0x0ULL,
    DMA_FIXED = 0x1ULL,
};

//DMS select and SMS select
enum DMA_Master_Select_Enum
{
    DMA_AXIMaster1 = 0x0ULL,// Linked Memory Address
    DMA_AXIMaster2 = 0x1ULL,// Linked Peripheral Address
};

//Channel Lock Level
enum
{
    DMA_OverCompleteDMATransfer = 0x0ULL,
    DMA_OverDMABlockTransfer = 0x1ULL,
};
//Handshaking type select
enum DMA_Handshaking_Enum
{
     DMA_HardwareHandshaking = 0x0ULL,
     DMA_SoftwareHandshaking = 0x1ULL,
};
//Transfer Type and Flow Control select
#define DMA_TT_MEM_TO_MEM_DMAC  0x0ULL
#define DMA_TT_MEM_TO_PER_DMAC  0x1ULL
#define DMA_TT_PER_TO_MEM_DMAC  0x2ULL
#define DMA_TT_PER_TO_PER_DMAC  0x3ULL
#define DMA_TT_PER_TO_MEM_SRC   0x4ULL
#define DMA_TT_PER_TO_PER_SRC   0x5ULL
#define DMA_TT_MEM_TO_PER_DST   0x6ULL
#define DMA_TT_PER_TO_PER_DST   0x7ULL


#define DMA_DATA_ITEM_1      0x0ULL
#define DMA_DATA_ITEMS_4     0x1ULL
#define DMA_DATA_ITEMS_8     0x2ULL
#define DMA_DATA_ITEMS_16    0x3ULL
#define DMA_DATA_ITEMS_32    0x4ULL
#define DMA_DATA_ITEMS_64    0x5ULL
#define DMA_DATA_ITEMS_128   0x6ULL
#define DMA_DATA_ITEMS_256   0x7ULL
#define DMA_DATA_ITEMS_512   0x8ULL
#define DMA_DATA_ITEMS_1024  0x9ULL


//Distination Transfer Width select and Source Transfer Width select
//map to AXI bus awsize and AXI bus arsize.
#define DMA_TR_WIDTH_8bits    0x0ULL
#define DMA_TR_WIDTH_16bits   0x1ULL
#define DMA_TR_WIDTH_32bits   0x2ULL
#define DMA_TR_WIDTH_64bits   0x3ULL
#define DMA_TR_WIDTH_128bits  0x4ULL
#define DMA_TR_WIDTH_256bits  0x5ULL
#define DMA_TR_WIDTH_512bits  0x6ULL

/** @defgroup DMA_Channel_selection DMA Channel selection
  * @brief    DMA channel selection
  */
#define DMA_CHANNEL0                 0x00ULL    /*!< DMA Channel 0 */
#define DMA_CHANNEL1                 0x01ULL    /*!< DMA Channel 1 */
#define DMA_CHANNEL2                 0x02ULL    /*!< DMA Channel 2 */
#define DMA_CHANNEL3                 0x03ULL    /*!< DMA Channel 3 */
#define DMA_CHANNEL4                 0x04ULL    /*!< DMA Channel 4 */
#define DMA_CHANNEL5                 0x05ULL    /*!< DMA Channel 5 */
#define DMA_CHANNEL6                 0x06ULL    /*!< DMA Channel 6 */
#define DMA_CHANNEL7                 0x07ULL    /*!< DMA Channel 7 */

#define DMA_NUM_CHANNELS                    (7ULL)
#define CH_EN_WE_OFFSET                     (8ULL)
#define DMA_MAX_CHANNEL_PRIORITY            (DMA_NUM_CHANNELS)
#define DMA_MIN_CHANNEL_PRIORITY            (0ULL)

#ifndef DMA_NUMBER_OF_HARDWARE_HS_INTERFACE
#define DMA_NUMBER_OF_HARDWARE_HS_INTERFACE (58ULL)
#endif
#define DMAX_NUM_HS_IF                      DMA_NUMBER_OF_HARDWARE_HS_INTERFACE

#define DMAX_CHx_MAX_AMBA_BURST_LENGTH      (16ULL)
#ifndef DMA_MAX_VALUE_OF_BLOCK_SIZE
#define DMA_MAX_VALUE_OF_BLOCK_SIZE         (1024ULL)
#endif
#define IS_DMA_BUFFER_SIZE(SIZE)            (((SIZE) > 0x00ULL) && ((SIZE) <= DMA_MAX_VALUE_OF_BLOCK_SIZE))

/** @defgroup DMA_Error_Code DMA Error Code
  * @brief    DMA Error Code
  */
#define HAL_DMA_ERROR_NONE            0x00000000U    /*!< No error                               */
#define HAL_DMA_ERROR_TE              0x00000001U    /*!< Transfer error                         */
#define HAL_DMA_ERROR_FE              0x00000002U    /*!< FIFO error                             */
#define HAL_DMA_ERROR_DME             0x00000004U    /*!< Direct Mode error                      */
#define HAL_DMA_ERROR_TIMEOUT         0x00000020U    /*!< Timeout error                          */
#define HAL_DMA_ERROR_PARAM           0x00000040U    /*!< Parameter error                        */
#define HAL_DMA_ERROR_NO_XFER         0x00000080U    /*!< Abort requested with no Xfer ongoing   */
#define HAL_DMA_ERROR_NOT_SUPPORTED   0x00000100U    /*!< Not supported mode                     */
/**
  * @brief  DMA handle Structure definition
  */
typedef struct __DMA_HandleTypeDef
{
    DMA_TypeDef                *Instance;                                                        /*!< Register base address                       */
    DMAChannel_InitTypeDef     Init;                                                             /*!< DMA communication parameters                */
    HAL_LockTypeDef            Lock;                                                             /*!< DMA locking object                          */
    __IO HAL_DMA_StateTypeDef  State;                                                            /*!< DMA transfer state                          */
    void                       *Parent;                                                          /*!< Parent object state                         */
    void                       (* XferCpltCallback)(struct __DMA_HandleTypeDef * hdma);          /*!< DMA transfer complete callback              */
    void                       (* XferHalfCpltCallback)(struct __DMA_HandleTypeDef * hdma);      /*!< DMA Half transfer complete callback         */
    void                       (* XferM1CpltCallback)(struct __DMA_HandleTypeDef * hdma);        /*!< DMA transfer complete Memory1 callback      */
    void                       (* XferM1HalfCpltCallback)(struct __DMA_HandleTypeDef * hdma);    /*!< DMA transfer Half complete Memory1 callback */
    void                       (* XferErrorCallback)(struct __DMA_HandleTypeDef * hdma);         /*!< DMA transfer error callback                 */
    void                       (* XferAbortCallback)(struct __DMA_HandleTypeDef * hdma);         /*!< DMA transfer Abort callback                 */
    __IO uint32_t              ErrorCode;                                                        /*!< DMA Error code                              */
}DMA_HandleTypeDef;
/**
  * @brief  HAL DMA Error Code structure definition
  */
typedef enum
{
    HAL_DMA_XFER_CPLT_CB_ID         = 0x00U,  /*!< Full transfer     */
    HAL_DMA_XFER_HALFCPLT_CB_ID     = 0x01U,  /*!< Half Transfer     */
    HAL_DMA_XFER_M1CPLT_CB_ID       = 0x02U,  /*!< M1 Full Transfer  */
    HAL_DMA_XFER_M1HALFCPLT_CB_ID   = 0x03U,  /*!< M1 Half Transfer  */
    HAL_DMA_XFER_ERROR_CB_ID        = 0x04U,  /*!< Error             */
    HAL_DMA_XFER_ABORT_CB_ID        = 0x05U,  /*!< Abort             */
    HAL_DMA_XFER_ALL_CB_ID          = 0x06U   /*!< All               */
}HAL_DMA_CallbackIDTypeDef;

enum DMA_INT_Source
{
    //CHx_INT
    DMA_CH_INT_ALL                  = 0x00000000FFFFFFFFUL,
    DMA_CH_INT_CH_ABORTED           = DMA_CHx_INT_CH_ABORTED_IntStat,
    DMA_CH_INT_CH_DISABLED          = DMA_CHx_INT_CH_DISABLED_IntStat,
    DMA_CH_INT_CH_SUSPENDED         = DMA_CHx_INT_CH_SUSPENDED_IntStat,
    DMA_CH_INT_CH_SRC_SUSPENDED     = DMA_CHx_INT_CH_SRC_SUSPENDED_IntStat,
    DMA_CH_INT_CH_LOCK_CLEARED      = DMA_CHx_INT_CH_LOCK_CLEARED_IntStat,
    DMA_CH_INT_SLVIF_WRONHOLD_ERR   = DMA_CHx_INT_SLVIF_WRONHOLD_ERR_IntStat,
    DMA_CH_INT_SLVIF_WRONCHEN_ERR   = DMA_CHx_INT_SLVIF_WRONCHEN_ERR_IntStat,
    DMA_CH_INT_SLVIF_RD2RWO_ERR     = DMA_CHx_INT_SLVIF_RD2RWO_ERR_IntStat,
    DMA_CH_INT_SLVIF_WR2RO_ERR      = DMA_CHx_INT_SLVIF_WR2RO_ERR_IntStat,
    DMA_CH_INT_SLVIF_DEC_ERR        = DMA_CHx_INT_SLVIF_DEC_ERR_IntStat,
    DMA_CH_INT_DST_SLV_ERR          = DMA_CHx_INT_DST_SLV_ERR_IntStat,
    DMA_CH_INT_SRC_SLV_ERR          = DMA_CHx_INT_SRC_SLV_ERR_IntStat,
    DMA_CH_INT_DST_DEC_ERR          = DMA_CHx_INT_DST_DEC_ERR_IntStat,
    DMA_CH_INT_SRC_DEC_ERR          = DMA_CHx_INT_SRC_DEC_ERR_IntStat,
    DMA_CH_INT_DST_TRANSCOMP        = DMA_CHx_INT_DST_TRANSCOMP_IntStat,
    DMA_CH_INT_SRC_TRANSCOMP        = DMA_CHx_INT_SRC_TRANSCOMP_IntStat,
    DMA_CH_INT_DMA_TFR_DONE         = DMA_CHx_INT_DMA_TFR_DONE_IntStat,
    DMA_CH_INT_BLOCK_TFR_DONE       = DMA_CHx_INT_BLOCK_TFR_DONE_IntStat,
};
/**
  * @brief  Enable the specified DMA Stream.
  * @param  hdma DMA handle
  * @retval None
  */
static inline void __HAL_DMA_CHX_ENABLE(DMA_HandleTypeDef *hdma)
{
    hdma->Instance->CH_EN |= (0x1UL << (hdma->Init.mChannel+CH_EN_WE_OFFSET) | 0x1UL << (hdma->Init.mChannel));
}
/**
  * @brief  Disable the specified DMA Stream.
  * @param  hdma DMA handle
  * @retval None
  */
static inline void __HAL_DMA_CHX_DISABLE(DMA_HandleTypeDef *hdma)
{
    uint64_t tempreg = hdma->Instance->CH_EN & ~(0x1UL << (hdma->Init.mChannel));
    tempreg |= 0x1UL << (hdma->Init.mChannel+CH_EN_WE_OFFSET);
    hdma->Instance->CH_EN = tempreg;
}
static inline bool __HAL_DMA_CHX_IS_ENABLE(DMA_HandleTypeDef *hdma)
{
    return ((hdma->Instance->CH_EN & (0x1UL << hdma->Init.mChannel)) != RESET);
}
/**
  * @brief  Returns the number of remaining data units in the current DMAy Streamx transfer.
  * @param  __HANDLE__ DMA handle
  * @retval The number of remaining data units in the current DMA Stream transfer.
  */
static inline bool __HAL_DMA_CHX_GET_COUNTER(DMA_HandleTypeDef *hdma)
{
    return ((hdma->Instance->CH[hdma->Init.mChannel].BLOCK_TS & 0x3FFFFF) - (hdma->Instance->CH[hdma->Init.mChannel].STATUS & 0x3FFFFF));
}
#define __HAL_DMA_GET_IT_STATUS(__HANDLE__, __CHANEEL__) (((__HANDLE__)->Instance->INTSTATUS & (0x01UL << __CHANEEL__)))
#define __HAL_DMA_GET_IT_STATUS_COM(__HANDLE__, IT_MASK) (((__HANDLE__)->Instance->C_INTSTATUS & IT_MASK) == IT_MASK)
#define __HAL_DMA_CLEAR_IT_STATUS_COM(__HANDLE__, IT_MASK) ((__HANDLE__)->Instance->C_INTCLEAR |= IT_MASK)
/**
  * @brief  Check whether the specified DMA Stream interrupt is enabled or disabled.
  * @param  __HANDLE__ DMA handle
  * @param  __INTERRUPT__ specifies the DMA interrupt source to check.
  *         This parameter can be one of the following values: enum DMA_INT_Source
  *            @arg DMA_CH_INT_ALL：All Status
  *            @arg DMA_CH_INT_CH_DISABLED：Channel Disabled Status.
  *            @arg DMA_CH_INT_CH_SUSPENDED：Channel Suspended Status.
  *            @arg DMA_CH_INT_CH_SRC_SUSPENDED：Channel Source Suspended Status.
  *            @arg DMA_CH_INT_CH_LOCK_CLEARED：Channel Lock Cleared Status.
  *            @arg DMA_CH_INT_SLVIF_WRONHOLD_ERR：Slave Interface Write On Hold Error Status.
  *            @arg DMA_CH_INT_SLVIF_WRONCHEN_ERR：Slave Interface Write On Channel Enabled Error Status.
  *            @arg DMA_CH_INT_SLVIF_RD2RWO_ERR：Slave Interface Read to write Only Error Status.
  *            @arg DMA_CH_INT_SLVIF_WR2RO_ERR：Slave Interface Write to Read Only Error Status.
  *            @arg DMA_CH_INT_SLVIF_DEC_ERR：Slave Interface Decode Error Status.
  *            @arg DMA_CH_INT_DST_SLV_ERR：Destination Slave Error Status.
  *            @arg DMA_CH_INT_SRC_SLV_ERR：Source Slave Error Status.
  *            @arg DMA_CH_INT_DST_DEC_ERR：Destination Decode Error Status.
  *            @arg DMA_CH_INT_SRC_DEC_ERR：Source Decode Error Status.
  *            @arg DMA_CH_INT_DST_TRANSCOMP：Destination Transaction Completed Status.
  *            @arg DMA_CH_INT_SRC_TRANSCOMP：Source Transaction Completed Status.
  *            @arg DMA_CH_INT_DMA_TFR_DONE：DMA Transfer Done Interrupt Status.
  *            @arg DMA_CH_INT_BLOCK_TFR_DONE：Block Transfer Done Interrupt Status.
  * @retval The source of DMA_IT.
  */
#define __HAL_DMA_CHX_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)  ((__HANDLE__)->Instance->CH[(__HANDLE__)->Init.mChannel].INTSTATUS_EN & (__INTERRUPT__))

#define __HAL_DMA_CHX_GET_IT_FLAG(__HANDLE__, __INTERRUPT__)  ((__HANDLE__)->Instance->CH[(__HANDLE__)->Init.mChannel].INTSTATUS & (__INTERRUPT__))
#define __HAL_DMA_CHX_CLEAR_IT_FLAG(__HANDLE__, __INTERRUPT__)  ((__HANDLE__)->Instance->CH[(__HANDLE__)->Init.mChannel].INTCLEAR = (__INTERRUPT__))

#define __HAL_DMA_CHX_CLEAR_ALL_IT_FLAG(__HANDLE__) (__HANDLE__)->Instance->CH[(__HANDLE__)->Init.mChannel].INTCLEAR = (__HANDLE__)->Instance->CH[(__HANDLE__)->Init.mChannel].INTSTATUS

/**
  * @brief  Enable channel interrupt.
  * @param  __HANDLE__ DMA handle
  * @param  __INTERRUPT__ specifies the DMA interrupt source to check.
  *         This parameter can be one of the following values: enum DMA_INT_Source
  *            @arg DMA_CH_INT_ALL：All Status
  *            @arg DMA_CH_INT_CH_DISABLED：Channel Disabled Status.
  *            @arg DMA_CH_INT_CH_SUSPENDED：Channel Suspended Status.
  *            @arg DMA_CH_INT_CH_SRC_SUSPENDED：Channel Source Suspended Status.
  *            @arg DMA_CH_INT_CH_LOCK_CLEARED：Channel Lock Cleared Status.
  *            @arg DMA_CH_INT_SLVIF_WRONHOLD_ERR：Slave Interface Write On Hold Error Status.
  *            @arg DMA_CH_INT_SLVIF_WRONCHEN_ERR：Slave Interface Write On Channel Enabled Error Status.
  *            @arg DMA_CH_INT_SLVIF_RD2RWO_ERR：Slave Interface Read to write Only Error Status.
  *            @arg DMA_CH_INT_SLVIF_WR2RO_ERR：Slave Interface Write to Read Only Error Status.
  *            @arg DMA_CH_INT_SLVIF_DEC_ERR：Slave Interface Decode Error Status.
  *            @arg DMA_CH_INT_DST_SLV_ERR：Destination Slave Error Status.
  *            @arg DMA_CH_INT_SRC_SLV_ERR：Source Slave Error Status.
  *            @arg DMA_CH_INT_DST_DEC_ERR：Destination Decode Error Status.
  *            @arg DMA_CH_INT_SRC_DEC_ERR：Source Decode Error Status.
  *            @arg DMA_CH_INT_DST_TRANSCOMP：Destination Transaction Completed Status.
  *            @arg DMA_CH_INT_SRC_TRANSCOMP：Source Transaction Completed Status.
  *            @arg DMA_CH_INT_DMA_TFR_DONE：DMA Transfer Done Interrupt Status.
  *            @arg DMA_CH_INT_BLOCK_TFR_DONE：Block Transfer Done Interrupt Status.
  */
#define __HAL_DMA_CHX_ENABLE_IT(__HANDLE__, __INTERRUPT__)      \
do{                                                             \
    (__HANDLE__)->Instance->CH[(__HANDLE__)->Init.mChannel].INTSIGNAL_EN |= (__INTERRUPT__);    \
    (__HANDLE__)->Instance->CH[(__HANDLE__)->Init.mChannel].INTSTATUS_EN |= (__INTERRUPT__);    \
}while(0)
/**
  * @brief  Disable channel interrupt.
  * @param  __HANDLE__ DMA handle
  * @param  __INTERRUPT__ specifies the DMA interrupt source to check.
  *         This parameter can be one of the following values: enum DMA_INT_Source
  *            @arg DMA_CH_INT_ALL：All Status
  *            @arg DMA_CH_INT_CH_DISABLED：Channel Disabled Status.
  *            @arg DMA_CH_INT_CH_SUSPENDED：Channel Suspended Status.
  *            @arg DMA_CH_INT_CH_SRC_SUSPENDED：Channel Source Suspended Status.
  *            @arg DMA_CH_INT_CH_LOCK_CLEARED：Channel Lock Cleared Status.
  *            @arg DMA_CH_INT_SLVIF_WRONHOLD_ERR：Slave Interface Write On Hold Error Status.
  *            @arg DMA_CH_INT_SLVIF_WRONCHEN_ERR：Slave Interface Write On Channel Enabled Error Status.
  *            @arg DMA_CH_INT_SLVIF_RD2RWO_ERR：Slave Interface Read to write Only Error Status.
  *            @arg DMA_CH_INT_SLVIF_WR2RO_ERR：Slave Interface Write to Read Only Error Status.
  *            @arg DMA_CH_INT_SLVIF_DEC_ERR：Slave Interface Decode Error Status.
  *            @arg DMA_CH_INT_DST_SLV_ERR：Destination Slave Error Status.
  *            @arg DMA_CH_INT_SRC_SLV_ERR：Source Slave Error Status.
  *            @arg DMA_CH_INT_DST_DEC_ERR：Destination Decode Error Status.
  *            @arg DMA_CH_INT_SRC_DEC_ERR：Source Decode Error Status.
  *            @arg DMA_CH_INT_DST_TRANSCOMP：Destination Transaction Completed Status.
  *            @arg DMA_CH_INT_SRC_TRANSCOMP：Source Transaction Completed Status.
  *            @arg DMA_CH_INT_DMA_TFR_DONE：DMA Transfer Done Interrupt Status.
  *            @arg DMA_CH_INT_BLOCK_TFR_DONE：Block Transfer Done Interrupt Status.
  */
#define __HAL_DMA_CHX_DISABLE_IT(__HANDLE__, __INTERRUPT__)          \
do{                                                              \
    (__HANDLE__)->Instance->CH[(__HANDLE__)->Init.mChannel].INTSIGNAL_EN &= ~(__INTERRUPT__);    \
    (__HANDLE__)->Instance->CH[(__HANDLE__)->Init.mChannel].INTSTATUS_EN &= ~(__INTERRUPT__);    \
}while(0)
/******************************** DMA Instances *******************************/
#define IS_DMA_STREAM_ALL_INSTANCE(INSTANCE) ((INSTANCE) == DMA)

#define __HAL_DMA_GET_RELOADEN(__HANDLE__)   ((__HANDLE__)->Init.mS_MultiBlk_Type == DMA_CONTIGUOUS && \
                                             (__HANDLE__)->Init.mS_MultiBlk_Type == DMA_CONTIGUOUS)

void HAL_DMA_Reset(DMA_TypeDef *DMAx);
HAL_StatusTypeDef HAL_DMA_StructInit(DMAChannel_InitTypeDef* DMAChannel_InitType);

HAL_StatusTypeDef HAL_DMA_Init(DMA_HandleTypeDef *hdma);
HAL_StatusTypeDef HAL_DMA_DeInit(DMA_HandleTypeDef *hdma);

HAL_StatusTypeDef HAL_DMA_Start(DMA_HandleTypeDef *hdma, uint64_t SrcAddress, uint64_t DstAddress, uint32_t DataLength);
HAL_StatusTypeDef HAL_DMA_Start_IT(DMA_HandleTypeDef *hdma, uint32_t SrcAddress, uint32_t DstAddress, uint32_t DataLength);
HAL_StatusTypeDef HAL_DMA_Abort(DMA_HandleTypeDef *hdma);
HAL_StatusTypeDef HAL_DMA_Abort_IT(DMA_HandleTypeDef *hdma);

HAL_StatusTypeDef HAL_DMA_RegisterCallback(DMA_HandleTypeDef *hdma, HAL_DMA_CallbackIDTypeDef CallbackID, void (* pCallback)(DMA_HandleTypeDef *_hdma));
HAL_StatusTypeDef HAL_DMA_UnRegisterCallback(DMA_HandleTypeDef *hdma, HAL_DMA_CallbackIDTypeDef CallbackID);

HAL_DMA_StateTypeDef HAL_DMA_GetState(DMA_HandleTypeDef *hdma);
uint32_t             HAL_DMA_GetError(DMA_HandleTypeDef *hdma);

void HAL_DMA_IRQHandler(DMA_HandleTypeDef *hdma);
void HAL_DMA_TxCpltCallback(DMA_HandleTypeDef * hdma);


#endif /* HAL_DMA_MODULE_ENABLED */
#ifdef cplusplus
}
#endif
#endif /* __GC9005_HAL_DMA_H__ */
