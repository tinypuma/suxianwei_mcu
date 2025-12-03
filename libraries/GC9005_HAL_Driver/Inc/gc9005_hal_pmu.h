/**
  ******************************************************************************
  * @file    gc9005_hal_pmu.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-18
  * @brief   This file contains all the functions prototypes for the PMU
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_PMU_H__
#define __GC9005_HAL_PMU_H__

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_PMU_MODULE_ENABLED

enum PMU_WAKE_UP_SOURCE
{
    PMU_WakeUp_NONE = 0x0,
    PMU_WakeUp_IO = 0x1,
    PMU_WakeUp_RTC = 0x2,
};
enum PMU_ADJ_TEMP
{
    //ADJ TEMP
    PMU_ADJ_TEMP_194P4 = 0x0,
    PMU_ADJ_TEMP_162P5 = 0x1,
    PMU_ADJ_TEMP_125P7 = 0x2,
    PMU_ADJ_TEMP_94P93 = 0x3,
    PMU_ADJ_TEMP_55P89 = 0x4,
    PMU_ADJ_TEMP_76P71 = 0x5,
    PMU_ADJ_TEMP_113P0 = 0x6,
    PMU_ADJ_TEMP_152P1 = 0x7,
};
enum PMU_TRT_OSC
{
    //TRT_OSC
    PMU_TRT_OSC_32P512 = 0x0,
    PMU_TRT_OSC_32P544 = 0x1,
    PMU_TRT_OSC_32P576 = 0x2,
    PMU_TRT_OSC_32P608 = 0x3,
    PMU_TRT_OSC_32P640 = 0x4,
    PMU_TRT_OSC_32P672 = 0x5,
    PMU_TRT_OSC_32P704 = 0x6,
    PMU_TRT_OSC_32P736 = 0x7,
    PMU_TRT_OSC_32P768 = 0x8,
    PMU_TRT_OSC_32P800 = 0x9,
    PMU_TRT_OSC_32P832 = 0xA,
    PMU_TRT_OSC_32P864 = 0xB,
    PMU_TRT_OSC_32P896 = 0xC,
    PMU_TRT_OSC_32P928 = 0xD,
    PMU_TRT_OSC_32P960 = 0xE,
    PMU_TRT_OSC_32P996 = 0xF,
};
enum PMU_ADJ_BOD
{
    //ADJ_BOD
    PMU_ADJ_BOD_1P4 = 0x0,
    PMU_ADJ_BOD_1P6 = 0x1,
    PMU_ADJ_BOD_1P8 = 0x2,
    PMU_ADJ_BOD_2P0 = 0x3,
    PMU_ADJ_BOD_2P2 = 0x4,
    PMU_ADJ_BOD_2P4 = 0x5,
    PMU_ADJ_BOD_2P6 = 0x6,
    PMU_ADJ_BOD_2P8 = 0x7
};

HAL_StatusTypeDef HAL_PMU_SetExitResetDelay(uint16_t Delay);
HAL_StatusTypeDef HAL_PMU_WeakUpSourceSel(enum PMU_WAKE_UP_SOURCE sel);
uint32_t          HAL_PMU_GetResetStatus(void);
HAL_StatusTypeDef HAL_PMU_ClearResetStatus(void);
HAL_StatusTypeDef HAL_PMU_PowerDown(void);

HAL_StatusTypeDef HAL_PMU_SetAdjTempValue(enum PMU_ADJ_TEMP adj_temp);
HAL_StatusTypeDef HAL_PMU_SetTrtOscValue(enum PMU_TRT_OSC trt_osc);
HAL_StatusTypeDef HAL_PMU_SetBodAdjValue(enum PMU_ADJ_BOD adj_bod);

HAL_StatusTypeDef HAL_PMU_Clk32Calibrate(void);
HAL_StatusTypeDef HAL_PMU_LdoCalibrate(void);

#endif/* HAL_PMU_MODULE_ENABLED */
#ifdef __cplusplus
 }
#endif
#endif /* __GC9005_HAL_PMU_H__ */
