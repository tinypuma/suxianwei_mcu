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

#define DBG_TAG         "T.ADC"
#define DBG_LVL         DBG_INFO
#include <rtdbg.h>

static ADC_HandleTypeDef handle_adc;
static DMA_HandleTypeDef adc_hdma;
rt_align(64)
static uint16_t value[64];

int test_adc_single(int argc, char *argv[])
{
    uint16_t tempVal = 0;
    rt_memset(&handle_adc, 0, sizeof(ADC_HandleTypeDef));
    handle_adc.Instance = ADC0;
    HAL_ADC_StructInit(&handle_adc);
    HAL_ADC_Init(&handle_adc);

    for(int i = 0; i < 16; i++)
    {
        HAL_ADC_Start(&handle_adc);
        __HAL_ADC_WAIT_DONE(&handle_adc);

        HAL_ADC_GetValue(&handle_adc, &tempVal, 1);
        LOG_I("value:%d", tempVal);

        rt_thread_mdelay(100);
    }
}
MSH_CMD_EXPORT(test_adc_single, test adc in mode single.);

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
static void TEST_HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    uint16_t tempVal[16];
    uint16_t count = HAL_ADC_GetValue(hadc, tempVal, 16);
    for (int i = 0; i < count; ++i) {
        LOG_I("value[%d]:%d", i, tempVal[i]);
    }
    HAL_ADC_Stop_IT(hadc);
}

int test_adc_it(int argc, char *argv[])
{
    rt_memset(&handle_adc, 0, sizeof(ADC_HandleTypeDef));
    handle_adc.Instance = ADC0;
    HAL_ADC_StructInit(&handle_adc);
    handle_adc.Init.FullSize = 15;
    handle_adc.Init.Mode = ADC_CONVERT_CONTINUE_MODE;
    HAL_ADC_Init(&handle_adc);
    HAL_ADC_RegisterCallback(&handle_adc, HAL_ADC_CONVERSION_COMPLETE_CB_ID, TEST_HAL_ADC_ConvCpltCallback);
    ECLIC_Register_IRQ(ADC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, TEST_ADCX_IRQHandler);
    HAL_ADC_Start_IT(&handle_adc);
}
MSH_CMD_EXPORT(test_adc_it, test adc in mode it.);

static void TEST_HAL_ADC_DmaConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    uint16_t count = 16;
    for (int i = 0; i < count; ++i) {
        LOG_I("value[%d]:%d", i, value[i]);
    }
}
int test_adc_dma(int argc, char *argv[])
{
    rt_memset(&handle_adc, 0, sizeof(ADC_HandleTypeDef));
    handle_adc.Instance = ADC0;
    HAL_ADC_StructInit(&handle_adc);
    handle_adc.Init.FullSize = 15;
    handle_adc.Init.Mode = ADC_CONVERT_CONTINUE_MODE;
    HAL_ADC_Init(&handle_adc);
    HAL_ADC_RegisterCallback(&handle_adc, HAL_ADC_CONVERSION_COMPLETE_CB_ID, TEST_HAL_ADC_DmaConvCpltCallback);
    ECLIC_Register_IRQ(ADC0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, TEST_ADCX_IRQHandler);

    rt_memset(&adc_hdma, 0, sizeof(DMA_HandleTypeDef));
    adc_hdma.Instance = DMA;
    HAL_DMA_StructInit(&(adc_hdma.Init));
    __HAL_LINKDMA(&handle_adc, hdma, adc_hdma);
    adc_hdma.Init.mChannel = DMA_CHANNEL1;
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
    adc_hdma.Init.mS_Peripheral = DMA_HS_ADC0;
    adc_hdma.Init.mD_Peripheral = DMA_HS_MEMORY;
    adc_hdma.Init.mEnable = DMA_DISABLE;
    HAL_DMA_Init(&adc_hdma);

    __HAL_DMA_CHX_DISABLE_IT(&adc_hdma, DMA_CH_INT_ALL);
    __HAL_DMA_CHX_ENABLE_IT(&adc_hdma, DMA_CH_INT_DMA_TFR_DONE);
    rt_dma_node_register(&adc_hdma);

    HAL_ADC_Start_DMA(&handle_adc, value, 16);
}
MSH_CMD_EXPORT(test_adc_dma, test adc in mode dma.);
