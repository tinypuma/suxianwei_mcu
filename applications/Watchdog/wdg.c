/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-26     mazy         the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <gc90xx_hal_def.h>

#define DBG_TAG     "wdg"
#define DBG_LVL     DBG_INFO
#include <rtdbg.h>

static IWDG_HandleTypeDef hwdg0 = {.Instance = IWDG_CPU0};

static void User_WDG_CPU0_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    if(HAL_WDT_GetIntrStatus(&hwdg0))
    {
        LOG_D("cpu0 wdg interrupt trigger.");

        HAL_WDT_ClearIntrStatus(&hwdg0);
        /* The wdg reset was incomplete */
        HAL_RCC_SystemReset();// If cpu0 watch dog not feeding, executive software reset
    }

    /* leave interrupt */
    rt_interrupt_leave();
}

static void User_WDG_CPU1_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    LOG_D("cpu1 wdg interrupt trigger.");

    HAL_RCC_SystemReset();// If cpu1 watch dog not feeding, executive software reset

    /* leave interrupt */
    rt_interrupt_leave();
}

static void idle_hook(void)
{
    HAL_IWDG_Refresh(&hwdg0);
}

int WDG_CPU0_Init(void)
{
    ECLIC_Register_IRQ(WDG_CPU0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 0, User_WDG_CPU0_IRQHandler);
    ECLIC_Register_IRQ(WDG_CPU1_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 0, User_WDG_CPU1_IRQHandler);

    HAL_WDT_StructInit(&hwdg0);
    hwdg0.Init.Counter = IWDT_TIMEOUT_32M_CLOCKS;
    hwdg0.Init.ResponseMode  = IWDT_INTERRUPT_MODE;
    if (HAL_IWDG_Init(&hwdg0) != HAL_OK)
    {
        LOG_E("wdg init failed.");
        return -1;
    }

    HAL_IWDG_Refresh(&hwdg0);
    rt_thread_idle_sethook(idle_hook);
    return 0;
}

void Feed_WDG(void)
{
    HAL_IWDG_Refresh(&hwdg0);
}
