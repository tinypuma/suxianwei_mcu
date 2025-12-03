/*
 * Copyright (c) 2006-2020, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-07-22     huyt         first version
 */
#include "drv_uart.h"

#ifdef RT_USING_SERIAL

#define DBG_TAG     "drv.uart"
#define DBG_LVL     DRV_UART_DEBUG_LVL
#define DBG_COLOR
#include <rtdbg.h>

#if !defined(BSP_USING_UART0) && !defined(BSP_USING_UART1) && !defined(BSP_USING_UART2) \
    && !defined(BSP_USING_UART3) && !defined(BSP_USING_UART4) && !defined(BSP_USING_UART5)
    #error "Please define at least one BSP_USING_UARTx"
    /* this driver can be disabled at menuconfig -> RT-Thread Components -> Device Drivers */
#endif

/* gc90xx uart config class */
struct rthw_uart_config
{
    const char *name;               // 注册的device名称
    UART_TypeDef *Instance;         // 外设寄存器入口
    IRQn_Type irq_type;             // 中断号
#ifdef RT_SERIAL_USING_DMA
    struct dma_config *dma_rx;      // RX DMA配置信息
    struct dma_config *dma_tx;      // TX DMA配置信息
#endif
    struct rthw_pin_config pin_tx;  // TX GPIO配置信息
    struct rthw_pin_config pin_rx;  // RX GPIO配置信息
    uint16_t clock_source;
};

/* gc90xx uart dirver class */
struct rthw_uart
{
    struct rt_serial_device serial; // RTThread serial组件设备对象
    UART_HandleTypeDef handle;      // HAL 库外设 UART 句柄对象
    struct rthw_uart_config *config;// 配置信息指针

#ifdef RT_SERIAL_USING_DMA
    struct
    {
        DMA_HandleTypeDef handle;   // HAL 库外设 DMA 句柄对象
        rt_size_t last_index;
        rt_size_t tfr_done;
    } dma_rx;
    struct
    {
        DMA_HandleTypeDef handle;   // HAL 库外设 DMA 句柄对象
    } dma_tx;
#endif
    void *irq_handler;
    rt_uint16_t dma_flag;
};

#if(defined BSP_USING_UART0 || \
    defined BSP_USING_UART1 || \
    defined BSP_USING_UART2 || \
    defined BSP_USING_UART3 || \
    defined BSP_USING_UART4 || \
    defined BSP_USING_UART5)
enum
{
#ifdef BSP_USING_UART0
    UART0_INDEX,
#endif
#ifdef BSP_USING_UART1
    UART1_INDEX,
#endif
#ifdef BSP_USING_UART2
    UART2_INDEX,
#endif
#ifdef BSP_USING_UART3
    UART3_INDEX,
#endif
#ifdef BSP_USING_UART4
    UART4_INDEX,
#endif
#ifdef BSP_USING_UART5
    UART5_INDEX,
#endif
#ifdef BSP_USING_UART6
    UART6_INDEX,
#endif
#ifdef BSP_USING_UART7
    UART7_INDEX,
#endif
};
static struct rthw_uart_config uart_config[] =
{
#ifdef BSP_USING_UART0
    UART0_CONFIG,
#endif
#ifdef BSP_USING_UART1
    UART1_CONFIG,
#endif
#ifdef BSP_USING_UART2
    UART2_CONFIG,
#endif
#ifdef BSP_USING_UART3
    UART3_CONFIG,
#endif
#ifdef BSP_USING_UART4
    UART4_CONFIG,
#endif
#ifdef BSP_USING_UART5
    UART5_CONFIG,
#endif
#ifdef BSP_USING_UART6
    UART6_CONFIG,
#endif
#ifdef BSP_USING_UART7
    UART7_CONFIG,
#endif
};
struct rthw_uart uart_obj[sizeof(uart_config) / sizeof(struct rthw_uart_config)] = {0};
#endif

static void uart_get_dma_config(void)
{
#ifdef BSP_USING_UART0
    uart_obj[UART0_INDEX].dma_flag = 0;
#ifdef BSP_UART0_RX_USING_DMA
    uart_obj[UART0_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_RX;
    static struct dma_config uart0_dma_rx = UART0_DMA_RX_CONFIG;
    uart_config[UART0_INDEX].dma_rx = &uart0_dma_rx;
#endif
#ifdef BSP_UART0_TX_USING_DMA
    uart_obj[UART0_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_TX;
    static struct dma_config uart0_dma_tx = UART0_DMA_TX_CONFIG;
    uart_config[UART0_INDEX].dma_tx = &uart0_dma_tx;
#endif
#endif

#ifdef BSP_USING_UART1
    uart_obj[UART1_INDEX].dma_flag = 0;
#ifdef BSP_UART1_RX_USING_DMA
    uart_obj[UART1_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_RX;
    static struct dma_config uart1_dma_rx = UART1_DMA_RX_CONFIG;
    uart_config[UART1_INDEX].dma_rx = &uart1_dma_rx;
#endif
#ifdef BSP_UART1_TX_USING_DMA
    uart_obj[UART1_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_TX;
    static struct dma_config uart1_dma_tx = UART1_DMA_TX_CONFIG;
    uart_config[UART1_INDEX].dma_tx = &uart1_dma_tx;
#endif
#endif

#ifdef BSP_USING_UART2
    uart_obj[UART2_INDEX].dma_flag = 0;
#ifdef BSP_UART2_RX_USING_DMA
    uart_obj[UART2_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_RX;
    static struct dma_config uart2_dma_rx = UART2_DMA_RX_CONFIG;
    uart_config[UART2_INDEX].dma_rx = &uart2_dma_rx;
#endif
#ifdef BSP_UART2_TX_USING_DMA
    uart_obj[UART2_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_TX;
    static struct dma_config uart2_dma_tx = UART2_DMA_TX_CONFIG;
    uart_config[UART2_INDEX].dma_tx = &uart2_dma_tx;
#endif
#endif

#ifdef BSP_USING_UART3
    uart_obj[UART3_INDEX].dma_flag = 0;
#ifdef BSP_UART3_RX_USING_DMA
    uart_obj[UART3_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_RX;
    static struct dma_config uart3_dma_rx = UART3_DMA_RX_CONFIG;
    uart_config[UART3_INDEX].dma_rx = &uart3_dma_rx;
#endif
#ifdef BSP_UART3_TX_USING_DMA
    uart_obj[UART3_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_TX;
    static struct dma_config uart3_dma_tx = UART3_DMA_TX_CONFIG;
    uart_config[UART3_INDEX].dma_tx = &uart3_dma_tx;
#endif
#endif

#ifdef BSP_USING_UART4
    uart_obj[UART4_INDEX].dma_flag = 0;
#ifdef BSP_UART4_RX_USING_DMA
    uart_obj[UART4_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_RX;
    static struct dma_config uart4_dma_rx = UART4_DMA_RX_CONFIG;
    uart_config[UART4_INDEX].dma_rx = &uart4_dma_rx;
#endif
#ifdef BSP_UART4_TX_USING_DMA
    uart_obj[UART4_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_TX;
    static struct dma_config uart4_dma_tx = UART4_DMA_TX_CONFIG;
    uart_config[UART4_INDEX].dma_tx = &uart4_dma_tx;
#endif
#endif

#ifdef BSP_USING_UART5
    uart_obj[UART5_INDEX].dma_flag = 0;
#ifdef BSP_UART5_RX_USING_DMA
    uart_obj[UART5_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_RX;
    static struct dma_config uart5_dma_rx = UART5_DMA_RX_CONFIG;
    uart_config[UART5_INDEX].dma_rx = &uart5_dma_rx;
#endif
#ifdef BSP_UART5_TX_USING_DMA
    uart_obj[UART5_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_TX;
    static struct dma_config uart5_dma_tx = UART5_DMA_TX_CONFIG;
    uart_config[UART5_INDEX].dma_tx = &uart5_dma_tx;
#endif
#endif

#ifdef BSP_USING_UART6
    uart_obj[UART6_INDEX].dma_flag = 0;
#ifdef BSP_UART6_RX_USING_DMA
    uart_obj[UART6_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_RX;
    static struct dma_config uart6_dma_rx = UART6_DMA_RX_CONFIG;
    uart_config[UART6_INDEX].dma_rx = &uart6_dma_rx;
#endif
#ifdef BSP_UART6_TX_USING_DMA
    uart_obj[UART6_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_TX;
    static struct dma_config uart6_dma_tx = UART6_DMA_TX_CONFIG;
    uart_config[UART6_INDEX].dma_tx = &uart6_dma_tx;
#endif
#endif

#ifdef BSP_USING_UART7
    uart_obj[UART7_INDEX].dma_flag = 0;
#ifdef BSP_UART7_RX_USING_DMA
    uart_obj[UART7_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_RX;
    static struct dma_config uart7_dma_rx = UART7_DMA_RX_CONFIG;
    uart_config[UART7_INDEX].dma_rx = &uart7_dma_rx;
#endif
#ifdef BSP_UART7_TX_USING_DMA
    uart_obj[UART7_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_TX;
    static struct dma_config uart7_dma_tx = UART7_DMA_TX_CONFIG;
    uart_config[UART7_INDEX].dma_tx = &uart7_dma_tx;
#endif
#endif
}

static void uart_isr(struct rt_serial_device *serial);
static void dma_isr(struct rt_serial_device *serial);

#ifdef BSP_USING_UART0
static void DRV_UART0_IRQHandler(void)
{
    rt_interrupt_enter();

    uart_isr(&uart_obj[UART0_INDEX].serial);

    rt_interrupt_leave();
}
#endif /* BSP_USING_UART0 */

#ifdef BSP_USING_UART1
static void DRV_UART1_IRQHandler(void)
{
    rt_interrupt_enter();

    uart_isr(&uart_obj[UART1_INDEX].serial);

    rt_interrupt_leave();
}
#endif /* BSP_USING_UART1 */

#ifdef BSP_USING_UART2
static void DRV_UART2_IRQHandler(void)
{
    rt_interrupt_enter();
    uart_isr(&uart_obj[UART2_INDEX].serial);
    rt_interrupt_leave();
}
#endif /* BSP_USING_UART2 */

#ifdef BSP_USING_UART3
static void DRV_UART3_IRQHandler(void)
{
    rt_interrupt_enter();

    uart_isr(&uart_obj[UART3_INDEX].serial);

    rt_interrupt_leave();
}
#endif /* BSP_USING_UART3 */

#ifdef BSP_USING_UART4
static void DRV_UART4_IRQHandler(void)
{
    rt_interrupt_enter();

    uart_isr(&uart_obj[UART4_INDEX].serial);

    rt_interrupt_leave();
}
#endif /* BSP_USING_UART4 */

#ifdef BSP_USING_UART5
static void DRV_UART5_IRQHandler(void)
{
    rt_interrupt_enter();

    uart_isr(&uart_obj[UART5_INDEX].serial);

    rt_interrupt_leave();
}
#endif /* BSP_USING_UART5 */

#ifdef BSP_USING_UART6
static void DRV_UART6_IRQHandler(void)
{
    rt_interrupt_enter();

    uart_isr(&uart_obj[UART6_INDEX].serial);

    rt_interrupt_leave();
}
#endif /* BSP_USING_UART6 */

#ifdef BSP_USING_UART7
static void DRV_UART7_IRQHandler(void)
{
    rt_interrupt_enter();

    uart_isr(&uart_obj[UART7_INDEX].serial);

    rt_interrupt_leave();
}
#endif /* BSP_USING_UART7 */

/* gc90xx uart irq handler array */
static void *uart_irq_handler[] =
{
#ifdef BSP_USING_UART0
    DRV_UART0_IRQHandler,
#endif
#ifdef BSP_USING_UART1
    DRV_UART1_IRQHandler,
#endif
#ifdef BSP_USING_UART2
    DRV_UART2_IRQHandler,
#endif
#ifdef BSP_USING_UART3
    DRV_UART3_IRQHandler,
#endif
#ifdef BSP_USING_UART4
    DRV_UART4_IRQHandler,
#endif
#ifdef BSP_USING_UART5
    DRV_UART5_IRQHandler,
#endif
#ifdef BSP_USING_UART6
    DRV_UART6_IRQHandler,
#endif
#ifdef BSP_USING_UART7
    DRV_UART7_IRQHandler,
#endif
};

static void DRV_HAL_UART_MspInitCallback(UART_HandleTypeDef *huart)
{
    rt_err_t ret = RT_EOK;
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_TypeDef *port = NULL;
    uint32_t pin = 0;
    struct rthw_uart *uart = RT_NULL;

    RT_ASSERT(huart != NULL);
    uart = rt_container_of(huart, struct rthw_uart, handle);

    HAL_GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

    // UART TX pin
    ret = get_pin_by_name(uart->config->pin_tx.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    GPIO_InitStruct.AltfMode = (uint32_t)(uart->config->pin_tx.pin_AFM);
#endif
    GPIO_InitStruct.Alternate = (uint32_t)(uart->config->pin_tx.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

    // UART RX pin
    ret = get_pin_by_name(uart->config->pin_rx.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    GPIO_InitStruct.AltfMode = (uint32_t)(uart->config->pin_rx.pin_AFM);
#endif
    GPIO_InitStruct.Alternate = (uint32_t)(uart->config->pin_rx.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

#ifdef BSP_USING_UART7
    if(huart->Init.ClockSource == 1)
    {
        HAL_RCC_Uart7ClkEnable();
    }
#endif
}
/**
  * @brief  UART error callbacks
  * @param  huart: UART handle
  * @note   This example shows a simple way to report transfer error, and you can
  *         add your own implementation.
  * @retval None
  */
static void DRV_HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    struct rthw_uart *uart = RT_NULL;
    RT_ASSERT(huart != NULL);
    uart = rt_container_of(huart, struct rthw_uart, handle);

    LOG_D("%s: %s %d\n", __FUNCTION__, uart->config->name, huart->ErrorCode);
    UNUSED(uart);
    UNUSED(huart);
}

/**
  * @brief  Rx Transfer completed callback
  * @param  huart: UART handle
  * @note   This example shows a simple way to report end of DMA Rx transfer, and
  *         you can add your own implementation.
  * @retval None
  */
static void DRV_HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    struct rthw_uart *uart = RT_NULL;
    RT_ASSERT(huart != NULL);
    uart = rt_container_of(huart, struct rthw_uart, handle);

#ifdef RT_SERIAL_USING_DMA
    if(uart->dma_flag)
    {
        struct rt_serial_rx_fifo *rx_fifo;
#ifdef RT_SERIAL_USING_DMA
        uart->dma_rx.tfr_done = RT_TRUE;
#endif
//        dma_isr(&uart->serial);
        rx_fifo = (struct rt_serial_rx_fifo *)uart->serial.serial_rx;
        /* Start DMA transfer */
        if (HAL_UART_Receive_DMA(&(uart->handle), rx_fifo->buffer, uart->serial.config.bufsz) != HAL_OK)
        {
            /* Transfer error in reception process */
            RT_ASSERT(0);
        }
    }
#endif
}

/**
  * @brief  Rx Half transfer completed callback
  * @param  huart: UART handle
  * @note   This example shows a simple way to report end of DMA Rx Half transfer,
  *         and you can add your own implementation.
  * @retval None
  */
static void DRV_HAL_UART_RxHalfCpltCallback(UART_HandleTypeDef *huart)
{
    struct rthw_uart *uart = RT_NULL;
    RT_ASSERT(huart != NULL);
    uart = rt_container_of(huart, struct rthw_uart, handle);

    UNUSED(huart);
    UNUSED(huart);
}

static void DRV_HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
    struct rthw_uart *uart = RT_NULL;
    RT_ASSERT(huart != NULL);
    uart = rt_container_of(huart, struct rthw_uart, handle);

    rt_hw_serial_isr(&uart->serial, (uart->dma_flag & RT_DEVICE_FLAG_DMA_TX) ? \
                                    RT_SERIAL_EVENT_TX_DMADONE : \
                                    RT_SERIAL_EVENT_TX_DONE);
}

static void DRV_HAL_UART_IDLECallback(UART_HandleTypeDef *huart)
{
    struct rthw_uart *uart = RT_NULL;
    RT_ASSERT(huart != NULL);
    uart = rt_container_of(huart, struct rthw_uart, handle);

    UNUSED(huart);
    UNUSED(huart);
}
static void uart_isr(struct rt_serial_device *serial)
{
    DMA_HandleTypeDef *hdma;
    struct rthw_uart *uart;
#ifdef RT_SERIAL_USING_DMA
    rt_size_t recv_total_index, recv_len;
    rt_base_t level;
#endif

    RT_ASSERT(serial != RT_NULL);
    uart = rt_container_of(serial, struct rthw_uart, serial);

    /* UART in mode Receiver -------------------------------------------------*/
    if ((__HAL_UART_GET_FLAG(&(uart->handle), UART_FLAG_RXNE) != RESET) &&
        (__HAL_UART_GET_IT_SOURCE(&(uart->handle), UART_IT_RXNE) != RESET))
    {
        rt_hw_serial_isr(serial, RT_SERIAL_EVENT_RX_IND);
    }
#ifdef RT_SERIAL_USING_DMA
    else if ((__HAL_UART_GET_FLAG(&(uart->handle), UART_FLAG_IDLE) != RESET) &&
            (__HAL_UART_GET_IT_SOURCE(&(uart->handle), UART_IT_IDLE) != RESET))
    {
        hdma = uart->handle.hdmarx;
        RT_ASSERT(hdma != RT_NULL);
        if(uart->dma_flag & RT_DEVICE_FLAG_DMA_RX)
        {
            recv_total_index = hdma->Instance->CH[hdma->Init.mChannel].DAR - hdma->Init.mD_Address;
            level = rt_hw_interrupt_disable();
            if(uart->dma_rx.tfr_done == RT_TRUE || __HAL_DMA_CHX_GET_IT_FLAG(hdma, DMA_CH_INT_BLOCK_TFR_DONE) != RESET)
            {
                recv_len = (uart->serial.config.bufsz - uart->dma_rx.last_index) + recv_total_index;
                uart->dma_rx.last_index = recv_total_index;
                uart->dma_rx.tfr_done = RT_FALSE;
            }
            else {
                recv_len = recv_total_index - uart->dma_rx.last_index;
                uart->dma_rx.last_index = recv_total_index;
            }
            rt_hw_interrupt_enable(level);
            ccm_InvalidateDCache_by_Addr((uint32_t *)(uint32_t)hdma->Init.mD_Address, (int32_t)hdma->Init.mBlockSize);

            if (recv_len)
            {
                rt_hw_serial_isr(serial, RT_SERIAL_EVENT_RX_DMADONE | (recv_len << 8));
            }
        }
        __HAL_UART_CLEAR_IDLEFLAG(&uart->handle);
    }
#endif
    else if (__HAL_UART_GET_FLAG(&(uart->handle), UART_FLAG_TC) != RESET)
    {
        if ((serial->parent.open_flag & RT_DEVICE_FLAG_DMA_TX) != 0)
        {
            HAL_UART_IRQHandler(&(uart->handle));
        }
        else
        {
            __HAL_UART_CLEAR_FLAG(&(uart->handle), UART_FLAG_TC);
        }
    }
    else
    {
        if (__HAL_UART_GET_FLAG(&(uart->handle), UART_FLAG_ORE) != RESET)
        {
            __HAL_UART_CLEAR_OREFLAG(&uart->handle);
        }
        if (__HAL_UART_GET_FLAG(&(uart->handle), UART_FLAG_NE) != RESET)
        {
            __HAL_UART_CLEAR_NEFLAG(&uart->handle);
        }
        if (__HAL_UART_GET_FLAG(&(uart->handle), UART_FLAG_FE) != RESET)
        {
            __HAL_UART_CLEAR_FEFLAG(&uart->handle);
        }
        if (__HAL_UART_GET_FLAG(&(uart->handle), UART_FLAG_PE) != RESET)
        {
            __HAL_UART_CLEAR_PEFLAG(&uart->handle);
        }
        if (__HAL_UART_GET_FLAG(&(uart->handle), UART_FLAG_LBD) != RESET)
        {
            __HAL_UART_CLEAR_FLAG(&(uart->handle), UART_FLAG_LBD);
        }
        if (__HAL_UART_GET_FLAG(&(uart->handle), UART_FLAG_CTS) != RESET)
        {
            __HAL_UART_CLEAR_FLAG(&(uart->handle), UART_FLAG_CTS);
        }
        if (__HAL_UART_GET_FLAG(&(uart->handle), UART_FLAG_TXE) != RESET)
        {
            __HAL_UART_CLEAR_FLAG(&(uart->handle), UART_FLAG_TXE);
        }
        if (__HAL_UART_GET_FLAG(&(uart->handle), UART_FLAG_TC) != RESET)
        {
            __HAL_UART_CLEAR_FLAG(&(uart->handle), UART_FLAG_TC);
        }
        if (__HAL_UART_GET_FLAG(&(uart->handle), UART_FLAG_RXNE) != RESET)
        {
            __HAL_UART_CLEAR_FLAG(&(uart->handle), UART_FLAG_RXNE);
        }
    }
}

#ifdef RT_SERIAL_USING_DMA
static void dma_isr(struct rt_serial_device *serial)
{
    struct rthw_uart *uart;
    DMA_HandleTypeDef *hdma;
    rt_size_t recv_total_index, recv_len;
    rt_base_t level;

    RT_ASSERT(serial != RT_NULL);
    uart = rt_container_of(serial, struct rthw_uart, serial);

    if(uart->handle.hdmarx == NULL)
    {
        return;
    }
    hdma = uart->handle.hdmarx;

    if (__HAL_DMA_CHX_GET_IT_SOURCE(hdma, DMA_CHx_INTSTATUS_EN_BLOCK_TFR_DONE_IntStat) != RESET)
    {
        recv_total_index = hdma->Instance->CH[hdma->Init.mChannel].DAR - hdma->Init.mD_Address;
        level = rt_hw_interrupt_disable();
        if (recv_total_index == 0)
        {
            recv_len = serial->config.bufsz - uart->dma_rx.last_index;
        }
        else
        {
            recv_len = recv_total_index - uart->dma_rx.last_index;
        }
        uart->dma_rx.last_index = recv_total_index;
        rt_hw_interrupt_enable(level);
        ccm_InvalidateDCache_by_Addr((uint32_t *)(uint32_t)hdma->Init.mD_Address, (int32_t)hdma->Init.mBlockSize);

        if (recv_len)
        {
            rt_hw_serial_isr(serial, RT_SERIAL_EVENT_RX_DMADONE | (recv_len << 8));
        }
    }
}
#endif

#ifdef RT_SERIAL_USING_DMA
static void hw_uart_dma_config(struct rt_serial_device *serial, rt_ubase_t flag)
{
    struct rt_serial_rx_fifo *rx_fifo;
    DMA_HandleTypeDef *DMA_Handle;
    struct dma_config *dma_config;
    struct rthw_uart *uart;
    LOG_D("%s dma config start", uart->config->name);

    RT_ASSERT(serial != RT_NULL);
    uart = rt_container_of(serial, struct rthw_uart, serial);

    if (RT_DEVICE_FLAG_DMA_RX == flag)
    {
        DMA_Handle = &uart->dma_rx.handle;
        dma_config = uart->config->dma_rx;
        __HAL_LINKDMA(&(uart->handle), hdmarx, uart->dma_rx.handle);
    }
    else if (RT_DEVICE_FLAG_DMA_TX == flag)
    {
        DMA_Handle = &uart->dma_tx.handle;
        dma_config = uart->config->dma_tx;
        __HAL_LINKDMA(&(uart->handle), hdmatx, uart->dma_tx.handle);
    }
    else {
        return;
    }

    DMA_Handle->Instance = dma_config->Instance;
    HAL_DMA_StructInit(&(DMA_Handle->Init));
    DMA_Handle->Init.mChannel                   = (uint64_t)(dma_config->channel);
    DMA_Handle->Init.mS_Address                 = 0UL;/*!< Specifies Source Address.             */
    DMA_Handle->Init.mD_Address                 = ((uint32_t)&(uart->handle.Instance->DR));/*!< Specifies Destination Address.        */
    DMA_Handle->Init.mBlockSize                 = 0UL;/*!<[1 ~ 1024]                             */
    DMA_Handle->Init.mS_TransferWidth           = DMA_TR_WIDTH_8bits;
    DMA_Handle->Init.mD_TransferWidth           = DMA_TR_WIDTH_8bits;
    DMA_Handle->Init.mS_BurstTransactionLen     = DMA_DATA_ITEM_1;
    DMA_Handle->Init.mD_BurstTransactionLen     = DMA_DATA_ITEM_1;
    DMA_Handle->Init.mSBurstLength              = 0UL;
    DMA_Handle->Init.mDBurstLength              = 0UL;/*!< [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH]*/
    DMA_Handle->Init.mSBurstLength_EN           = DMA_ENABLE;
    DMA_Handle->Init.mDBurstLength_EN           = DMA_ENABLE;
    DMA_Handle->Init.mNonPostedLastWrite_EN     = DMA_DISABLE;
    DMA_Handle->Init.mChannelPriority           = DMA_MIN_CHANNEL_PRIORITY;
    DMA_Handle->Init.mS_Peripheral              = (uint64_t)(dma_config->S_Peripheral);
    DMA_Handle->Init.mD_Peripheral              = (uint64_t)(dma_config->D_Peripheral);
    DMA_Handle->Init.mS_OutstandingRequestLimit = 4;
    DMA_Handle->Init.mD_OutstandingRequestLimit = 4;
    DMA_Handle->Init.mEnable                    = DMA_DISABLE;

    if (RT_DEVICE_FLAG_DMA_RX == flag)
    {
        DMA_Handle->Init.mS_AddrInc         = DMA_FIXED;
        DMA_Handle->Init.mD_AddrInc         = DMA_INCREMENTAL;
        DMA_Handle->Init.mTransferType_FlowControl = DMA_TT_PER_TO_MEM_DMAC;
    }
    else if (RT_DEVICE_FLAG_DMA_TX == flag)
    {
        DMA_Handle->Init.mS_AddrInc         = DMA_INCREMENTAL;
        DMA_Handle->Init.mD_AddrInc         = DMA_FIXED;
        DMA_Handle->Init.mTransferType_FlowControl = DMA_TT_MEM_TO_PER_DMAC;
    }

    __HAL_DMA_CHX_DISABLE_IT(DMA_Handle, DMA_CH_INT_ALL);
    __HAL_DMA_CHX_ENABLE_IT(DMA_Handle, DMA_CH_INT_DMA_TFR_DONE);
    if (HAL_DMA_Init(DMA_Handle) != HAL_OK)
    {
        LOG_E("dma init fail");
        RT_ASSERT(0);
    }
    rt_dma_node_register(DMA_Handle);
    /* enable interrupt */
    if (flag == RT_DEVICE_FLAG_DMA_RX)
    {
        rx_fifo = (struct rt_serial_rx_fifo *)serial->serial_rx;
//        if(uart->dma_rx.pbuff == RT_NULL)
//        {
//            uart->dma_rx.pbuff = rt_malloc_align(RT_SERIAL_RB_BUFSZ, CACHE_LINE_SIZE);
//        }
        /* Start DMA transfer */
        if (HAL_UART_Receive_DMA(&(uart->handle), rx_fifo->buffer, serial->config.bufsz) != HAL_OK)
        {
            LOG_E("uart start receive fail");
            /* Transfer error in reception process */
            RT_ASSERT(0);
        }
        CLEAR_BIT(uart->handle.Instance->CR3, UART_CR3_EIE);
        __HAL_UART_CLEAR_IDLEFLAG(&(uart->handle));
        __HAL_UART_ENABLE_IT(&(uart->handle), UART_IT_IDLE);
    }
    LOG_D("%s dma %s instance: %x", uart->config->name, flag == RT_DEVICE_FLAG_DMA_RX ? "RX" : "TX", DMA_Handle->Instance);
}
#endif  /* RT_SERIAL_USING_DMA */

static rt_err_t drv_uart_configure(struct rt_serial_device *serial, struct serial_configure *cfg)
{
    struct rthw_uart *uart;

    RT_ASSERT(serial != RT_NULL);
    RT_ASSERT(cfg != RT_NULL);

    uart = rt_container_of(serial, struct rthw_uart, serial);
    HAL_UART_StructInit(&uart->handle.Init);
    uart->handle.Instance       = uart->config->Instance;
    uart->handle.Init.BaudRate  = cfg->baud_rate;
    uart->handle.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    uart->handle.Init.Mode      = UART_MODE_TX_RX;
    switch (cfg->data_bits)
    {
    case DATA_BITS_8:
        uart->handle.Init.WordLength = UART_WORDLENGTH_8B;
        break;
    case DATA_BITS_9:
        uart->handle.Init.WordLength = UART_WORDLENGTH_9B;
        break;
    default:
        uart->handle.Init.WordLength = UART_WORDLENGTH_8B;
        break;
    }
    switch (cfg->stop_bits)
    {
    case STOP_BITS_1:
        uart->handle.Init.StopBits = UART_STOPBITS_1;
        break;
    case STOP_BITS_2:
        uart->handle.Init.StopBits = UART_STOPBITS_0_5;
        break;
    case STOP_BITS_3:
        uart->handle.Init.StopBits = UART_STOPBITS_1_5;
        break;
    case STOP_BITS_4:
        uart->handle.Init.StopBits = UART_STOPBITS_2;
        break;
    default:
        uart->handle.Init.StopBits = UART_STOPBITS_1;
        break;
    }
    switch (cfg->parity)
    {
    case PARITY_NONE:
        uart->handle.Init.Parity = UART_PARITY_NONE;
        break;
    case PARITY_ODD:
        uart->handle.Init.Parity = UART_PARITY_ODD;
        break;
    case PARITY_EVEN:
        uart->handle.Init.Parity = UART_PARITY_EVEN;
        break;
    default:
        uart->handle.Init.Parity = UART_PARITY_NONE;
        break;
    }
    uart->handle.Init.ClockSource = uart->config->clock_source;

    HAL_UART_RegisterCallback(&uart->handle, HAL_UART_MSPINIT_CB_ID, DRV_HAL_UART_MspInitCallback);
    if (HAL_UART_Init(&uart->handle) != HAL_OK)
    {
        LOG_E("uart init fail");
        return -RT_ERROR;
    }
    HAL_UART_RegisterCallback(&uart->handle, HAL_UART_TX_COMPLETE_CB_ID, DRV_HAL_UART_TxCpltCallback);
    HAL_UART_RegisterCallback(&uart->handle, HAL_UART_RX_COMPLETE_CB_ID, DRV_HAL_UART_RxCpltCallback);
    HAL_UART_RegisterCallback(&uart->handle, HAL_UART_RX_HALFCOMPLETE_CB_ID, DRV_HAL_UART_RxHalfCpltCallback);
    HAL_UART_RegisterCallback(&uart->handle, HAL_UART_ERROR_CB_ID, DRV_HAL_UART_ErrorCallback);
    HAL_UART_RegisterCallback(&uart->handle, HAL_UART_IDLE_CB_ID, DRV_HAL_UART_IDLECallback);
    ECLIC_Register_IRQ(uart->config->irq_type, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, uart->irq_handler);
    return RT_EOK;
}

static rt_err_t drv_uart_control(struct rt_serial_device *serial, int cmd, void *arg)
{
    struct rthw_uart *uart;
#ifdef RT_SERIAL_USING_DMA
    rt_ubase_t ctrl_arg = (rt_ubase_t)arg;
#endif
    RT_ASSERT(serial != RT_NULL);
    uart = rt_container_of(serial, struct rthw_uart, serial);

    switch (cmd)
    {
        /* disable interrupt */
    case RT_DEVICE_CTRL_CLR_INT:
        ECLIC_DisableIRQ(uart_config->irq_type);
        __HAL_UART_DISABLE_IT(&(uart->handle), UART_IT_RXNE);
        break;
        /* enable interrupt */
    case RT_DEVICE_CTRL_SET_INT:
        ECLIC_EnableIRQ(uart_config->irq_type);
        __HAL_UART_CLEAR_FLAG(&(uart->handle), UART_FLAG_RXNE);
        /* enable UART receive interrupt */
        __HAL_UART_ENABLE_IT(&(uart->handle), UART_IT_RXNE);
        break;
#ifdef RT_SERIAL_USING_DMA
    case RT_DEVICE_CTRL_CONFIG:
        hw_uart_dma_config(serial, ctrl_arg);
        break;
#endif
    default:break;
    }
    return RT_EOK;
}

static int drv_uart_putc(struct rt_serial_device *serial, char ch)
{
    struct rthw_uart *uart = RT_NULL;
    RT_ASSERT(serial != RT_NULL);
    uart = rt_container_of(serial, struct rthw_uart, serial);

    HAL_UART_SendData(uart->handle.Instance, ch);
    return 1;
}

static int drv_uart_getc(struct rt_serial_device *serial)
{
    int ch = -1;
    struct rthw_uart *uart;
    RT_ASSERT(serial != RT_NULL);
    uart = rt_container_of(serial, struct rthw_uart, serial);

    if (__HAL_UART_GET_FLAG(&(uart->handle), UART_FLAG_RXNE) != RESET)
    {
        ch = uart->handle.Instance->DR & 0xff;
    }
    return ch;
}

static rt_ssize_t drv_uart_dma_transmit(struct rt_serial_device *serial, rt_uint8_t *buf, rt_size_t size, int direction)
{
    struct rthw_uart *uart;
    RT_ASSERT(serial != RT_NULL);
    uart = rt_container_of(serial, struct rthw_uart, serial);

    if (size == 0)
    {
        return 0;
    }

    if (RT_SERIAL_DMA_TX == direction)
    {
        if (HAL_UART_Transmit_DMA(&uart->handle, buf, size) != HAL_OK)
        {
            LOG_E("device %s dma tx failed", uart->config->name);
            return 0;
        }
        return size;
    } else {
        if (HAL_UART_Receive_DMA(&uart->handle, buf, size) == HAL_OK)
        {
            return size;
        }
        else
        {
            return 0;
        }
    }
    return 0;
}

static const struct rt_uart_ops ops =
{
    .configure    = drv_uart_configure,
    .control      = drv_uart_control,
    .putc         = drv_uart_putc,
    .getc         = drv_uart_getc,
    .dma_transmit = drv_uart_dma_transmit
};

int rt_hw_uart_init(void)
{
    rt_err_t result = 0;
    rt_size_t obj_num;
    struct rthw_uart *uart = NULL;
    struct serial_configure serial_config = RT_SERIAL_CONFIG_DEFAULT;

    obj_num = sizeof(uart_obj) / sizeof(struct rthw_uart);
    rt_memset(uart_obj, 0, sizeof(uart_obj));

    uart_get_dma_config();

    for (int index = 0; index < obj_num; index++)
    {
        uart = &uart_obj[index];
        /* init UART object */
        uart->config = &uart_config[index];
        uart->irq_handler = uart_irq_handler[index];
        uart->handle.Instance = uart->config->Instance;
        uart->serial.ops = &ops;
        rt_memcpy(&uart->serial.config, &serial_config, sizeof(struct serial_configure));

        /* register UART device */
        result = rt_hw_serial_register(&uart->serial,
                                       uart->config->name,
                                       RT_DEVICE_FLAG_RDWR
                                       | RT_DEVICE_FLAG_INT_RX
                                       | RT_DEVICE_FLAG_INT_TX
                                       | uart->dma_flag,
                                       uart);
        RT_ASSERT(result == RT_EOK);
    }

    return result;
}

#endif /* RT_USING_SERIAL */

/******************** end of file *******************/
