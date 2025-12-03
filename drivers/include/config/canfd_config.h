/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-02     huyt       the first version
 */
#ifndef __CANFD_CONFIG_H__
#define __CANFD_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif


#define DRV_CANFD_DEBUG_LVL               DBG_INFO

#define DRV_CANFD_STB_SLOTS             BSP_CANFD_STB_SLOTS
#define DRV_CANFD_PTB_SLOTS             BSP_CANFD_PTB_SLOTS

#if defined(BSP_USING_CANFD0)
#ifndef CANFD0_CONFIG
#define CANFD0_CONFIG                                                                 \
    {                                                                                 \
        .name = "canfd0",                                                             \
        .Instance = CANFD0,                                                           \
        .irq_type = CANFD0_IRQn,                                                      \
        .pin_tx = {.pin_AFx = BSP_CANFD0_TX_PIN_AFx, .pin_name = BSP_CANFD0_TX_PIN},  \
        .pin_rx = {.pin_AFx = BSP_CANFD0_RX_PIN_AFx, .pin_name = BSP_CANFD0_RX_PIN},  \
    }
#endif /* CANFD0_CONFIG */
#endif /* BSP_USING_CANFD0 */

#if defined(BSP_USING_CANFD1)
#ifndef CANFD1_CONFIG
#define CANFD1_CONFIG                                                                 \
    {                                                                                 \
        .name = "canfd1",                                                             \
        .Instance = CANFD1,                                                           \
        .irq_type = CANFD1_IRQn,                                                      \
        .pin_tx = {.pin_AFx = BSP_CANFD1_TX_PIN_AFx, .pin_name = BSP_CANFD1_TX_PIN},  \
        .pin_rx = {.pin_AFx = BSP_CANFD1_RX_PIN_AFx, .pin_name = BSP_CANFD1_RX_PIN},  \
    }
#endif /* CANFD1_CONFIG */
#endif /* BSP_USING_CANFD1 */

#define DRV_CANFD_MODE_DEFAULT                 CANFD_Mode_Normal
#define DRV_CANFD_ISO_EN_DEFAULT               CANFD_DISABLE
#define DRV_CANFD_PRESCALER_DEFAULT            CANFD_PRESCALER_2
#define DRV_CANFD_BAUDRATE_SLOW_DEFAULT        CANFD_BAUDRATE_250kbps
#define DRV_CANFD_BAUDRATE_FAST_DEFAULT        CANFD_BAUDRATE_1mbps


#ifdef __cplusplus
}
#endif

#endif /* __CANFD_CONFIG_H__ */
