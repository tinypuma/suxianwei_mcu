/**
  ******************************************************************************
  * @file    gc9005_hal_codec.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-08
  * @brief   This file contains all the functions prototypes for the Codec
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_CODEC_H__
#define __GC9005_HAL_CODEC_H__

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_CODEC_MODULE_ENABLED

/**
  * @brief Codec Init structure definition
  */
typedef struct
{
    uint32_t ADCMode : 1;           /*!< Specifies the ADC operating mode.
                                         This parameter can be a value of @ref CODEC_MODE_SEL */
    uint32_t DACMode : 1;           /*!< Specifies the ADC operating mode.
                                         This parameter can be a value of @ref CODEC_MODE_SEL */
    uint32_t ChannelSet : 2;        /*!< Specifies the I2S data transfer set of CODEC.
                                         This parameter can be a value of @ref CODEC_CHANNEL_SET */
    uint32_t Volume : 7;            /*!< Specifies the Volume.
                                         This parameter can be a value of @ref 0~100 */
    uint32_t PM_DAC : 2;            /*!< Specifies the POWRE_MANAGER of DAC Typical Usage.
                                         This parameter can be a value of @ref CODEC_PM */
    uint32_t PM_ADC : 2;            /*!< Specifies the POWRE_MANAGER of ADC Typical Usage.
                                         This parameter can be a value of @ref CODEC_PM */
    uint32_t HPF_MUX_EN : 1;
    uint32_t            : 16;
    struct{
        uint32_t LINE1_EN   : 1;
        uint32_t LINE2_EN   : 1;
        uint32_t MIC_N_EN   : 1;
        uint32_t MIC_P_EN   : 1;
        uint32_t VMID_EN    : 1;
        uint32_t MIC_PGA_RIN: 2;
        uint32_t VMID_RIN   : 2;
        uint32_t MIC_PGA_RF : 4;
        uint32_t            : 19;
    }chx[3];
}CODEC_InitTypeDef;

/**
  * @brief Codec handle Structure definition
  */
typedef struct __CODEC_HandleTypeDef
{
    CODEC_TypeDef               *Instance;    /*!< Codec registers base address */
    CODEC_InitTypeDef           Init;         /*!< Codec communication parameters */
    __IO HAL_LockTypeDef        Lock;         /*!< Codec locking object */
    __IO uint32_t               ErrorCode;    /*!< Codec Error code This parameter can be a value of @ref CODEC_Error */
#if (USE_HAL_CODEC_REGISTER_CALLBACKS == 1U)
    void (* MspInitCallback)(struct __CODEC_HandleTypeDef *hcodec);            /*!< CODEC Msp Init callback              */
    void (* MspDeInitCallback)(struct __CODEC_HandleTypeDef *hcodec);          /*!< CODEC Msp DeInit callback            */
#endif  /* USE_HAL_CODEC_REGISTER_CALLBACKS */
}CODEC_HandleTypeDef;

#if (USE_HAL_CODEC_REGISTER_CALLBACKS == 1U)
/**
  * @brief  HAL CODEC Callback ID enumeration definition
  */
typedef enum
{
    HAL_CODEC_MSPINIT_CB_ID                 = 0x01U,    /*!< CODEC Msp Init callback ID             */
    HAL_CODEC_MSPDEINIT_CB_ID               = 0x02U     /*!< CODEC Msp DeInit callback ID           */
} HAL_CODEC_CallbackIDTypeDef;

/**
  * @brief  HAL CODEC Callback pointer definition
  */
typedef  void (*pCODEC_CallbackTypeDef)(CODEC_HandleTypeDef *hcodec); /*!< pointer to an CODEC callback function */

#endif /* USE_HAL_CODEC_REGISTER_CALLBACKS */


#define IS_CODEC_INSTANCE(INSTANCE)     ((INSTANCE) == CODEC)
enum CODEC_CHANNEL_SET
{
	CODEC_CHANNEL_SET00 = 0x0U,//left<-->ADC1/ADC3/SDIN;  right<-->ADC2/ADC3
	CODEC_CHANNEL_SET01,//reserved
	CODEC_CHANNEL_SET10,//reserved
	CODEC_CHANNEL_SET11,//left<-->ADC2/ADC3;  right<-->ADC1/ADC3/SDIN
};
#define IS_CODEC_CHANNEL_SET(CHANNEL_SET)     ((CHANNEL_SET) == CODEC_CHANNEL_SET00 || \
                                               (CHANNEL_SET) == CODEC_CHANNEL_SET01 || \
                                               (CHANNEL_SET) == CODEC_CHANNEL_SET10 || \
                                               (CHANNEL_SET) == CODEC_CHANNEL_SET11)

typedef enum
{
    CODEC_LINEOUT_GAIN_60dB = 0x00U,
    CODEC_LINEOUT_GAIN_56dB,
    CODEC_LINEOUT_GAIN_52dB,
    CODEC_LINEOUT_GAIN_48dB,
    CODEC_LINEOUT_GAIN_44dB,
    CODEC_LINEOUT_GAIN_40dB,
    CODEC_LINEOUT_GAIN_36dB,
    CODEC_LINEOUT_GAIN_32dB,
    CODEC_LINEOUT_GAIN_28dB,
    CODEC_LINEOUT_GAIN_24dB,
    CODEC_LINEOUT_GAIN_20dB,
    CODEC_LINEOUT_GAIN_18dB,
    CODEC_LINEOUT_GAIN_16dB,
    CODEC_LINEOUT_GAIN_14dB,
    CODEC_LINEOUT_GAIN_12dB,
    CODEC_LINEOUT_GAIN_11dB,
    CODEC_LINEOUT_GAIN_10dB,
    CODEC_LINEOUT_GAIN_9dB,
    CODEC_LINEOUT_GAIN_8dB,
    CODEC_LINEOUT_GAIN_7dB,
    CODEC_LINEOUT_GAIN_6dB,
    CODEC_LINEOUT_GAIN_5dB,
    CODEC_LINEOUT_GAIN_4_5dB,
    CODEC_LINEOUT_GAIN_4dB,
    CODEC_LINEOUT_GAIN_3_5dB,
    CODEC_LINEOUT_GAIN_3dB,
    CODEC_LINEOUT_GAIN_2_5dB,
    CODEC_LINEOUT_GAIN_2dB,
    CODEC_LINEOUT_GAIN_1_5dB,
    CODEC_LINEOUT_GAIN_1dB,
    CODEC_LINEOUT_GAIN_0_5dB,
    CODEC_LINEOUT_GAIN_0dB,
}CODEC_LINEOUT_GAIN_Type;
#define IS_CODEC_LINEOUT_GAIN(LINEOUT_GAIN)   ((LINEOUT_GAIN) >= 0 || \
                                               (LINEOUT_GAIN) <= 100)
enum CODEC_PM
{
    CODEC_PM_100 = 0x0U,
    CODEC_PM_125,
    CODEC_PM_150,
    CODEC_PM_175,
};
#define IS_CODEC_PM(PM)   (PM == CODEC_PM_100 || \
                           PM == CODEC_PM_125 || \
                           PM == CODEC_PM_150 || \
                           PM == CODEC_PM_175)
enum CODEC_ADC_MUTE_SEL
{
    CODEC_Ignore_1Bit = 0x0U,
    CODEC_Ignore_2Bits,
    CODEC_Ignore_3Bits,
    CODEC_Ignore_4Bits,
};
enum CODEC_CHOP_CLK
{
    CODEC_CHOP_CLK_64 = 0x0U,
    CODEC_CHOP_CLK_32,
    CODEC_CHOP_CLK_16,
    CODEC_CHOP_CLK_8,
};

enum CODEC_HP_TIME_SET
{
    CODEC_HP_TIME_SET_85MS = 0x0U,
    CODEC_HP_TIME_SET_170MS,
    CODEC_HP_TIME_SET_340MS,
    CODEC_HP_TIME_SET_680MS,
};

enum CODEC_MIC_PGA_RIN
{
    CODEC_MIC_PGA_RIN_7_5K = 0x0U,
    CODEC_MIC_PGA_RIN_15K,
    CODEC_MIC_PGA_RIN_30K,
};

enum CODEC_MIC_PGA_RF
{
    CODEC_MIC_PGA_RF_7_5K = 0x0U,
    CODEC_MIC_PGA_RF_10_6K,
    CODEC_MIC_PGA_RF_15K,
    CODEC_MIC_PGA_RF_21_2K,
    CODEC_MIC_PGA_RF_30K,
    CODEC_MIC_PGA_RF_42_4K,
    CODEC_MIC_PGA_RF_60K,
    CODEC_MIC_PGA_RF_85K,
    CODEC_MIC_PGA_RF_120K,
    CODEC_MIC_PGA_RF_170K,
    CODEC_MIC_PGA_RF_230K,
    CODEC_MIC_PGA_RF_335K,
    CODEC_MIC_PGA_RF_475K,
};

enum CODEC_MODE_SEL
{
    CODEC_MASTER = 0x0U,
    CODEC_SLAVE,
};
#define IS_CODEC_MODE_SEL(MODE_SEL)       ((MODE_SEL) == CODEC_MASTER || \
                                           (MODE_SEL) == CODEC_SLAVE)
enum CODEC_SDM_FPS
{
    CODEC_SDM_FPS_67 = 0x0U,
    CODEC_SDM_FPS_65,
};
enum CODEC_SDM_GAIN
{
    CODEC_SDM_GAIN_0_75 = 0x0U,
    CODEC_SDM_GAIN_1_0,
    CODEC_SDM_GAIN_1_25,
    CODEC_SDM_GAIN_1_5,
};


/** @brief  Enable Codec ADC Mute.
  * @retval None
  */
static inline void __HAL_CODEC_ADC_Data_Mute_Enable(CODEC_HandleTypeDef *hcodec, uint32_t mute_sel)
{
    uint32_t tempreg = 0;
    tempreg = hcodec->Instance->ADC.value;
    ((union _CODEC_Reg04 *)&tempreg)->bits.ADC_MUTE_EN = 1;
    hcodec->Instance->ADC.value = tempreg;
}
/** @brief  Disable Codec ADC Mute.
  * @retval None
  */
static inline void __HAL_CODEC_ADC_Data_Mute_Disable(CODEC_HandleTypeDef *hcodec, uint32_t mute_sel)
{
    uint32_t tempreg = 0;
    tempreg = hcodec->Instance->ADC.value;
    ((union _CODEC_Reg04 *)&tempreg)->bits.ADC_MUTE_EN = 0;
    hcodec->Instance->ADC.value = tempreg;
}
/** @brief  Select Codec ADC Mute.
  * @retval None
  */
static inline void __HAL_CODEC_ADC_Mute_Sel(CODEC_HandleTypeDef *hcodec, uint32_t mute_sel)
{
    uint32_t tempreg = 0;
    tempreg = hcodec->Instance->ADC.value;
    ((union _CODEC_Reg04 *)&tempreg)->bits.ADC_MUTE_SEL = mute_sel;
    hcodec->Instance->ADC.value = tempreg;
}

/** @brief  Enable Codec DAC Mute.
  * @retval None
  */
static inline void __HAL_CODEC_DAC_Data_Mute_Enable(CODEC_HandleTypeDef *hcodec)
{
    uint32_t tempreg = 0;
    tempreg = hcodec->Instance->DAC.value;
    ((union _CODEC_Reg14 *)&tempreg)->bits.DATA_MUTE = 1;
    hcodec->Instance->DAC.value = tempreg;
}
/** @brief  Disable Codec DAC Mute.
  * @retval None
  */
static inline void __HAL_CODEC_DAC_Data_Mute_Disable(CODEC_HandleTypeDef *hcodec)
{
    uint32_t tempreg = 0;
    tempreg = hcodec->Instance->DAC.value;
    ((union _CODEC_Reg14 *)&tempreg)->bits.DATA_MUTE = 0;
    hcodec->Instance->DAC.value = tempreg;
}

/* if you config GPIO pin for i2s, you should OFF DAC of Codec after HAL_CODEC_Init() */
/** @brief  Close Codec DAC.
  * @retval None
  */
static inline void __HAL_CODEC_DAC_OFF(CODEC_HandleTypeDef *hcodec)
{
    uint32_t tempreg = 0;
    tempreg = hcodec->Instance->POWER.value;
    ((union _CODEC_Reg00 *)&tempreg)->bits.PD_DAC = 1;
    hcodec->Instance->POWER.value = tempreg;
}
/** @brief  Open Codec DAC.
  * @retval None
  */
static inline void __HAL_CODEC_DAC_ON(CODEC_HandleTypeDef *hcodec)
{
    uint32_t tempreg = 0;
    tempreg = hcodec->Instance->POWER.value;
    ((union _CODEC_Reg00 *)&tempreg)->bits.PD_DAC = 0;
    hcodec->Instance->POWER.value = tempreg;
}



void HAL_CODEC_StructInit(CODEC_HandleTypeDef *hcodec);
void HAL_CODEC_Init(CODEC_HandleTypeDef *hcodec);
void HAL_CODEC_SetVolume(CODEC_HandleTypeDef *hcodec, int Volume);

#endif/* HAL_CODEC_MODULE_ENABLED */
#ifdef __cplusplus
 }
#endif
#endif /* __GC9005_HAL_CODEC_H__ */
