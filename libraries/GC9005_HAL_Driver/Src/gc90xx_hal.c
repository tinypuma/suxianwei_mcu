/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-08-04     huyt         the first version
 */
#include <gc90xx_hal.h>

HAL_TickFreqTypeDef uwTickFreq = HAL_TICK_FREQ_DEFAULT;  /* 1KHz */

/**
  * @brief Provides a tick value in millisecond.
  * @note This function is declared as __weak to be overwritten in case of other
  *       implementations in user file.
  * @retval tick value
  */
__WEAK uint32_t HAL_GetTick(void)
{
    return SysTimer_GetLoadValue();
}

/**
  * @brief This function provides minimum delay (in milliseconds) based
  *        on variable incremented.
  * @note In the default implementation , SysTick timer is the source of time base.
  *       It is used to generate interrupts at regular time intervals where uwTick
  *       is incremented.
  * @note This function is declared as __weak to be overwritten in case of other
  *       implementations in user file.
  * @param Delay specifies the delay time length, in milliseconds.
  * @retval None
  */
__WEAK void HAL_Delay(uint32_t Delay)
{
    uint32_t tickstart = HAL_GetTick();
    uint32_t wait = Delay;

    /* Add a freq to guarantee minimum wait */
    if (wait < HAL_MAX_DELAY)
    {
        wait += (uint32_t)(uwTickFreq);
    }

    while((HAL_GetTick() - tickstart) < wait)
    {
        __NOP();
    }
}

__WEAK void assert_failed(uint8_t* file, uint32_t line)
{
    rt_kprintf("File[%s], Line[%d], Parameter verification fails.\n", file, line);
    while(1);
}

#if(defined BSP_GPIO_USE_PHY && BSP_GPIO_USE_PHY == 1U)
#include "inno_dphy/inno_dphy.h"
/**
* @brief  Initialize MIPI PHY to GPIO mode
* @retval NONE
*/
static void gpio_phy_mode_ttl(enum DPHY_Channel ch)
{
   inno_dphy_init_ttl(MIPI_DPHY_BASE, ch);
}

void gpio_phy_line_ctrl(enum DPHY_Channel ch, enum DPHY_Lane lane, bool en)
{
    inno_dphy_line_ctrl(MIPI_DPHY_BASE, ch, lane, en);
}
/**
* @brief  Get MIPI config status. MIPI has 2 groups.
* @param  dphy_base_addr: base addr of D-PHY.
* @param  group: 0-Get Group 0 config mode.
*                1-Get Group 1 config mode
* @retval
*         Group 0 can be configured as:
*            0: GPIO mode
*            1: LVDS mode
*            2: MIPI mode
*         Group 1 can be configured as:
*            0: GPIO mode
*            1: LVDS mode
*/
static uint32_t get_phy_mode(uint32_t group)
{
    return inno_dphy_get_mode(MIPI_DPHY_BASE, group);
}
void phy_pin_mode_init(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin)
{
    if(IS_GPIO_PHY_PORT(GPIOx) && IS_GPIO_PHY_PIN(GPIO_Pin))
    {
        if(IS_GPIO_MIPI_GROUP0_PIN(GPIO_Pin))
        {
            gpio_phy_mode_ttl(DPHY_Channel0);
            if(IS_GPIO_PHY_CH0_CLOCK_LANE(GPIO_Pin))
            {
                gpio_phy_line_ctrl(DPHY_Channel0, DPHY_CLOCK_Lane, true);
            }
            if(IS_GPIO_PHY_CH0_DATA_LANE0(GPIO_Pin))
            {
                gpio_phy_line_ctrl(DPHY_Channel0, DPHY_DATA_Lane0, true);
            }
            if(IS_GPIO_PHY_CH0_DATA_LANE1(GPIO_Pin))
            {
                gpio_phy_line_ctrl(DPHY_Channel0, DPHY_DATA_Lane1, true);
            }
            if(IS_GPIO_PHY_CH0_DATA_LANE2(GPIO_Pin))
            {
                gpio_phy_line_ctrl(DPHY_Channel0, DPHY_DATA_Lane2, true);
            }
            if(IS_GPIO_PHY_CH0_DATA_LANE3(GPIO_Pin))
            {
                gpio_phy_line_ctrl(DPHY_Channel0, DPHY_DATA_Lane3, true);
            }
        }
        if(IS_GPIO_MIPI_GROUP1_PIN(GPIO_Pin))
        {
            gpio_phy_mode_ttl(DPHY_Channel1);
            if(IS_GPIO_PHY_CH1_CLOCK_LANE(GPIO_Pin))
            {
                gpio_phy_line_ctrl(DPHY_Channel1, DPHY_CLOCK_Lane, true);
            }
            if(IS_GPIO_PHY_CH1_DATA_LANE0(GPIO_Pin))
            {
                gpio_phy_line_ctrl(DPHY_Channel1, DPHY_DATA_Lane0, true);
            }
            if(IS_GPIO_PHY_CH1_DATA_LANE1(GPIO_Pin))
            {
                gpio_phy_line_ctrl(DPHY_Channel1, DPHY_DATA_Lane1, true);
            }
            if(IS_GPIO_PHY_CH1_DATA_LANE2(GPIO_Pin))
            {
                gpio_phy_line_ctrl(DPHY_Channel1, DPHY_DATA_Lane2, true);
            }
            if(IS_GPIO_PHY_CH1_DATA_LANE3(GPIO_Pin))
            {
                gpio_phy_line_ctrl(DPHY_Channel1, DPHY_DATA_Lane3, true);
            }
        }
    }
}
void phy_pin_mode_ctrl(GPIO_TypeDef *GPIOx, uint32_t GPIO_Pin)
{
    if(IS_GPIO_PHY_PORT(GPIOx) && IS_GPIO_PHY_PIN(GPIO_Pin))
    {
        if(IS_GPIO_MIPI_GROUP0_PIN(GPIO_Pin) && get_phy_mode(0) != 0)
        {
            GPIO_MIPI_PIN_CLEAR(GPIO_Pin, GPIO_MIPI_GROUP0);
        }
        if(IS_GPIO_MIPI_GROUP1_PIN(GPIO_Pin) && get_phy_mode(1) != 0)
        {
            GPIO_MIPI_PIN_CLEAR(GPIO_Pin, GPIO_MIPI_GROUP1);
        }
    }
}
void phy_pin_ch1_all_line_disable(void)
{
    gpio_phy_mode_ttl(DPHY_Channel1);
    gpio_phy_line_ctrl(DPHY_Channel1, DPHY_CLOCK_Lane, false);
    gpio_phy_line_ctrl(DPHY_Channel1, DPHY_DATA_Lane0, false);
    gpio_phy_line_ctrl(DPHY_Channel1, DPHY_DATA_Lane1, false);
    gpio_phy_line_ctrl(DPHY_Channel1, DPHY_DATA_Lane2, false);
    gpio_phy_line_ctrl(DPHY_Channel1, DPHY_DATA_Lane3, false);
}
#endif /* BSP_GPIO_USE_PHY */
