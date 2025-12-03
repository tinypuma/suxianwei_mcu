/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2023-01-06     mazy         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_WDT_MODULE_ENABLED

/**
  * @brief  Initialize the IWDT according to the specified.
  *         parameters in the IWDT_InitTypeDef of  associated handle.
  * @param  hwdt  pointer to a IWDT_HandleTypeDef structure that contains
  *                the configuration information for the specified IWDT module.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_WDT_StructInit(IWDG_HandleTypeDef *hiwdg)
{
    assert_param(IS_IWDG_ALL_INSTANCE(hiwdg->Instance));
    hiwdg->Init.ResponseMode  = IWDT_RESET_MODE;
    hiwdg->Init.ResetPulseLen = IWDT_PCLK_CYCLES_32;
    hiwdg->Init.Counter = IWDT_TIMEOUT_16M_CLOCKS;
    /* Return function status */
    return HAL_OK;
}

/**
  * @brief  Set WatchDogTimer Reset Pulse Length
  * @param  hiwdg  pointer to a IWDG_HandleTypeDef structure that contains
  *                the configuration information for the specified IWDG module.
  * @param  rpl:reset pulse length
  * @retval None
  */
void HAL_WDT_SetResetPulseLength(IWDG_HandleTypeDef *hiwdg, uint32_t rpl)
{
    assert_param(IS_IWDG_ALL_INSTANCE(hiwdg->Instance));
    assert_param(IS_IWDG_PULSE_LEN(rpl));

    uint32_t tmp = hiwdg->Instance->CR;
    tmp &= ~IWDG_CR_RPL_Msk;
    tmp |= (rpl << IWDG_CR_RPL_Pos);
    hiwdg->Instance->CR = tmp;
}

/**
  * @brief  Set WatchDogTimer Response Mode
  * @param  hiwdg  pointer to a IWDG_HandleTypeDef structure that contains
  *                the configuration information for the specified IWDG module.
  * @param  mode:response mode.  
  * @retval None
  */
void HAL_WDT_SetResponseMode(IWDG_HandleTypeDef *hiwdg, uint32_t mode)
{
    assert_param(IS_IWDG_ALL_INSTANCE(hiwdg->Instance));
    assert_param(IS_IWDG_RMOD(mode));

    if(mode == IWDT_RESET_MODE)
    {
        hiwdg->Instance->CR &= ~IWDG_CR_RMOD_Msk;
    }
    else if(mode == IWDT_INTERRUPT_MODE)
    {
        hiwdg->Instance->CR |= IWDG_CR_RMOD_Msk;
    }
}

/**
  * @brief  Set WatchDogTimer Timeout Period
  * @param  hiwdg  pointer to a IWDG_HandleTypeDef structure that contains
  *                the configuration information for the specified IWDG module.
  * @param  timeout: timeout period
  * @retval None
  */
void HAL_WDT_SetTimeoutPeriod(IWDG_HandleTypeDef *hiwdg, uint32_t timeout)
{
    assert_param(IS_IWDG_ALL_INSTANCE(hiwdg->Instance));
    assert_param(IS_IWDG_COUNTER(timeout));

    uint32_t tmp = hiwdg->Instance->TORR;
    tmp &= ~IWDG_TORR_TOP_Msk;
    tmp |= timeout;
    hiwdg->Instance->TORR = tmp;
}

/**
  * @brief  Get WatchDogTimer Current Counter Value
  * @param  hiwdg  pointer to a IWDG_HandleTypeDef structure that contains
  *                the configuration information for the specified IWDG module.
  * @retval current counter value
  */
uint32_t HAL_WDT_GetCurrentCounterValue(IWDG_HandleTypeDef *hiwdg)
{
    assert_param(IS_IWDG_ALL_INSTANCE(hiwdg->Instance));

    return hiwdg->Instance->CCVR;
}

/**
  * @brief  Get WatchDogTimer interrupt status
  * @param  hiwdg  pointer to a IWDG_HandleTypeDef structure that contains
  *                the configuration information for the specified IWDG module.
  * @retval interrupt status,0 or 1
  */
uint32_t HAL_WDT_GetIntrStatus(IWDG_HandleTypeDef *hiwdg)
{
    assert_param(IS_IWDG_ALL_INSTANCE(hiwdg->Instance));

    return (hiwdg->Instance->STAT & IWDG_STAT_STAT);
}

/**
  * @brief  Clear WatchDogTimer interrupt status
  * @param  hiwdg  pointer to a IWDG_HandleTypeDef structure that contains
  *                the configuration information for the specified IWDG module.
  * @retval none
  */
#pragma GCC push_options
#pragma GCC optimize ("O0")
void HAL_WDT_ClearIntrStatus(IWDG_HandleTypeDef *hiwdg)
{
    assert_param(IS_IWDG_ALL_INSTANCE(hiwdg->Instance));

    uint32_t tmp = hiwdg->Instance->EOI;
}
#pragma GCC pop_options


/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/

/**
  * @brief  Initialize the IWDG according to the specified parameters in the
  *         IWDG_InitTypeDef and start watchdog. Before exiting function,
  *         watchdog is refreshed in order to have correct time base.
  * @param  hiwdg  pointer to a IWDG_HandleTypeDef structure that contains
  *                the configuration information for the specified IWDG module.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_IWDG_Init(IWDG_HandleTypeDef *hiwdg)
{
    /* Check the IWDG handle allocation */
    if (hiwdg == NULL)
    {
        return HAL_ERROR;
    }

#if(defined USE_PERIPHERAL_LOCK && USE_PERIPHERAL_LOCK == 1U)
    __HAL_CHECK_PERI_LOCK((uint32_t)(hiwdg->Instance));
#endif
    /* Check the parameters */
    assert_param(IS_IWDG_ALL_INSTANCE(hiwdg->Instance));
    assert_param(IS_IWDG_RMOD(hiwdg->Init.ResponseMode));
    assert_param(IS_IWDG_PULSE_LEN(hiwdg->Init.ResetPulseLen));
    assert_param(IS_IWDG_COUNTER(hiwdg->Init.Counter));

    uint32_t tempreg = 0;

    tempreg  = hiwdg->Instance->CR;
    tempreg &= ~(IWDG_CR_RMOD_Msk | IWDG_CR_RPL_Msk);
    tempreg |= hiwdg->Init.ResetPulseLen;
    tempreg |= hiwdg->Init.ResponseMode;
    hiwdg->Instance->CR = tempreg;

    tempreg  = hiwdg->Instance->TORR;
    tempreg &= ~IWDG_TORR_TOP_Msk;
    tempreg |= hiwdg->Init.Counter;
    hiwdg->Instance->TORR = tempreg;

    __HAL_IWDG_RELOAD_COUNTER(hiwdg);

    __HAL_IWDG_START(hiwdg);

#if(defined USE_PERIPHERAL_LOCK && USE_PERIPHERAL_LOCK == 1U)
    __HAL_SET_PERI_LOCK((uint32_t)(hiwdg->Instance), PERIPHERAL_INITED);
#endif
    return HAL_OK;
}

/** @addtogroup IWDG_Exported_Functions_Group2
  *  @brief   IO operation functions
  *
@verbatim
 ===============================================================================
                      ##### IO operation functions #####
 ===============================================================================
 [..]  This section provides functions allowing to:
      (+) Refresh the IWDG.

@endverbatim
  * @{
  */

/**
  * @brief  Refresh the IWDG.
  * @param  hiwdg  pointer to a IWDG_HandleTypeDef structure that contains
  *                the configuration information for the specified IWDG module.
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_IWDG_Refresh(IWDG_HandleTypeDef *hiwdg)
{
    assert_param(hiwdg != NULL);

    /* Reload IWDG counter with value defined in the reload register */
    __HAL_IWDG_RELOAD_COUNTER(hiwdg);

    /* Return function status */
    return HAL_OK;
}

/**
  * @}
  */



#endif
