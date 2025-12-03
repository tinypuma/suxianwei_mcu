/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-21     mazy         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_ADC_MODULE_ENABLED

/**
  * @brief  Fills each ADC_InitStruct member with its default value.
  * @param  ADC_InitStruct: pointer to a ADC_InitTypeDef structure
  *         which will be initialized.
  * @retval None
  */
void HAL_ADC_StructInit(ADC_HandleTypeDef* hadc)
{
    hadc->Init.Channel = ADC_CHANNEL_0;
    hadc->Init.ClockDiv = 0xff;
    hadc->Init.Mode = ADC_CONVERT_SINGLE_MODE;
    hadc->Init.FullSize = ADC_FIFO_DEPTH-1;
}

/**
  * @brief  Initializes the ADCx peripheral according to the specified parameters
  *         in the ADC_InitStruct without initializing the ADC MSP.
  * @param  hadc pointer to a ADC_HandleTypeDef structure that contains
  *         the configuration information for the specified ADC.
  * @retval None
  */
static void ADC_Init(ADC_HandleTypeDef* hadc)
{
    /* Set ADC Clk Divide */
    hadc->Instance->ADCSTAT &= ~ADC_CLKDIV_MASK;
    hadc->Instance->ADCSTAT |= (hadc->Init.ClockDiv << ADC_CLKDIV_SHIFT);
    /* Clear Dma Enable Bit */
    hadc->Instance->ADCSTAT &= ~ADC_DMA_EN_MASK;
    /* Set ADC Scan Mode */
    hadc->Instance->ADCSTAT &= ~ADC_CONT_EN_MASK;
    hadc->Instance->ADCSTAT |= (hadc->Init.Mode == ADC_CONVERT_CONTINUE_MODE ? ADC_CONT_EN_MASK : 0);
    /* Set ADC Convert Channel */
    hadc->Instance->CHSEL = hadc->Init.Channel;
    /* Set ADC Full Size */
    hadc->Instance->ADCSTAT &= ~ADC_FULLFLAG_MASK;
    hadc->Instance->ADCSTAT |= (hadc->Init.FullSize << ADC_FULLFLAG_SHIFT);

    __HAL_ADC_DISABLE_IT(hadc);
}
/**
  * @param  adc: ADC0 or ADC1
  * @param  initStruct: pointer to a instance of ADC_InitTypeDef for Init ADC.
  */
HAL_StatusTypeDef HAL_ADC_Init(ADC_HandleTypeDef* hadc)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));
    assert_param(IS_ADC_CLOCKDIV(hadc->Init.ClockDiv));
    assert_param(IS_ADC_MODE(hadc->Init.Mode));
    assert_param(IS_ADC_CHANNEL(hadc->Init.Channel));
    assert_param(IS_ADC_FULLSIZE(hadc->Init.FullSize));
    if(hadc->State == HAL_ADC_STATE_RESET)
    {
#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1)
        /* Init the ADC Callback settings */
        hadc->ConvCpltCallback              = HAL_ADC_ConvCpltCallback;                 /* Legacy weak callback */
        hadc->AlmostFullCpltCallback        = HAL_ADC_AlmostFullCpltCallback;           /* Legacy weak callback */
        hadc->ErrorCallback                 = HAL_ADC_ErrorCallback;                    /* Legacy weak callback */
        if (hadc->MspInitCallback == NULL)
        {
          hadc->MspInitCallback = HAL_ADC_MspInit; /* Legacy weak MspInit  */
        }
        if (hadc->MspDeInitCallback == NULL)
        {
          hadc->MspDeInitCallback = HAL_ADC_MspDeInit; /* Legacy weak MspInit  */
        }
        /* Init the low level hardware */
        hadc->MspInitCallback(hadc);
#else
        /* Init the low level hardware */
        HAL_ADC_MspInit(hadc);
#endif /* USE_HAL_ADC_REGISTER_CALLBACKS */
    }
    hadc->State = HAL_ADC_STATE_BUSY_INTERNAL;
    __HAL_ADC_DISABLE(hadc);
    ADC_Init(hadc);
    __HAL_ADC_ENABLE(hadc);
    hadc->State = HAL_ADC_STATE_READY;

    return HAL_OK;
}
HAL_StatusTypeDef HAL_ADC_DeInit(ADC_HandleTypeDef *hadc)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));
    /* Stop potential conversion on going, on regular and injected groups */
    /* Disable ADC peripheral */
    __HAL_ADC_DISABLE(hadc);
#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1)
    if (hadc->MspDeInitCallback == NULL)
    {
        hadc->MspDeInitCallback = HAL_ADC_MspDeInit; /* Legacy weak MspDeInit  */
    }

    /* DeInit the low level hardware: RCC clock, NVIC */
    hadc->MspDeInitCallback(hadc);
#else
    /* DeInit the low level hardware: RCC clock, NVIC */
    HAL_ADC_MspDeInit(hadc);
#endif /* USE_HAL_ADC_REGISTER_CALLBACKS */
    /* Set ADC state */
    hadc->State = HAL_ADC_STATE_RESET;
    /* Process unlocked */
    __HAL_UNLOCK(hadc);
    /* Return function status */
    return HAL_OK;
}

/**
  * @param  adc: ADC0 or ADC1
  * @param  threshold: use it in continuous mode. When DATA_CNT is greater or equal than threshold,Interrupt Flag or DMA request will be assert.
  */
void HAL_ADC_SetFullThreshold(ADC_HandleTypeDef* hadc, uint8_t threshold)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));

    if(threshold > 15U)
        return;
    uint32_t tmp = hadc->Instance->ADCSTAT;
    tmp &= ~ADC_FULLFLAG_MASK;
    tmp += (threshold<<ADC_FULLFLAG_SHIFT);
    hadc->Instance->ADCSTAT = tmp;
}

/**
  * @param  adc: ADC0 or ADC1
  * @param  div: clock divide.
  * @note   div should be >= 2.
  * @note   if you use continuous mode, you'd better choose a big div value(for example 0xff) to give the host enough time to deal with datas.
  */
HAL_StatusTypeDef HAL_ADC_SetFreqDiv(ADC_HandleTypeDef* hadc, uint8_t div)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));
    if(!IS_ADC_CLOCKDIV(div))
    {
        return HAL_ERROR;
    }
    /* Lock */
    __HAL_LOCK(hadc);
    hadc->Init.ClockDiv = div;
    __HAL_ADC_DISABLE(hadc);
    /* Set ADC Clk Divide */
    hadc->Instance->ADCSTAT &= ~ADC_CLKDIV_MASK;
    hadc->Instance->ADCSTAT |= (hadc->Init.ClockDiv << ADC_CLKDIV_SHIFT);
    __HAL_ADC_ENABLE(hadc);
    /* Release Lock */
    __HAL_UNLOCK(hadc);
    return HAL_OK;
}

__HAL_ADC_DRIVER_ATTRIBUTE static void ADC_ClearFIFO(ADC_HandleTypeDef* hadc)
{
    uint16_t tempreg = 0;
    uint32_t count = __HAL_ADC_GetDataNumbers(hadc);
    for (int i = 0; i < count; i++)
    {
        tempreg = (hadc->Instance->DATA & ADC_DATA_MASK);
    }
}
/**
  * @brief  Enables ADC and starts conversion of the regular channels.
  * @param  hadc pointer to a ADC_HandleTypeDef structure that contains
  *         the configuration information for the specified ADC.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_ADC_Start(ADC_HandleTypeDef* hadc)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));

    __HAL_ADC_DISABLE(hadc);
    __HAL_ADC_ENABLE(hadc);
    ADC_ClearFIFO(hadc);

    if((hadc->Instance->ADCSTAT & ADC_BUSY_MASK) == 0)
    {
        hadc->Instance->ADCSTART = ADC_START_DONE_MASK;
    }
    else
    {
        return HAL_BUSY;
    }
    /* Return function status */
    return HAL_OK;
}

/**
  * @brief  Disables ADC and stop conversion of regular channels.
  *
  * @note   Caution: This function will stop also injected channels.
  *
  * @param  hadc pointer to a ADC_HandleTypeDef structure that contains
  *         the configuration information for the specified ADC.
  *
  * @retval HAL status.
  */
HAL_StatusTypeDef HAL_ADC_Stop(ADC_HandleTypeDef* hadc)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));

    hadc->Instance->ADCSTART = ADC_STOP_MASK;
    while(hadc->Instance->ADCSTAT & ADC_BUSY_MASK);
    return HAL_OK;
}
/**
  * @brief  Enables the interrupt and starts ADC conversion of regular channels.
  * @param  hadc pointer to a ADC_HandleTypeDef structure that contains
  *         the configuration information for the specified ADC.
  * @retval HAL status.
  */
HAL_StatusTypeDef HAL_ADC_Start_IT(ADC_HandleTypeDef* hadc)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));

    __HAL_ADC_DISABLE(hadc);
    __HAL_ADC_ENABLE(hadc);
    ADC_ClearFIFO(hadc);

    if(!HAL_IS_BIT_SET(hadc->Instance->ADCSTAT, ADC_BUSY_MASK))
    {
        hadc->Instance->ADCINT = 0;
        __HAL_ADC_ENABLE_IT(hadc);
        hadc->Instance->ADCSTART = ADC_START_DONE_MASK;
    }
    else
    {
        return HAL_BUSY;
    }
    /* Return function status */
    return HAL_OK;
}
/**
  * @brief  Disables the interrupt and stop ADC conversion of regular channels.
  *
  * @note   Caution: This function will stop also injected channels.
  *
  * @param  hadc pointer to a ADC_HandleTypeDef structure that contains
  *         the configuration information for the specified ADC.
  * @retval HAL status.
  */
HAL_StatusTypeDef HAL_ADC_Stop_IT(ADC_HandleTypeDef* hadc)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));

    hadc->Instance->ADCSTART = ADC_STOP_MASK;
    while(hadc->Instance->ADCSTAT & ADC_BUSY_MASK);
    __HAL_ADC_DISABLE_IT(hadc);
    return HAL_OK;
}
/**
  * @brief  DMA ADC receive process complete callback.
  * @param  hdma  Pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA module.
  * @retval None
  */
static void ADC_DMAReceiveCplt(DMA_HandleTypeDef *hdma)
{
    ADC_HandleTypeDef *hadc = (ADC_HandleTypeDef *)((DMA_HandleTypeDef *)hdma)->Parent;
    /* DMA Normal mode*/
    if(!__HAL_DMA_GET_RELOADEN(hdma))
    {
        hadc->XferCount = 0x00U;
    }
    HAL_ADC_Stop_DMA(hadc);
#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1)
    /*Call registered complete callback*/
    hadc->ConvCpltCallback(hadc);
#else
    /*Call legacy weak complete callback*/
    HAL_ADC_ConvCpltCallback(hadc);
#endif /* USE_HAL_ADC_REGISTER_CALLBACKS */
}
/**
  * @brief  DMA ADC communication error callback.
  * @param  hdma  Pointer to a DMA_HandleTypeDef structure that contains
  *               the configuration information for the specified DMA module.
  * @retval None
  */
static void ADC_DMAError(DMA_HandleTypeDef *hdma)
{
    ADC_HandleTypeDef *hadc = (ADC_HandleTypeDef *)((DMA_HandleTypeDef *)hdma)->Parent;

    hadc->ErrorCode |= HAL_ADC_ERROR_DMA;
#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1)
    /*Call registered error callback*/
    hadc->ErrorCallback(hadc);
#else
    /*Call legacy weak error callback*/
    HAL_ADC_ErrorCallback(hadc);
#endif /* USE_HAL_ADC_REGISTER_CALLBACKS */
}
HAL_StatusTypeDef HAL_ADC_Start_DMA(ADC_HandleTypeDef* hadc, uint16_t *pData, uint16_t Size)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));
    /* Process locked */
    __HAL_LOCK(hadc);
    __HAL_ADC_DISABLE(hadc);
    __HAL_ADC_ENABLE(hadc);
    ADC_ClearFIFO(hadc);
    /* Start conversion if ADC is effectively enabled */
    if(!HAL_IS_BIT_SET(hadc->Instance->ADCSTAT, ADC_BUSY_MASK))
    {
        /* Set ADC state                                                          */
        /* - Clear state bitfield related to regular group conversion results     */
        /* - Set state bitfield related to regular group operation                */
        hadc->State = HAL_ADC_STATE_BUSY_INTERNAL;
        /* Process unlocked */
        /* Unlock before starting ADC conversions: in case of potential           */
        /* interruption, to let the process to ADC IRQ Handler.                   */
        __HAL_UNLOCK(hadc);

        hadc->pBuffPtr = pData;
        hadc->XferSize = Size;
        hadc->XferCount = 0;
        /* Set the ADC DMA transfer complete callback */
        hadc->hdma->XferCpltCallback = ADC_DMAReceiveCplt;
        /* Set the DMA error callback */
        hadc->hdma->XferErrorCallback = ADC_DMAError;
        /* Set the DMA abort callback */
        hadc->hdma->XferAbortCallback = NULL;
        /* Set ADC Scan Mode */
        hadc->Instance->ADCSTAT |= ADC_CONT_EN_MASK;
        /* Enable the ADC transmit DMA stream */
        HAL_DMA_Start_IT(hadc->hdma, (uint32_t)&hadc->Instance->DATA, (uint32_t)pData, Size);

        hadc->Instance->ADCSTAT |= ADC_DMA_EN_MASK;
        hadc->Instance->ADCINT = 0;
        hadc->Instance->ADCSTART = ADC_START_DONE_MASK;
    }
    else
    {
        __HAL_UNLOCK(hadc);
        /* Return function status */
        return HAL_ERROR;
    }
    /* Return function status */
    return HAL_OK;
}
HAL_StatusTypeDef HAL_ADC_Stop_DMA(ADC_HandleTypeDef* hadc)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));

    /* Process locked */
    __HAL_LOCK(hadc);

    /* Stop potential conversion on going */
    hadc->Instance->ADCSTART = ADC_STOP_MASK;
    while(hadc->Instance->ADCSTAT & ADC_BUSY_MASK);

    /* Disable ADC end of conversion interrupt for regular group */
    __HAL_ADC_DISABLE_IT(hadc);

    /* Set ADC state */
    hadc->State = HAL_ADC_STATE_READY;

    /* Process unlocked */
    __HAL_UNLOCK(hadc);

    /* Return function status */
    return HAL_OK;
}

/**
  * @brief  Set ADC channel.
  * @param  hadc pointer to a ADC_HandleTypeDef structure that contains
  *         the configuration information for the specified ADC.
  * @param  channel id of channel
  * @retval None
  */
HAL_StatusTypeDef HAL_ADC_SetChannel(ADC_HandleTypeDef* hadc, uint8_t channel)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));
    assert_param(IS_ADC_CHANNEL(channel));
    hadc->Init.Channel = channel;
    __HAL_ADC_DISABLE(hadc);
    hadc->Instance->CHSEL = hadc->Init.Channel;
    __HAL_ADC_ENABLE(hadc);
}
/**
  * @brief  ADC Continue Mode controler.
  * @param  hadc pointer to a ADC_HandleTypeDef structure that contains
  *         the configuration information for the specified ADC.
  * @param  is_enable  true->enable false->disable
  * @retval None
  */
HAL_StatusTypeDef HAL_ADC_ContinueModeCtrl(ADC_HandleTypeDef* hadc, bool is_enable)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));
    /* Lock */
    __HAL_LOCK(hadc);
    if(is_enable)
    {
        hadc->Init.Mode = ADC_CONVERT_CONTINUE_MODE;
    }
    else
    {
        hadc->Init.Mode = ADC_CONVERT_SINGLE_MODE;
    }
    __HAL_ADC_DISABLE(hadc);
    /* Set ADC Scan Mode */
    hadc->Instance->ADCSTAT &= ~ADC_CONT_EN_MASK;
    hadc->Instance->ADCSTAT |= (is_enable ? ADC_CONT_EN_MASK : 0);
    __HAL_ADC_ENABLE(hadc);
    /* Release Lock */
    __HAL_UNLOCK(hadc);
    return HAL_OK;
}
/**
  * @brief  Gets the converted value from data register of regular channel.
  * @param  hadc pointer to a ADC_HandleTypeDef structure that contains
  *         the configuration information for the specified ADC.
  * @retval the count of adc value reading from fifo
  */
uint8_t HAL_ADC_GetValue(ADC_HandleTypeDef* hadc, uint16_t *buf, uint8_t size)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));
    if(buf == NULL)
    {
        return 0;
    }
    uint32_t dataCount = __HAL_ADC_GetDataNumbers(hadc);
    dataCount = (size <= dataCount ? size : dataCount);
    for (int i = 0; i < dataCount; i++)
    {
        buf[i] = (hadc->Instance->DATA & ADC_DATA_MASK);
    }
}

/**
  * @param  adc: ADC0 or ADC1
  * @retval  1:ADC FIFO is almost full.   0:ADC FIFO is not almost full.
  * @note   the threshold value is set by ADC_SetFullThreshold().
  */
uint8_t HAL_ADC_isAlmostFull(ADC_HandleTypeDef* hadc)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));
    return !!(hadc->Instance->RFIFO & ADC_AFULL_MASK);
}

/**
  * @param  adc: ADC0 or ADC1
  * @retval  1:ADC FIFO is full.   0:ADC FIFO is not full
  */
uint8_t HAL_ADC_isFull(ADC_HandleTypeDef* hadc)
{
    /* Check the parameters */
    assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));
    return !!(hadc->Instance->RFIFO & ADC_FULL_MASK);
}

/**
  * @brief  Regular conversion complete callback in non blocking mode
  * @param  hadc pointer to a ADC_HandleTypeDef structure that contains
  *         the configuration information for the specified ADC.
  * @retval None
  */
__WEAK void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hadc);
  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_ADC_ConvCpltCallback could be implemented in the user file
   */
}
/**
  * @brief  Regular conversion half DMA transfer callback in non blocking mode
  * @param  hadc pointer to a ADC_HandleTypeDef structure that contains
  *         the configuration information for the specified ADC.
  * @retval None
  */
__WEAK void HAL_ADC_AlmostFullCpltCallback(ADC_HandleTypeDef* hadc)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hadc);
  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_ADC_ConvHalfCpltCallback could be implemented in the user file
   */
}
/**
  * @brief  Error ADC callback.
  * @note   In case of error due to overrun when using ADC with DMA transfer
  *         (HAL ADC handle paramater "ErrorCode" to state "HAL_ADC_ERROR_OVR"):
  *         - Reinitialize the DMA using function "HAL_ADC_Stop_DMA()".
  *         - If needed, restart a new ADC conversion using function
  *           "HAL_ADC_Start_DMA()"
  *           (this function is also clearing overrun flag)
  * @param  hadc pointer to a ADC_HandleTypeDef structure that contains
  *         the configuration information for the specified ADC.
  * @retval None
  */
__WEAK void HAL_ADC_ErrorCallback(ADC_HandleTypeDef *hadc)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hadc);
  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_ADC_ErrorCallback could be implemented in the user file
   */
}

/**
  * @brief  Initializes the ADC MSP.
  * @param  hadc pointer to a ADC_HandleTypeDef structure that contains
  *         the configuration information for the specified ADC.
  * @retval None
  */
__WEAK void HAL_ADC_MspInit(ADC_HandleTypeDef* hadc)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hadc);
  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_ADC_MspInit could be implemented in the user file
   */
}

/**
  * @brief  DeInitializes the ADC MSP.
  * @param  hadc pointer to a ADC_HandleTypeDef structure that contains
  *         the configuration information for the specified ADC.
  * @retval None
  */
__WEAK void HAL_ADC_MspDeInit(ADC_HandleTypeDef* hadc)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hadc);
  /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_ADC_MspDeInit could be implemented in the user file
   */
}

#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1)
/**
  * @brief  Register a User ADC Callback
  *         To be used instead of the weak predefined callback
  * @param  hadc Pointer to a ADC_HandleTypeDef structure that contains
  *                the configuration information for the specified ADC.
  * @param  CallbackID ID of the callback to be registered
  *         This parameter can be one of the following values:
  *          @arg @ref HAL_ADC_CONVERSION_COMPLETE_CB_ID      ADC conversion complete callback ID
  *          @arg @ref HAL_ADC_CONVERSION_HALF_CB_ID          ADC conversion DMA half-transfer callback ID
  *          @arg @ref HAL_ADC_LEVEL_OUT_OF_WINDOW_1_CB_ID    ADC analog watchdog 1 callback ID
  *          @arg @ref HAL_ADC_ERROR_CB_ID                    ADC error callback ID
  *          @arg @ref HAL_ADC_INJ_CONVERSION_COMPLETE_CB_ID  ADC group injected conversion complete callback ID
  *          @arg @ref HAL_ADC_INJ_QUEUE_OVEFLOW_CB_ID        ADC group injected context queue overflow callback ID
  *          @arg @ref HAL_ADC_MSPINIT_CB_ID                  ADC Msp Init callback ID
  *          @arg @ref HAL_ADC_MSPDEINIT_CB_ID                ADC Msp DeInit callback ID
  * @param  pCallback pointer to the Callback function
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_ADC_RegisterCallback(ADC_HandleTypeDef *hadc, HAL_ADC_CallbackIDTypeDef CallbackID, pADC_CallbackTypeDef pCallback)
{
  HAL_StatusTypeDef status = HAL_OK;
  /* Check the parameters */
  assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));

  if (pCallback == NULL)
  {
    /* Update the error code */
    hadc->ErrorCode |= HAL_ADC_ERROR_INVALID_CALLBACK;

    return HAL_ERROR;
  }

  if ((hadc->State & HAL_ADC_STATE_READY) != 0UL)
  {
    switch (CallbackID)
    {
      case HAL_ADC_CONVERSION_COMPLETE_CB_ID :
        hadc->ConvCpltCallback = pCallback;
        break;

      case HAL_ADC_ALMOST_FULL_CB_ID :
        hadc->AlmostFullCpltCallback = pCallback;
        break;

      case HAL_ADC_ERROR_CB_ID :
        hadc->ErrorCallback = pCallback;
        break;

      case HAL_ADC_MSPINIT_CB_ID :
        hadc->MspInitCallback = pCallback;
        break;

      case HAL_ADC_MSPDEINIT_CB_ID :
        hadc->MspDeInitCallback = pCallback;
        break;

      default :
        /* Update the error code */
        hadc->ErrorCode |= HAL_ADC_ERROR_INVALID_CALLBACK;

        /* Return error status */
        status = HAL_ERROR;
        break;
    }
  }
  else if (HAL_ADC_STATE_RESET == hadc->State)
  {
    switch (CallbackID)
    {
      case HAL_ADC_MSPINIT_CB_ID :
        hadc->MspInitCallback = pCallback;
        break;

      case HAL_ADC_MSPDEINIT_CB_ID :
        hadc->MspDeInitCallback = pCallback;
        break;

      default :
        /* Update the error code */
        hadc->ErrorCode |= HAL_ADC_ERROR_INVALID_CALLBACK;

        /* Return error status */
        status = HAL_ERROR;
        break;
    }
  }
  else
  {
    /* Update the error code */
    hadc->ErrorCode |= HAL_ADC_ERROR_INVALID_CALLBACK;

    /* Return error status */
    status =  HAL_ERROR;
  }

  return status;
}

/**
  * @brief  Unregister a ADC Callback
  *         ADC callback is redirected to the weak predefined callback
  * @param  hadc Pointer to a ADC_HandleTypeDef structure that contains
  *                the configuration information for the specified ADC.
  * @param  CallbackID ID of the callback to be unregistered
  *         This parameter can be one of the following values:
  *          @arg @ref HAL_ADC_CONVERSION_COMPLETE_CB_ID      ADC conversion complete callback ID
  *          @arg @ref HAL_ADC_CONVERSION_HALF_CB_ID          ADC conversion DMA half-transfer callback ID
  *          @arg @ref HAL_ADC_LEVEL_OUT_OF_WINDOW_1_CB_ID    ADC analog watchdog 1 callback ID
  *          @arg @ref HAL_ADC_ERROR_CB_ID                    ADC error callback ID
  *          @arg @ref HAL_ADC_INJ_CONVERSION_COMPLETE_CB_ID  ADC group injected conversion complete callback ID
  *          @arg @ref HAL_ADC_INJ_QUEUE_OVEFLOW_CB_ID        ADC group injected context queue overflow callback ID
  *          @arg @ref HAL_ADC_MSPINIT_CB_ID                  ADC Msp Init callback ID
  *          @arg @ref HAL_ADC_MSPDEINIT_CB_ID                ADC Msp DeInit callback ID
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_ADC_UnRegisterCallback(ADC_HandleTypeDef *hadc, HAL_ADC_CallbackIDTypeDef CallbackID)
{
  HAL_StatusTypeDef status = HAL_OK;
  /* Check the parameters */
  assert_param(IS_ADC_ALL_INSTANCE(hadc->Instance));

  if ((hadc->State & HAL_ADC_STATE_READY) != 0UL)
  {
    switch (CallbackID)
    {
      case HAL_ADC_CONVERSION_COMPLETE_CB_ID :
        hadc->ConvCpltCallback = HAL_ADC_ConvCpltCallback;
        break;

      case HAL_ADC_ALMOST_FULL_CB_ID :
        hadc->AlmostFullCpltCallback = HAL_ADC_AlmostFullCpltCallback;
        break;

      case HAL_ADC_ERROR_CB_ID :
        hadc->ErrorCallback = HAL_ADC_ErrorCallback;
        break;

      case HAL_ADC_MSPINIT_CB_ID :
        hadc->MspInitCallback = HAL_ADC_MspInit; /* Legacy weak MspInit              */
        break;

      case HAL_ADC_MSPDEINIT_CB_ID :
        hadc->MspDeInitCallback = HAL_ADC_MspDeInit; /* Legacy weak MspDeInit            */
        break;

      default :
        /* Update the error code */
        hadc->ErrorCode |= HAL_ADC_ERROR_INVALID_CALLBACK;

        /* Return error status */
        status =  HAL_ERROR;
        break;
    }
  }
  else if (HAL_ADC_STATE_RESET == hadc->State)
  {
    switch (CallbackID)
    {
      case HAL_ADC_MSPINIT_CB_ID :
        hadc->MspInitCallback = HAL_ADC_MspInit;                   /* Legacy weak MspInit              */
        break;

      case HAL_ADC_MSPDEINIT_CB_ID :
        hadc->MspDeInitCallback = HAL_ADC_MspDeInit;               /* Legacy weak MspDeInit            */
        break;

      default :
        /* Update the error code */
        hadc->ErrorCode |= HAL_ADC_ERROR_INVALID_CALLBACK;

        /* Return error status */
        status =  HAL_ERROR;
        break;
    }
  }
  else
  {
    /* Update the error code */
    hadc->ErrorCode |= HAL_ADC_ERROR_INVALID_CALLBACK;

    /* Return error status */
    status =  HAL_ERROR;
  }

  return status;
}
#endif /* USE_HAL_ADC_REGISTER_CALLBACKS */
/**
  * @brief  Handles ADC interrupt request
  * @param  hadc pointer to a ADC_HandleTypeDef structure that contains
  *         the configuration information for the specified ADC.
  * @retval None
  */
void HAL_ADC_IRQHandler(ADC_HandleTypeDef* hadc)
{
    /* Check End of conversion flag for regular channels */
    if(__HAL_ADC_GET_IT_FLAG(hadc))
    {
        /* Conversion complete callback */
#if (USE_HAL_ADC_REGISTER_CALLBACKS == 1)
        hadc->ConvCpltCallback(hadc);
#else
        HAL_ADC_ConvCpltCallback(hadc);
#endif /* USE_HAL_ADC_REGISTER_CALLBACKS */

        /* Clear regular group conversion flag */
        __HAL_ADC_CLEAR_IT_FLAG(hadc);
    }
}
#endif
