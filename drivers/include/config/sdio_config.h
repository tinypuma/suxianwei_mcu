/*
 * Copyright (c) 2006-2018, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2018-12-13     BalanceTWK   first version
 */
#ifndef __SDIO_CONFIG_H__
#define __SDIO_CONFIG_H__

#ifdef __cplusplus
extern "C" {
#endif

#define DRV_SDIO_DEBUG_LVL          DBG_INFO

#define DRV_SDIO_HOST_INSTANCE      SDIO_Host
#define DRV_SDIO_SLOT_COUNT         (2U)

#define DRV_SDIO_STATIC_DATA_SIZE   (4096)
#define DRV_SDIO_STATIC_DESP_SIZE   (1024)


#define DRV_SDIO_USE_SEM            (1U)
#define DRV_SDIO_DATA_DEBUG         (0U)

#define DRV_NO_DMA                  (0U)
#define DRV_SDMA                    (1U)
#define DRV_ADMA1                   (2U)
#define DRV_ADMA2                   (3U)

#define DRV_SDIO_DMA_SELECT         DRV_ADMA2 /*<- DRV_NO_DMA/DRV_SDMA/DRV_ADMA1/DRV_ADMA2 ->*/
#define DRV_SDIO_WRITE_DMA_SELECT   DRV_NO_DMA

#if(defined BSP_SDIO_HIGH_SPEED_ENABLE)
#ifndef SDIO_MAX_FREQ
#define SDIO_MAX_FREQ               HAL_RCC_GetAPBClock()
#endif /* SDIO_MAX_FREQ */
#else
#ifndef SDIO_MAX_FREQ
#define SDIO_MAX_FREQ               (HAL_RCC_GetAPBClock()/2)
#endif /* SDIO_MAX_FREQ */
#endif /* DRV_SDIO_HIGH_SPEED_ENABLE */

#ifndef BSP_SDIO_CLOCK_HZ
#define BSP_SDIO_CLOCK_HZ           400000
#endif

#define DRV_SDIO_CMD_TIMEOUT_MS     (10)
#define DRV_SDIO_DAT_TIMEOUT_MS     (50)
#define DRV_SDIO_TABLE_COUNT        (2U)

#define DRV_SDIO_USE_STATIC_MEM     (0U)// 0-user mem  1-static mem  2-malloc
#define DRV_SDIO_USE_IO_DEBUG       (0U)

#if defined(BSP_USING_SDIO0)
#ifndef SDIO0_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define SDIO0_CONFIG                                                                                                    \
{                                                                                                                       \
        .name = "sdio0",                                                                                                \
        .Instance = {.Host = BSP_SDIO_HOST_INSTANCE, .Slot = BSP_SDIO_SLOT0_INSTANCE},                                  \
        .irq_type = SDIO_IRQn,                                                                                          \
        .pin_wp  = {.pin_AFM = BSP_SDIO0_WP_PIN_AFM,  .pin_AFx = BSP_SDIO0_WP_PIN_AFx,  .pin_name = BSP_SDIO0_WP_PIN},  \
        .pin_clk = {.pin_AFM = BSP_SDIO0_CLK_PIN_AFM, .pin_AFx = BSP_SDIO0_CLK_PIN_AFx, .pin_name = BSP_SDIO0_CLK_PIN}, \
        .pin_cmd = {.pin_AFM = BSP_SDIO0_CMD_PIN_AFM, .pin_AFx = BSP_SDIO0_CMD_PIN_AFx, .pin_name = BSP_SDIO0_CMD_PIN}, \
        .pin_d0  = {.pin_AFM = BSP_SDIO0_D0_PIN_AFM,  .pin_AFx = BSP_SDIO0_D0_PIN_AFx,  .pin_name = BSP_SDIO0_D0_PIN},  \
        .pin_d1  = {.pin_AFM = BSP_SDIO0_D1_PIN_AFM,  .pin_AFx = BSP_SDIO0_D1_PIN_AFx,  .pin_name = BSP_SDIO0_D1_PIN},  \
        .pin_d2  = {.pin_AFM = BSP_SDIO0_D2_PIN_AFM,  .pin_AFx = BSP_SDIO0_D2_PIN_AFx,  .pin_name = BSP_SDIO0_D2_PIN},  \
        .pin_d3  = {.pin_AFM = BSP_SDIO0_D3_PIN_AFM,  .pin_AFx = BSP_SDIO0_D3_PIN_AFx,  .pin_name = BSP_SDIO0_D3_PIN},  \
        .pin_cd  = {.pin_AFM = BSP_SDIO0_CD_PIN_AFM,  .pin_AFx = BSP_SDIO0_CD_PIN_AFx,  .pin_name = BSP_SDIO0_CD_PIN},  \
}
#else
#define SDIO0_CONFIG                                                                   \
{                                                                                      \
        .name = "sdio0",                                                               \
        .Instance = {.Host = BSP_SDIO_HOST_INSTANCE, .Slot = BSP_SDIO_SLOT0_INSTANCE}, \
        .irq_type = SDIO_IRQn,                                                         \
        .pin_wp  = {.pin_AFx = BSP_SDIO0_WP_PIN_AFx,  .pin_name = BSP_SDIO0_WP_PIN},   \
        .pin_clk = {.pin_AFx = BSP_SDIO0_CLK_PIN_AFx, .pin_name = BSP_SDIO0_CLK_PIN},  \
        .pin_cmd = {.pin_AFx = BSP_SDIO0_CMD_PIN_AFx, .pin_name = BSP_SDIO0_CMD_PIN},  \
        .pin_d0  = {.pin_AFx = BSP_SDIO0_D0_PIN_AFx,  .pin_name = BSP_SDIO0_D0_PIN},   \
        .pin_d1  = {.pin_AFx = BSP_SDIO0_D1_PIN_AFx,  .pin_name = BSP_SDIO0_D1_PIN},   \
        .pin_d2  = {.pin_AFx = BSP_SDIO0_D2_PIN_AFx,  .pin_name = BSP_SDIO0_D2_PIN},   \
        .pin_d3  = {.pin_AFx = BSP_SDIO0_D3_PIN_AFx,  .pin_name = BSP_SDIO0_D3_PIN},   \
        .pin_cd  = {.pin_AFx = BSP_SDIO0_CD_PIN_AFx,  .pin_name = BSP_SDIO0_CD_PIN},   \
}
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* SDIO0_CONFIG */
#endif /* BSP_USING_SDIO0 */

#if defined(BSP_USING_SDIO1)
#ifndef SDIO1_CONFIG
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
#define SDIO1_CONFIG                                                                                                    \
{                                                                                                                       \
        .name = "sdio1",                                                                                                \
        .Instance = {.Host = BSP_SDIO_HOST_INSTANCE, .Slot = BSP_SDIO_SLOT1_INSTANCE},                                  \
        .irq_type = SDIO_IRQn,                                                                                          \
        .pin_wp  = {.pin_AFM = BSP_SDIO1_WP_PIN_AFM,  .pin_AFx = BSP_SDIO1_WP_PIN_AFx,  .pin_name = BSP_SDIO1_WP_PIN},  \
        .pin_clk = {.pin_AFM = BSP_SDIO1_CLK_PIN_AFM, .pin_AFx = BSP_SDIO1_CLK_PIN_AFx, .pin_name = BSP_SDIO1_CLK_PIN}, \
        .pin_cmd = {.pin_AFM = BSP_SDIO1_CMD_PIN_AFM, .pin_AFx = BSP_SDIO1_CMD_PIN_AFx, .pin_name = BSP_SDIO1_CMD_PIN}, \
        .pin_d0  = {.pin_AFM = BSP_SDIO1_D0_PIN_AFM,  .pin_AFx = BSP_SDIO1_D0_PIN_AFx,  .pin_name = BSP_SDIO1_D0_PIN},  \
        .pin_d1  = {.pin_AFM = BSP_SDIO1_D1_PIN_AFM,  .pin_AFx = BSP_SDIO1_D1_PIN_AFx,  .pin_name = BSP_SDIO1_D1_PIN},  \
        .pin_d2  = {.pin_AFM = BSP_SDIO1_D2_PIN_AFM,  .pin_AFx = BSP_SDIO1_D2_PIN_AFx,  .pin_name = BSP_SDIO1_D2_PIN},  \
        .pin_d3  = {.pin_AFM = BSP_SDIO1_D3_PIN_AFM,  .pin_AFx = BSP_SDIO1_D3_PIN_AFx,  .pin_name = BSP_SDIO1_D3_PIN},  \
        .pin_cd  = {.pin_AFM = BSP_SDIO1_CD_PIN_AFM,  .pin_AFx = BSP_SDIO1_CD_PIN_AFx,  .pin_name = BSP_SDIO1_CD_PIN},  \
}
#else
#define SDIO1_CONFIG                                                                   \
{                                                                                      \
        .name = "sdio1",                                                               \
        .Instance = {.Host = BSP_SDIO_HOST_INSTANCE, .Slot = BSP_SDIO_SLOT1_INSTANCE}, \
        .irq_type = SDIO_IRQn,                                                         \
        .pin_wp  = {.pin_AFx = BSP_SDIO1_WP_PIN_AFx,  .pin_name = BSP_SDIO1_WP_PIN},   \
        .pin_clk = {.pin_AFx = BSP_SDIO1_CLK_PIN_AFx, .pin_name = BSP_SDIO1_CLK_PIN},  \
        .pin_cmd = {.pin_AFx = BSP_SDIO1_CMD_PIN_AFx, .pin_name = BSP_SDIO1_CMD_PIN},  \
        .pin_d0  = {.pin_AFx = BSP_SDIO1_D0_PIN_AFx,  .pin_name = BSP_SDIO1_D0_PIN},   \
        .pin_d1  = {.pin_AFx = BSP_SDIO1_D1_PIN_AFx,  .pin_name = BSP_SDIO1_D1_PIN},   \
        .pin_d2  = {.pin_AFx = BSP_SDIO1_D2_PIN_AFx,  .pin_name = BSP_SDIO1_D2_PIN},   \
        .pin_d3  = {.pin_AFx = BSP_SDIO1_D3_PIN_AFx,  .pin_name = BSP_SDIO1_D3_PIN},   \
        .pin_cd  = {.pin_AFx = BSP_SDIO1_CD_PIN_AFx,  .pin_name = BSP_SDIO1_CD_PIN},   \
}
#endif /* BSP_GPIO_USE_AFMODE */
#endif /* SDIO1_CONFIG */
#endif /* BSP_USING_SDIO1 */

#ifdef __cplusplus
}
#endif

#endif /*__SDIO_CONFIG_H__ */
