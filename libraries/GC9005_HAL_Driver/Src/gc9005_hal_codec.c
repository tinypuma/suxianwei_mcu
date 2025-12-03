/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-08     huyt         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_CODEC_MODULE_ENABLED

static const float GainMAX = 95.0;
static const float VolumeGain[] = {60, 56,  52, 48,  44, 40,  36, 32,  28, 24,
                                   20, 18,  16, 14,  12, 11,  10,  9,   8,  7,
                                    6,  5, 4.5,  4, 3.5,  3, 2.5,  2, 1.5,  1,
                                  0.5,  0};

void HAL_CODEC_SetVolume(CODEC_HandleTypeDef *hcodec, int Volume)
{
    int index = 0;
    if(Volume > 100)
    {
        return;
    }
    CODEC_LINEOUT_GAIN_Type volumeControl;
    hcodec->Init.Volume = Volume;
    if(Volume <= 0)
    {
        __HAL_CODEC_DAC_OFF(hcodec);
    }
    else
    {
        index = Volume / 3;
        if(index > 32)
        {
            index = 32;
        }
        else if(index <= 0)
        {
            index = 1;
        }
        volumeControl = index - 1;
        //DAC LINEOUT GAIN
        MODIFY_REG(hcodec->Instance->DAC.value, CODEC_DAC_LINEOUT_GAIN_Msk, volumeControl << CODEC_DAC_LINEOUT_GAIN_Pos);
        __HAL_CODEC_DAC_ON(hcodec);
    }
}

void HAL_CODEC_StructInit(CODEC_HandleTypeDef *hcodec)
{
    hcodec->Init.ADCMode = CODEC_SLAVE;  //must be slave mode
    hcodec->Init.DACMode = CODEC_SLAVE;
    hcodec->Init.ChannelSet = CODEC_CHANNEL_SET00;
    hcodec->Init.Volume = 50;
    hcodec->Init.PM_DAC = 0;
    hcodec->Init.PM_ADC = 0;
    hcodec->Init.HPF_MUX_EN = 1;

    for(int channel=0; channel<3; channel++)
    {
        hcodec->Init.chx[channel].LINE1_EN = 0;
        hcodec->Init.chx[channel].LINE2_EN = 0;
        hcodec->Init.chx[channel].MIC_N_EN = 0;
        hcodec->Init.chx[channel].MIC_P_EN = 0;
        hcodec->Init.chx[channel].VMID_EN = 1;
        hcodec->Init.chx[channel].MIC_PGA_RIN = 2;
        hcodec->Init.chx[channel].VMID_RIN = 2;
        hcodec->Init.chx[channel].MIC_PGA_RF = 4;
    }
}

__WEAK void HAL_CODEC_MspInit(CODEC_HandleTypeDef *hcodec)
{
    /* Prevent unused argument(s) compilation warning */
    UNUSED(hcodec);

    /* NOTE : This function Should not be modified, when the callback is needed,
            the HAL_CODEC_MspInit could be implemented in the user file
    */
}

void HAL_CODEC_Init(CODEC_HandleTypeDef *hcodec)
{
#if (USE_HAL_CODEC_REGISTER_CALLBACKS == 1U)
    if (hcodec->MspInitCallback == NULL)
    {
        hcodec->MspInitCallback = HAL_CODEC_MspInit; /* Legacy weak MspInit  */
    }
    /* Init the low level hardware : GPIO, CLOCK, NVIC... */
    hcodec->MspInitCallback(hcodec);
#else
    /* Init the low level hardware : GPIO, CLOCK, CORTEX...etc */
    HAL_CODEC_MspInit(hcodec);
#endif /* USE_HAL_CODEC_REGISTER_CALLBACKS */

    uint32_t tempreg = hcodec->Instance->POWER.value;
    ((union _CODEC_Reg00 *)&tempreg)->bits.SUSPEND = 0;
    ((union _CODEC_Reg00 *)&tempreg)->bits.PD_BIAS = 0;
    ((union _CODEC_Reg00 *)&tempreg)->bits.PD_BUFFER = 0;
    ((union _CODEC_Reg00 *)&tempreg)->bits.PD_ADC1 = 0;
    ((union _CODEC_Reg00 *)&tempreg)->bits.PD_ADC2 = 0;
    ((union _CODEC_Reg00 *)&tempreg)->bits.PD_ADC3 = 0;
    ((union _CODEC_Reg00 *)&tempreg)->bits.PD_CHOP = 0;
    ((union _CODEC_Reg00 *)&tempreg)->bits.PM_ADC = 0;
    ((union _CODEC_Reg00 *)&tempreg)->bits.PD_DAC = 0;
    ((union _CODEC_Reg00 *)&tempreg)->bits.PM_DAC = 0;
    hcodec->Instance->POWER.value = tempreg;

    tempreg = 0;// read back is error, so write only
    ((union _CODEC_Reg04 *)&tempreg)->bits.ADC_MUTE_EN = 0;
    ((union _CODEC_Reg04 *)&tempreg)->bits.ADC_MUTE_SEL = 0;
    ((union _CODEC_Reg04 *)&tempreg)->bits.CHOP_CLK = 1;
    ((union _CODEC_Reg04 *)&tempreg)->bits.HP_PREV_EN = 1;
    ((union _CODEC_Reg04 *)&tempreg)->bits.HP_TIME_SET = 0;
    ((union _CODEC_Reg04 *)&tempreg)->bits.CIC_MUX_EN = 1;
    ((union _CODEC_Reg04 *)&tempreg)->bits.CIC_DOWN_MUX = 1;
    ((union _CODEC_Reg04 *)&tempreg)->bits.HPF_MUX_EN = hcodec->Init.HPF_MUX_EN;
    ((union _CODEC_Reg04 *)&tempreg)->bits.MICBIAS_EN = 1;
    hcodec->Instance->ADC.value = tempreg;

    tempreg = hcodec->Instance->ADC_CH1.value;
    ((union _CODEC_Channel *)&tempreg)->bits.LINE1_EN = hcodec->Init.chx[0].LINE1_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.LINE2_EN = hcodec->Init.chx[0].LINE2_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.MIC_N_EN = hcodec->Init.chx[0].MIC_N_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.MIC_P_EN = hcodec->Init.chx[0].MIC_P_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.VMID_EN = hcodec->Init.chx[0].VMID_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.MIC_PGA_RIN = hcodec->Init.chx[0].MIC_PGA_RIN;
    ((union _CODEC_Channel *)&tempreg)->bits.VMID_RIN = hcodec->Init.chx[0].VMID_RIN;
    ((union _CODEC_Channel *)&tempreg)->bits.MIC_PGA_RF = hcodec->Init.chx[0].MIC_PGA_RF;
    hcodec->Instance->ADC_CH1.value = tempreg;

    tempreg = hcodec->Instance->ADC_CH2.value;
    ((union _CODEC_Channel *)&tempreg)->bits.LINE1_EN = hcodec->Init.chx[1].LINE1_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.LINE2_EN = hcodec->Init.chx[1].LINE2_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.MIC_N_EN = hcodec->Init.chx[1].MIC_N_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.MIC_P_EN = hcodec->Init.chx[1].MIC_P_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.VMID_EN = hcodec->Init.chx[1].VMID_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.MIC_PGA_RIN = hcodec->Init.chx[1].MIC_PGA_RIN;
    ((union _CODEC_Channel *)&tempreg)->bits.VMID_RIN = hcodec->Init.chx[1].VMID_RIN;
    ((union _CODEC_Channel *)&tempreg)->bits.MIC_PGA_RF = hcodec->Init.chx[1].MIC_PGA_RF;
    hcodec->Instance->ADC_CH2.value = tempreg;

    tempreg = hcodec->Instance->ADC_CH3.value;
    ((union _CODEC_Channel *)&tempreg)->bits.LINE1_EN = hcodec->Init.chx[2].LINE1_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.LINE2_EN = hcodec->Init.chx[2].LINE2_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.MIC_N_EN = hcodec->Init.chx[2].MIC_N_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.MIC_P_EN = hcodec->Init.chx[2].MIC_P_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.VMID_EN = hcodec->Init.chx[2].VMID_EN;
    ((union _CODEC_Channel *)&tempreg)->bits.MIC_PGA_RIN = hcodec->Init.chx[2].MIC_PGA_RIN;
    ((union _CODEC_Channel *)&tempreg)->bits.VMID_RIN = hcodec->Init.chx[2].VMID_RIN;
    ((union _CODEC_Channel *)&tempreg)->bits.MIC_PGA_RF = hcodec->Init.chx[2].MIC_PGA_RF;
    hcodec->Instance->ADC_CH3.value = tempreg;

    tempreg = hcodec->Instance->DAC.value;
    ((union _CODEC_Reg14 *)&tempreg)->bits.DATA_MUTE = 0;
    ((union _CODEC_Reg14 *)&tempreg)->bits.DATA_CLEAR = 0;
    ((union _CODEC_Reg14 *)&tempreg)->bits.RAM_CLEAR = 0;
    ((union _CODEC_Reg14 *)&tempreg)->bits.LINE_MUTE = 0;
    ((union _CODEC_Reg14 *)&tempreg)->bits.DWA_EN = 1;
    ((union _CODEC_Reg14 *)&tempreg)->bits.SDM_FPS = 0;
    ((union _CODEC_Reg14 *)&tempreg)->bits.SDM_GAIN = 3;
    ((union _CODEC_Reg14 *)&tempreg)->bits.LINEOUT_GAIN = 0x10;
    hcodec->Instance->DAC.value = tempreg;

    //channel set
    tempreg = hcodec->Instance->IIS.value;
    ((union _CODEC_Reg18 *)&tempreg)->bits.CHANNEL_SET = hcodec->Init.ChannelSet;
    ((union _CODEC_Reg18 *)&tempreg)->bits.ADC_MODE = hcodec->Init.ADCMode;
    ((union _CODEC_Reg18 *)&tempreg)->bits.DAC_MODE = hcodec->Init.DACMode;
    hcodec->Instance->IIS.value = tempreg;
    HAL_CODEC_SetVolume(hcodec, hcodec->Init.Volume);
}

#endif /* HAL_CODEC_MODULE_ENABLED */
