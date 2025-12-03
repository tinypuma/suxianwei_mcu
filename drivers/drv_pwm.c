/*
 * Copyright (c) 2006-2018, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-12-6      hth          first version
 */
#include "drv_pwm.h"

#ifdef RT_USING_PWM

#define DBG_TAG     "drv.pwm"
#define DBG_LVL     DRV_PWM_DEBUG_LVL
#include <rtdbg.h>

/* gc90xx pwm config class */
struct rthw_pwm_config
{
    const char *name;               // 注册的device名称
    TIM_TypeDef *Instance;          // 外设寄存器入口
    IRQn_Type irq_type;             // 中断号

    struct rthw_pin_config pin_ch1; // ch1 GPIO配置信息
    struct rthw_pin_config pin_ch2; // ch2 GPIO配置信息
    struct rthw_pin_config pin_ch3; // ch3 GPIO配置信息
    struct rthw_pin_config pin_ch4; // ch4 GPIO配置信息
};
/* gc90xx pwm dirver class */
struct rthw_pwm
{
    struct rt_device_pwm dev;
    TIM_HandleTypeDef handle;       // HAL 库外设 TIM 句柄对象
    struct rthw_pwm_config *config; // 配置信息指针
    void *irq_handler;
    struct rt_pwm_configuration hw_config;
    rt_uint32_t time_count;
    rt_uint32_t dead_time[4];
    rt_uint32_t pulse[4];
    rt_uint8_t init_flag[4];
};

#if(defined BSP_USING_PWM0 || \
    defined BSP_USING_PWM1 || \
    defined BSP_USING_PWM2 || \
    defined BSP_USING_PWM3 || \
    defined BSP_USING_PWM4 || \
    defined BSP_USING_PWM5 || \
    defined BSP_USING_PWM6 || \
    defined BSP_USING_PWM7 || \
    defined BSP_USING_PWM8 || \
    defined BSP_USING_PWM9 || \
    defined BSP_USING_PWM10 || \
    defined BSP_USING_PWM11 || \
    defined BSP_USING_PWM12 || \
    defined BSP_USING_PWM13 || \
    defined BSP_USING_PWM14 || \
    defined BSP_USING_PWM15)
enum
{
#ifdef BSP_USING_PWM0
    PWM0_INDEX,
#endif
#ifdef BSP_USING_PWM1
    PWM1_INDEX,
#endif
#ifdef BSP_USING_PWM2
    PWM2_INDEX,
#endif
#ifdef BSP_USING_PWM3
    PWM3_INDEX,
#endif
#ifdef BSP_USING_PWM4
    PWM4_INDEX,
#endif
#ifdef BSP_USING_PWM5
    PWM5_INDEX,
#endif
#ifdef BSP_USING_PWM6
    PWM6_INDEX,
#endif
#ifdef BSP_USING_PWM7
    PWM7_INDEX,
#endif
#ifdef BSP_USING_PWM8
    PWM8_INDEX,
#endif
#ifdef BSP_USING_PWM9
    PWM9_INDEX,
#endif
#ifdef BSP_USING_PWM10
    PWM10_INDEX,
#endif
#ifdef BSP_USING_PWM11
    PWM11_INDEX,
#endif
#ifdef BSP_USING_PWM12
    PWM12_INDEX,
#endif
#ifdef BSP_USING_PWM13
    PWM13_INDEX,
#endif
#ifdef BSP_USING_PWM14
    PWM14_INDEX,
#endif
#ifdef BSP_USING_PWM15
    PWM15_INDEX,
#endif
};

static struct rthw_pwm_config pwm_config[] =
{
#ifdef BSP_USING_PWM0
    {
        PWM0_CONFIG,
#ifdef BSP_USING_PWM0_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM0_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM0_CH1_PIN_AFx,
                    .pin_name = BSP_PWM0_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM0_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM0_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM0_CH2_PIN_AFx, .pin_name = BSP_PWM0_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM0_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM0_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM0_CH3_PIN_AFx, .pin_name = BSP_PWM0_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM0_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM0_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM0_CH4_PIN_AFx, .pin_name = BSP_PWM0_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM0 */

#ifdef BSP_USING_PWM1
    {
        PWM1_CONFIG,
#ifdef BSP_USING_PWM1_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM1_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM1_CH1_PIN_AFx, .pin_name = BSP_PWM1_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM1_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM1_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM1_CH2_PIN_AFx, .pin_name = BSP_PWM1_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM1_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM3_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM1_CH3_PIN_AFx, .pin_name = BSP_PWM1_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM1_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM1_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM1_CH4_PIN_AFx, .pin_name = BSP_PWM1_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM1 */

#ifdef BSP_USING_PWM2
    {
        PWM2_CONFIG,
#ifdef BSP_USING_PWM2_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM2_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM2_CH1_PIN_AFx, .pin_name = BSP_PWM2_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM2_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM2_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM2_CH2_PIN_AFx, .pin_name = BSP_PWM2_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM2_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM2_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM2_CH3_PIN_AFx, .pin_name = BSP_PWM2_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM2_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM2_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM2_CH4_PIN_AFx, .pin_name = BSP_PWM2_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM2 */

#ifdef BSP_USING_PWM3
    {
        PWM3_CONFIG,
#ifdef BSP_USING_PWM3_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM3_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM3_CH1_PIN_AFx, .pin_name = BSP_PWM3_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM3_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM3_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM3_CH2_PIN_AFx, .pin_name = BSP_PWM3_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM3_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM3_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM3_CH3_PIN_AFx, .pin_name = BSP_PWM3_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM3_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM3_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM3_CH4_PIN_AFx, .pin_name = BSP_PWM3_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM3 */

#ifdef BSP_USING_PWM4
    {
        PWM4_CONFIG,
#ifdef BSP_USING_PWM4_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM4_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM4_CH1_PIN_AFx, .pin_name = BSP_PWM4_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM4_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM4_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM4_CH2_PIN_AFx, .pin_name = BSP_PWM4_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM4_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM4_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM4_CH3_PIN_AFx, .pin_name = BSP_PWM4_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM4_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM4_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM4_CH4_PIN_AFx, .pin_name = BSP_PWM4_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM4 */

#ifdef BSP_USING_PWM5
    {
        PWM5_CONFIG,
#ifdef BSP_USING_PWM5_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM5_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM5_CH1_PIN_AFx, .pin_name = BSP_PWM5_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM5_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM5_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM5_CH2_PIN_AFx, .pin_name = BSP_PWM5_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM5_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM5_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM5_CH3_PIN_AFx, .pin_name = BSP_PWM5_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM5_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM5_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM5_CH4_PIN_AFx, .pin_name = BSP_PWM5_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM5 */

#ifdef BSP_USING_PWM6
    {
        PWM6_CONFIG,
#ifdef BSP_USING_PWM6_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM6_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM6_CH1_PIN_AFx, .pin_name = BSP_PWM6_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM6_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM6_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM6_CH2_PIN_AFx, .pin_name = BSP_PWM6_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM6_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM6_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM6_CH3_PIN_AFx, .pin_name = BSP_PWM6_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM6_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM6_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM6_CH4_PIN_AFx, .pin_name = BSP_PWM6_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM6 */

#ifdef BSP_USING_PWM7
    {
        PWM7_CONFIG,
#ifdef BSP_USING_PWM7_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM7_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM7_CH1_PIN_AFx, .pin_name = BSP_PWM7_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM7_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM7_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM7_CH2_PIN_AFx, .pin_name = BSP_PWM7_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM7_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM7_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM7_CH3_PIN_AFx, .pin_name = BSP_PWM7_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM7_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM7_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM7_CH4_PIN_AFx, .pin_name = BSP_PWM7_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM7 */

#ifdef BSP_USING_PWM8
    {
        PWM8_CONFIG,
#ifdef BSP_USING_PWM8_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM8_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM8_CH1_PIN_AFx, .pin_name = BSP_PWM8_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM8_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM8_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM8_CH2_PIN_AFx, .pin_name = BSP_PWM8_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM8_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM8_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM8_CH3_PIN_AFx, .pin_name = BSP_PWM8_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM8_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM8_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM8_CH4_PIN_AFx, .pin_name = BSP_PWM8_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM8 */

#ifdef BSP_USING_PWM9
    {
        PWM9_CONFIG,
#ifdef BSP_USING_PWM9_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM9_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM9_CH1_PIN_AFx, .pin_name = BSP_PWM9_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM9_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM9_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM9_CH2_PIN_AFx, .pin_name = BSP_PWM9_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM9_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM9_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM9_CH3_PIN_AFx, .pin_name = BSP_PWM9_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM9_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM9_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM9_CH4_PIN_AFx, .pin_name = BSP_PWM9_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM9 */

#ifdef BSP_USING_PWM10
    {
        PWM10_CONFIG,
#ifdef BSP_USING_PWM10_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM10_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM10_CH1_PIN_AFx, .pin_name = BSP_PWM10_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM10_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM10_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM10_CH2_PIN_AFx, .pin_name = BSP_PWM10_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM10_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM10_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM10_CH3_PIN_AFx, .pin_name = BSP_PWM10_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM10_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM10_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM10_CH4_PIN_AFx, .pin_name = BSP_PWM10_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM10 */

#ifdef BSP_USING_PWM11
    {
        PWM11_CONFIG,
#ifdef BSP_USING_PWM11_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM11_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM11_CH1_PIN_AFx, .pin_name = BSP_PWM11_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM11_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM11_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM11_CH2_PIN_AFx, .pin_name = BSP_PWM11_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM11_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM11_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM11_CH3_PIN_AFx, .pin_name = BSP_PWM11_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM11_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM11_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM11_CH4_PIN_AFx, .pin_name = BSP_PWM11_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM11 */

#ifdef BSP_USING_PWM12
    {
        PWM12_CONFIG,
#ifdef BSP_USING_PWM12_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM12_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM12_CH1_PIN_AFx, .pin_name = BSP_PWM12_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM12_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM12_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM12_CH2_PIN_AFx, .pin_name = BSP_PWM12_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM12_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM12_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM12_CH3_PIN_AFx, .pin_name = BSP_PWM12_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM12_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM12_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM12_CH4_PIN_AFx, .pin_name = BSP_PWM12_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM12 */

#ifdef BSP_USING_PWM13
    {
        PWM13_CONFIG,
#ifdef BSP_USING_PWM13_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM13_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM13_CH1_PIN_AFx, .pin_name = BSP_PWM13_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM13_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM13_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM13_CH2_PIN_AFx, .pin_name = BSP_PWM13_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM13_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM13_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM13_CH3_PIN_AFx, .pin_name = BSP_PWM13_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM13_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM13_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM13_CH4_PIN_AFx, .pin_name = BSP_PWM13_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM13 */

#ifdef BSP_USING_PWM14
    {
        PWM14_CONFIG,
#ifdef BSP_USING_PWM14_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM14_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM14_CH1_PIN_AFx, .pin_name = BSP_PWM14_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM14_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM14_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM14_CH2_PIN_AFx, .pin_name = BSP_PWM14_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM14_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM14_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM14_CH3_PIN_AFx, .pin_name = BSP_PWM14_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM14_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM14_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM14_CH4_PIN_AFx, .pin_name = BSP_PWM14_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM14 */

#ifdef BSP_USING_PWM15
    {
        PWM15_CONFIG,
#ifdef BSP_USING_PWM15_CH1
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM15_CH1_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM15_CH1_PIN_AFx, .pin_name = BSP_PWM15_CH1_PIN},
#else
        .pin_ch1 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM15_CH2
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM15_CH2_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM15_CH2_PIN_AFx, .pin_name = BSP_PWM15_CH2_PIN},
#else
        .pin_ch2 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM15_CH3
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM15_CH3_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM15_CH3_PIN_AFx, .pin_name = BSP_PWM15_CH3_PIN},
#else
        .pin_ch3 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
#ifdef BSP_USING_PWM15_CH4
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = BSP_PWM15_CH4_PIN_AFM,
#endif
                    .pin_AFx = BSP_PWM15_CH4_PIN_AFx, .pin_name = BSP_PWM15_CH4_PIN},
#else
        .pin_ch4 = {
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
                    .pin_AFM = 0,
#endif
                    .pin_AFx = 0, .pin_name = 0},
#endif
    },
#endif /* BSP_USING_PWM15 */
};
struct rthw_pwm pwm_obj[sizeof(pwm_config) / sizeof(struct rthw_pwm_config)] = {0};
#endif

#ifdef BSP_USING_PWM0
static void DRV_TIM0_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_TIM_IRQHandler(&pwm_obj[PWM0_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif

#ifdef BSP_USING_PWM1
static void DRV_TIM1_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_TIM_IRQHandler(&pwm_obj[PWM1_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif

#ifdef BSP_USING_PWM2
static void DRV_TIM2_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_TIM_IRQHandler(&pwm_obj[PWM2_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif

#ifdef BSP_USING_PWM3
static void DRV_TIM3_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_TIM_IRQHandler(&pwm_obj[PWM3_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif

#ifdef BSP_USING_PWM4
static void DRV_TIM4_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_TIM_IRQHandler(&pwm_obj[PWM4_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif

#ifdef BSP_USING_PWM5
static void DRV_TIM5_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_TIM_IRQHandler(&pwm_obj[PWM5_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif

#ifdef BSP_USING_PWM6
static void DRV_TIM6_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_TIM_IRQHandler(&pwm_obj[PWM6_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif

#ifdef BSP_USING_PWM10
static void DRV_TIM10_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_TIM_IRQHandler(&pwm_obj[PWM10_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif
/* gc90xx pwm irq handler array */
static void *pwm_irq_handler[] =
{
#ifdef BSP_USING_PWM0
    DRV_TIM0_IRQHandler,
#endif
#ifdef BSP_USING_PWM1
    DRV_TIM1_IRQHandler,
#endif
#ifdef BSP_USING_PWM2
    DRV_TIM2_IRQHandler,
#endif
#ifdef BSP_USING_PWM3
    DRV_TIM3_IRQHandler,
#endif
#ifdef BSP_USING_PWM4
    DRV_TIM4_IRQHandler,
#endif
#ifdef BSP_USING_PWM5
    DRV_TIM5_IRQHandler,
#endif
#ifdef BSP_USING_PWM6
    DRV_TIM6_IRQHandler,
#endif
#ifdef BSP_USING_PWM10
    DRV_TIM10_IRQHandler,
#endif
};

static uint32_t pwm_get_channel(struct rt_pwm_configuration *config)
{
    switch (config->channel) {
        case 1: return TIM_CHANNEL_1;
        case 2: return TIM_CHANNEL_2;
        case 3: return TIM_CHANNEL_3;
        case 4: return TIM_CHANNEL_4;
        default: RT_ASSERT(config->channel > 0 && config->channel < 4);
            break;
    }
    return 0;
}
static void DRV_HAL_TIM_PWM_MspInit(TIM_HandleTypeDef *htim)
{
    struct rthw_pwm *pwm = RT_NULL;
    rt_err_t ret = RT_EOK;
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_TypeDef *port = NULL;
    uint32_t pin = 0;

    RT_ASSERT(htim != RT_NULL);
    pwm = rt_container_of(htim, struct rthw_pwm, handle);

    HAL_GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

    // channel1 pin
    if(pwm->config->pin_ch1.pin_name)
    {
        ret = get_pin_by_name(pwm->config->pin_ch1.pin_name, &port, &pin);
        RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
        GPIO_InitStruct.AltfMode = (uint32_t)(pwm->config->pin_ch1.pin_AFM);
#endif
        GPIO_InitStruct.Alternate = (uint32_t)(pwm->config->pin_ch1.pin_AFx);
        GPIO_InitStruct.Pin = pin;
        HAL_GPIO_Init(port, &GPIO_InitStruct);
    }

    // channel2 pin
    if(pwm->config->pin_ch2.pin_name)
    {
        ret = get_pin_by_name(pwm->config->pin_ch2.pin_name, &port, &pin);
        RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
        GPIO_InitStruct.AltfMode = (uint32_t)(pwm->config->pin_ch2.pin_AFM);
#endif
        GPIO_InitStruct.Alternate = (uint32_t)(pwm->config->pin_ch2.pin_AFx);
        GPIO_InitStruct.Pin = pin;
        HAL_GPIO_Init(port, &GPIO_InitStruct);
    }

    // channel3 pin
    if(pwm->config->pin_ch3.pin_name)
    {
        ret = get_pin_by_name(pwm->config->pin_ch3.pin_name, &port, &pin);
        RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
        GPIO_InitStruct.AltfMode = (uint32_t)(pwm->config->pin_ch3.pin_AFM);
#endif
        GPIO_InitStruct.Alternate = (uint32_t)(pwm->config->pin_ch3.pin_AFx);
        GPIO_InitStruct.Pin = pin;
        HAL_GPIO_Init(port, &GPIO_InitStruct);
    }

    // channel4 pin
    if(pwm->config->pin_ch4.pin_name)
    {
        ret = get_pin_by_name(pwm->config->pin_ch4.pin_name, &port, &pin);
        RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
        GPIO_InitStruct.AltfMode = (uint32_t)(pwm->config->pin_ch4.pin_AFM);
#endif
        GPIO_InitStruct.Alternate = (uint32_t)(pwm->config->pin_ch4.pin_AFx);
        GPIO_InitStruct.Pin = pin;
        HAL_GPIO_Init(port, &GPIO_InitStruct);
    }
}
static void DRV_HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    struct rthw_pwm *pwm = RT_NULL;
    RT_ASSERT(htim != RT_NULL);
    pwm = rt_container_of(htim, struct rthw_pwm, handle);
    UNUSED(pwm);
}
static void DRV_HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    struct rthw_pwm *pwm = RT_NULL;
    RT_ASSERT(htim != RT_NULL);
    pwm = rt_container_of(htim, struct rthw_pwm, handle);
    UNUSED(pwm);
}
static void DRV_HAL_TIM_PWM_PulseFinished(TIM_HandleTypeDef *htim)
{
    struct rthw_pwm *pwm = RT_NULL;
    RT_ASSERT(htim != RT_NULL);
    pwm = rt_container_of(htim, struct rthw_pwm, handle);
    pwm->time_count += pwm->hw_config.period;
    if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
    {
        if(pwm->dead_time[0] != 0 && pwm->time_count >= pwm->dead_time[0])
        {
            HAL_TIM_PWM_Stop_IT(htim, TIM_CHANNEL_1);
        }
    } else if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2) {
        if(pwm->dead_time[1] != 0 && pwm->time_count >= pwm->dead_time[1])
        {
            HAL_TIM_PWM_Stop_IT(htim, TIM_CHANNEL_2);
        }
    } else if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3) {
        if(pwm->dead_time[2] != 0 && pwm->time_count >= pwm->dead_time[2])
        {
            HAL_TIM_PWM_Stop_IT(htim, TIM_CHANNEL_3);
        }
    } else if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_4) {
        if(pwm->dead_time[3] != 0 && pwm->time_count >= pwm->dead_time[3])
        {
            HAL_TIM_PWM_Stop_IT(htim, TIM_CHANNEL_4);
        }
    }
}
static void DRV_HAL_TIM_ErrorCallback(TIM_HandleTypeDef *htim)
{
    struct rthw_pwm *pwm = RT_NULL;
    RT_ASSERT(htim != RT_NULL);
    pwm = rt_container_of(htim, struct rthw_pwm, handle);
    UNUSED(pwm);
}
static rt_err_t pwm_init(struct rthw_pwm *pwm, struct rt_pwm_configuration *config)
{
    rt_err_t result = RT_EOK;
    int index = config->channel-1;
    if(index < 0 && index > DRV_PWM_CHANNEL_MAX-1) {
        LOG_E("config->channel %d is Invalid argument", config->channel);
        result = -RT_EINVAL;
        goto __exit;
    }
    /*-- check timer is init--*/
    if(pwm->init_flag[0] == 0xA5 || pwm->init_flag[1] == 0xA5 || pwm->init_flag[2] == 0xA5 || pwm->init_flag[3] == 0xA5)
    {
        goto __config_channel;
    }
    /* configure the timer to pwm mode */
    pwm->handle.Init.Prescaler = 0;
    pwm->handle.Init.Period = 0;
    pwm->handle.Init.CounterMode = TIM_COUNTERMODE_UP;
    pwm->handle.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    pwm->handle.Init.RepetitionCounter = 0;
    pwm->handle.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;

    HAL_TIM_RegisterCallback(&pwm->handle, HAL_TIM_PWM_MSPINIT_CB_ID, DRV_HAL_TIM_PWM_MspInit);
    if (HAL_TIM_PWM_Init(&pwm->handle) != HAL_OK)
    {
        LOG_E("%s init failed", pwm->config->name);
        result = -RT_ERROR;
        goto __exit;
    }
    HAL_TIM_RegisterCallback(&pwm->handle, HAL_TIM_PERIOD_ELAPSED_CB_ID, DRV_HAL_TIM_PeriodElapsedCallback);
    HAL_TIM_RegisterCallback(&pwm->handle, HAL_TIM_IC_CAPTURE_CB_ID, DRV_HAL_TIM_IC_CaptureCallback);
    HAL_TIM_RegisterCallback(&pwm->handle, HAL_TIM_PWM_PULSE_FINISHED_CB_ID, DRV_HAL_TIM_PWM_PulseFinished);
    HAL_TIM_RegisterCallback(&pwm->handle, HAL_TIM_ERROR_CB_ID, DRV_HAL_TIM_ErrorCallback);
    ECLIC_Register_IRQ(pwm->config->irq_type, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 0, pwm->irq_handler);
    /* enable update request source */
    __HAL_TIM_URS_ENABLE(&pwm->handle);
__config_channel:
    if(pwm->init_flag[index] == 0xA5)
    {
        result = RT_EOK;
        goto __exit;
    }
    TIM_OC_InitTypeDef sConfigOC = {0};
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 0; //比较值
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH; //输出极性
    sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
    sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
    /* config pwm channel */
    if (HAL_TIM_PWM_ConfigChannel(&pwm->handle, &sConfigOC, pwm_get_channel(config)) != HAL_OK)
    {
        LOG_E("%s channel%d config failed", pwm->config->name, config->channel);
        result = -RT_ERROR;
        goto __exit;
    }
    pwm->init_flag[index] = 0xA5;
__exit:
    return result;
}
static rt_err_t drv_pwm_get(TIM_HandleTypeDef *htim, struct rt_pwm_configuration *config)
{
    /* Converts the channel number to the channel number of Hal library */
    rt_uint32_t channel = 0x04 * (config->channel - 1);
    rt_uint64_t tim_clock;

    RT_ASSERT(htim != RT_NULL);
    RT_ASSERT(config != RT_NULL);

    tim_clock = HAL_RCC_GetAPBClock();

    if (__HAL_TIM_GET_CLOCKDIVISION(htim) == TIM_CLOCKDIVISION_DIV2)
    {
        tim_clock = tim_clock / 2;
    }
    else if (__HAL_TIM_GET_CLOCKDIVISION(htim) == TIM_CLOCKDIVISION_DIV4)
    {
        tim_clock = tim_clock / 4;
    }

    /* Convert nanosecond to frequency and duty cycle. 1s = 1 * 1000 * 1000 * 1000 ns */
    tim_clock /= 1000000UL;
    config->period = (__HAL_TIM_GET_AUTORELOAD(htim) + 1) * (htim->Instance->PSC + 1) * 1000UL / tim_clock;
    config->pulse = (__HAL_TIM_GET_COMPARE(htim, channel) + 1) * (htim->Instance->PSC + 1) * 1000UL / tim_clock;

    return RT_EOK;
}
static rt_err_t pwm_set_config(struct rt_pwm_configuration *config, rt_uint32_t *prescaler, rt_uint32_t *period, rt_uint32_t *pulse)
{
    rt_uint32_t period_us, pulse_width_us;
    rt_uint32_t clk = HAL_RCC_GetAPBClock();
    period_us = config->period;
    pulse_width_us = config->pulse;
    if(period_us  == 0)
    {
        return 0;
    }
    if(period_us < pulse_width_us)
    {
        pulse_width_us = period_us;
    }
    if(pulse_width_us == 0)
    {
        pulse_width_us = period_us;
    }
    period_us = config->period - 1;
    if(period_us <= 0xFFFF)
    {
        *prescaler = clk/1000000 - 1;
        *period = period_us;
    }
    else if(period_us > 65535 && period_us <= 655350)//0xFFFF*10
    {
        *prescaler = clk/100000 - 1;
        *period = period_us/10;
    }
    else if(period_us > 655350 && period_us <= 6553500)//0xFFFF*100
    {
        *prescaler = clk/10000 - 1;
        *period = period_us/100;
    }
    else if(period_us > 6553500 && period_us <= 65535000)//0xFFFF*1000
    {
        *prescaler = clk/1000 - 1;
        *period = period_us/1000;
    } else {
        LOG_E("not support this period:%d", config->period);
        return -RT_EINVAL;
    }
    rt_uint64_t val = (rt_uint64_t)pulse_width_us*((rt_uint64_t)(*period));
    *pulse = (uint32_t)(val/period_us);    //比较值
    return RT_EOK;
}
static rt_err_t pwm_get_config(struct rthw_pwm *pwm, struct rt_pwm_configuration *config)
{
    /*
     * 频率(CK_CNT)   = 48MHz/(4799+1)    = 10000 Hz
     * 周期(CK_CNT)   = 1/10000 Hz        = 0.1 ms
     * 周期(计数值200)= 0.1 ms * 200      = 20 ms
     * 频率(pwm)      = 1/0.02 s          = 50 Hz
     * */
    rt_uint32_t clk = HAL_RCC_GetAPBClock();
    rt_uint32_t prescaler = pwm->handle.Init.Prescaler;
    rt_uint64_t time_us = 0;
    clk = clk/prescaler;
    time_us = 1000000/clk;
    int index = config->channel-1;
    if(index >= 0 && index <= (sizeof(pwm->pulse)/sizeof(rt_uint32_t))) {
        LOG_E("config->channel %d is Invalid argument", config->channel);
        return -RT_EINVAL;
    }
    config->period = pwm->handle.Init.Period*time_us;
    config->pulse = pwm->pulse[index]*time_us;
    return RT_EOK;
}
static rt_err_t pwm_set(struct rthw_pwm *pwm, struct rt_pwm_configuration *config)
{
    rt_err_t ret = RT_EOK;
    TIM_OC_InitTypeDef sConfigOC = {0};
    /* Converts the channel number to the channel number of Hal library */
    rt_uint32_t channel = pwm_get_channel(config);
    rt_memcpy(&pwm->hw_config, config, sizeof(struct rt_pwm_configuration));

    int index = config->channel-1;
    if(index >= 0 && index <= (sizeof(pwm->pulse)/sizeof(rt_uint32_t))) {
        ret = pwm_set_config(config, &pwm->handle.Init.Prescaler, &pwm->handle.Init.Period, &pwm->pulse[index]);
    } else {
        LOG_E("channel %d is Invalid argument", config->channel);
        ret = -RT_EINVAL;
        goto __exit;
    }

    if(ret != RT_EOK)
    {
        goto __exit;
    }
    /*
          * 频率(CK_CNT)   = 48MHz/(4799+1)    = 10000 Hz
          * 周期(CK_CNT)   = 1/10000 Hz        = 0.1 ms
          * 周期(计数值200)= 0.1 ms * 200      = 20 ms
          * 频率(pwm)      = 1/0.02 s          = 50 Hz
     * */
    __HAL_TIM_SET_PRESCALER(&pwm->handle, pwm->handle.Init.Prescaler);
    __HAL_TIM_SET_AUTORELOAD(&pwm->handle, pwm->handle.Init.Period);
    __HAL_TIM_SET_COMPARE(&pwm->handle, channel, pwm->pulse[index]);
__exit:
    return ret;
}

static rt_err_t drv_control(struct rt_device_pwm *device, int cmd, void *arg)
{
    struct rthw_pwm *pwm = RT_NULL;
    RT_ASSERT(device != RT_NULL);
    pwm = rt_container_of(device, struct rthw_pwm, dev);
    RT_ASSERT(arg != RT_NULL);
    struct rt_pwm_configuration *config = (struct rt_pwm_configuration *)arg;

    switch (cmd)
    {
    case PWM_CMD_ENABLE:{
        HAL_TIM_PWM_Start_IT(&pwm->handle, pwm_get_channel(config));
    }break;
    case PWM_CMD_DISABLE:{
        HAL_TIM_PWM_Stop_IT(&pwm->handle, pwm_get_channel(config));
    }break;
    case PWM_CMD_SET:{
        pwm_init(pwm, config);
        pwm_set(pwm, config);
    }break;
    case PWM_CMD_GET:{
        pwm_get_config(pwm, config);
    }break;
    case PWM_CMD_SET_PERIOD:{
        pwm->hw_config.channel = config->channel;
        pwm->hw_config.period = config->period;
        pwm_set(pwm, &pwm->hw_config);
    }break;
    case PWM_CMD_SET_PULSE:{
        pwm->hw_config.channel = config->channel;
        pwm->hw_config.pulse = config->pulse;
        pwm_set(pwm, &pwm->hw_config);
    }break;
    case PWM_CMD_SET_DEAD_TIME:{
        int index = config->channel-1;
        if(index >= 0 && index <= (sizeof(pwm->dead_time)/sizeof(rt_uint32_t))) {
            pwm->dead_time[index] = config->dead_time;
        } else {
            LOG_E("config->channel %d is Invalid argument", config->channel);
            return -RT_EINVAL;
        }
    }break;
    case PWM_CMD_ENABLE_IRQ:
        break;
    case PWM_CMD_DISABLE_IRQ:
        break;
    default:
        return -RT_EINVAL;
    }
    return RT_EOK;
}
static struct rt_pwm_ops ops =
{
    .control = drv_control
};
static int rt_hw_pwm_init(void)
{
    rt_size_t obj_num;
    struct rthw_pwm *pwm = NULL;

#if(defined BSP_USING_PWM0 || \
    defined BSP_USING_PWM1 || \
    defined BSP_USING_PWM2 || \
    defined BSP_USING_PWM3 || \
    defined BSP_USING_PWM4 || \
    defined BSP_USING_PWM5 || \
    defined BSP_USING_PWM6 || \
    defined BSP_USING_PWM10)
    obj_num = sizeof(pwm_obj) / sizeof(struct rthw_pwm);
    rt_memset(pwm_obj, 0, sizeof(pwm_obj));

    for (int index = 0; index < obj_num; index++)
    {
        pwm = &pwm_obj[index];
        /* init UART object */
        pwm->config = &pwm_config[index];
        pwm->irq_handler = pwm_irq_handler[index];
        pwm->handle.Instance = pwm->config->Instance;
        /* register pwm device */
        rt_device_pwm_register(&pwm->dev, pwm->config->name, &ops, NULL);
        LOG_I("device [%s] registered", pwm->config->name);
    }
#endif
    return RT_EOK;
}
INIT_DEVICE_EXPORT(rt_hw_pwm_init);

#endif /* RT_USING_PWM */
