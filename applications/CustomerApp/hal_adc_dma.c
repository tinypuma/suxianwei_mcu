/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-08-01     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <drv_dma.h>
#include "gc90xx.h"

#define TEST_ADC            ADC1            /* ADC0 OR ADC1     */
#define TEST_ADC_CHANNEL    ADC_CHANNEL_5   /* ADC 通道                   */
#define TEST_ADC_DMA_SIZE   (64)            /* 64字节对齐               */
#define TEST_ADCx_IRQn      ADC1_IRQn       /* ADC中断选择              */
#define TEST_DMA_HS_ADCx    DMA_HS_ADC1     /* DMA&ADC通道选择      */
#define TEST_DMA_CHANNELx   DMA_CHANNEL2    /* DMA 通道选择             */
#define EVENT_FLAG_ADC_DMA  (1 << 4)

static struct rt_event event_adc;
static ADC_HandleTypeDef handle_adc;
static DMA_HandleTypeDef adc_hdma;

rt_align(64) static uint16_t buff_a[TEST_ADC_DMA_SIZE];

/**
 * @brief This function handles ADCx interrupts.
 */
static void TEST_ADCX_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_ADC_IRQHandler(&handle_adc);

    /* leave interrupt */
    rt_interrupt_leave();
}

static void TSET_HAL_ADC_ErrorCallback(ADC_HandleTypeDef *hadc)
{
    rt_kprintf("Error = %d\n",hadc->ErrorCode);
}

static void TEST_HAL_ADC_DmaConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    HAL_ADC_Stop_DMA(hadc);

    if(RT_EOK != rt_event_send(&event_adc, EVENT_FLAG_ADC_DMA))
    {
        rt_kprintf("rt_event_send event_adc err! \r\n");
    }
}
void hal_adc_dma_thread_entry(void *para)
{
    rt_err_t result;

    result = rt_event_init(&event_adc, "event_adc", RT_IPC_FLAG_PRIO);
    if (result != RT_EOK)
    {
        rt_kprintf("init event failed.\n");
    }

    HAL_RCC_SetADC1PreDiv(APBtoADC_PRE_DIV2);
    rt_memset(&handle_adc, 0, sizeof(ADC_HandleTypeDef));

    handle_adc.Instance = TEST_ADC;
    HAL_ADC_StructInit(&handle_adc);

    handle_adc.Init.Channel  = TEST_ADC_CHANNEL;
    handle_adc.Init.ClockDiv = 0x0F;
    handle_adc.Init.FullSize = 15;
    handle_adc.Init.Mode = ADC_CONVERT_CONTINUE_MODE;
    HAL_ADC_Init(&handle_adc);

    HAL_ADC_RegisterCallback(&handle_adc, HAL_ADC_CONVERSION_COMPLETE_CB_ID, TEST_HAL_ADC_DmaConvCpltCallback);
    HAL_ADC_RegisterCallback(&handle_adc, HAL_ADC_ERROR_CB_ID, TSET_HAL_ADC_ErrorCallback);
    ECLIC_Register_IRQ(TEST_ADCx_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, TEST_ADCX_IRQHandler);

    rt_memset(&adc_hdma, 0, sizeof(DMA_HandleTypeDef));
    adc_hdma.Instance = DMA;
    HAL_DMA_StructInit(&(adc_hdma.Init));
    __HAL_LINKDMA(&handle_adc, hdma, adc_hdma);
    adc_hdma.Init.mChannel = TEST_DMA_CHANNELx;
    adc_hdma.Init.mS_Address = 0;/*!< Specifies Source Address.             */
    adc_hdma.Init.mD_Address = 0;/*!< Specifies Destination Address.        */
    adc_hdma.Init.mBlockSize = 0;
    adc_hdma.Init.mS_TransferWidth = DMA_TR_WIDTH_16bits;
    adc_hdma.Init.mD_TransferWidth = DMA_TR_WIDTH_16bits;
    adc_hdma.Init.mSBurstLength              = 0UL;
    adc_hdma.Init.mDBurstLength              = 0UL;/*!< [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH]*/
    adc_hdma.Init.mSBurstLength_EN           = DMA_ENABLE;
    adc_hdma.Init.mDBurstLength_EN           = DMA_ENABLE;
    adc_hdma.Init.mNonPostedLastWrite_EN     = DMA_DISABLE;
    adc_hdma.Init.mS_BurstTransactionLen = DMA_DATA_ITEM_1;
    adc_hdma.Init.mD_BurstTransactionLen = DMA_DATA_ITEM_1;
    adc_hdma.Init.mS_OutstandingRequestLimit = 4;
    adc_hdma.Init.mD_OutstandingRequestLimit = 4;
    adc_hdma.Init.mS_AddrInc = DMA_FIXED;
    adc_hdma.Init.mD_AddrInc = DMA_INCREMENTAL;
    adc_hdma.Init.mChannelPriority = DMA_MIN_CHANNEL_PRIORITY;
    adc_hdma.Init.mTransferType_FlowControl = DMA_TT_PER_TO_MEM_DMAC;
    adc_hdma.Init.mS_Peripheral = TEST_DMA_HS_ADCx;
    adc_hdma.Init.mD_Peripheral = DMA_HS_MEMORY;
    adc_hdma.Init.mEnable = DMA_DISABLE;
    HAL_DMA_Init(&adc_hdma);

    __HAL_DMA_CHX_DISABLE_IT(&adc_hdma, DMA_CH_INT_ALL);
    __HAL_DMA_CHX_ENABLE_IT(&adc_hdma, DMA_CH_INT_DMA_TFR_DONE);
    rt_dma_node_register(&adc_hdma);

    HAL_ADC_SetChannel(&handle_adc, TEST_ADC_CHANNEL);
    HAL_ADC_Start_DMA(&handle_adc, buff_a, TEST_ADC_DMA_SIZE);

    while(1)
    {
        if (RT_EOK == rt_event_recv(&event_adc, EVENT_FLAG_ADC_DMA,
                RT_EVENT_FLAG_AND | RT_EVENT_FLAG_CLEAR,RT_WAITING_FOREVER, NULL))
        {
            HAL_ADC_Start_DMA(&handle_adc, buff_a, TEST_ADC_DMA_SIZE);

            rt_kprintf("buff[%d]:%d\n", 0, buff_a[0]);
        }

        rt_thread_delay(10);
    }
}

#define THREAD_PRIORITY    16
#define THREAD_STACK_SIZE  4096
#define THREAD_TIMESLICE   5
static struct rt_thread tid_adc_dma_gpio;
rt_align(64)
static rt_uint8_t thread_stack[THREAD_STACK_SIZE];

int create_hal_adc_dma_thread(void)
{
    rt_thread_init(&tid_adc_dma_gpio, "hal_adc", hal_adc_dma_thread_entry, NULL, thread_stack,
                   THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    rt_thread_startup(&tid_adc_dma_gpio);

    return 0;
}

int hal_adc_dma_impl(void)
{
    create_hal_adc_dma_thread();
}
INIT_APP_EXPORT(hal_adc_dma_impl);
