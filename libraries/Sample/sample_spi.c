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

#define DBG_TAG         "T.SPI"
#define DBG_LVL         DBG_INFO
#include <rtdbg.h>
/*
 * 片内2个spi自测 master/slaver 需注意不使用dma的情况下，rx端容易FIFO溢出导致丢数据
 *
 *
 * */
#define TEST_DATA_LENGTH        4
#define TEST_DMA_DATA_LENGTH    63
static SPI_HandleTypeDef handle_spi0;
static SPI_HandleTypeDef handle_spi1;
static DMA_HandleTypeDef spi0_tx_hdma;
static DMA_HandleTypeDef spi0_rx_hdma;
static DMA_HandleTypeDef spi1_tx_hdma;
static DMA_HandleTypeDef spi1_rx_hdma;
static uint8_t s_count = 0;
static rt_event_t evt;
rt_align(64)
static uint8_t tx_data[64];
rt_align(64)
static uint8_t rx_data[64];
static void TEST_HAL_SPI_MspInitCallback(SPI_HandleTypeDef* hspi)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    if(hspi->Instance == SPI0)
    {
//        HAL_RCC_ResetSPI0();
//        HAL_RCC_SetSPI0PreDiv(APBtoSPI_PRE_DIV128);
        /**SPI0 GPIO Configuration
        PB6     ------> SPI0_SCK
        PB7     ------> SPI0_NSS
        PB8     ------> SPI0_MISI
        PB9     ------> SPI0_MOSO
        */
        HAL_GPIO_StructInit(&GPIO_InitStruct);

        GPIO_InitStruct.Pin = GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_8 | GPIO_PIN_9;
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    }
    else if(hspi->Instance == SPI1)
    {
//        HAL_RCC_ResetSPI1();
//        HAL_RCC_SetSPI1PreDiv(APBtoSPI_PRE_DIV128);
        /**SPI1 GPIO Configuration
        PB14    ------> SPI1_SCK
        PB15    ------> SPI1_NSS
        PB16    ------> SPI1_MISI
        PB17    ------> SPI1_MOSO
        */
        HAL_GPIO_StructInit(&GPIO_InitStruct);

        GPIO_InitStruct.Pin = GPIO_PIN_14 | GPIO_PIN_15 | GPIO_PIN_16 | GPIO_PIN_17;
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    }
    else if(hspi->Instance == SPI2)
    {
//        HAL_RCC_ResetSPI2();
//        HAL_RCC_SetSPI2PreDiv(APBtoSPI_PRE_DIV128);

        /**SPI2 GPIO Configuration
        PB24    ------> SPI2_SCK
        PB25    ------> SPI2_NSS
        PB26    ------> SPI2_MISI
        PB27    ------> SPI2_MOSO
        */
        HAL_GPIO_StructInit(&GPIO_InitStruct);

        GPIO_InitStruct.Pin = GPIO_PIN_24 | GPIO_PIN_26 | GPIO_PIN_27;
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    }
    else if(hspi->Instance == SPI3)
    {
//        HAL_RCC_ResetSPI3();
//        HAL_RCC_SetSPI3PreDiv(APBtoSPI_PRE_DIV128);

        /**SPI3 GPIO Configuration
        PB28    ------> SPI3_SCK
        PB29    ------> SPI3_NSS
        PB30    ------> SPI3_MOSI
        PB31    ------> SPI3_MISO
        */
        HAL_GPIO_StructInit(&GPIO_InitStruct);

        GPIO_InitStruct.Pin = GPIO_PIN_28 | GPIO_PIN_30 | GPIO_PIN_31;
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    }
    else if(hspi->Instance == SPI4)
    {
//        HAL_RCC_ResetSPI4();
//        HAL_RCC_SetSPI4PreDiv(APBtoSPI_PRE_DIV128);

        /**SPI4 GPIO Configuration
        PB27    ------> SPI4_SCK
        PB28    ------> SPI4_NSS
        PB29    ------> SPI4_MISI
        PB30    ------> SPI4_MOSO
        */
        HAL_GPIO_StructInit(&GPIO_InitStruct);

        GPIO_InitStruct.Pin = GPIO_PIN_27 | GPIO_PIN_29 | GPIO_PIN_30;
        GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF3;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    }
}


int test_spi(int argc, char *argv[])
{
    if(argc < 2)
    {
        LOG_E("param error");
        return 0;
    }
    HAL_StatusTypeDef status = HAL_OK;
    /*--SPI0--------------------------------------------------------------------------------------*/
    rt_memset(&handle_spi0, 0, sizeof(SPI_HandleTypeDef));
    handle_spi0.Instance = SPI0;
    HAL_SPI_StructInit(&handle_spi0);
    HAL_RCC_ConfigSPICLK(0, 1000, &handle_spi0.Init.CPSDVR, &handle_spi0.Init.SCR);
    HAL_SPI_RegisterCallback(&handle_spi0, HAL_SPI_MSPINIT_CB_ID, TEST_HAL_SPI_MspInitCallback);
    HAL_SPI_Init(&handle_spi0);
    for (int j = 0; j < 3; ++j) {
        LOG_I("s_count: %02X", s_count);
        for (int i = 0; i < TEST_DATA_LENGTH; ++i) {
            tx_data[i] = (++s_count);
            rx_data[i] = 0;
        }
        if(rt_memcmp("tx", argv[1], 2) == 0)
        {
            LOG_I("%s", argv[1]);
            status = HAL_SPI_Transmit(&handle_spi0, tx_data, TEST_DATA_LENGTH, HAL_MAX_DELAY);
        }
        else if(rt_memcmp("rx", argv[1], 2) == 0)
        {
            LOG_I("%s", argv[1]);
            status = HAL_SPI_Receive(&handle_spi0, rx_data, TEST_DATA_LENGTH, HAL_MAX_DELAY);
        }
        else if(rt_memcmp("tr", argv[1], 2) == 0 || rt_memcmp("rt", argv[1], 2) == 0)
        {
            LOG_I("%s", argv[1]);
            status = HAL_SPI_TransmitReceive(&handle_spi0, tx_data, rx_data, TEST_DATA_LENGTH, HAL_MAX_DELAY);
        }
        for (int i = 0; i < TEST_DATA_LENGTH; ++i) {
            LOG_I("rx_data[%d]:%02X", i, rx_data[i]);
        }
        LOG_I("exit, status:%d", status);
        rt_thread_mdelay(1000);
    }
}
MSH_CMD_EXPORT(test_spi, test spi in mode tx.);

static void TEST_SPI0_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_SPI_IRQHandler(&handle_spi0);

    /* leave interrupt */
    rt_interrupt_leave();
}
static void TEST_SPI1_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_SPI_IRQHandler(&handle_spi1);

    /* leave interrupt */
    rt_interrupt_leave();
}
static void TEST_HAL_SPI_TXCpltCallback(SPI_HandleTypeDef* hspi)
{
    LOG_I("%08X: tx cplt", (uint32_t)hspi->Instance);
    rt_event_send(evt, 0x0010);
}
static void TEST_HAL_SPI_RXCpltCallback(SPI_HandleTypeDef* hspi)
{
    LOG_I("%08X: rx cplt", (uint32_t)hspi->Instance);
    for (int i = 0; i < TEST_DATA_LENGTH; ++i) {
        LOG_I("rx_data[%d]:%02X", i, rx_data[i]);
    }
    rt_event_send(evt, 0x0001);
}

int test_spi_it(int argc, char *argv[])
{
    if(argc < 2)
    {
        LOG_E("param error");
        return 0;
    }
    HAL_StatusTypeDef status = HAL_OK;
    HAL_StatusTypeDef status1 = HAL_OK;
    rt_uint32_t recved;
    rt_err_t error = RT_EOK;
    LOG_I("s_count: %02X", s_count);
    for (int i = 0; i < TEST_DATA_LENGTH; ++i) {
        tx_data[i] = (++s_count);
        rx_data[i] = 0;
    }
    evt = rt_event_create("spi", RT_IPC_FLAG_FIFO);
    RT_ASSERT(evt != RT_NULL);
    /*--SPI0---------------------------------------------------------------------------------------------------*/
    rt_memset(&handle_spi0, 0, sizeof(SPI_HandleTypeDef));
    handle_spi0.Instance = SPI0;
    HAL_SPI_StructInit(&handle_spi0);
    handle_spi0.Init.Mode = SPI_MODE_SLAVE | SPI_MODE_NORMAL;
    HAL_RCC_ConfigSPICLK(0, 1000, &handle_spi0.Init.CPSDVR, &handle_spi0.Init.SCR);
    HAL_SPI_RegisterCallback(&handle_spi0, HAL_SPI_MSPINIT_CB_ID, TEST_HAL_SPI_MspInitCallback);
    HAL_SPI_Init(&handle_spi0);
    HAL_SPI_RegisterCallback(&handle_spi0, HAL_SPI_TX_COMPLETE_CB_ID, TEST_HAL_SPI_TXCpltCallback);
    HAL_SPI_RegisterCallback(&handle_spi0, HAL_SPI_RX_COMPLETE_CB_ID, TEST_HAL_SPI_RXCpltCallback);
    ECLIC_Register_IRQ(SPI0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 1, 1, TEST_SPI0_IRQHandler);
    /*--SPI1---------------------------------------------------------------------------------------------------*/
    rt_memset(&handle_spi1, 0, sizeof(SPI_HandleTypeDef));
    handle_spi1.Instance = SPI1;
    HAL_SPI_StructInit(&handle_spi1);
    handle_spi1.Init.Mode = SPI_MODE_MASTER | SPI_MODE_NORMAL;
    HAL_RCC_ConfigSPICLK(1, 1000, &handle_spi1.Init.CPSDVR, &handle_spi1.Init.SCR);
    HAL_SPI_RegisterCallback(&handle_spi1, HAL_SPI_MSPINIT_CB_ID, TEST_HAL_SPI_MspInitCallback);
    HAL_SPI_Init(&handle_spi1);
    HAL_SPI_RegisterCallback(&handle_spi1, HAL_SPI_TX_COMPLETE_CB_ID, TEST_HAL_SPI_TXCpltCallback);
    HAL_SPI_RegisterCallback(&handle_spi1, HAL_SPI_RX_COMPLETE_CB_ID, TEST_HAL_SPI_RXCpltCallback);
    ECLIC_Register_IRQ(SPI1_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, TEST_SPI1_IRQHandler);

    if(rt_memcmp("tx", argv[1], 2) == 0)
    {
        LOG_I("it-%s", argv[1]);
        status = HAL_SPI_Transmit_IT(&handle_spi0, tx_data, TEST_DATA_LENGTH);
    }
    else if(rt_memcmp("rx", argv[1], 2) == 0)
    {
        LOG_I("it-%s", argv[1]);
        status = HAL_SPI_Receive_IT(&handle_spi0, rx_data, TEST_DATA_LENGTH);
    }
    // test slaver rx / master tx, and slaver tx / master rx
    else if(rt_memcmp("tr", argv[1], 2) == 0 || rt_memcmp("rt", argv[1], 2) == 0)
    {
        LOG_I("it-%s", argv[1]);
        status = HAL_SPI_TransmitReceive_IT(&handle_spi0, NULL, rx_data, TEST_DATA_LENGTH);
        status1 = HAL_SPI_TransmitReceive_IT(&handle_spi1, tx_data, NULL, TEST_DATA_LENGTH);
        LOG_I("status:%d, status1:%d", status, status1);

        error = rt_event_recv(evt, 0x11, RT_EVENT_FLAG_AND | RT_EVENT_FLAG_CLEAR, rt_tick_from_millisecond(1000), &recved);
        if(error != RT_EOK)
        {
            LOG_E("wait slaver rx done timeout");
            goto __exit;
        }
        LOG_I("s_count: %02X", s_count);
        for (int i = 0; i < TEST_DATA_LENGTH; ++i) {
            tx_data[i] = (++s_count);
            rx_data[i] = 0;
        }
        status = HAL_SPI_TransmitReceive_IT(&handle_spi0, tx_data, NULL, TEST_DATA_LENGTH);
        status1 = HAL_SPI_TransmitReceive_IT(&handle_spi1, NULL, rx_data, TEST_DATA_LENGTH);
        LOG_I("exit, status:%d, status1:%d", status, status1);

        error = rt_event_recv(evt, 0x11, RT_EVENT_FLAG_AND | RT_EVENT_FLAG_CLEAR, rt_tick_from_millisecond(1000), &recved);
        if(error != RT_EOK)
        {
            LOG_E("wait master rx done timeout");
            goto __exit;
        }
    }
__exit:
    rt_event_delete(evt);
    return error;
}
MSH_CMD_EXPORT(test_spi_it, test spi in mode tx it.);

static void TEST_HAL_SPI_DMATXCpltCallback(SPI_HandleTypeDef* hspi)
{
    LOG_I("%08X: tx cplt", (uint32_t)hspi->Instance);
    rt_event_send(evt, 0x0010);
}
static void TEST_HAL_SPI_DMARXCpltCallback(SPI_HandleTypeDef* hspi)
{
    LOG_I("%08X: rx cplt", (uint32_t)hspi->Instance);
    for (int i = 0; i < TEST_DMA_DATA_LENGTH; ++i) {
        LOG_I("rx_data[%d]:%02X", i, rx_data[i]);
    }
    rt_event_send(evt, 0x0001);
}
int test_spi_dma(int argc, char *argv[])
{
    if(argc < 2)
    {
        LOG_E("param error");
        return 0;
    }
    HAL_StatusTypeDef status = HAL_OK;
    HAL_StatusTypeDef status1 = HAL_OK;
    rt_uint32_t recved;
    rt_err_t error = RT_EOK;
    LOG_I("s_count: %02X", s_count);
    for (int i = 0; i < TEST_DMA_DATA_LENGTH; ++i) {
        tx_data[i] = (++s_count);
        rx_data[i] = 0;
    }
    evt = rt_event_create("spi", RT_IPC_FLAG_FIFO);
    RT_ASSERT(evt != RT_NULL);
    /*---spi0---------------------------------------------------------------------------------------------*/
    rt_memset(&handle_spi0, 0, sizeof(SPI_HandleTypeDef));
    handle_spi0.Instance = SPI0;
    HAL_SPI_StructInit(&handle_spi0);
    //baudrate = Fspiclk / (CPSDVR * (1 + SCR))
    handle_spi0.Init.CPSDVR = 100; // Clock predivision coefficient Value range 2-254, only Even number
    handle_spi0.Init.SCR = 4;       // Value range 0-255
    handle_spi0.Init.Mode = SPI_MODE_SLAVE | SPI_MODE_NORMAL;
    HAL_RCC_ConfigSPICLK(0, 1000, &handle_spi0.Init.CPSDVR, &handle_spi0.Init.SCR);
    HAL_SPI_RegisterCallback(&handle_spi0, HAL_SPI_MSPINIT_CB_ID, TEST_HAL_SPI_MspInitCallback);
    HAL_SPI_Init(&handle_spi0);
    ECLIC_Register_IRQ(SPI0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, TEST_SPI0_IRQHandler);
    HAL_SPI_RegisterCallback(&handle_spi0, HAL_SPI_TX_COMPLETE_CB_ID, TEST_HAL_SPI_DMATXCpltCallback);
    HAL_SPI_RegisterCallback(&handle_spi0, HAL_SPI_RX_COMPLETE_CB_ID, TEST_HAL_SPI_DMARXCpltCallback);

    /*---spi1---------------------------------------------------------------------------------------------*/
    rt_memset(&handle_spi1, 0, sizeof(SPI_HandleTypeDef));
    handle_spi1.Instance = SPI1;
    HAL_SPI_StructInit(&handle_spi1);
    //baudrate = Fspiclk / (CPSDVR * (1 + SCR))
    handle_spi1.Init.CPSDVR = 100; // Clock predivision coefficient Value range 2-254, only Even number
    handle_spi1.Init.SCR = 4;       // Value range 0-255
    handle_spi1.Init.Mode = SPI_MODE_MASTER | SPI_MODE_NORMAL;
    HAL_RCC_ConfigSPICLK(1, 1000, &handle_spi1.Init.CPSDVR, &handle_spi1.Init.SCR);
    HAL_SPI_RegisterCallback(&handle_spi1, HAL_SPI_MSPINIT_CB_ID, TEST_HAL_SPI_MspInitCallback);
    HAL_SPI_Init(&handle_spi1);
    ECLIC_Register_IRQ(SPI1_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, TEST_SPI1_IRQHandler);
    HAL_SPI_RegisterCallback(&handle_spi1, HAL_SPI_TX_COMPLETE_CB_ID, TEST_HAL_SPI_DMATXCpltCallback);
    HAL_SPI_RegisterCallback(&handle_spi1, HAL_SPI_RX_COMPLETE_CB_ID, TEST_HAL_SPI_DMARXCpltCallback);

    /*---spi0-TX-DMA--------------------------------------------------------------------------------------------*/
    rt_memset(&spi0_tx_hdma, 0, sizeof(DMA_HandleTypeDef));
    spi0_tx_hdma.Instance = DMA;
    HAL_DMA_StructInit(&(spi0_tx_hdma.Init));
    __HAL_LINKDMA(&handle_spi0, hdmatx, spi0_tx_hdma);
    spi0_tx_hdma.Init.mChannel                   = DMA_CHANNEL0;
    spi0_tx_hdma.Init.mS_Address                 = 0;/*!< Specifies Source Address.             */
    spi0_tx_hdma.Init.mD_Address                 = 0;/*!< Specifies Destination Address.        */
    spi0_tx_hdma.Init.mBlockSize                 = 0;
    spi0_tx_hdma.Init.mS_TransferWidth           = DMA_TR_WIDTH_8bits;
    spi0_tx_hdma.Init.mD_TransferWidth           = DMA_TR_WIDTH_8bits;
    spi0_tx_hdma.Init.mSBurstLength              = 0UL;
    spi0_tx_hdma.Init.mDBurstLength              = 0UL;/*!< [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH]*/
    spi0_tx_hdma.Init.mSBurstLength_EN           = DMA_ENABLE;
    spi0_tx_hdma.Init.mDBurstLength_EN           = DMA_ENABLE;
    spi0_tx_hdma.Init.mNonPostedLastWrite_EN     = DMA_DISABLE;
    spi0_tx_hdma.Init.mS_BurstTransactionLen     = DMA_DATA_ITEMS_4;
    spi0_tx_hdma.Init.mD_BurstTransactionLen     = DMA_DATA_ITEMS_4;
    spi0_tx_hdma.Init.mS_OutstandingRequestLimit = 4;
    spi0_tx_hdma.Init.mD_OutstandingRequestLimit = 4;
    spi0_tx_hdma.Init.mS_AddrInc                 = DMA_INCREMENTAL;
    spi0_tx_hdma.Init.mD_AddrInc                 = DMA_FIXED;
    spi0_tx_hdma.Init.mChannelPriority           = spi0_tx_hdma.Init.mChannel;
    spi0_tx_hdma.Init.mTransferType_FlowControl  = DMA_TT_MEM_TO_PER_DMAC;
    spi0_tx_hdma.Init.mS_Peripheral              = DMA_HS_MEMORY;
    spi0_tx_hdma.Init.mD_Peripheral              = DMA_HS_SPI0_TX;
    spi0_tx_hdma.Init.mEnable = DMA_DISABLE;
    HAL_DMA_Init(&spi0_tx_hdma);
    __HAL_DMA_CHX_DISABLE_IT(&spi0_tx_hdma, DMA_CH_INT_ALL);
    __HAL_DMA_CHX_ENABLE_IT(&spi0_tx_hdma, DMA_CH_INT_DMA_TFR_DONE);
    rt_dma_node_register(&spi0_tx_hdma);

    /*---spi0-RX-DMA--------------------------------------------------------------------------------------------*/
    rt_memset(&spi0_rx_hdma, 0, sizeof(DMA_HandleTypeDef));
    spi0_rx_hdma.Instance = DMA;
    HAL_DMA_StructInit(&(spi0_rx_hdma.Init));
    __HAL_LINKDMA(&handle_spi0, hdmarx, spi0_rx_hdma);
    spi0_rx_hdma.Init.mChannel                   = DMA_CHANNEL1;
    spi0_rx_hdma.Init.mS_Address                 = 0;/*!< Specifies Source Address.             */
    spi0_rx_hdma.Init.mD_Address                 = 0;/*!< Specifies Destination Address.        */
    spi0_rx_hdma.Init.mBlockSize                 = 0;
    spi0_rx_hdma.Init.mS_TransferWidth           = DMA_TR_WIDTH_8bits;
    spi0_rx_hdma.Init.mD_TransferWidth           = DMA_TR_WIDTH_8bits;
    spi0_rx_hdma.Init.mSBurstLength              = 0UL;
    spi0_rx_hdma.Init.mDBurstLength              = 0UL;/*!< [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH]*/
    spi0_rx_hdma.Init.mSBurstLength_EN           = DMA_ENABLE;
    spi0_rx_hdma.Init.mDBurstLength_EN           = DMA_ENABLE;
    spi0_rx_hdma.Init.mNonPostedLastWrite_EN     = DMA_DISABLE;
    spi0_rx_hdma.Init.mS_BurstTransactionLen     = DMA_DATA_ITEMS_4;
    spi0_rx_hdma.Init.mD_BurstTransactionLen     = DMA_DATA_ITEMS_4;
    spi0_rx_hdma.Init.mS_OutstandingRequestLimit = 4;
    spi0_rx_hdma.Init.mD_OutstandingRequestLimit = 4;
    spi0_rx_hdma.Init.mS_AddrInc                 = DMA_FIXED;
    spi0_rx_hdma.Init.mD_AddrInc                 = DMA_INCREMENTAL;
    spi0_rx_hdma.Init.mChannelPriority           = spi0_rx_hdma.Init.mChannel;
    spi0_rx_hdma.Init.mTransferType_FlowControl  = DMA_TT_PER_TO_MEM_DMAC;
    spi0_rx_hdma.Init.mS_Peripheral              = DMA_HS_SPI0_RX;
    spi0_rx_hdma.Init.mD_Peripheral              = DMA_HS_MEMORY;
    spi0_rx_hdma.Init.mEnable = DMA_DISABLE;
    HAL_DMA_Init(&spi0_rx_hdma);
    __HAL_DMA_CHX_DISABLE_IT(&spi0_rx_hdma, DMA_CH_INT_ALL);
    __HAL_DMA_CHX_ENABLE_IT(&spi0_rx_hdma, DMA_CH_INT_DMA_TFR_DONE);
    rt_dma_node_register(&spi0_rx_hdma);

    /*---spi1-TX-DMA--------------------------------------------------------------------------------------------*/
    rt_memset(&spi1_tx_hdma, 0, sizeof(DMA_HandleTypeDef));
    spi1_tx_hdma.Instance = DMA;
    HAL_DMA_StructInit(&(spi1_tx_hdma.Init));
    __HAL_LINKDMA(&handle_spi1, hdmatx, spi1_tx_hdma);
    spi1_tx_hdma.Init.mChannel                   = DMA_CHANNEL2;
    spi1_tx_hdma.Init.mS_Address                 = 0;/*!< Specifies Source Address.             */
    spi1_tx_hdma.Init.mD_Address                 = 0;/*!< Specifies Destination Address.        */
    spi1_tx_hdma.Init.mBlockSize                 = 0;
    spi1_tx_hdma.Init.mS_TransferWidth           = DMA_TR_WIDTH_8bits;
    spi1_tx_hdma.Init.mD_TransferWidth           = DMA_TR_WIDTH_8bits;
    spi1_tx_hdma.Init.mSBurstLength              = 0UL;
    spi1_tx_hdma.Init.mDBurstLength              = 0UL;/*!< [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH]*/
    spi1_tx_hdma.Init.mSBurstLength_EN           = DMA_ENABLE;
    spi1_tx_hdma.Init.mDBurstLength_EN           = DMA_ENABLE;
    spi1_tx_hdma.Init.mNonPostedLastWrite_EN     = DMA_DISABLE;
    spi1_tx_hdma.Init.mS_BurstTransactionLen     = DMA_DATA_ITEMS_4;
    spi1_tx_hdma.Init.mD_BurstTransactionLen     = DMA_DATA_ITEMS_4;
    spi1_tx_hdma.Init.mS_OutstandingRequestLimit = 4;
    spi1_tx_hdma.Init.mD_OutstandingRequestLimit = 4;
    spi1_tx_hdma.Init.mS_AddrInc                 = DMA_INCREMENTAL;
    spi1_tx_hdma.Init.mD_AddrInc                 = DMA_FIXED;
    spi1_tx_hdma.Init.mChannelPriority           = spi1_rx_hdma.Init.mChannel;
    spi1_tx_hdma.Init.mTransferType_FlowControl  = DMA_TT_MEM_TO_PER_DMAC;
    spi1_tx_hdma.Init.mS_Peripheral              = DMA_HS_MEMORY;
    spi1_tx_hdma.Init.mD_Peripheral              = DMA_HS_SPI1_TX;
    spi1_tx_hdma.Init.mEnable = DMA_DISABLE;
    HAL_DMA_Init(&spi1_tx_hdma);
    __HAL_DMA_CHX_DISABLE_IT(&spi1_tx_hdma, DMA_CH_INT_ALL);
    __HAL_DMA_CHX_ENABLE_IT(&spi1_tx_hdma, DMA_CH_INT_DMA_TFR_DONE);
    rt_dma_node_register(&spi1_tx_hdma);

    /*---spi1-RX-DMA--------------------------------------------------------------------------------------------*/
    rt_memset(&spi1_rx_hdma, 0, sizeof(DMA_HandleTypeDef));
    spi1_rx_hdma.Instance = DMA;
    HAL_DMA_StructInit(&(spi1_rx_hdma.Init));
    __HAL_LINKDMA(&handle_spi1, hdmarx, spi1_rx_hdma);
    spi1_rx_hdma.Init.mChannel                   = DMA_CHANNEL3;
    spi1_rx_hdma.Init.mS_Address                 = 0;/*!< Specifies Source Address.             */
    spi1_rx_hdma.Init.mD_Address                 = 0;/*!< Specifies Destination Address.        */
    spi1_rx_hdma.Init.mBlockSize                 = 0;
    spi1_rx_hdma.Init.mS_TransferWidth           = DMA_TR_WIDTH_8bits;
    spi1_rx_hdma.Init.mD_TransferWidth           = DMA_TR_WIDTH_8bits;
    spi1_rx_hdma.Init.mSBurstLength              = 0UL;
    spi1_rx_hdma.Init.mDBurstLength              = 0UL;/*!< [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH]*/
    spi1_rx_hdma.Init.mSBurstLength_EN           = DMA_ENABLE;
    spi1_rx_hdma.Init.mDBurstLength_EN           = DMA_ENABLE;
    spi1_rx_hdma.Init.mNonPostedLastWrite_EN     = DMA_DISABLE;
    spi1_rx_hdma.Init.mS_BurstTransactionLen     = DMA_DATA_ITEMS_4;
    spi1_rx_hdma.Init.mD_BurstTransactionLen     = DMA_DATA_ITEMS_4;
    spi1_rx_hdma.Init.mS_OutstandingRequestLimit = 4;
    spi1_rx_hdma.Init.mD_OutstandingRequestLimit = 4;
    spi1_rx_hdma.Init.mS_AddrInc                 = DMA_FIXED;
    spi1_rx_hdma.Init.mD_AddrInc                 = DMA_INCREMENTAL;
    spi1_rx_hdma.Init.mChannelPriority           = spi1_rx_hdma.Init.mChannel;
    spi1_rx_hdma.Init.mTransferType_FlowControl  = DMA_TT_PER_TO_MEM_DMAC;
    spi1_rx_hdma.Init.mS_Peripheral              = DMA_HS_SPI1_RX;
    spi1_rx_hdma.Init.mD_Peripheral              = DMA_HS_MEMORY;
    spi1_rx_hdma.Init.mEnable = DMA_DISABLE;
    HAL_DMA_Init(&spi1_rx_hdma);
    __HAL_DMA_CHX_DISABLE_IT(&spi1_rx_hdma, DMA_CH_INT_ALL);
    __HAL_DMA_CHX_ENABLE_IT(&spi1_rx_hdma, DMA_CH_INT_DMA_TFR_DONE);
    rt_dma_node_register(&spi1_rx_hdma);

    LOG_I("tx_data:0x%08X", tx_data);
    LOG_I("rx_data:0x%08X", rx_data);
    if(rt_memcmp("tx", argv[1], 2) == 0)
    {
        LOG_I("dma-%s", argv[1]);
        status = HAL_SPI_Transmit_DMA(&handle_spi0, tx_data, TEST_DMA_DATA_LENGTH);
    }
    else if(rt_memcmp("rx", argv[1], 2) == 0)
    {
        LOG_I("dma-%s", argv[1]);
        status = HAL_SPI_Receive_DMA(&handle_spi0, rx_data, TEST_DMA_DATA_LENGTH);
    }
    else if(rt_memcmp("tr", argv[1], 2) == 0 || rt_memcmp("rt", argv[1], 2) == 0)
    {
        LOG_I("dma-%s", argv[1]);
        status = HAL_SPI_TransmitReceive_DMA(&handle_spi0, NULL, rx_data, TEST_DMA_DATA_LENGTH);
        status1 = HAL_SPI_TransmitReceive_DMA(&handle_spi1, tx_data, NULL, TEST_DMA_DATA_LENGTH);
        LOG_I("status:%d, status1:%d", status, status1);

        error = rt_event_recv(evt, 0x11, RT_EVENT_FLAG_AND | RT_EVENT_FLAG_CLEAR, rt_tick_from_millisecond(1000), &recved);
        if(error != RT_EOK)
        {
            LOG_E("wait slaver rx done timeout");
            goto __exit;
        }

        LOG_I("s_count: %02X", s_count);
        for (int i = 0; i < TEST_DATA_LENGTH; ++i) {
            tx_data[i] = (++s_count);
            rx_data[i] = 0;
        }
        rt_thread_mdelay(100);
        status = HAL_SPI_TransmitReceive_DMA(&handle_spi0, tx_data, NULL, TEST_DMA_DATA_LENGTH);
        status1 = HAL_SPI_TransmitReceive_DMA(&handle_spi1, NULL, rx_data, TEST_DMA_DATA_LENGTH);
        LOG_I("status:%d, status1:%d", status, status1);
        error = rt_event_recv(evt, 0x11, RT_EVENT_FLAG_AND | RT_EVENT_FLAG_CLEAR, rt_tick_from_millisecond(1000), &recved);
        if(error != RT_EOK)
        {
            LOG_E("wait master rx done timeout");
            goto __exit;
        }
    }
__exit:
    rt_event_delete(evt);
    return error;
}
MSH_CMD_EXPORT(test_spi_dma, test spi in mode dma.);
