/**
  ******************************************************************************
  * @file    gc9005_hal_adc.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-18
  * @brief   This file contains all the functions prototypes for the ADC
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_ADC_H__
#define __GC9005_HAL_ADC_H__

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_ADC_MODULE_ENABLED

/* Exported types ------------------------------------------------------------*/
#define __HAL_ADC_DRIVER_ATTRIBUTE              __attribute__((optimize(0)))

enum
{
    ADC_BUSY_MASK = 0x80000000,
    ADC_FULLFLAG_MASK = 0x000f0000,
    ADC_FULLFLAG_SHIFT = 16,
    ADC_CLKDIV_MASK = 0x0000ff00,
    ADC_CLKDIV_SHIFT = 8,
    ADC_INTR_EN_MASK = 0x00000008,
    ADC_DMA_EN_MASK = 0x00000004,
    ADC_CONT_EN_MASK = 0x00000002,
    ADC_EN_MASK = 0x00000001,

    ADC_STOP_MASK = 0x00000002,
    ADC_START_DONE_MASK = 0x00000001,

    ADC_ADCIF_MASK = 0x00000001,

    ADC_CH_MASK = 0x00000007,

    ADC_DATA_MASK = 0x000003ff,

    ADC_EMPTY_MASK = 0x01000000,
    ADC_AFULL_MASK = 0x00010000,
    ADC_FULL_MASK = 0x00000100,
    ADC_DATA_CNT_MASK = 0x0000001f,

};

typedef struct
{
    uint32_t ClockDiv : 8;      /*!< Specifies the ADC clock divide value.
                                       This parameter can be a value of @ref 2~0xFF */
    uint32_t Mode     : 1;      /*!< Specifies the ADC convert mode, single or continus.
                                       This parameter can be a value of @ref  ADC_Mode */
    uint32_t Channel  : 3;      /*!< Specifies the ADC convert channel.
                                       This parameter can be a value of @ref ADC_channels  */
    uint32_t FullSize : 4;      /*!< Specifies the ADC full size.
                                       This parameter can be a value of @ref 0~ADC_FIFO_DEPTH-1 */
    uint32_t          : 16;
}ADC_InitTypeDef;

typedef struct __ADC_HandleTypeDef
{
    ADC_TypeDef              *Instance;      /*!< Register base address             */
    ADC_InitTypeDef          Init;           /*!< ADC required parameters           */
    DMA_HandleTypeDef        *hdma;          /*!< Pointer DMA Handler               */
    uint16_t                 *pBuffPtr;      /*!< Pointer to ADC Tx transfer Buffer */
    uint16_t                 XferSize;       /*!< ADC Tx Transfer size              */
    __IO uint16_t            XferCount;      /*!< ADC Tx Transfer Counter           */
    HAL_LockTypeDef          Lock;           /*!< Locking object                    */
    __IO uint32_t            State;          /*!< ADC communication state           */
    __IO uint32_t            ErrorCode;      /*!< ADC Error code                    */
#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1U)
  void (* ConvCpltCallback)(struct __ADC_HandleTypeDef *hadc);           /*!< ADC conversion complete callback */
  void (* AlmostFullCpltCallback)(struct __ADC_HandleTypeDef *hadc);     /*!< ADC conversion DMA half-transfer callback */
  void (* ErrorCallback)(struct __ADC_HandleTypeDef *hadc);              /*!< ADC error callback */
  void (* MspInitCallback)(struct __ADC_HandleTypeDef *hadc);            /*!< ADC Msp Init callback */
  void (* MspDeInitCallback)(struct __ADC_HandleTypeDef *hadc);          /*!< ADC Msp DeInit callback */
#endif  /* USE_HAL_ADC_REGISTER_CALLBACKS */
}ADC_HandleTypeDef;
#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1U)
/**
  * @brief  HAL ADC Callback ID enumeration definition
  */
typedef enum
{
    HAL_ADC_CONVERSION_COMPLETE_CB_ID     = 0x00U,  /*!< ADC conversion complete callback ID */
    HAL_ADC_ALMOST_FULL_CB_ID             = 0x01U,  /*!< ADC conversion DMA half-transfer callback ID */
    HAL_ADC_ERROR_CB_ID                   = 0x02U,  /*!< ADC error callback ID */
    HAL_ADC_MSPINIT_CB_ID                 = 0x03U,  /*!< ADC Msp Init callback ID          */
    HAL_ADC_MSPDEINIT_CB_ID               = 0x04U   /*!< ADC Msp DeInit callback ID        */
} HAL_ADC_CallbackIDTypeDef;

/**
  * @brief  HAL ADC Callback pointer definition
  */
typedef  void (*pADC_CallbackTypeDef)(ADC_HandleTypeDef *hadc); /*!< pointer to an ADC callback function */

#endif /* USE_HAL_ADC_REGISTER_CALLBACKS */

/**
  * @brief  HAL ADC state machine: ADC states definition (bitfields)
  */
/* States of ADC global scope */
enum HAL_ADC_STATUS
{
    HAL_ADC_STATE_RESET,  /*!< ADC not yet initialized or disabled */
    HAL_ADC_STATE_READY,  /*!< ADC peripheral ready for use */

    HAL_ADC_STATE_BUSY_INTERNAL,  /*!< ADC is busy to internal process (initialization, calibration) */
    HAL_ADC_STATE_TIMEOUT,  /*!< TimeOut occurrence */

    /* States of ADC errors */
    HAL_ADC_STATE_ERROR_INTERNAL,  /*!< Internal error occurrence */
    HAL_ADC_STATE_ERROR_CONFIG,  /*!< Configuration error occurrence */
    HAL_ADC_STATE_ERROR_DMA,  /*!< DMA error occurrence */

    /* States of ADC FIFO */
    HAL_ADC_STATE_FIFO_EMPTY,
    HAL_ADC_STATE_FIFO_FULL  /*!< Fifo full */
};

/** @defgroup ADC_Mode ADC Convert Mode Selection
  * @{
  */
#define ADC_CONVERT_SINGLE_MODE           0x0U
#define ADC_CONVERT_CONTINUE_MODE         0x1U
/* Exported constants --------------------------------------------------------*/
/** @defgroup ADC_Error_Code ADC Error Code
  * @{
  */
#define HAL_ADC_ERROR_NONE        0x00U   /*!< No error                                              */
#define HAL_ADC_ERROR_INTERNAL    0x01U   /*!< ADC IP internal error: if problem of clocking,
                                               enable/disable, erroneous state                       */
#define HAL_ADC_ERROR_FULL        0x02U   /*!< Fifo full error                                       */
#define HAL_ADC_ERROR_DMA         0x04U   /*!< DMA transfer error                                    */
#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1)
#define HAL_ADC_ERROR_INVALID_CALLBACK  (0x10U)   /*!< Invalid Callback error */
#endif /* USE_HAL_ADC_REGISTER_CALLBACKS */

/** @defgroup ADC_channels  ADC Common Channels
  * @{
  */
#define ADC_CHANNEL_0           0x00000000U
#define ADC_CHANNEL_1           0x00000001U
#define ADC_CHANNEL_2           0x00000002U
#define ADC_CHANNEL_3           0x00000003U
#define ADC_CHANNEL_4           0x00000004U
#define ADC_CHANNEL_5           0x00000005U
#define ADC_CHANNEL_6           0x00000006U
#define ADC_CHANNEL_7           0x00000007U
#define IS_ADC_CHANNEL(CH)             ((CH) <= ADC_CHANNEL_7)

#define ADC_FIFO_DEPTH  16
#define IS_ADC_FULLSIZE(SIZE)          ((SIZE) < ADC_FIFO_DEPTH)

#define IS_ADC_CLOCKDIV(DIV)           ((DIV) >= 0x2 && ((DIV) <= 0xFF))
#define IS_ADC_MODE(MODE)              (((MODE) == ADC_CONVERT_SINGLE_MODE) || \
                                        ((MODE) == ADC_CONVERT_CONTINUE_MODE))

/**
  * @brief  Enable the ADC peripheral.
  * @param  __HANDLE__ ADC handle
  * @retval None
  */
#define __HAL_ADC_ENABLE(__HANDLE__) ((__HANDLE__)->Instance->ADCSTAT |=  ADC_EN_MASK)

/**
  * @brief  Disable the ADC peripheral.
  * @param  __HANDLE__ ADC handle
  * @retval None
  */
#define __HAL_ADC_DISABLE(__HANDLE__) ((__HANDLE__)->Instance->ADCSTAT &=  ~ADC_EN_MASK)
/**
  * @brief  Enable the ADC end of conversion interrupt.
  * @param  __HANDLE__ specifies the ADC Handle.
  * @param  __INTERRUPT__ ADC Interrupt.
  * @retval None
  */
#define __HAL_ADC_ENABLE_IT(__HANDLE__) (((__HANDLE__)->Instance->ADCSTAT) |= (ADC_INTR_EN_MASK))

/**
  * @brief  Disable the ADC end of conversion interrupt.
  * @param  __HANDLE__ specifies the ADC Handle.
  * @param  __INTERRUPT__ ADC interrupt.
  * @retval None
  */
#define __HAL_ADC_DISABLE_IT(__HANDLE__) (((__HANDLE__)->Instance->ADCSTAT) &= ~(ADC_INTR_EN_MASK))
/**
  * @brief  Wait adc convert done.
  * @param  __HANDLE__ specifies the ADC Handle.
  * @retval None
  */
#define __HAL_ADC_WAIT_DONE(__HANDLE__) while((((__HANDLE__)->Instance->ADCSTART) & ADC_START_DONE_MASK) != ADC_START_DONE_MASK)
/**
  * @brief  Get adc convert done flag.
  * @param  __HANDLE__ specifies the ADC Handle.
  * @retval None
  */
#define __HAL_ADC_GET_DONE(__HANDLE__) ((((__HANDLE__)->Instance->ADCSTART) & ADC_START_DONE_MASK) == ADC_START_DONE_MASK)
/**
  * @brief  Get adc interrupt flag.
  * @param  __HANDLE__ specifies the ADC Handle.
  * @retval None
  */
#define __HAL_ADC_GET_IT_FLAG(__HANDLE__) (((__HANDLE__)->Instance->ADCINT & ADC_ADCIF_MASK) == ADC_ADCIF_MASK)
/**
  * @brief  Clear adc interrupt flag.
  * @param  __HANDLE__ specifies the ADC Handle.
  * @retval None
  */
#define __HAL_ADC_CLEAR_IT_FLAG(__HANDLE__) ((__HANDLE__)->Instance->ADCINT = 0)

#define __HAL_ADC_GetDataNumbers(__HANDLE__) ((__HANDLE__)->Instance->RFIFO & ADC_DATA_CNT_MASK)
/**
  * @}
  */

void HAL_ADC_StructInit(ADC_HandleTypeDef* hadc);
HAL_StatusTypeDef HAL_ADC_Init(ADC_HandleTypeDef* hadc);
HAL_StatusTypeDef HAL_ADC_DeInit(ADC_HandleTypeDef *hadc);
void HAL_ADC_MspInit(ADC_HandleTypeDef* hadc);
void HAL_ADC_MspDeInit(ADC_HandleTypeDef* hadc);

HAL_StatusTypeDef HAL_ADC_Start(ADC_HandleTypeDef* hadc);
HAL_StatusTypeDef HAL_ADC_Stop(ADC_HandleTypeDef* hadc);
HAL_StatusTypeDef HAL_ADC_Start_IT(ADC_HandleTypeDef* hadc);
HAL_StatusTypeDef HAL_ADC_Stop_IT(ADC_HandleTypeDef* hadc);
HAL_StatusTypeDef HAL_ADC_Start_DMA(ADC_HandleTypeDef* hadc, uint16_t *pData, uint16_t Size);
HAL_StatusTypeDef HAL_ADC_Stop_DMA(ADC_HandleTypeDef* hadc);

uint8_t HAL_ADC_GetValue(ADC_HandleTypeDef* hadc, uint16_t *buf, uint8_t size);
uint8_t HAL_ADC_isAlmostFull(ADC_HandleTypeDef* hadc);
uint8_t HAL_ADC_isFull(ADC_HandleTypeDef* hadc);
void HAL_ADC_SetFullThreshold(ADC_HandleTypeDef* hadc,uint8_t threshold);
void HAL_ADC_SetClockDivide(ADC_HandleTypeDef* hadc, uint8_t div);
HAL_StatusTypeDef HAL_ADC_SetFreqDiv(ADC_HandleTypeDef* hadc, uint8_t div);
HAL_StatusTypeDef HAL_ADC_SetChannel(ADC_HandleTypeDef* hadc, uint8_t channel);
HAL_StatusTypeDef HAL_ADC_ContinueModeCtrl(ADC_HandleTypeDef* hadc, bool is_enable);

#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1)
/* Callbacks Register/UnRegister functions  ***********************************/
HAL_StatusTypeDef HAL_ADC_RegisterCallback(ADC_HandleTypeDef *hadc, HAL_ADC_CallbackIDTypeDef CallbackID, pADC_CallbackTypeDef pCallback);
HAL_StatusTypeDef HAL_ADC_UnRegisterCallback(ADC_HandleTypeDef *hadc, HAL_ADC_CallbackIDTypeDef CallbackID);
#endif /* USE_HAL_ADC_REGISTER_CALLBACKS */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc);
void HAL_ADC_AlmostFullCpltCallback(ADC_HandleTypeDef* hadc);
void HAL_ADC_ErrorCallback(ADC_HandleTypeDef *hadc);
void HAL_ADC_IRQHandler(ADC_HandleTypeDef* hadc);

#endif /* HAL_ADC_MODULE_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_ADC_H__ */
