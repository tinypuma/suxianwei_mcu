/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-11-14     huyt         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_PMU_MODULE_ENABLED

/** @brief  Get Last Reset Reason
  * @retval Last reset reason
  *         A Reset could caused by :
  *         0x00: Power Up
  *         0x01: Exit Low Power State by a GPIO interrupt
  *         0x02: Exit Low Power State by an RTC interrupt
  *         0x04: The System enterd Low Power State causing by an ext power failure,
  *               When the ext power recovery, the Reset should be trigger
  *         0x08: CPU0 reset by Watch Dog
  *         0x10: CPU1 reset by Watch Dog
  *         0x40: Whole System soft reset
  */
uint32_t HAL_PMU_GetResetStatus(void)
{
    return PMU->RST_STATUS.value;
}
/** @brief  Clear Reset Status
  * @retval Last reset reason
  */
HAL_StatusTypeDef HAL_PMU_ClearResetStatus(void)
{
    PMU->RST_STATUS.value = 0;
    return HAL_OK;
}
/** @brief  When An Weakup interrupt occures, set how many clk-32k cycles delay,
  *         before set EXT_PWR33 & EXT_PWR11 to HIGH
  * @param  Delay     : Delay Cycles,it should > 1
  * @retval void
  */    
HAL_StatusTypeDef HAL_PMU_SetExitResetDelay(uint16_t Delay)
{
    if(Delay < 1)
    {
        Delay = 1;
    }
    PMU->DELAY_TIME = Delay;
    return HAL_OK;
}

/** @brief  Set Weak up mask, it could from IO or RTC
  * @param  mask : PMU_WakeUp_IO or/and PMU_WakeUp_RTC
  * @retval void
  */
HAL_StatusTypeDef HAL_PMU_WeakUpSourceSel(enum PMU_WAKE_UP_SOURCE sel)
{
    PMU->WEAKUP_MASK.value = sel;
    return HAL_OK;
}

/** @brief  Enter PowerDown mode. When enters PowerDown mode,
  *         the RTCPMU drives SOC_PWR11 and SOC_PWR33 low, 
  *         controlls extern PMIC to shut the SOC power down.
  *         If extern PMIC is not controlled by SOC_PWR11 and SOC_PWR33,
  *         this function will not be valid.
  * @param 
  * @retval HAL_OK: Success.
  */    
HAL_StatusTypeDef HAL_PMU_PowerDown(void)
{
    PMU->POWER = 1;
    return HAL_OK;
}

/** @brief Set CLK32K LDO TEMP adjust value.
  * @param adj_temp
  * @retval HAL_OK: Success.
  */    
HAL_StatusTypeDef HAL_PMU_SetAdjTempValue(enum PMU_ADJ_TEMP adj_temp)
{
    uint32_t tempreg = 0;
    tempreg = PMU->ADJ_OTHER.value;
    ((union _PMU_Reg18 *)&tempreg)->bits.ADJ_TEMP = adj_temp;
    PMU->ADJ_OTHER.value = tempreg;
    return HAL_OK;
}
/** @brief  Set TRT OSC adjust value.
  * @param trt_osc: This adjust factor no need to be changed.
  * @retval HAL_OK: Success.
  */    
HAL_StatusTypeDef HAL_PMU_SetTrtOscValue(enum PMU_TRT_OSC trt_osc)
{
    uint32_t tempreg = 0;
    tempreg = PMU->ADJ_OTHER.value;
    ((union _PMU_Reg18 *)&tempreg)->bits.TRT_OSC = trt_osc;
    PMU->ADJ_OTHER.value = tempreg;
    return HAL_OK;
}
/** @brief Set BOD threshold adjust value.
  * @param adj_bod
  * @retval HAL_OK: Sucess.
  */
HAL_StatusTypeDef HAL_PMU_SetBodAdjValue(enum PMU_ADJ_BOD adj_bod)
{
    uint32_t tempreg = 0;
    tempreg = PMU->ADJ_OTHER.value;
    ((union _PMU_Reg18 *)&tempreg)->bits.ADJ_BOD = adj_bod;
    PMU->ADJ_OTHER.value = tempreg;
    return HAL_OK;
}
HAL_StatusTypeDef HAL_PMU_Clk32Calibrate(void)
{
    volatile uint32_t *result = (volatile uint32_t *)0x41001078;
    volatile uint32_t *factor = (volatile uint32_t *)0x4020100C;
    const uint32_t targetResuslt = HAL_RCC_GetAHBClock() / 32768 / 2;  //3052=SYS_CLK/32.768/2
    uint32_t maxFactor = 0x200;  //0x4020100C寄存器仅使用bit0-bit8，这里不使用0x1FF，因为取不到0x200
    uint32_t minFactor = 0;
    uint32_t midFactor = (maxFactor + minFactor) >> 1;
    //factor值越大则反馈值也越大
    do {
        PMU->ADJ_32K = midFactor;
        for(uint32_t i=0; i<10000; i++) __NOP();
        uint32_t val = *result;
        if(val > targetResuslt)
        {
            maxFactor = midFactor;
            midFactor = (maxFactor + minFactor) >> 1;
        }
        else
        {
            minFactor = midFactor;
            midFactor = (maxFactor + minFactor) >> 1;
        }
    } while((midFactor - minFactor) > 1);

    uint32_t diff[3] = {0, 0, 0};
    uint32_t tmpFactor[3] = {minFactor , midFactor, maxFactor};
    uint32_t minDiff = 0xFFFFFFFF;
    uint32_t targetFactor = 0;
    for(uint32_t i=0; i<3; i++)
    {
        PMU->ADJ_32K = tmpFactor[i];
        for(uint32_t i=0; i<10000; i++) __NOP();
        uint32_t val = *result;
        diff[i] = (val > targetResuslt) ? (val - targetResuslt) : (targetResuslt - val);
        if(diff[i] < minDiff)
        {
            minDiff = diff[i];
            targetFactor = tmpFactor[i];
        }
    }

    PMU->ADJ_32K = targetFactor;
    return HAL_OK;
}

HAL_StatusTypeDef HAL_PMU_LdoCalibrate(void)
{
    //use adc1_in7 to calibrate
    volatile uint32_t *adc1 = (volatile uint32_t *)0x40101800;
    const uint32_t targetAdcVal = 341;  //341=(1024/3.3)*1.1

    *adc1 &= ~0x1;  //adc disable
    *(adc1 + 3) = 7;  //adc use channel 7
    *adc1 |= 0x1;  //adc enable

    for(uint32_t i=0; i<5; i++)
    {
        *(adc1 + 1) |= 0x01;  //start
        while(!(*(adc1 + 1) & 0x1));  //wait done
        //*(adc1 + 1) |= 0x2;  //stop only use for dma and continue convert mode
        uint32_t tmp = *(adc1 + 4) & 0x3FF;
        UNUSED(tmp);
    }

    //adjLdo值越大则采集的adc值越小
    uint32_t maxFactor = 16;
    uint32_t minFactor = 0;
    uint32_t midFactor = (maxFactor + minFactor) >> 1;
    do {
        PMU->ADJ_LDO = midFactor;
        for(uint32_t i=0; i<10000; i++) __NOP();
        *(adc1 + 1) |= 0x01;  //start
        while(!(*(adc1 + 1) & 0x1));  //wait done
        //*(adc1 + 1) |= 0x2;  //stop only use for dma and continue convert mode
        uint32_t val = *(adc1 + 4) & 0x3FF;
        if(val < targetAdcVal)
        {
            maxFactor = midFactor;
            midFactor = (maxFactor + minFactor) >> 1;
        }
        else
        {
            minFactor = midFactor;
            midFactor = (maxFactor + minFactor) >> 1;
        }
    } while((midFactor - minFactor) > 1);

    uint32_t diff[3] = {0, 0, 0};
    uint32_t tmpFactor[3] = {minFactor , midFactor, maxFactor};
    uint32_t minDiff = 0xFFFFFFFF;
    uint32_t targetFactor = 0;
    for(uint32_t i=0; i<3; i++)
    {
        PMU->ADJ_LDO = tmpFactor[i];
        for(uint32_t i=0; i<10000; i++) __NOP();
        *(adc1 + 1) |= 0x01;  //start
        while(!(*(adc1 + 1) & 0x1));  //wait done
        //*(adc1 + 1) |= 0x2;  //stop only use for dma and continue convert mode
        uint32_t val = *(adc1 + 4) & 0x3FF;
        diff[i] = (val > targetAdcVal) ? (val - targetAdcVal) : (targetAdcVal - val);
        if(diff[i] < minDiff)
        {
            minDiff = diff[i];
            targetFactor = tmpFactor[i];
        }
    }

    PMU->ADJ_LDO = targetFactor;
    return HAL_OK;
}
#endif /* HAL_PMU_MODULE_ENABLED */
