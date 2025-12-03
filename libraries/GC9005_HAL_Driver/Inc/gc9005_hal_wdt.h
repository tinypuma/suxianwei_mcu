/**
  ******************************************************************************
  * @file    gc9005_hal_wdt.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-18
  * @brief   This file contains all the functions prototypes for the WDT
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_WDT_H__
#define __GC9005_HAL_WDT_H__

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_WDT_MODULE_ENABLED

/* Exported types ------------------------------------------------------------*/
/** @defgroup IWDG_Exported_Types IWDG Exported Types
  * @{
  */

/**
  * @brief  IWDG Init structure definition
  */
 typedef struct
 {
     uint32_t ResponseMode;  /*!< Specifies the Response mode of the IWDT.
                                This parameter can be a value of @ref IWDT_RMOD_TypeDef */
     uint32_t ResetPulseLen; /*!< Specifies the Reset Pulse Length value of the IWDT.
                                This parameter can be a value of @ref IWDT_RPL_TypeDef */
     uint32_t Counter;       /*!< Specifies the IWDT free-running up-counter value.
                                This parameter can be a value of @ref IWDT_Timeout_TypeDef */
 } IWDG_InitTypeDef;

/**
  * @brief  IWDG Handle Structure definition
  */
typedef struct
{
    IWDG_TypeDef                 *Instance;  /*!< Register base address    */

    IWDG_InitTypeDef             Init;       /*!< IWDG required parameters */
} IWDG_HandleTypeDef;


/**
  * @}
  */

/* Exported constants --------------------------------------------------------*/
/** @defgroup IWDG_Exported_Constants IWDG Exported Constants
  * @{
  */

/** @defgroup IWDT_RMOD_TypeDef IWDG response mode
  * @{
  */
#define IWDT_RESET_MODE            0x00000000U                  /*!< IWDG response mode set to 0   */
#define IWDT_INTERRUPT_MODE        IWDG_CR_RMOD                 /*!< IWDG response mode set to 1   */
/**
  * @}
  */

/** @defgroup IWDT_RPL_TypeDef IWDG reset pluse length
  * @{
  */
#define IWDT_PCLK_CYCLES_2         IWDG_CR_RPL_2_PCLK
#define IWDT_PCLK_CYCLES_4         IWDG_CR_RPL_4_PCLK
#define IWDT_PCLK_CYCLES_8         IWDG_CR_RPL_8_PCLK
#define IWDT_PCLK_CYCLES_16        IWDG_CR_RPL_16_PCLK
#define IWDT_PCLK_CYCLES_32        IWDG_CR_RPL_32_PCLK
#define IWDT_PCLK_CYCLES_64        IWDG_CR_RPL_64_PCLK
#define IWDT_PCLK_CYCLES_128       IWDG_CR_RPL_128_PCLK
#define IWDT_PCLK_CYCLES_256       IWDG_CR_RPL_256_PCLK
/**
  * @}
  */

/** @defgroup IWDT_Timeout_TypeDef IWDG timeout period
  * @{
  */
#define IWDT_TIMEOUT_64K_CLOCKS    0x00000000U
#define IWDT_TIMEOUT_128K_CLOCKS   0x00000001U
#define IWDT_TIMEOUT_256K_CLOCKS   0x00000002U
#define IWDT_TIMEOUT_512K_CLOCKS   0x00000003U
#define IWDT_TIMEOUT_1M_CLOCKS     0x00000004U
#define IWDT_TIMEOUT_2M_CLOCKS     0x00000005U
#define IWDT_TIMEOUT_4M_CLOCKS     0x00000006U
#define IWDT_TIMEOUT_8M_CLOCKS     0x00000007U
#define IWDT_TIMEOUT_16M_CLOCKS    0x00000008U
#define IWDT_TIMEOUT_32M_CLOCKS    0x00000009U
#define IWDT_TIMEOUT_64M_CLOCKS    0x0000000AU
#define IWDT_TIMEOUT_128M_CLOCKS   0x0000000BU
#define IWDT_TIMEOUT_256M_CLOCKS   0x0000000CU
#define IWDT_TIMEOUT_512M_CLOCKS   0x0000000DU
#define IWDT_TIMEOUT_1G_CLOCKS     0x0000000EU
#define IWDT_TIMEOUT_2G_CLOCKS     0x0000000FU
/**
  * @}
  */

/**
  * @}
  */


void HAL_WDT_SetResetPulseLength(IWDG_HandleTypeDef *hiwdg, uint32_t rpl);
void HAL_WDT_SetResponseMode(IWDG_HandleTypeDef *hiwdg, uint32_t mode);
void HAL_WDT_SetTimeoutPeriod(IWDG_HandleTypeDef *hiwdg, uint32_t timeout);
uint32_t HAL_WDT_GetCurrentCounterValue(IWDG_HandleTypeDef *hiwdg);
uint32_t HAL_WDT_GetIntrStatus(IWDG_HandleTypeDef *hiwdg);
void HAL_WDT_ClearIntrStatus(IWDG_HandleTypeDef *hiwdg);


/* Private constants ---------------------------------------------------------*/
/** @defgroup IWDG_Private_Constants IWDG Private Constants
  * @{
  */

/**
  * @brief  IWDG Key Register BitMask
  */
#define IWDG_KEY_RELOAD                 0x76U  /*!< IWDG Reload Counter Enable   */
/**
  * @}
  */

/* Exported macros -----------------------------------------------------------*/
/** @defgroup IWDG_Exported_Macros IWDG Exported Macros
  * @{
  */

/**
  * @brief  Enable the IWDG peripheral.
  * @param  __HANDLE__  IWDG handle
  * @retval None
  */
#define __HAL_IWDG_START(__HANDLE__)                SET_BIT((__HANDLE__)->Instance->CR, IWDG_CR_EN)

/**
  * @brief  Reload IWDG counter with value defined in the reload register
  *         (write access to IWDG_PR and IWDG_RLR registers disabled).
  * @param  __HANDLE__  IWDG handle
  * @retval None
  */
#define __HAL_IWDG_RELOAD_COUNTER(__HANDLE__)       WRITE_REG((__HANDLE__)->Instance->CRR, IWDG_KEY_RELOAD)

/**
  * @}
  */

/* Exported functions --------------------------------------------------------*/
/** @defgroup IWDG_Exported_Functions  IWDG Exported Functions
  * @{
  */

/** @defgroup IWDG_Exported_Functions_Group1 Initialization and Start functions
  * @{
  */
/* Initialization struct functions  ********************************************/
HAL_StatusTypeDef HAL_WDT_StructInit(IWDG_HandleTypeDef *hiwdg);
/* Initialization/Start functions  ********************************************/
HAL_StatusTypeDef HAL_IWDG_Init(IWDG_HandleTypeDef *hiwdg);
/**
  * @}
  */

/** @defgroup IWDG_Exported_Functions_Group2 IO operation functions
  * @{
  */
/* I/O operation functions ****************************************************/
HAL_StatusTypeDef HAL_IWDG_Refresh(IWDG_HandleTypeDef *hiwdg);
/**
  * @}
  */

/**
  * @}
  */



#endif /* HAL_WDT_MODULE_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_WDT_H__ */
