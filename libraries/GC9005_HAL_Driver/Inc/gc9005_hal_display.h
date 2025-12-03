/**
  ******************************************************************************
  * @file    gc9005_hal_display.c
  * @author  GraphichinaSX Team
  * @version V1.0.1
  * @date    2023/1/12
  * @brief   This file provides all the display functions.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_DISPLAY_H__
#define __GC9005_HAL_DISPLAY_H__

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_DISPLAY_MODULE_ENABLED

typedef struct {
    uint16_t Hpixels;
    uint16_t VLines;
    uint16_t HSyncPW;
    uint16_t VSyncPW;
    uint16_t HFnPrch;
    uint16_t VFnPrch;
    uint16_t HBkPrch;
    uint16_t VBkPrch;
} DISPLAY_BinConfPar;

typedef struct {
    uint32_t PolarityPara;
    DISPLAY_BinConfPar Cfg;
    uint32_t Ch1PolarityPara;
    DISPLAY_BinConfPar Ch1Cfg;
    uint32_t VCOMutiply;
    uint32_t CLKINDevide;
    uint32_t PLLOutputDivide;
    uint32_t dispPrescaler;
    uint32_t BaseAddr0;
    uint32_t BaseAddr1;
} DISPLAY_BinParam;

typedef struct
{
    //red in red
    uint8_t Mr0; /*!< Fixed-point integer: 0.1.7 , range: 0~1.992 */
    //red in green
    uint8_t Mr1; /*!< Fixed-point integer: 0.1.7 , range: 0~1.992 */
    //red in blue
    uint8_t Mr2; /*!< Fixed-point integer: 0.1.7 , range: 0~1.992 */
    uint8_t Mr3; /*!< Fixed-point integer: 1.7.0 , range: -128~128 */

    //green in red
    uint8_t Mg0; /*!< Fixed-point integer: 0.1.7 , range: 0~1.992 */
    //green in green
    uint8_t Mg1; /*!< Fixed-point integer: 0.1.7 , range: 0~1.992 */
    //green in blue
    uint8_t Mg2; /*!< Fixed-point integer: 0.1.7 , range: 0~1.992 */
    uint8_t Mg3; /*!< Fixed-point integer: 1.7.0 , range: -128~128 */

    //blue in red
    uint8_t Mb0; /*!< Fixed-point integer: 0.1.7 , range: 0~1.992 */
    //blue in green
    uint8_t Mb1; /*!< Fixed-point integer: 0.1.7 , range: 0~1.992 */
    //blue in blue
    uint8_t Mb2; /*!< Fixed-point integer: 0.1.7 , range: 0~1.992 */
    uint8_t Mb3; /*!< Fixed-point integer: 1.7.0 , range: -128~128 */
} DISPLAY_CCM_Type;

typedef struct
{
    uint8_t Mco0; /*!< Fixed-point integer: 1.1.6 , range: -2~1.984 */
    uint8_t Mco1; /*!< Fixed-point integer: 1.1.6 , range: -2~1.984 */
    uint8_t Mcg0; /*!< Fixed-point integer: 1.1.6 , range: -2~1.984 */
    uint8_t Mcg1; /*!< Fixed-point integer: 1.1.6 , range: -2~1.984 */
} DISPLAY_YCT_Type;

typedef struct
{
    union
    {
        struct
        {
            unsigned char m[2][2];
        };
        DISPLAY_YCT_Type yct;
    };
} Mat2_t;

typedef struct
{
    union
    {
        struct
        {
            unsigned char m[4][4];
        };
        struct
        {
            DISPLAY_CCM_Type ccm;
            unsigned char t[4];
        };
    };
} Mat4_t;

/**
  * @brief  DISPLAY Structure definition
  */
typedef struct
{
    uint32_t OutputMode;            /*!< Specifies the DISPLAY output mode.
                                     This parameter can be a value of @ref DISPLAY_Output_mode */
    uint32_t ColorMode;             /*!< Specifies the DISPLAY color mode.
                                     This parameter can be a value of @ref DISPLAY_Color_mode */
    uint32_t Channel0Status;        /*!< Specifies the DISPLAY channel0 enable or disable status. */
    uint32_t Channel1Status;        /*!< Specifies the DISPLAY channel1 enable or disable status. */
    uint32_t EnlargeStatus;         /*!< Specifies the DISPLAY enlarge enable or disable status. */
    uint32_t UpdateRamStatus;       /*!< Specifies the DISPLAY update ram enable or disable status. */
    uint32_t VsInvert;              /*!< Specifies the DISPLAY vs invert enable or disable status. */
    uint32_t HsInvert;              /*!< Specifies the DISPLAY hs invert enable or disable status. */
    uint32_t ClkInvert;             /*!< Specifies the DISPLAY clk invert enable or disable status. */
    uint32_t Ch0Bright;
    uint32_t Ch0Contrast;
    uint32_t Ch0Saturation;
    uint32_t Ch1ColorMode;             /*!< Specifies the DISPLAY color mode.
                                         This parameter can be a value of @ref DISPLAY_Color_mode */
    uint32_t Ch1UpdateRamStatus;       /*!< Specifies the DISPLAY update ram enable or disable status. */
    uint32_t Ch1VsInvert;              /*!< Specifies the DISPLAY vs invert enable or disable status. */
    uint32_t Ch1HsInvert;              /*!< Specifies the DISPLAY hs invert enable or disable status. */
    uint32_t Ch1ClkInvert;             /*!< Specifies the DISPLAY clk invert enable or disable status. */
    uint32_t Ch1Bright;
    uint32_t Ch1Contrast;
    uint32_t Ch1Saturation;
    uint32_t OutputModeConfig;

    uint32_t  isMipiMode;

    DISPLAY_BinParam Par;
} DISPLAY_InitTypeDef;

/**
  * @brief  HAL DISPLAY State structure definition
  */
typedef enum
{
    HAL_DISPLAY_STATE_RESET      = 0x00U,
    HAL_DISPLAY_STATE_READY      = 0x01U,
    HAL_DISPLAY_STATE_BUSY       = 0x02U,
    HAL_DISPLAY_STATE_ERROR      = 0x03U,
    HAL_DISPLAY_STATE_ABORT      = 0x04U
} HAL_DISPLAY_StateTypeDef;


typedef struct __DISPLAY_CfgInfo
{
    uint8_t                         if_polarity_invert;     /*!< Indicate if polarity need to invert          */
    uint8_t                         if_rgb2lvds_adapt;      /*!< Indicate if RGB2LVDS color need adapt        */
    uint8_t                         if_backlight_has_en;    /*!< Indicate if backlight has enable PIN         */
    uint8_t                         if_lvds_need_reset;     /*!< Indicate if LVDS need reset when init        */
    GPIO_TypeDef*                   backlight_en_port;      /*!< The Port of Backlight enable PIN             */
    uint32_t                        backlight_en_pin;       /*!< The Pin of Backlight enable PIN              */
    GPIO_TypeDef*                   lvds_reset_port;        /*!< The Port of LVDS reset PIN                   */
    uint32_t                        lvds_reset_pin;         /*!< The Pin of LVDS reset PIN                    */

    uint8_t                         if_mipi_need_reset;     /*!< Indicate if MIPI need reset when init        */
    GPIO_TypeDef*                   mipi_rst_en_port;       /*!< The Port of Backlight enable PIN             */
    uint32_t                        mipi_rst_en_pin;        /*!< The Pin of Backlight enable PIN              */
    uint8_t                         if_mipi_need_cmd_cfg;   /*!< Indicate if MIPI need send cmd when init     */
    uint16_t                        delay_after_screen_rst; /*!< delay time after screen reset (ms)           */
    uint16_t                        delay_after_sleep_out;  /*!< delay time after send sleep out cmd (ms)     */
}DISPLAY_CfgInfo;


/**
  * @brief  DISPLAY handle Structure definition
  */
typedef struct __DISPLAY_HandleTypeDef
{
    DISPLAY_TypeDef                *Instance;      /*!< DISPLAY registers base address               */

    DISPLAY_InitTypeDef            Init;           /*!< DISPLAY communication parameters             */

    HAL_LockTypeDef                Lock;           /*!< Locking object                               */

    __IO HAL_DISPLAY_StateTypeDef  State;          /*!< DISPLAY communication state                  */

    __IO uint32_t                  ErrorCode;      /*!< DISPLAY Error code                           */

    DISPLAY_CfgInfo                CfgInfo;
#if (USE_HAL_DISPLAY_REGISTER_CALLBACKS == 1U)
  void (* DrawDoneCallback)(struct __DISPLAY_HandleTypeDef *hdisplay);           /*!< DISPLAY Draw Done callback         */
  void (* ErrorCallback)(struct __DISPLAY_HandleTypeDef *hdisplay);              /*!< DISPLAY Fifo Error callback        */
  void (* AbortCpltCallback)(struct __DISPLAY_HandleTypeDef *hdisplay);          /*!< DISPLAY Abort callback             */
  void (* MspInitCallback)(struct __DISPLAY_HandleTypeDef *hdisplay);            /*!< DISPLAY Msp Init callback          */
  void (* MspDeInitCallback)(struct __DISPLAY_HandleTypeDef *hdisplay);          /*!< DISPLAY Msp DeInit callback        */
#endif  /* USE_HAL_DISPLAY_REGISTER_CALLBACKS */
} DISPLAY_HandleTypeDef;

#if (USE_HAL_DISPLAY_REGISTER_CALLBACKS == 1U)
/**
  * @brief  HAL DISPLAY Callback ID enumeration definition
  */
typedef enum
{
    HAL_DISPLAY_DRAW_DONE_CB_ID               = 0x00U,    /*!< DISPLAY Draw Done callback ID            */
    HAL_DISPLAY_ERROR_CB_ID                   = 0x01U,    /*!< DISPLAY Error callback ID                */
    HAL_DISPLAY_ABORT_CB_ID                   = 0x02U,    /*!< DISPLAY Abort callback ID                */
    HAL_DISPLAY_MSPINIT_CB_ID                 = 0x03U,    /*!< DISPLAY Msp Init callback ID             */
    HAL_DISPLAY_MSPDEINIT_CB_ID               = 0x04U     /*!< DISPLAY Msp DeInit callback ID           */
} HAL_DISPLAY_CallbackIDTypeDef;

/**
  * @brief  HAL DISPLAY Callback pointer definition
  */
typedef  void (*pDISPLAY_CallbackTypeDef)(DISPLAY_HandleTypeDef *hdisplay); /*!< pointer to an DISPLAY callback function */

#endif /* USE_HAL_DISPLAY_REGISTER_CALLBACKS */

/** @defgroup DISPLAY_Error_Code DISPLAY Error Code
  * @{
  */
#if (USE_HAL_DISPLAY_REGISTER_CALLBACKS == 1U)
#define HAL_DISPLAY_ERROR_INVALID_CALLBACK  (0x00000001U)   /*!< Invalid Callback error                 */
#endif /* USE_HAL_DISPLAY_REGISTER_CALLBACKS */
/**
  * @}
  */

/** @defgroup DISPLAY_Output_mode rgb or lvds
  * @{
  */
#define DISPLAY_OUTPUT_MODE_RGB              DISPLAY_MODE_RGB
#define DISPLAY_OUTPUT_MODE_LVDS             DISPLAY_MODE_LVDS
/**
  * @}
  */

/** @defgroup DISPLAY_Color_mode rgb8888, rgb565, rgb, sfbc or y8
  * @{
  */
#define DISPLAY_COLOR_MODE_RGBA8888          (0x00000000UL)                          /*!< color mode 32bit rgba 8888*/
#define DISPLAY_COLOR_MODE_RGB565            (0x1UL << DISPLAY_COLOR_MODE_Pos)      /*!< color mode 16bit rgb 565*/
#define DISPLAY_COLOR_MODE_RGB               (0x2UL << DISPLAY_COLOR_MODE_Pos)      /*!< color mode 24bit rgb*/
#define DISPLAY_COLOR_MODE_SFBC              (0x3UL << DISPLAY_COLOR_MODE_Pos)      /*!< color mode sfbc*/
#define DISPLAY_COLOR_MODE_Y8                (0x4UL << DISPLAY_COLOR_MODE_Pos)      /*!< color mode Y8*/

#define DISPLAY_CH1_COLOR_MODE_RGBA8888      (0x00000000UL)                          /*!< color mode 32bit rgba 8888*/
#define DISPLAY_CH1_COLOR_MODE_RGB565        (0x1UL << DISPLAY_CHANNEL1_COLOR_MODE_Pos)      /*!< color mode 16bit rgb 565*/
#define DISPLAY_CH1_COLOR_MODE_RGB           (0x2UL << DISPLAY_CHANNEL1_COLOR_MODE_Pos)      /*!< color mode 24bit rgb*/
#define DISPLAY_CH1_COLOR_MODE_SFBC          (0x3UL << DISPLAY_CHANNEL1_COLOR_MODE_Pos)      /*!< color mode sfbc*/
#define DISPLAY_CH1_COLOR_MODE_Y8            (0x4UL << DISPLAY_CHANNEL1_COLOR_MODE_Pos)      /*!< color mode Y8*/
/**
  * @}
  */

#define DISPLAY_CHANNEL0                     (0x00000000UL)
#define DISPLAY_CHANNEL1                     (0x00000001UL)

#define DISPLAY_CHANNEL0_DISABLE             (0x00000000UL)
#define DISPLAY_CHANNEL1_DISABLE             (0x00000000UL)

#define DISPLAY_CH1_UPDATERAM_DISABLE        (0x00000000UL)
#define DISPLAY_CH1_UPDATERAM_ENABLE         DISPLAY_CHANNEL1_UPDATE_RAM

#define DISPLAY_CH1_VS_INVERT_DISABLE        (0x00000000UL)
#define DISPLAY_CH1_VS_INVERT_ENABLE         DISPLAY_CHANNEL1_VS_INVERT

#define DISPLAY_CH1_HS_INVERT_DISABLE        (0x00000000UL)
#define DISPLAY_CH1_HS_INVERT_ENABLE         DISPLAY_CHANNEL1_HS_INVERT

#define DISPLAY_CH1_CLK_INVERT_DISABLE       (0x00000000UL)
#define DISPLAY_CH1_CLK_INVERT_ENABLE        DISPLAY_CHANNEL1_CLK_INVERT

#define DISPLAY_ENLARGE_DISABLE              (0x00000000UL)
#define DISPLAY_ENLARGE_ENABLE               DISPLAY_ENLARGE

#define DISPLAY_UPDATERAM_DISABLE            (0x00000000UL)
#define DISPLAY_UPDATERAM_ENABLE             DISPLAY_UPDATE_RAM

#define DISPLAY_VS_INVERT_DISABLE            (0x00000000UL)
#define DISPLAY_VS_INVERT_ENABLE             DISPLAY_VS_INVERT

#define DISPLAY_HS_INVERT_DISABLE            (0x00000000UL)
#define DISPLAY_HS_INVERT_ENABLE             DISPLAY_HS_INVERT

#define DISPLAY_CLK_INVERT_DISABLE           (0x00000000UL)
#define DISPLAY_CLK_INVERT_ENABLE            DISPLAY_CLK_INVERT

#define DISPLAY_STREAM_LENGTH       3
#define DISPLAY_BUFFER_SIZE         (DISPLAY_STREAM_LENGTH+1)
#define DISPLAY_BRIGHT_DEFAULT      100
#define DISPLAY_BRIGHT_MAX          200
#define DISPLAY_CONTRAST_DEFAULT    100
#define DISPLAY_CONTRAST_MAX        200
#define DISPLAY_SATURATION_DEFAULT  100
#define DISPLAY_SATURATION_MAX      200
#define DISPLAY_COLOR_MEDIAN        0x7F
#define DISPLAY_HUE_ANGLE_DEFAULT   (0)

/**
  * @}
  */

#define __HAL_DISPLAY_ENABLE_IT(__HANDLE__, __INTERRUPT__)   SET_BIT((__HANDLE__)->Instance->IER, (__INTERRUPT__))
#define __HAL_DISPLAY_DISABLE_IT(__HANDLE__, __INTERRUPT__)  CLEAR_BIT((__HANDLE__)->Instance->IER, (__INTERRUPT__))
#define __HAL_DISPLAY_GET_IT_SOURCE(__HANDLE__, __INTERRUPT__)  ((((__HANDLE__)->Instance->IER \
                                                              & (__INTERRUPT__)) == (__INTERRUPT__)) ? SET : RESET)
#define __HAL_DISPLAY_GET_FLAG(__HANDLE__, __FLAG__)  ((((__HANDLE__)->Instance->ISR) & (__FLAG__)) == (__FLAG__))
#define __HAL_DISPLAY_CLEAR_FLAG(__HANDLE__, __FLAG__)  CLEAR_BIT((__HANDLE__)->Instance->ISR, (__FLAG__))

#define __HAL_DISPLAY_ENABLE(__HANDLE__)   SET_BIT((__HANDLE__)->Instance->CR, DISPLAY_ENABLE_DIS)
#define __HAL_DISPLAY_DISABLE(__HANDLE__)  CLEAR_BIT((__HANDLE__)->Instance->CR, DISPLAY_ENABLE_DIS)

#define __HAL_DISPLAY_SET_CHANNEL0_ADDRESS(__HANDLE__, ADD)  WRITE_REG((__HANDLE__)->Instance->CH0_BASE_ADDR, ADD)
#define __HAL_DISPLAY_GET_CHANNEL0_ADDRESS(__HANDLE__)       READ_REG((__HANDLE__)->Instance->CH0_BASE_ADDR)
#define __HAL_DISPLAY_SET_CHANNEL1_ADDRESS(__HANDLE__, ADD)  WRITE_REG((__HANDLE__)->Instance->CH1_BASE_ADDR, ADD)
#define __HAL_DISPLAY_GET_CHANNEL1_ADDRESS(__HANDLE__)       READ_REG((__HANDLE__)->Instance->CH1_BASE_ADDR)


#define IS_DISPLAY_CHANNEL(__CHANNEL__)      (((__CHANNEL__) == DISPLAY_CHANNEL0) || \
                                              ((__CHANNEL__) == DISPLAY_CHANNEL1))

#define IS_DISPLAY_OUTPUT_MODE(__MODE__)      (((__MODE__) == DISPLAY_OUTPUT_MODE_RGB) || \
                                               ((__MODE__) == DISPLAY_OUTPUT_MODE_LVDS))

#define IS_DISPLAY_COLOR_MODE(__MODE__)       (((__MODE__) == DISPLAY_COLOR_MODE_RGBA8888) || \
                                               ((__MODE__) == DISPLAY_COLOR_MODE_RGB565) || \
                                               ((__MODE__) == DISPLAY_COLOR_MODE_RGB) || \
                                               ((__MODE__) == DISPLAY_COLOR_MODE_SFBC) || \
                                               ((__MODE__) == DISPLAY_COLOR_MODE_Y8))

/* Exported functions --------------------------------------------------------*/

void HAL_DISPLAY_MspInit(DISPLAY_HandleTypeDef *hdisplay);
void HAL_DISPLAY_MspDeInit(DISPLAY_HandleTypeDef *hdisplay);

void HAL_Display_StructInit(DISPLAY_InitTypeDef* DISPLAY_InitStruct);
HAL_StatusTypeDef HAL_Display_Init(DISPLAY_HandleTypeDef *hdisplay);

HAL_StatusTypeDef HAL_DISPLAY_SetParamForRotate(DISPLAY_HandleTypeDef *hdisplay, uint8_t channel);
HAL_StatusTypeDef HAL_SetDisplayContrast(DISPLAY_HandleTypeDef *hdisplay, uint32_t channel, uint32_t contrast);
HAL_StatusTypeDef HAL_SetDisplayBrightness(DISPLAY_HandleTypeDef *hdisplay, uint32_t channel, uint32_t bright);
HAL_StatusTypeDef HAL_SetDisplaySaturation(DISPLAY_HandleTypeDef *hdisplay, uint32_t channel, uint32_t saturation, int64_t angle);

uint32_t HAL_DISPLAY_GetError(DISPLAY_HandleTypeDef *hdisplay);
void HAL_DISPLAY_DrawDoneCallback(DISPLAY_HandleTypeDef *hdisplay);
void HAL_DISPLAY_ErrorCallback(DISPLAY_HandleTypeDef *hdisplay);
void HAL_DISPLAY_AbortCpltCallback(DISPLAY_HandleTypeDef *hdisplay);

void HAL_DISPLAY_IRQHandler(DISPLAY_HandleTypeDef *hdisplay);

#endif /* HAL_DISPLAY_MODULE_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_DISPLAY_H__ */
