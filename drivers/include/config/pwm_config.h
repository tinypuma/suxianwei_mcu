/*
 * Copyright (c) 2006-2018, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2018-12-13     zylx         first version
 */
#ifndef __PWM_CONFIG_H__
#define __PWM_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif

#define DRV_PWM_DEBUG_LVL       DBG_INFO
#define DRV_PWM_CHANNEL_MAX     4
#define DRV_PWM_PERIOD_MAX      65535
#define DRV_PWM_PERIOD_MIN      3
#define DRV_PWM_PULSE_MIN       2

#ifdef BSP_USING_PWM0
#ifndef PWM0_CONFIG
#define PWM0_CONFIG             \
        .name = "pwm0",         \
        .Instance = TIM0,       \
        .irq_type = TIM0_IRQn
#endif /* PWM0_CONFIG */
#endif /* BSP_USING_PWM0 */

#ifdef BSP_USING_PWM1
#ifndef PWM1_CONFIG
#define PWM1_CONFIG             \
        .name = "pwm1",         \
        .Instance = TIM1,       \
        .irq_type = TIM1_IRQn
#endif /* PWM1_CONFIG */
#endif /* BSP_USING_PWM1 */

#ifdef BSP_USING_PWM2
#ifndef PWM2_CONFIG
#define PWM2_CONFIG             \
        .name = "pwm2",         \
        .Instance = TIM2,       \
        .irq_type = TIM2_IRQn
#endif /* PWM2_CONFIG */
#endif /* BSP_USING_PWM2 */

#ifdef BSP_USING_PWM3
#ifndef PWM3_CONFIG
#define PWM3_CONFIG             \
        .name = "pwm3",         \
        .Instance = TIM3,       \
        .irq_type = TIM3_IRQn
#endif /* PWM3_CONFIG */
#endif /* BSP_USING_PWM3 */

#ifdef BSP_USING_PWM4
#ifndef PWM4_CONFIG
#define PWM4_CONFIG             \
        .name = "pwm4",         \
        .Instance = TIM4,       \
        .irq_type = TIM4_IRQn
#endif /* PWM4_CONFIG */
#endif /* BSP_USING_PWM4 */

#ifdef BSP_USING_PWM5
#ifndef PWM5_CONFIG
#define PWM5_CONFIG             \
        .name = "pwm5",         \
        .Instance = TIM5,       \
        .irq_type = TIM5_IRQn
#endif /* PWM5_CONFIG */
#endif /* BSP_USING_PWM5 */

#ifdef BSP_USING_PWM6
#ifndef PWM6_CONFIG
#define PWM6_CONFIG             \
        .name = "pwm6",         \
        .Instance = TIM6,       \
        .irq_type = TIM6_IRQn
#endif /* PWM6_CONFIG */
#endif /* BSP_USING_PWM6 */

#ifdef BSP_USING_PWM7
#ifndef PWM7_CONFIG
#define PWM7_CONFIG             \
        .name = "pwm7",         \
        .Instance = TIM7,       \
        .irq_type = TIM7_IRQn
#endif /* PWM7_CONFIG */
#endif /* BSP_USING_PWM7 */

#ifdef BSP_USING_PWM8
#ifndef PWM8_CONFIG
#define PWM8_CONFIG             \
        .name = "pwm8",         \
        .Instance = TIM8,       \
        .irq_type = TIM8_IRQn
#endif /* PWM8_CONFIG */
#endif /* BSP_USING_PWM8 */

#ifdef BSP_USING_PWM9
#ifndef PWM9_CONFIG
#define PWM9_CONFIG             \
        .name = "pwm9",         \
        .Instance = TIM9,       \
        .irq_type = TIM9_IRQn
#endif /* PWM9_CONFIG */
#endif /* BSP_USING_PWM9 */

#ifdef BSP_USING_PWM10
#ifndef PWM10_CONFIG
#define PWM10_CONFIG             \
        .name = "pwm10",         \
        .Instance = TIM10,       \
        .irq_type = TIM10_IRQn
#endif /* PWM10_CONFIG */
#endif /* BSP_USING_PWM10 */

#ifdef BSP_USING_PWM11
#ifndef PWM11_CONFIG
#define PWM11_CONFIG             \
        .name = "pwm11",         \
        .Instance = TIM11,       \
        .irq_type = TIM11_IRQn
#endif /* PWM11_CONFIG */
#endif /* BSP_USING_PWM11 */

#ifdef BSP_USING_PWM12
#ifndef PWM12_CONFIG
#define PWM12_CONFIG             \
        .name = "pwm12",         \
        .Instance = TIM12,       \
        .irq_type = TIM12_IRQn
#endif /* PWM12_CONFIG */
#endif /* BSP_USING_PWM12 */

#ifdef BSP_USING_PWM13
#ifndef PWM13_CONFIG
#define PWM13_CONFIG             \
        .name = "pwm13",         \
        .Instance = TIM13,       \
        .irq_type = TIM13_IRQn
#endif /* PWM13_CONFIG */
#endif /* BSP_USING_PWM13 */

#ifdef BSP_USING_PWM14
#ifndef PWM14_CONFIG
#define PWM14_CONFIG             \
        .name = "pwm14",         \
        .Instance = TIM14,       \
        .irq_type = TIM14_IRQn
#endif /* PWM14_CONFIG */
#endif /* BSP_USING_PWM14 */

#ifdef BSP_USING_PWM15
#ifndef PWM15_CONFIG
#define PWM15_CONFIG             \
        .name = "pwm15",         \
        .Instance = TIM15,       \
        .irq_type = TIM15_IRQn
#endif /* PWM15_CONFIG */
#endif /* BSP_USING_PWM15 */

#ifdef __cplusplus
}
#endif

#endif /* __PWM_CONFIG_H__ */
