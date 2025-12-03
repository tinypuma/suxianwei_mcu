/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author        Notes
 * 2022-08-18     huyt          the first version
 * 2024-07-12     sunzhongming  the second version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "drv_common.h"

#define DBG_TAG     "T.UART.DMA.RX"
#define DBG_LVL     DBG_LOG
#include <rtdbg.h>

#define THREAD_PRIORITY 2
#define THREAD_STACK_SIZE 2048
#define THREAD_TIMESLICE 5

/************* 串口配置 Start ******************************/
#define TEST_UART_DEVICE                    UART4
#define TEST_DMA_CHANNEL                    DMA_CHANNEL1
#define TEST_HDMARX_S_Peripheral            DMA_HS_UART4_RX
#define TEST_UART_IRQn                      UART4_IRQn

#define TEST_UART_TX_PORT                   GPIOB
#define TEST_UART_RX_PORT                   GPIOB
#define TEST_UART_TX_PIN                    GPIO_PIN_20
#define TEST_UART_RX_PIN                    GPIO_PIN_21
#define TEST_UART_TX_AF                     (uint32_t)GPIO_AF1
#define TEST_UART_RX_AF                     (uint32_t)GPIO_AF1

#define TEST_UART_RX_LEN_MAX                (512)   /* 最大可定义一次接收长度为1024 */
/************* 串口配置 End ********************************/

typedef struct mq_msg
{
    uint8_t buff_handler[TEST_UART_RX_LEN_MAX];
    rt_size_t size;  //接收数据的大小
}msg_uart_rx;

/* Align stack when using static thread */
rt_align(RT_ALIGN_SIZE)
static rt_uint8_t thread_stack[THREAD_STACK_SIZE];
static struct rt_thread tid_hal_uart;

DMA_DATA_ALIGNMENT static char buff[TEST_UART_RX_LEN_MAX];

static DMA_HandleTypeDef rx_hdma ={.Instance = DMA,};
static DMA_HandleTypeDef tx_hdma ={.Instance = DMA,};
static UART_HandleTypeDef uart ={.Instance = TEST_UART_DEVICE,.hdmarx = &rx_hdma,.hdmatx = &tx_hdma};
static rt_mq_t uart_rx_mq;

static void TEST_DMA_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();
    HAL_DMA_IRQHandler(uart.hdmarx);
    /* leave interrupt */
    rt_interrupt_leave();
}

static void TEST_UART_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();
    HAL_UART_IRQHandler(&uart);
    /* leave interrupt */
    rt_interrupt_leave();
}

static void TEST_HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    HAL_GPIO_StructInit(&GPIO_InitStruct);
    /* tx pin initialize */
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = TEST_UART_TX_AF;
    GPIO_InitStruct.Pin = TEST_UART_TX_PIN;
    HAL_GPIO_Init(TEST_UART_TX_PORT, &GPIO_InitStruct);

    /* rx pin initialize */
    GPIO_InitStruct.Alternate = TEST_UART_RX_AF;
    GPIO_InitStruct.Pin = TEST_UART_RX_PIN;
    HAL_GPIO_Init(TEST_UART_RX_PORT, &GPIO_InitStruct);
}

void TEST_HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
}

void TEST_HAL_UART_IDLECpltCallback(UART_HandleTypeDef *huart)
{
    msg_uart_rx msg;

    uint32_t uart_rx_len = huart->hdmarx->Instance->CH[huart->hdmarx->Init.mChannel].DAR-huart->hdmarx->Init.mD_Address;
    HAL_UART_DMAStop(huart);

    msg.size = uart_rx_len;
    memcpy(msg.buff_handler, buff, uart_rx_len);

    rt_mq_send(uart_rx_mq, &msg, sizeof(msg_uart_rx));

    HAL_UART_Receive_DMA(huart, &buff[0], sizeof(buff));
}

void UART_Init_Test(void)
{
    HAL_UART_StructInit(&(uart.Init));
    HAL_UART_RegisterCallback(&uart, HAL_UART_MSPINIT_CB_ID, TEST_HAL_UART_MspInit);
    HAL_UART_Init(&uart);
    HAL_UART_RegisterCallback(&uart, HAL_UART_RX_COMPLETE_CB_ID, TEST_HAL_UART_RxCpltCallback);
    HAL_UART_RegisterCallback(&uart, HAL_UART_IDLE_CB_ID, TEST_HAL_UART_IDLECpltCallback);
    ECLIC_Register_IRQ(TEST_UART_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, TEST_UART_IRQHandler);
    CLEAR_BIT(uart.Instance->CR3, UART_CR3_EIE);
    __HAL_UART_CLEAR_IDLEFLAG(&(uart));
    __HAL_UART_ENABLE_IT(&(uart), UART_IT_IDLE);
}

void DMA_Init_Test(void)
{
    HAL_DMA_StructInit(&(uart.hdmarx->Init));
    uart.hdmarx->Init.mChannel = TEST_DMA_CHANNEL;
    uart.hdmarx->Init.mS_Address = ((uint32_t)&(TEST_UART_DEVICE->DR));/*!< Specifies Destination Address.        */
    uart.hdmarx->Init.mD_Address = ((uint32_t)&(buff[0]));/*!< Specifies Source Address.             */
    uart.hdmarx->Init.mBlockSize = 8;/*!<[1 ~ 1024]                             */
    uart.hdmarx->Init.mS_TransferWidth = DMA_TR_WIDTH_8bits;
    uart.hdmarx->Init.mD_TransferWidth = DMA_TR_WIDTH_8bits;
    uart.hdmarx->Init.mS_BurstTransactionLen = DMA_DATA_ITEM_1;
    uart.hdmarx->Init.mD_BurstTransactionLen = DMA_DATA_ITEM_1;
    uart.hdmarx->Init.mSBurstLength = 0;
    uart.hdmarx->Init.mDBurstLength = 0;/*!< [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH]*/
    uart.hdmarx->Init.mSBurstLength_EN = DMA_ENABLE;
    uart.hdmarx->Init.mDBurstLength_EN = DMA_ENABLE;
    uart.hdmarx->Init.mS_AddrInc = DMA_FIXED;
    uart.hdmarx->Init.mD_AddrInc = DMA_INCREMENTAL;
    uart.hdmarx->Init.mNonPostedLastWrite_EN = DMA_DISABLE;
    uart.hdmarx->Init.mChannelPriority = DMA_MIN_CHANNEL_PRIORITY;
    uart.hdmarx->Init.mTransferType_FlowControl = DMA_TT_PER_TO_MEM_DMAC;
    uart.hdmarx->Init.mS_Peripheral = TEST_HDMARX_S_Peripheral;
    uart.hdmarx->Init.mD_Peripheral = DMA_HS_MEMORY;
    uart.hdmarx->Init.mS_OutstandingRequestLimit = 4;
    uart.hdmarx->Init.mD_OutstandingRequestLimit = 4;
    uart.hdmarx->Init.mEnable = DMA_DISABLE;
    uart.hdmarx->Parent = &uart;
    HAL_DMA_Init(uart.hdmarx);

    /* Clear the Overrun flag just before enabling the DMA Rx request: can be mandatory for the second transfer */
    __HAL_UART_CLEAR_OREFLAG(&uart);

    /* Process Unlocked */
    __HAL_UNLOCK(&uart);

    /* Enable the UART Parity Error Interrupt */
    SET_BIT(uart.Instance->CR1, UART_CR1_PEIE);

    /* Enable the UART Error Interrupt: (Frame error, noise error, overrun error) */
    SET_BIT(uart.Instance->CR3, UART_CR3_EIE);

    /* Enable the DMA transfer for the receiver request by setting the DMAR bit
    in the UART CR3 register */
    SET_BIT(uart.Instance->CR3, UART_CR3_DMAR);

    __HAL_DMA_CHX_DISABLE_IT(uart.hdmarx, DMA_CH_INT_ALL);
    __HAL_DMA_CHX_ENABLE_IT(uart.hdmarx, DMA_CH_INT_DMA_TFR_DONE);
    extern void DMA_IRQHandler(void);
    ECLIC_Register_IRQ(DMA_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 1, TEST_DMA_IRQHandler);
}

/**
  * @name       dev_uart_thread_entry
  * @brief      线程处理
  * @param      none
  * @retval     none
  * @date       2024年7月11日15:29:43
  */
void hal_uart_thread_entry(void *parameter)
{
    msg_uart_rx msg;

    uart_rx_mq = rt_mq_create("uart_mq", sizeof(msg_uart_rx), 8, RT_IPC_FLAG_FIFO);

    UART_Init_Test();
    DMA_Init_Test();
    HAL_UART_Receive_DMA(&uart, &buff[0], sizeof(buff));

    while (1)
    {
        if (rt_mq_recv(uart_rx_mq, &msg, sizeof(msg_uart_rx), RT_WAITING_FOREVER) > RT_EOK)
        {
            for(int i = 0; i < msg.size; i++)
            {
                HAL_UART_SendData(TEST_UART_DEVICE, msg.buff_handler[i]);
            }
        }

        rt_thread_mdelay(10);
    }
}

/**
  * @name       hal_uart_dma_impl && INIT_APP_EXPORT && create_hal_uart_dma_tid
  * @brief      静态线程创建
  * @param      none
  * @retval     -1: rt_thread_init err
  * @date       2024年7月11日17:01:39
  */
int create_hal_uart_dma_tid(void)
{
    rt_thread_init(&tid_hal_uart, "hal_uart_task", hal_uart_thread_entry, NULL, thread_stack,
            THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    rt_thread_startup(&tid_hal_uart);

    return 0;
}

int hal_uart_dma_impl(void)
{
    create_hal_uart_dma_tid();
}
//INIT_APP_EXPORT(hal_uart_dma_impl);
/******************** end of file *******************/
