/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2023-01-12     mazy         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_DISPLAY_MODULE_ENABLED


//void Dump_Display_Register(void)
//{
//    printf("\n=======================================\n");
//    printf("CR:%08X \n",            DISPLAY->CR);
//    printf("IER:%08X \n",           DISPLAY->IER);
//    printf("ISR:%08X \n",           DISPLAY->ISR);
//    printf("CH0_PR1:%08X \n",       DISPLAY->CH0_PR1);
//    printf("CH0_PR2:%08X \n",       DISPLAY->CH0_PR2);
//    printf("CH0_PR3:%08X \n",       DISPLAY->CH0_PR3);
//    printf("CH0_PR4:%08X \n",       DISPLAY->CH0_PR4);
//    printf("CH0_FTB:%08X \n",       DISPLAY->CH0_FTB);
//    printf("CH0_CC_MAT_R:%08X \n",  DISPLAY->CH0_CC_MAT_R);
//    printf("CH0_CC_MAT_G:%08X \n",  DISPLAY->CH0_CC_MAT_G);
//    printf("CH0_BASE_ADDR:%08X \n", DISPLAY->CH0_BASE_ADDR);
//    printf("CH0_CC_MAT_B:%08X \n",  DISPLAY->CH0_CC_MAT_B);
//    printf("CH0_PR1_15:%08X \n",    DISPLAY->CH0_PR1_15);
//    printf("CH0_PR2_15:%08X \n",    DISPLAY->CH0_PR2_15);
//    printf("CH0_PR3_15:%08X \n",    DISPLAY->CH0_PR3_15);
//    printf("CH0_PR4_15:%08X \n",    DISPLAY->CH0_PR4_15);
//    printf("CH0_STC:%08X \n",       DISPLAY->CH0_STC);
//    printf("CH0_CO_CG_FAC:%08X \n", DISPLAY->CH0_CO_CG_FAC);
//    printf("CH1_BASE_ADDR:%08X \n", DISPLAY->CH1_BASE_ADDR);
//    printf("BURST_LEN:%08X \n",     DISPLAY->BURST_LEN);
//    printf("CH1_FTB:%08X \n",       DISPLAY->CH1_FTB);
//    printf("CH1_CC_MAT_R:%08X \n",  DISPLAY->CH1_CC_MAT_R);
//    printf("CH1_CC_MAT_G:%08X \n",  DISPLAY->CH1_CC_MAT_G);
//    printf("CH1_CC_MAT_B:%08X \n",  DISPLAY->CH1_CC_MAT_B);
//    printf("CH1_CO_CG_FAC:%08X \n", DISPLAY->CH1_CO_CG_FAC);
//    printf("CH1_PR1:%08X \n",       DISPLAY->CH1_PR1);
//    printf("CH1_PR2:%08X \n",       DISPLAY->CH1_PR2);
//    printf("CH1_PR3:%08X \n",       DISPLAY->CH1_PR3);
//    printf("CH1_PR4:%08X \n",       DISPLAY->CH1_PR4);
//    printf("=======================================\n");
//}


/**
  * @brief  Initialize the DISPLAY MSP.
  * @param  hdisplay pointer to a DISPLAY_HandleTypeDef structure that contains
  *               the configuration information for DISPLAY module.
  * @retval None
  */
__WEAK void HAL_DISPLAY_MspInit(DISPLAY_HandleTypeDef *hdisplay)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(hdisplay);

    /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DISPLAY_MspInit should be implemented in the user file
    */
}

/**
  * @brief  De-Initialize the DISPLAY MSP.
  * @param  hdisplay pointer to a DISPLAY_HandleTypeDef structure that contains
  *               the configuration information for DISPLAY module.
  * @retval None
  */
__WEAK void HAL_DISPLAY_MspDeInit(DISPLAY_HandleTypeDef *hdisplay)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(hdisplay);

    /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DISPLAY_MspDeInit should be implemented in the user file
    */
}

/**
  * @brief  Fills each DISPLAY_InitStruct member with its default value.
  * @param  DISPLAY_InitStruct: pointer to a DISPLAY_InitTypeDef structure
  *         which will be initialized.
  * @retval None
  */
void HAL_Display_StructInit(DISPLAY_InitTypeDef* DISPLAY_InitStruct)
{
  /* DISPLAY_InitStruct members default value */
    DISPLAY_InitStruct->OutputMode = DISPLAY_OUTPUT_MODE_RGB;
    DISPLAY_InitStruct->ColorMode = DISPLAY_COLOR_MODE_SFBC;
    DISPLAY_InitStruct->Channel0Status = DISPLAY_CHANNEL0_ENABLE;
    DISPLAY_InitStruct->Channel1Status = DISPLAY_CHANNEL1_DISABLE;
    DISPLAY_InitStruct->EnlargeStatus = DISPLAY_ENLARGE_DISABLE;
    DISPLAY_InitStruct->UpdateRamStatus = DISPLAY_UPDATERAM_ENABLE;
    DISPLAY_InitStruct->VsInvert = DISPLAY_VS_INVERT_DISABLE;
    DISPLAY_InitStruct->HsInvert = DISPLAY_HS_INVERT_DISABLE;
    DISPLAY_InitStruct->ClkInvert = DISPLAY_CLK_INVERT_DISABLE;
    DISPLAY_InitStruct->Ch0Bright = DISPLAY_BRIGHT_DEFAULT;
    DISPLAY_InitStruct->Ch0Contrast = DISPLAY_CONTRAST_DEFAULT;
    DISPLAY_InitStruct->Ch0Saturation = DISPLAY_SATURATION_DEFAULT;
    DISPLAY_InitStruct->Ch1ColorMode = DISPLAY_CH1_COLOR_MODE_SFBC;
    DISPLAY_InitStruct->Ch1UpdateRamStatus = DISPLAY_CH1_UPDATERAM_ENABLE;
    DISPLAY_InitStruct->Ch1VsInvert = DISPLAY_CH1_VS_INVERT_DISABLE;
    DISPLAY_InitStruct->Ch1HsInvert = DISPLAY_CH1_HS_INVERT_DISABLE;
    DISPLAY_InitStruct->Ch1ClkInvert = DISPLAY_CH1_CLK_INVERT_DISABLE;
    DISPLAY_InitStruct->Ch1Bright = DISPLAY_BRIGHT_DEFAULT;
    DISPLAY_InitStruct->Ch1Contrast = DISPLAY_CONTRAST_DEFAULT;
    DISPLAY_InitStruct->Ch1Saturation = DISPLAY_SATURATION_DEFAULT;
    DISPLAY_InitStruct->isMipiMode = 0;
}

/**
    *    @brief set display parameter
    *    @param Hpixels: horizental pixels.
    *    @param HSyncPW: horizental sync pulse width.
    *    @param HFnPrch: horizental front porch.
    *    @param HBkPrch: horizental back porch.
    *    @param VLines: vertical pixels.
    *    @param VSyncPW: vertical sync pulse width.
    *    @param VFnPrch: vertical front porch.
    *    @param VBkPrch: vertical front porch.
    *    @retval none
    */
static HAL_StatusTypeDef HAL_DISPLAY_SetParam(DISPLAY_HandleTypeDef *hdisplay)
{
    HAL_StatusTypeDef errorcode = HAL_OK;
    uint32_t tmpreg = 0;

    DISPLAY_BinConfPar *cfg = &(hdisplay->Init.Par.Cfg);
    DISPLAY_BinConfPar *ch1cfg = &(hdisplay->Init.Par.Ch1Cfg);

    /* Process Locked */
    __HAL_LOCK(hdisplay);

    if (hdisplay->State != HAL_DISPLAY_STATE_READY)
    {
        errorcode = HAL_BUSY;
        goto error;
    }

    hdisplay->State = HAL_DISPLAY_STATE_BUSY;

    if(hdisplay->Init.Channel0Status == DISPLAY_CHANNEL0_ENABLE)
    {
        hdisplay->Instance->CH0_PR1 = (uint32_t)((cfg->Hpixels << DISPLAY_PARAM1_HPIXELS_Pos) | cfg->HSyncPW);
        hdisplay->Instance->CH0_PR2 = (uint32_t)((cfg->HFnPrch << DISPLAY_PARAM2_HFNPRCH_Pos) | cfg->HBkPrch);
        hdisplay->Instance->CH0_PR3 = (uint32_t)((cfg->VLines  << DISPLAY_PARAM3_VLINES_Pos)  | cfg->VSyncPW);
        hdisplay->Instance->CH0_PR4 = (uint32_t)((cfg->VFnPrch << DISPLAY_PARAM4_VFNPRCH_Pos) | cfg->VBkPrch);
        switch(hdisplay->Init.ColorMode)
        {
            case DISPLAY_COLOR_MODE_RGBA8888:
                hdisplay->Instance->CH0_FTB = (uint32_t)(((cfg->Hpixels & 0x01) ? (cfg->Hpixels + 1) : cfg->Hpixels) * (cfg->VLines)) * 4;
                break;
            case DISPLAY_COLOR_MODE_RGB565:
                hdisplay->Instance->CH0_FTB = (uint32_t)(((cfg->Hpixels & 0x03) ? (cfg->Hpixels + 4 - (cfg->Hpixels & 0x03)) : cfg->Hpixels) * (cfg->VLines)) * 2;
                break;
            case DISPLAY_COLOR_MODE_RGB:
                hdisplay->Instance->CH0_FTB = (uint32_t)(((cfg->Hpixels & 0x07) ? (cfg->Hpixels + 8 - (cfg->Hpixels & 0x07)) : cfg->Hpixels) * (cfg->VLines)) * 3;
                break;
            case DISPLAY_COLOR_MODE_SFBC:
                hdisplay->Instance->CH0_FTB = (uint32_t)(((cfg->Hpixels & 0x03) ? (cfg->Hpixels + 4 - (cfg->Hpixels & 0x03)) : cfg->Hpixels) * ((cfg->VLines & 0x03) ? (cfg->VLines + 4 - (cfg->VLines & 0x03)) : cfg->VLines));
                break;
            case DISPLAY_COLOR_MODE_Y8:
                hdisplay->Instance->CH0_FTB = (uint32_t)(((cfg->Hpixels & 0x07) ? (cfg->Hpixels + 8 - (cfg->Hpixels & 0x07)) : cfg->Hpixels) * (cfg->VLines));
                break;
            default:
                errorcode = HAL_ERROR;
                break;
        }
    }

    if(hdisplay->Init.Channel1Status == DISPLAY_CHANNEL1_ENABLE)
    {
        hdisplay->Instance->CH1_PR1 = (uint32_t)((ch1cfg->Hpixels << DISPLAY_PARAM1_HPIXELS_Pos) | ch1cfg->HSyncPW);
        hdisplay->Instance->CH1_PR2 = (uint32_t)((ch1cfg->HFnPrch << DISPLAY_PARAM2_HFNPRCH_Pos) | ch1cfg->HBkPrch);
        hdisplay->Instance->CH1_PR3 = (uint32_t)((ch1cfg->VLines  << DISPLAY_PARAM3_VLINES_Pos)  | ch1cfg->VSyncPW);
        hdisplay->Instance->CH1_PR4 = (uint32_t)((ch1cfg->VFnPrch << DISPLAY_PARAM4_VFNPRCH_Pos) | ch1cfg->VBkPrch);
        switch(hdisplay->Init.Ch1ColorMode)
        {
            case DISPLAY_CH1_COLOR_MODE_RGBA8888:
                hdisplay->Instance->CH1_FTB = (uint32_t)(((cfg->Hpixels & 0x01) ? (cfg->Hpixels + 1) : cfg->Hpixels) * (cfg->VLines)) * 4;
                break;
            case DISPLAY_CH1_COLOR_MODE_RGB565:
                hdisplay->Instance->CH1_FTB = (uint32_t)(((cfg->Hpixels & 0x03) ? (cfg->Hpixels + 4 - (cfg->Hpixels & 0x03)) : cfg->Hpixels) * (cfg->VLines)) * 2;
                break;
            case DISPLAY_CH1_COLOR_MODE_RGB:
                hdisplay->Instance->CH1_FTB = (uint32_t)(((cfg->Hpixels & 0x07) ? (cfg->Hpixels + 8 - (cfg->Hpixels & 0x07)) : cfg->Hpixels) * (cfg->VLines)) * 3;
                break;
            case DISPLAY_CH1_COLOR_MODE_SFBC:
                hdisplay->Instance->CH1_FTB = (uint32_t)(((cfg->Hpixels & 0x03) ? (cfg->Hpixels + 4 - (cfg->Hpixels & 0x03)) : cfg->Hpixels) * ((cfg->VLines & 0x03) ? (cfg->VLines + 4 - (cfg->VLines & 0x03)) : cfg->VLines));
                break;
            case DISPLAY_CH1_COLOR_MODE_Y8:
                hdisplay->Instance->CH1_FTB = (uint32_t)(((cfg->Hpixels & 0x07) ? (cfg->Hpixels + 8 - (cfg->Hpixels & 0x07)) : cfg->Hpixels) * (cfg->VLines));
                break;
            default:
                errorcode = HAL_ERROR;
                break;
        }
    }

error:
    hdisplay->State = HAL_DISPLAY_STATE_READY;
    /* Process Unlocked */
    __HAL_UNLOCK(hdisplay);
    return errorcode;
}

/**
  * @brief  Initialize the DISPLAY according to the specified parameters
  *         in the DISPLAY_InitTypeDef and initialize the associated handle.
  * @param  hdisplay pointer to a DISPLAY_HandleTypeDef structure that contains
  *               the configuration information for DISPLAY module.
  * @retval DISPLAY error code in bitmap format
  */
extern u16 gDisplayWidth, gDisplayHeight;
HAL_StatusTypeDef HAL_Display_Init(DISPLAY_HandleTypeDef *hdisplay)
{
    DISPLAY_BinParam *par = &hdisplay->Init.Par;
    uint32_t tmpreg = 0;

    /* Check the DISPLAY handle allocation */
    if (hdisplay == NULL)
    {
        return HAL_ERROR;
    }

    /* Check the parameters */
    assert_param(IS_DISPLAY_INSTANCE(hdisplay->Instance));
    assert_param(IS_DISPLAY_OUTPUT_MODE(hdisplay->Init.OutputMode));
    assert_param(IS_DISPLAY_COLOR_MODE(hdisplay->Init.ColorMode));

    if (hdisplay->State == HAL_DISPLAY_STATE_RESET)
    {
        /* Allocate lock resource and initialize it */
        hdisplay->Lock = HAL_UNLOCKED;

#if (USE_HAL_DISPLAY_REGISTER_CALLBACKS == 1U)
        /* Init the Display Callback settings */
        hdisplay->DrawDoneCallback     = HAL_DISPLAY_DrawDoneCallback;     /* Legacy weak DrawDoneCpltCallback */
        hdisplay->ErrorCallback        = HAL_DISPLAY_ErrorCallback;        /* Legacy weak ErrorCallback        */
        hdisplay->AbortCpltCallback    = HAL_DISPLAY_AbortCpltCallback;    /* Legacy weak AbortCpltCallback    */

        if (hdisplay->MspInitCallback == NULL)
        {
            hdisplay->MspInitCallback = HAL_DISPLAY_MspInit; /* Legacy weak MspInit  */
        }

        /* Init the low level hardware : GPIO, CLOCK, ECLIC... */
        hdisplay->MspInitCallback(hdisplay);
#else
        /* Init the low level hardware : GPIO, CLOCK, ECLIC... */
        HAL_DISPLAY_MspInit(hdisplay);
#endif /* USE_HAL_DISPLAY_REGISTER_CALLBACKS */
    }

    hdisplay->State = HAL_DISPLAY_STATE_BUSY;

    __HAL_DISPLAY_DISABLE(hdisplay);

    hdisplay->Init.ClkInvert = (par->PolarityPara & 0x1) ? DISPLAY_CLK_INVERT_ENABLE : DISPLAY_CLK_INVERT_DISABLE;
    hdisplay->Init.HsInvert  = (par->PolarityPara & 0x2) ? DISPLAY_HS_INVERT_ENABLE  : DISPLAY_HS_INVERT_DISABLE;
    hdisplay->Init.VsInvert  = (par->PolarityPara & 0x4) ? DISPLAY_VS_INVERT_ENABLE  : DISPLAY_VS_INVERT_DISABLE;

    hdisplay->Init.Ch1ClkInvert = (par->Ch1PolarityPara & 0x1) ? DISPLAY_CH1_CLK_INVERT_ENABLE : DISPLAY_CH1_CLK_INVERT_DISABLE;
    hdisplay->Init.Ch1HsInvert  = (par->Ch1PolarityPara & 0x2) ? DISPLAY_CH1_HS_INVERT_ENABLE  : DISPLAY_CH1_HS_INVERT_DISABLE;
    hdisplay->Init.Ch1VsInvert  = (par->Ch1PolarityPara & 0x4) ? DISPLAY_CH1_VS_INVERT_ENABLE  : DISPLAY_CH1_VS_INVERT_DISABLE;

    gDisplayWidth = hdisplay->Init.Par.Cfg.Hpixels;
    gDisplayHeight = hdisplay->Init.Par.Cfg.VLines;

    if(par->BaseAddr0 != 0)
    {
        __HAL_DISPLAY_SET_CHANNEL0_ADDRESS(hdisplay, par->BaseAddr0);
    }

    if(par->BaseAddr1 != 0)
    {
        __HAL_DISPLAY_SET_CHANNEL1_ADDRESS(hdisplay, par->BaseAddr1);
    }

    tmpreg |= (uint32_t)hdisplay->Init.OutputMode | hdisplay->Init.ColorMode |
            hdisplay->Init.Channel0Status | hdisplay->Init.Channel1Status |
            hdisplay->Init.EnlargeStatus | hdisplay->Init.UpdateRamStatus |
            hdisplay->Init.VsInvert | hdisplay->Init.HsInvert |
            hdisplay->Init.ClkInvert | hdisplay->Init.Ch1ColorMode |
            hdisplay->Init.Ch1UpdateRamStatus | hdisplay->Init.Ch1VsInvert |
            hdisplay->Init.Ch1HsInvert | hdisplay->Init.Ch1ClkInvert;

    hdisplay->Instance->CR = tmpreg;

    hdisplay->ErrorCode = 0;
    hdisplay->State     = HAL_DISPLAY_STATE_READY;

    HAL_DISPLAY_SetParam(hdisplay);

    /* Some LVDS need to set this reg */
    if(hdisplay->CfgInfo.if_rgb2lvds_adapt)
    {
        *((volatile uint32_t *)RGB2LVDS_BASE) = 3;
    }
    
    if(!hdisplay->Init.isMipiMode)
    {
        __HAL_DISPLAY_ENABLE(hdisplay);
    }

    return HAL_OK;
}

HAL_StatusTypeDef HAL_DISPLAY_SetParamForRotate(DISPLAY_HandleTypeDef *hdisplay, uint8_t channel)
{
    HAL_StatusTypeDef errorcode = HAL_OK;
    uint32_t tempreg = 0;

    /* Check the parameters */
    assert_param(IS_DISPLAY_CHANNEL(channel));

    /* Process Locked */
    __HAL_LOCK(hdisplay);

    if (hdisplay->State != HAL_DISPLAY_STATE_READY)
    {
        errorcode = HAL_BUSY;
        goto error;
    }

    hdisplay->State = HAL_DISPLAY_STATE_BUSY;

    if(DISPLAY_CHANNEL0 == channel)
    {
        tempreg = hdisplay->Instance->CH0_PR1 & (~DISPLAY_PARAM1_HSYNCPW_Msk);
        hdisplay->Instance->CH0_PR1 &= DISPLAY_PARAM1_HSYNCPW_Msk;
        hdisplay->Instance->CH0_PR1 |= (DISPLAY->CH0_PR3 & DISPLAY_PARAM3_VLINES_Msk);
        hdisplay->Instance->CH0_PR3 &= DISPLAY_PARAM3_VSYNCPW_Msk;
        hdisplay->Instance->CH0_PR3 |= tempreg;
    }
    else
    {
        tempreg = hdisplay->Instance->CH1_PR1 & (~DISPLAY_PARAM1_HSYNCPW_Msk);
        hdisplay->Instance->CH1_PR1 &= DISPLAY_PARAM1_HSYNCPW_Msk;
        hdisplay->Instance->CH1_PR1 |= (DISPLAY->CH1_PR3 & DISPLAY_PARAM3_VLINES_Msk);
        hdisplay->Instance->CH1_PR3 &= DISPLAY_PARAM3_VSYNCPW_Msk;
        hdisplay->Instance->CH1_PR3 |= tempreg;
    }

error:
    hdisplay->State = HAL_DISPLAY_STATE_READY;
    /* Process Unlocked */
    __HAL_UNLOCK(hdisplay);
    return errorcode;
}

/**
  * @brief  Return the DISPLAY error code.
  * @param  hdisplay pointer to a DISPLAY_HandleTypeDef structure that contains
  *               the configuration information for DISPLAY module.
  * @retval DISPLAY error code in bitmap format
  */
uint32_t HAL_DISPLAY_GetError(DISPLAY_HandleTypeDef *hdisplay)
{
    /* Return DISPLAY ErrorCode */
    return hdisplay->ErrorCode;
}

/**
  * @brief  Draw done callback.
  * @param  hdisplay pointer to a DISPLAY_HandleTypeDef structure that contains
  *               the configuration information for DISPLAY module.
  * @retval None
  */
__WEAK void HAL_DISPLAY_DrawDoneCallback(DISPLAY_HandleTypeDef *hdisplay)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdisplay);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DISPLAY_TxCpltCallback should be implemented in the user file
   */
}

/**
  * @brief  DISPLAY fifo error callback.
  * @param  hdisplay pointer to a DISPLAY_HandleTypeDef structure that contains
  *               the configuration information for DISPLAY module.
  * @retval None
  */
__WEAK void HAL_DISPLAY_ErrorCallback(DISPLAY_HandleTypeDef *hdisplay)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdisplay);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DISPLAY_ErrorCallback should be implemented in the user file
   */
  /* NOTE : The ErrorCode parameter in the hdisplay handle is updated by the DISPLAY processes
            and user can use HAL_DISPLAY_GetError() API to check the latest error occurred
   */
}

/**
  * @brief  DISPLAY Abort Complete callback.
  * @param  hdisplay DISPLAY handle.
  * @retval None
  */
__WEAK void HAL_DISPLAY_AbortCpltCallback(DISPLAY_HandleTypeDef *hdisplay)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hdisplay);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_DISPLAY_AbortCpltCallback can be implemented in the user file.
   */
}

#if (USE_HAL_DISPLAY_REGISTER_CALLBACKS == 1U)
/**
  * @brief  Register a User DISPLAY Callback
  *         To be used instead of the weak predefined callback
  * @param  hdisplay Pointer to a DISPLAY_HandleTypeDef structure that contains
  *                the configuration information for the specified DISPLAY.
  * @param  CallbackID ID of the callback to be registered
  * @param  pCallback pointer to the Callback function
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DISPLAY_RegisterCallback(DISPLAY_HandleTypeDef *hdisplay, HAL_DISPLAY_CallbackIDTypeDef CallbackID, \
        pDISPLAY_CallbackTypeDef pCallback)
{
    HAL_StatusTypeDef status = HAL_OK;

    if (pCallback == NULL)
    {
        /* Update the error code */
        hdisplay->ErrorCode |= HAL_DISPLAY_ERROR_INVALID_CALLBACK;

        return HAL_ERROR;
    }
    /* Process locked */
    __HAL_LOCK(hdisplay);

    if (HAL_DISPLAY_STATE_READY == hdisplay->State)
    {
        switch (CallbackID)
        {
        case HAL_DISPLAY_DRAW_DONE_CB_ID :
            hdisplay->DrawDoneCallback = pCallback;

        case HAL_DISPLAY_ERROR_CB_ID :
            hdisplay->ErrorCallback = pCallback;
            break;

        case HAL_DISPLAY_ABORT_CB_ID :
            hdisplay->AbortCpltCallback = pCallback;
            break;

        case HAL_DISPLAY_MSPINIT_CB_ID :
            hdisplay->MspInitCallback = pCallback;
            break;

        case HAL_DISPLAY_MSPDEINIT_CB_ID :
            hdisplay->MspDeInitCallback = pCallback;
            break;

        default :
            /* Update the error code */
            SET_BIT(hdisplay->ErrorCode, HAL_DISPLAY_ERROR_INVALID_CALLBACK);

            /* Return error status */
            status =  HAL_ERROR;
            break;
        }
    }
    else if (HAL_DISPLAY_STATE_RESET == hdisplay->State)
    {
        switch (CallbackID)
        {
        case HAL_DISPLAY_MSPINIT_CB_ID :
            hdisplay->MspInitCallback = pCallback;
            break;

        case HAL_DISPLAY_MSPDEINIT_CB_ID :
            hdisplay->MspDeInitCallback = pCallback;
            break;

        default :
            /* Update the error code */
            SET_BIT(hdisplay->ErrorCode, HAL_DISPLAY_ERROR_INVALID_CALLBACK);

            /* Return error status */
            status =  HAL_ERROR;
            break;
        }
    }
    else
    {
        /* Update the error code */
        SET_BIT(hdisplay->ErrorCode, HAL_DISPLAY_ERROR_INVALID_CALLBACK);

        /* Return error status */
        status =  HAL_ERROR;
    }

    /* Release Lock */
    __HAL_UNLOCK(hdisplay);
    return status;
}

/**
  * @brief  Unregister an DISPLAY Callback
  *         DISPLAY callback is redirected to the weak predefined callback
  * @param  hdisplay Pointer to a DISPLAY_HandleTypeDef structure that contains
  *                the configuration information for the specified DISPLAY.
  * @param  CallbackID ID of the callback to be unregistered
  * @retval HAL status
  */
HAL_StatusTypeDef HAL_DISPLAY_UnRegisterCallback(DISPLAY_HandleTypeDef *hdisplay, HAL_DISPLAY_CallbackIDTypeDef CallbackID)
{
    HAL_StatusTypeDef status = HAL_OK;

    /* Process locked */
    __HAL_LOCK(hdisplay);

    if (HAL_DISPLAY_STATE_READY == hdisplay->State)
    {
        switch (CallbackID)
        {
        case HAL_DISPLAY_DRAW_DONE_CB_ID :
            hdisplay->DrawDoneCallback = HAL_DISPLAY_DrawDoneCallback;         /* Legacy weak DrawDoneCallback     */
            break;

        case HAL_DISPLAY_ERROR_CB_ID :
            hdisplay->ErrorCallback = HAL_DISPLAY_ErrorCallback;               /* Legacy weak ErrorCallback        */
            break;

        case HAL_DISPLAY_ABORT_CB_ID :
            hdisplay->AbortCpltCallback = HAL_DISPLAY_AbortCpltCallback;       /* Legacy weak AbortCpltCallback    */
            break;

        case HAL_DISPLAY_MSPINIT_CB_ID :
            hdisplay->MspInitCallback = HAL_DISPLAY_MspInit;                   /* Legacy weak MspInit              */
            break;

        case HAL_DISPLAY_MSPDEINIT_CB_ID :
            hdisplay->MspDeInitCallback = HAL_DISPLAY_MspDeInit;               /* Legacy weak MspDeInit            */
            break;

        default :
            /* Update the error code */
            SET_BIT(hdisplay->ErrorCode, HAL_DISPLAY_ERROR_INVALID_CALLBACK);

            /* Return error status */
            status =  HAL_ERROR;
            break;
        }
    }
    else if (HAL_DISPLAY_STATE_RESET == hdisplay->State)
    {
        switch (CallbackID)
        {
        case HAL_DISPLAY_MSPINIT_CB_ID :
            hdisplay->MspInitCallback = HAL_DISPLAY_MspInit;                   /* Legacy weak MspInit              */
            break;

        case HAL_DISPLAY_MSPDEINIT_CB_ID :
            hdisplay->MspDeInitCallback = HAL_DISPLAY_MspDeInit;               /* Legacy weak MspDeInit            */
            break;

        default :
            /* Update the error code */
            SET_BIT(hdisplay->ErrorCode, HAL_DISPLAY_ERROR_INVALID_CALLBACK);

            /* Return error status */
            status =  HAL_ERROR;
            break;
        }
    }
    else
    {
        /* Update the error code */
        SET_BIT(hdisplay->ErrorCode, HAL_DISPLAY_ERROR_INVALID_CALLBACK);

        /* Return error status */
        status =  HAL_ERROR;
    }

    /* Release Lock */
    __HAL_UNLOCK(hdisplay);
    return status;
}
#endif /* USE_HAL_DISPLAY_REGISTER_CALLBACKS */

/**
  * @brief  Handle DISPLAY interrupt request.
  * @param  hdisplay pointer to a DISPLAY_HandleTypeDef structure that contains
  *               the configuration information for the specified DISPLAY module.
  * @retval None
  */
void HAL_DISPLAY_IRQHandler(DISPLAY_HandleTypeDef *hdisplay)
{
    if ((__HAL_DISPLAY_GET_IT_SOURCE(hdisplay, DISPLAY_DRAW_DONE_INT) != RESET) && \
        (__HAL_DISPLAY_GET_FLAG(hdisplay, DISPLAY_DRAW_DONE_INT) != RESET))
    {
        __HAL_DISPLAY_CLEAR_FLAG(hdisplay, DISPLAY_DRAW_DONE_INT);
        if(hdisplay->DrawDoneCallback != NULL)
        {
            /* Draw done callback */
            hdisplay->DrawDoneCallback(hdisplay);
        }
        return;
    }

    if ((__HAL_DISPLAY_GET_IT_SOURCE(hdisplay, DISPLAY_FIFO_ERROR_INT) != RESET) && \
        (__HAL_DISPLAY_GET_FLAG(hdisplay, DISPLAY_FIFO_ERROR_INT) != RESET))
    {
        __HAL_DISPLAY_DISABLE_IT(hdisplay, DISPLAY_DRAW_DONE_INT_ENABLE | DISPLAY_FIFO_ERROR_INT_ENABLE);
        __HAL_DISPLAY_CLEAR_FLAG(hdisplay, DISPLAY_FIFO_ERROR_INT);
        if(hdisplay->ErrorCallback != NULL)
        {
            /* Error callback */
            hdisplay->ErrorCallback(hdisplay);
        }
        return;
    }
}

static void HAL_DISPLAY_GetCCM(DISPLAY_HandleTypeDef *hdisplay, uint8_t channel, DISPLAY_CCM_Type *pccm)
{
    uint32_t tmp = 0;
    DISPLAY_TypeDef *pdis = hdisplay->Instance;

    tmp = (DISPLAY_CHANNEL0 == channel) ? pdis->CH0_CC_MAT_R : pdis->CH1_CC_MAT_R;
    pccm->Mr3 = (tmp & 0xFF000000) >> 24;
    pccm->Mr2 = (tmp & 0x00FF0000) >> 16;
    pccm->Mr1 = (tmp & 0x0000FF00) >> 8;
    pccm->Mr0 =  tmp & 0x000000FF;

    tmp = (DISPLAY_CHANNEL0 == channel) ? pdis->CH0_CC_MAT_G : pdis->CH1_CC_MAT_G;
    pccm->Mg3 = (tmp & 0xFF000000) >> 24;
    pccm->Mg2 = (tmp & 0x00FF0000) >> 16;
    pccm->Mg1 = (tmp & 0x0000FF00) >> 8;
    pccm->Mg0 =  tmp & 0x000000FF;

    tmp = (DISPLAY_CHANNEL0 == channel) ? pdis->CH0_CC_MAT_B : pdis->CH1_CC_MAT_B;
    pccm->Mb3 = (tmp & 0xFF000000) >> 24;
    pccm->Mb2 = (tmp & 0x00FF0000) >> 16;
    pccm->Mb1 = (tmp & 0x0000FF00) >> 8;
    pccm->Mb0 =  tmp & 0x000000FF;
}

static void HAL_DISPLAY_SetCCM(DISPLAY_HandleTypeDef *hdisplay, uint8_t channel, const DISPLAY_CCM_Type *pccm)
{
    uint32_t tmp = 0;
    DISPLAY_TypeDef *pdis = hdisplay->Instance;

    tmp  = (uint32_t)(pccm->Mr3) << 24;
    tmp |= (uint32_t)(pccm->Mr2) << 16;
    tmp |= (uint32_t)(pccm->Mr1) << 8;
    tmp |= (uint32_t)(pccm->Mr0);
    __IO uint32_t *tmpRegAddr0 = (DISPLAY_CHANNEL0 == channel) ? &(pdis->CH0_CC_MAT_R) : &(pdis->CH1_CC_MAT_R);
    *tmpRegAddr0 = tmp;

    tmp  = (uint32_t)(pccm->Mg3) << 24;
    tmp |= (uint32_t)(pccm->Mg2) << 16;
    tmp |= (uint32_t)(pccm->Mg1) << 8;
    tmp |= (uint32_t)(pccm->Mg0);
    __IO uint32_t *tmpRegAddr1 = (DISPLAY_CHANNEL0 == channel) ? &(pdis->CH0_CC_MAT_G) : &(pdis->CH1_CC_MAT_G);
    *tmpRegAddr1 = tmp;

    tmp  = (uint32_t)(pccm->Mb3) << 24;
    tmp |= (uint32_t)(pccm->Mb2) << 16;
    tmp |= (uint32_t)(pccm->Mb1) << 8;
    tmp |= (uint32_t)(pccm->Mb0);
    __IO uint32_t *tmpRegAddr2 = (DISPLAY_CHANNEL0 == channel) ? &(pdis->CH0_CC_MAT_B) : &(pdis->CH1_CC_MAT_B);
    *tmpRegAddr2 = tmp;
}

static void HAL_DISPLAY_GetYCT(DISPLAY_HandleTypeDef *hdisplay, uint8_t channel, DISPLAY_YCT_Type *yct)
{
    uint32_t tmp = 0;
    DISPLAY_TypeDef *pdis = hdisplay->Instance;

    tmp = (DISPLAY_CHANNEL0 == channel) ? pdis->CH0_CO_CG_FAC : pdis->CH1_CO_CG_FAC;
    yct->Mcg1 = (tmp & 0xFF000000) >> 24;
    yct->Mcg0 = (tmp & 0x00FF0000) >> 16;
    yct->Mco1 = (tmp & 0x0000FF00) >> 8;
    yct->Mco0 =  tmp & 0x000000FF;
}

static void HAL_DISPLAY_SetYCT(DISPLAY_HandleTypeDef *hdisplay, uint8_t channel, const DISPLAY_YCT_Type *yct)
{
    uint32_t tmp = 0;
    DISPLAY_TypeDef *pdis = hdisplay->Instance;

    tmp  = (uint32_t)(yct->Mcg1) << 24;
    tmp |= (uint32_t)(yct->Mcg0) << 16;
    tmp |= (uint32_t)(yct->Mco1) << 8;
    tmp |= (uint32_t)(yct->Mco0);
    __IO uint32_t *tmpRegAddr = (DISPLAY_CHANNEL0 == channel) ? &(pdis->CH0_CO_CG_FAC) : &(pdis->CH1_CO_CG_FAC);
    *tmpRegAddr = tmp;
}

static void set_mat4_bright(uint32_t bright, DISPLAY_CCM_Type *pccm)
{
    uint8_t div_fix = (uint8_t)Divfix(itofix(bright, 16), itofix(DISPLAY_BRIGHT_MAX, 16), 7);
    uint8_t val_fix = (uint8_t)Mulfix(div_fix, 0xFF, 7);

    pccm->Mr0 = val_fix;
    pccm->Mr1 = 0;
    pccm->Mr2 = 0;
    //pccm->Mr3 = 0;

    pccm->Mg0 = 0;
    pccm->Mg1 = val_fix;
    pccm->Mg2 = 0;
    //pccm->Mg3 = 0;

    pccm->Mb0 = 0;
    pccm->Mb1 = 0;
    pccm->Mb2 = val_fix;
    //pccm->Mb3 = 0;
}

static void set_mat4_contrast(uint32_t contrast, DISPLAY_CCM_Type *pccm)
{
    uint8_t div_fix = (uint8_t)Divfix(itofix(contrast, 16), itofix(DISPLAY_CONTRAST_MAX, 16), 7);
    uint8_t val_fix = (uint8_t)Mulfix(div_fix, 0xFF, 7);

    //pccm->Mr0 = val_fix;
    //pccm->Mr1 = 0;
    //pccm->Mr2 = 0;
    pccm->Mr3 = DISPLAY_COLOR_MEDIAN-val_fix;//此时的val_fix作为0.8.0的定点数

    //pccm->Mg0 = 0;
    //pccm->Mg1 = val_fix;
    //pccm->Mg2 = 0;
    pccm->Mg3 = DISPLAY_COLOR_MEDIAN-val_fix;

    //pccm->Mb0 = 0;
    //pccm->Mb1 = 0;
    //pccm->Mb2 = val_fix;
    pccm->Mb3 = DISPLAY_COLOR_MEDIAN-val_fix;
}

/**
  * @brief  定点4x4矩阵相乘算法
  * @note   矩阵参数需要是无符号位
  * @retval none
  */
static void matrix_multiply_fixed_unsigned(const Mat4_t *mat_a, const Mat4_t *mat_b, Mat4_t *mat_c, unsigned char q)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        for (unsigned int j = 0; j < 4; ++j)
        {
            for (unsigned int k = 0; k < 4; ++k)
            {
                mat_c->m[i][j] += multip_fixed_unsigned(mat_a->m[i][k], mat_b->m[k][j], q);
            }
        }
    }
}

/**
  * @brief  Set DISPLAY contrast parameter.
  * @param  hdisplay pointer to a DISPLAY_HandleTypeDef structure that contains
  *               the configuration information for DISPLAY module.
  * @retval DISPLAY error code in bitmap format
  */
HAL_StatusTypeDef HAL_SetDisplayContrast(DISPLAY_HandleTypeDef *hdisplay, uint32_t channel, uint32_t contrast)
{
    Mat4_t matContrast;
    HAL_StatusTypeDef errorcode = HAL_OK;

    /* Check the parameters */
    assert_param(IS_DISPLAY_CHANNEL(channel));

    /* Process Locked */
    __HAL_LOCK(hdisplay);

    if (hdisplay->State != HAL_DISPLAY_STATE_READY)
    {
        errorcode = HAL_BUSY;
        goto error;
    }

    hdisplay->State = HAL_DISPLAY_STATE_BUSY;

    if(contrast > DISPLAY_CONTRAST_MAX)
    {
        errorcode = HAL_ERROR;
        goto error;
    }

    if(DISPLAY_CHANNEL0 == channel)
    {
        hdisplay->Init.Ch0Contrast = contrast;
        set_mat4_contrast(hdisplay->Init.Ch0Contrast, &(matContrast.ccm));
    }
    else
    {
        hdisplay->Init.Ch1Contrast = contrast;
        set_mat4_contrast(hdisplay->Init.Ch1Contrast, &(matContrast.ccm));
    }
    HAL_DISPLAY_SetCCM(hdisplay, channel, &(matContrast.ccm));
    //set_mat4_contrast(hdisplay->Init.Ch0Contrast, &(matContrast.ccm));
    //matrix_multiply_fixed_unsigned(&matBright, &matContrast, &matCcm, 7);
    //HAL_DISPLAY_SetCCM(hdisplay, &(matCcm.ccm));

error:
    hdisplay->State = HAL_DISPLAY_STATE_READY;
    /* Process Unlocked */
    __HAL_UNLOCK(hdisplay);
    return errorcode;
}

/**
  * @brief  Set DISPLAY brightness parameter.
  * @param  hdisplay pointer to a DISPLAY_HandleTypeDef structure that contains
  *               the configuration information for DISPLAY module.
  * @retval DISPLAY error code in bitmap format
  */
HAL_StatusTypeDef HAL_SetDisplayBrightness(DISPLAY_HandleTypeDef *hdisplay, uint32_t channel, uint32_t bright)
{
    Mat4_t matBright;
    HAL_StatusTypeDef errorcode = HAL_OK;

    /* Check the parameters */
    assert_param(IS_DISPLAY_CHANNEL(channel));

    /* Process Locked */
    __HAL_LOCK(hdisplay);

    if (hdisplay->State != HAL_DISPLAY_STATE_READY)
    {
        errorcode = HAL_BUSY;
        goto error;
    }

    hdisplay->State = HAL_DISPLAY_STATE_BUSY;

    if(bright > DISPLAY_BRIGHT_MAX)
    {
        errorcode = HAL_ERROR;
        goto error;
    }

    if(DISPLAY_CHANNEL0 == channel)
    {
        hdisplay->Init.Ch0Bright = bright;
        set_mat4_bright(hdisplay->Init.Ch0Bright, &(matBright.ccm));
    }
    else
    {
        hdisplay->Init.Ch1Bright = bright;
        set_mat4_bright(hdisplay->Init.Ch1Bright, &(matBright.ccm));
    }
    HAL_DISPLAY_SetCCM(hdisplay, channel, &(matBright.ccm));
    //set_mat4_contrast(hdisplay->Init.Ch0Contrast, &(matContrast.ccm));
    //matrix_multiply_fixed_unsigned(&matBright, &matContrast, &matCcm, 7);
    //HAL_DISPLAY_SetCCM(hdisplay, &(matCcm.ccm));

error:
    hdisplay->State = HAL_DISPLAY_STATE_READY;
    /* Process Unlocked */
    __HAL_UNLOCK(hdisplay);
    return errorcode;
}

static void set_mat2_hue_saturation(DISPLAY_HandleTypeDef *hdisplay, uint32_t saturation, int64_t hueAngle, DISPLAY_YCT_Type *pyct)
{
    uint8_t div_fix;
    uint8_t val_fix;
    uint8_t val_u8_cos_fix;
    uint8_t val_u8_sin_fix;
    int cos_hue_fix;
    int sin_hue_fix;

    div_fix = (uint8_t)Divfix(itofix(saturation, 6), itofix(DISPLAY_SATURATION_MAX, 6), 6);
    if(div_fix >= 0x40)
    {
        val_fix = (uint8_t)Mulfix(div_fix, 0x7F, 6);
    }
    else
    {
        div_fix = 0x40 - div_fix;
        val_fix = (uint8_t)Mulfix(div_fix, 0x7F, 6);
        val_fix |= 0x80;
    }

    double ang = hueAngle * (double)3.1415926 / 180;
    cos_hue_fix = cos(ang);//1.15.16
    sin_hue_fix = sin(ang);//1.15.16
    val_u8_cos_fix = ((uint8_t)(cos_hue_fix >> 10) | (cos_hue_fix > 0 ? 0x00 : 0x80));//1.1.6
    val_u8_sin_fix = ((uint8_t)(sin_hue_fix >> 10) | (sin_hue_fix > 0 ? 0x00 : 0x80));//1.1.6
    pyct->Mco0 = multip_fixed_signed(val_fix, val_u8_cos_fix, 6);
    pyct->Mco1 = multip_fixed_signed(val_fix, val_u8_sin_fix, 6);
    pyct->Mcg0 = multip_fixed_signed(val_fix, val_u8_sin_fix, 6) + 0x80;
    pyct->Mcg1 = multip_fixed_signed(val_fix, val_u8_cos_fix, 6);
}

/**
  * @brief  Set DISPLAY saturation parameter.
  * @param  hdisplay pointer to a DISPLAY_HandleTypeDef structure that contains
  *               the configuration information for DISPLAY module.
  * @retval DISPLAY error code in bitmap format
  */
HAL_StatusTypeDef HAL_SetDisplaySaturation(DISPLAY_HandleTypeDef *hdisplay, uint32_t channel, uint32_t saturation, int64_t angle)
{
    Mat2_t matYct;
    HAL_StatusTypeDef errorcode = HAL_OK;

    /* Check the parameters */
    assert_param(IS_DISPLAY_CHANNEL(channel));

    /* Process Locked */
    __HAL_LOCK(hdisplay);

    if (hdisplay->State != HAL_DISPLAY_STATE_READY)
    {
        errorcode = HAL_BUSY;
        goto error;
    }

    hdisplay->State = HAL_DISPLAY_STATE_BUSY;

    if(saturation > DISPLAY_SATURATION_MAX)
    {
        errorcode = HAL_ERROR;
        goto error;
    }

    if(DISPLAY_CHANNEL0 == channel)
    {
        hdisplay->Init.Ch0Saturation = saturation;
        set_mat2_hue_saturation(hdisplay, saturation, angle, &(matYct.yct));
    }
    else
    {
        hdisplay->Init.Ch1Saturation = saturation;
        set_mat2_hue_saturation(hdisplay, saturation, angle, &(matYct.yct));
    }
    HAL_DISPLAY_SetYCT(hdisplay, channel, &(matYct.yct));

error:
    hdisplay->State = HAL_DISPLAY_STATE_READY;
    /* Process Unlocked */
    __HAL_UNLOCK(hdisplay);
    return errorcode;
}

#endif /* HAL_DISPLAY_MODULE_ENABLED */
