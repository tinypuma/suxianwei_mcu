/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-11-24     huyt         the first version
 */
#ifndef __CAN_CONFIG_H__
#define __CAN_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif


#define DRV_CAN_DEBUG_LVL               DBG_INFO


#if defined(BSP_USING_CAN0)
#ifndef CAN0_CONFIG
#define CAN0_CONFIG                                                               \
    {                                                                             \
        .name = "can0",                                                           \
        .Instance = CAN0,                                                         \
        .irq_type = CAN0_IRQn,                                                    \
        .pin_tx = {.pin_AFx = BSP_CAN0_TX_PIN_AFx, .pin_name = BSP_CAN0_TX_PIN},  \
        .pin_rx = {.pin_AFx = BSP_CAN0_RX_PIN_AFx, .pin_name = BSP_CAN0_RX_PIN},  \
    }
#endif /* CAN0_CONFIG */
#endif /* BSP_USING_CAN0 */

#if defined(BSP_USING_CAN1)
#ifndef CAN1_CONFIG
#define CAN1_CONFIG                                                               \
    {                                                                             \
        .name = "can1",                                                           \
        .Instance = CAN1,                                                         \
        .irq_type = CAN1_IRQn,                                                    \
        .pin_tx = {.pin_AFx = BSP_CAN1_TX_PIN_AFx, .pin_name = BSP_CAN1_TX_PIN},  \
        .pin_rx = {.pin_AFx = BSP_CAN1_RX_PIN_AFx, .pin_name = BSP_CAN1_RX_PIN},  \
    }
#endif /* CAN1_CONFIG */
#endif /* BSP_USING_CAN1 */

#define DRV_CAN_MODE_DEFAULT           CAN_MODE_NORMAL//CAN_MODE_LOOPBACK
#define DRV_CAN_BAUDRATE_DEFAULT       CAN_BaudRate_250k//CAN_BaudRate_1000k

#ifdef __cplusplus
}
#endif

#endif /* __CAN_CONFIG_H__ */
