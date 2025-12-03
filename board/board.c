/*
 * Copyright (c) 2006-2020, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2020-04-02     hqfang       first version
 *
 */

#include <rtthread.h>
#include <rtdevice.h>
#include "board.h"
#include "cpuport.h"
#include "drv_common.h"
#include "cpuusage.h"


/** _end symbol defined in linker script of Nuclei SDK */
extern void *_end;

/** _heap_end symbol defined in linker script of Nuclei SDK */
extern void *_heap_end;
#define HEAP_BEGIN  &_end
#define HEAP_END    &_heap_end

/*
 * - Implemented and defined in Nuclei SDK system_<Device>.c file
 * - Required macro NUCLEI_BANNER set to 0
 */
extern void _init(void);

/**
 * @brief Setup hardware board for rt-thread
 *
 */
void rt_hw_board_init(void)
{
    /* OS Tick Configuration */
    rt_hw_ticksetup();

#ifdef RT_USING_HEAP
    rt_system_heap_init((void *) HEAP_BEGIN, (void *) HEAP_END);
#endif

    //_init(); // __libc_init_array is not used in RT-Thread

#ifdef HAL_SHAREDRAM_MODULE_ENABLED
    HAL_SharedRAM_Init();
#endif

    extern int rt_hw_dma_init(void);
    rt_hw_dma_init();
    /* USART driver initialization is open by default */
#ifdef RT_USING_SERIAL
    extern int rt_hw_uart_init(void);
    rt_hw_uart_init();
#endif

    /* Set the shell console output device */
#ifdef RT_USING_CONSOLE
    rt_console_set_device(RT_CONSOLE_DEVICE_NAME);
#endif

    /* Board underlying hardware initialization */
#ifdef RT_USING_COMPONENTS_INIT
    rt_components_board_init();
#endif

#ifdef CONFIG_USER_CPUUSAGE_ENABLE
    cpu_usage_init();
#endif
}


#ifdef RT_USING_FINSH
#include <finsh.h>
static void reboot(uint8_t argc, char **argv)
{
    HAL_RCC_SystemReset();
}
FINSH_FUNCTION_EXPORT_ALIAS(reboot, __cmd_reboot, Reboot System);
#endif /* RT_USING_FINSH */
__attribute__((optimize(0))) void rt_hw_us_delay(rt_uint32_t us)
{
    uint32_t count = HAL_RCC_GetSYSCLK()/1000000;
    count = count * us;
    for (uint32_t i = 0; i < count; ++i) {
        __NOP();
    }
}
void rt_hw_cpu_reset(void)
{
    HAL_RCC_SystemReset();
}
const char *rt_hw_cpu_arch(void)
{
    return "RISCV32";
}


uint32_t HAL_GetTick(void)
{
#ifdef SYSTEM_RTTHREAD
    return rt_tick_get();
#else
    uint64_t tick = SysTimer_GetHartCompareValue(0);
    return (tick%0xFFFFFFFF);
#endif
}
/******************** end of file *******************/

