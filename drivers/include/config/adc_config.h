/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-18     huyt         first version
 */
#ifndef __ADC_CONFIG_H__
#define __ADC_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif

#define DRV_ADC_DEBUG_LVL             DBG_INFO
#define DRV_ADC_USING_IT              0
#define DRV_ADC_CHANNEL_MAX           ADC_CHANNEL_7
#define DRV_ADC_RESOLUTION            10
#define DRV_ADC_REFVOLTAGE_MV         3300

#ifdef BSP_USING_ADC0
#ifndef ADC0_CONFIG
#define ADC0_CONFIG                                                                     \
        {                                                                               \
            .name = "adc0",                                                             \
            .Instance = ADC0,                                                           \
            .irq_type = ADC0_IRQn,                                                      \
        }
#endif /* ADC0_CONFIG */
#endif /* BSP_USING_ADC0 */

#ifdef BSP_USING_ADC1
#ifndef ADC1_CONFIG
#define ADC1_CONFIG                                                                     \
        {                                                                               \
            .name = "adc1",                                                             \
            .Instance = ADC1,                                                           \
            .irq_type = ADC1_IRQn,                                                      \
        }
#endif /* ADC1_CONFIG */
#endif /* BSP_USING_ADC1 */

#ifdef __cplusplus
}
#endif

#endif /* __ADC_CONFIG_H__ */
