/*
 * Copyright (c) 2006-2021, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-1-6       mazy         first version
 */
#include "drv_spi.h"

#ifdef RT_USING_SPI

#define DBG_TAG         "drv.spi"
#define DBG_LVL         DRV_SPI_DEBUG_LVL
#include <rtdbg.h>

/* gc90xx spi config class */
struct rthw_spi_config
{
    const char *name;
    SPI_TypeDef *Instance;
    IRQn_Type irq_type;
#ifdef BSP_SPI_USING_DMA
    struct dma_config *dma_tx;      // TX DMA配置信息
    struct dma_config *dma_rx;      // RX DMA配置信息
#endif
    struct rthw_pin_config pin_sck;
    struct rthw_pin_config pin_nss;
    struct rthw_pin_config pin_mosi;
    struct rthw_pin_config pin_miso;
};

/* gc90xx spi driver */
struct rthw_spi
{
    struct rt_spi_bus bus;
//    struct rt_spi_device dev;
    SPI_HandleTypeDef handle;
    struct rthw_spi_config *config;
    struct rt_spi_configuration cfg;
    void *irq_handler;
    rt_uint16_t dma_flag;
    rt_uint8_t init_flag;
    rt_uint8_t id;
    struct rt_event evt_cplt;
#ifdef BSP_SPI_USING_DMA
    struct
    {
        DMA_HandleTypeDef handle;   // HAL 库外设 DMA 句柄对象
    } dma_tx;
    struct
    {
        DMA_HandleTypeDef handle;   // HAL 库外设 DMA 句柄对象
        rt_size_t last_index;
        rt_size_t tfr_done;
    } dma_rx;
    rt_uint8_t *psend;
    rt_uint8_t *precv;
#endif
};
#if(defined(BSP_USING_SPI0) || \
    defined(BSP_USING_SPI1) || \
    defined(BSP_USING_SPI2) || \
    defined(BSP_USING_SPI3) || \
    defined(BSP_USING_SPI4))
enum
{
#ifdef BSP_USING_SPI0
    SPI0_INDEX,
#endif
#ifdef BSP_USING_SPI1
    SPI1_INDEX,
#endif
#ifdef BSP_USING_SPI2
    SPI2_INDEX,
#endif
#ifdef BSP_USING_SPI3
    SPI3_INDEX,
#endif
#ifdef BSP_USING_SPI4
    SPI4_INDEX,
#endif
};

static struct rthw_spi_config spi_config[] =
{
#ifdef BSP_USING_SPI0
    SPI0_CONFIG,
#endif

#ifdef BSP_USING_SPI1
    SPI1_CONFIG,
#endif

#ifdef BSP_USING_SPI2
    SPI2_CONFIG,
#endif

#ifdef BSP_USING_SPI3
    SPI3_CONFIG,
#endif

#ifdef BSP_USING_SPI4
    SPI4_CONFIG,
#endif
};

static struct rthw_spi spi_obj[sizeof(spi_config) / sizeof(struct rthw_spi_config)] = {0};
#endif /* BSP_USING_SPI0 || BSP_USING_SPI1 || BSP_USING_SPI2 || BSP_USING_SPI3 || BSP_USING_SPI4 */

#ifdef BSP_SPI_USING_DMA
static void spi_get_dma_config(void)
{
#ifdef BSP_USING_SPI0
    spi_obj[SPI0_INDEX].dma_flag = 0;
#ifdef BSP_SPI0_TX_USING_DMA
    spi_obj[SPI0_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_TX;
    static struct dma_config spi0_dma_tx = SPI0_DMA_TX_CONFIG;
    spi_config[SPI0_INDEX].dma_tx = &spi0_dma_tx;
    rt_align(CACHE_LINE_SIZE) static rt_uint8_t spi0_dma_send_buff[64];
    spi_obj[SPI0_INDEX].psend = spi0_dma_send_buff;
#endif
#ifdef BSP_SPI0_RX_USING_DMA
    spi_obj[SPI0_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_RX;
    static struct dma_config spi0_dma_rx = SPI0_DMA_RX_CONFIG;
    spi_config[SPI0_INDEX].dma_rx = &spi0_dma_rx;
    rt_align(CACHE_LINE_SIZE) static rt_uint8_t spi0_dma_recv_buff[64];
    spi_obj[SPI0_INDEX].precv = spi0_dma_recv_buff;
#endif
#endif /* BSP_USING_SPI0 */

#ifdef BSP_USING_SPI1
    spi_obj[SPI1_INDEX].dma_flag = 0;
#ifdef BSP_SPI1_TX_USING_DMA
    spi_obj[SPI1_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_TX;
    static struct dma_config spi1_dma_tx = SPI1_DMA_TX_CONFIG;
    spi_config[SPI1_INDEX].dma_tx = &spi1_dma_tx;
    rt_align(CACHE_LINE_SIZE) static rt_uint8_t spi1_dma_send_buff[64];
    spi_obj[SPI1_INDEX].psend = spi1_dma_send_buff;
#endif
#ifdef BSP_SPI1_RX_USING_DMA
    spi_obj[SPI1_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_RX;
    static struct dma_config spi1_dma_rx = SPI1_DMA_RX_CONFIG;
    spi_config[SPI1_INDEX].dma_rx = &spi1_dma_rx;
    rt_align(CACHE_LINE_SIZE) static rt_uint8_t spi1_dma_recv_buff[64];
    spi_obj[SPI1_INDEX].precv = spi1_dma_recv_buff;
#endif
#endif /* BSP_USING_SPI1 */

#ifdef BSP_USING_SPI2
    spi_obj[SPI2_INDEX].dma_flag = 0;
#ifdef BSP_SPI2_TX_USING_DMA
    spi_obj[SPI2_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_TX;
    static struct dma_config spi2_dma_tx = SPI2_DMA_TX_CONFIG;
    spi_config[SPI2_INDEX].dma_tx = &spi2_dma_tx;
    rt_align(CACHE_LINE_SIZE) static rt_uint8_t spi2_dma_send_buff[64];
    spi_obj[SPI2_INDEX].psend = spi2_dma_send_buff;
#endif
#ifdef BSP_SPI2_RX_USING_DMA
    spi_obj[SPI2_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_RX;
    static struct dma_config spi2_dma_rx = SPI2_DMA_RX_CONFIG;
    spi_config[SPI2_INDEX].dma_rx = &spi2_dma_rx;
    rt_align(CACHE_LINE_SIZE) static rt_uint8_t spi2_dma_recv_buff[64];
    spi_obj[SPI2_INDEX].precv = spi2_dma_recv_buff;
#endif
#endif /* BSP_USING_SPI2 */

#ifdef BSP_USING_SPI3
    spi_obj[SPI3_INDEX].dma_flag = 0;
#ifdef BSP_SPI3_TX_USING_DMA
    spi_obj[SPI3_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_TX;
    static struct dma_config spi3_dma_tx = SPI3_DMA_TX_CONFIG;
    spi_config[SPI3_INDEX].dma_tx = &spi3_dma_tx;
    rt_align(CACHE_LINE_SIZE) static rt_uint8_t spi3_dma_send_buff[64];
    spi_obj[SPI3_INDEX].psend = spi3_dma_send_buff;
#endif
#ifdef BSP_SPI3_RX_USING_DMA
    spi_obj[SPI3_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_RX;
    static struct dma_config spi3_dma_rx = SPI3_DMA_RX_CONFIG;
    spi_config[SPI3_INDEX].dma_rx = &spi3_dma_rx;
    rt_align(CACHE_LINE_SIZE) static rt_uint8_t spi3_dma_recv_buff[64];
    spi_obj[SPI3_INDEX].precv = spi3_dma_recv_buff;
#endif
#endif /* BSP_USING_SPI3 */

#ifdef BSP_USING_SPI4
    spi_obj[SPI4_INDEX].dma_flag = 0;
#ifdef BSP_SPI4_TX_USING_DMA
    spi_obj[SPI4_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_TX;
    static struct dma_config spi4_dma_tx = SPI4_DMA_TX_CONFIG;
    spi_config[SPI4_INDEX].dma_tx = &spi4_dma_tx;
    rt_align(CACHE_LINE_SIZE) static rt_uint8_t spi4_dma_send_buff[64];
    spi_obj[SPI4_INDEX].psend = spi4_dma_send_buff;
#endif
#ifdef BSP_SPI4_RX_USING_DMA
    spi_obj[SPI4_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_RX;
    static struct dma_config spi4_dma_rx = SPI4_DMA_RX_CONFIG;
    spi_config[SPI4_INDEX].dma_rx = &spi4_dma_rx;
    rt_align(CACHE_LINE_SIZE) static rt_uint8_t spi4_dma_recv_buff[64];
    spi_obj[SPI4_INDEX].precv = spi4_dma_recv_buff;
#endif
#endif /* BSP_USING_SPI4 */
}
#endif

#ifdef BSP_USING_SPI0
/**
 * @brief This function handles SPI0 interrupts.
 */
static void DRV_SPI0_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_SPI_IRQHandler(&spi_obj[SPI0_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif // BSP_USING_SPI0

#ifdef BSP_USING_SPI1
/**
 * @brief This function handles SPI1 interrupts.
 */
static void DRV_SPI1_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_SPI_IRQHandler(&spi_obj[SPI1_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif // BSP_USING_SPI1

#ifdef BSP_USING_SPI2
/**
 * @brief This function handles SPI2 interrupts.
 */
static void DRV_SPI2_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_SPI_IRQHandler(&spi_obj[SPI2_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif // BSP_USING_SPI2

#ifdef BSP_USING_SPI3
/**
 * @brief This function handles SPI3 interrupts.
 */
static void DRV_SPI3_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_SPI_IRQHandler(&spi_obj[SPI3_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif // BSP_USING_SPI3

#ifdef BSP_USING_SPI4
/**
 * @brief This function handles SPI4 interrupts.
 */
static void DRV_SPI4_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_SPI_IRQHandler(&spi_obj[SPI4_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
#endif // BSP_USING_SPI4

#if(defined(BSP_USING_SPI0) || \
    defined(BSP_USING_SPI1) || \
    defined(BSP_USING_SPI2) || \
    defined(BSP_USING_SPI3) || \
    defined(BSP_USING_SPI4))
/* gc90xx spi irq handler array */
static void *spi_irq_handler[] =
{
#ifdef BSP_USING_SPI0
    DRV_SPI0_IRQHandler,
#endif /* BSP_USING_SPI0 */

#ifdef BSP_USING_SPI1
    DRV_SPI1_IRQHandler,
#endif /* BSP_USING_SPI1 */

#ifdef BSP_USING_SPI2
    DRV_SPI2_IRQHandler,
#endif /* BSP_USING_SPI2 */

#ifdef BSP_USING_SPI3
    DRV_SPI3_IRQHandler,
#endif /* BSP_USING_SPI3 */

#ifdef BSP_USING_SPI4
    DRV_SPI4_IRQHandler,
#endif /* BSP_USING_SPI4 */
};
#endif

static void DRV_HAL_SPI_MspInitCallback(SPI_HandleTypeDef* hspi)
{
    struct rthw_spi *spi = NULL;
    rt_err_t ret = RT_EOK;
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_TypeDef *port = NULL;
    uint32_t pin = 0;
    RT_ASSERT(hspi != RT_NULL);

    spi = rt_container_of(hspi, struct rthw_spi, handle);

    HAL_GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

    // SPI SCK pin
    ret = get_pin_by_name(spi->config->pin_sck.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    GPIO_InitStruct.AltfMode = (uint32_t)(uart->config->pin_sck.pin_AFM);
#endif
    GPIO_InitStruct.Alternate = (uint32_t)(spi->config->pin_sck.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

    // SPI NSS pin
    ret = get_pin_by_name(spi->config->pin_nss.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    GPIO_InitStruct.AltfMode = (uint32_t)(uart->config->pin_nss.pin_AFM);
#endif
    GPIO_InitStruct.Alternate = (uint32_t)(spi->config->pin_nss.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

    // SPI MOSI pin
    ret = get_pin_by_name(spi->config->pin_mosi.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    GPIO_InitStruct.AltfMode = (uint32_t)(uart->config->pin_mosi.pin_AFM);
#endif
    GPIO_InitStruct.Alternate = (uint32_t)(spi->config->pin_mosi.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

    // SPI MISO pin
    ret = get_pin_by_name(spi->config->pin_miso.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    GPIO_InitStruct.AltfMode = (uint32_t)(uart->config->pin_miso.pin_AFM);
#endif
    GPIO_InitStruct.Alternate = (uint32_t)(spi->config->pin_miso.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);
}
static void DRV_HAL_SPI_TXCpltCallback(SPI_HandleTypeDef* hspi)
{
    struct rthw_spi *spi = NULL;
    rt_err_t ret = RT_EOK;
    RT_ASSERT(hspi != RT_NULL);

    spi = rt_container_of(hspi, struct rthw_spi, handle);

    rt_event_send(&spi->evt_cplt, DRV_TX_CPLT_EVT_ID);
}
static void DRV_HAL_SPI_RXCpltCallback(SPI_HandleTypeDef* hspi)
{
    struct rthw_spi *spi = NULL;
    rt_err_t ret = RT_EOK;
    RT_ASSERT(hspi != RT_NULL);

    spi = rt_container_of(hspi, struct rthw_spi, handle);

    rt_event_send(&spi->evt_cplt, DRV_RX_CPLT_EVT_ID);
}
static void DRV_HAL_SPI_ErrorCallback(SPI_HandleTypeDef* hspi)
{
    struct rthw_spi *spi = NULL;
    rt_err_t ret = RT_EOK;
    RT_ASSERT(hspi != RT_NULL);

    spi = rt_container_of(hspi, struct rthw_spi, handle);
    LOG_E("dev[%s] error call", spi->config->name);
}

#ifdef BSP_SPI_USING_DMA
static void hw_spi_dma_config(struct rthw_spi *spi)
{
    if(spi->dma_flag & RT_DEVICE_FLAG_DMA_TX)
    {
        /*---TX---------------------------------------------------------------------------------------------*/
        rt_memset(&spi->dma_tx.handle, 0, sizeof(DMA_HandleTypeDef));
        spi->dma_tx.handle.Instance = spi->config->dma_tx->Instance;
        HAL_DMA_StructInit(&(spi->dma_tx.handle.Init));
        __HAL_LINKDMA(&spi->handle, hdmatx, spi->dma_tx.handle);
        spi->dma_tx.handle.Init.mChannel                   = spi->config->dma_tx->channel;
        spi->dma_tx.handle.Init.mS_Address                 = 0;/*!< Specifies Source Address.             */
        spi->dma_tx.handle.Init.mD_Address                 = 0;/*!< Specifies Destination Address.        */
        spi->dma_tx.handle.Init.mBlockSize                 = 0;
        spi->dma_tx.handle.Init.mS_TransferWidth           = (spi->handle.Init.DataSize <= SPI_DATASIZE_8BIT ? DMA_TR_WIDTH_8bits : DMA_TR_WIDTH_16bits);
        spi->dma_tx.handle.Init.mD_TransferWidth           = (spi->handle.Init.DataSize <= SPI_DATASIZE_8BIT ? DMA_TR_WIDTH_8bits : DMA_TR_WIDTH_16bits);
        spi->dma_tx.handle.Init.mSBurstLength              = 0UL;
        spi->dma_tx.handle.Init.mDBurstLength              = 0UL;/*!< [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH]*/
        spi->dma_tx.handle.Init.mSBurstLength_EN           = DMA_ENABLE;
        spi->dma_tx.handle.Init.mDBurstLength_EN           = DMA_ENABLE;
        spi->dma_tx.handle.Init.mNonPostedLastWrite_EN     = DMA_DISABLE;
        spi->dma_tx.handle.Init.mS_BurstTransactionLen     = DMA_DATA_ITEMS_4;
        spi->dma_tx.handle.Init.mD_BurstTransactionLen     = DMA_DATA_ITEMS_4;
        spi->dma_tx.handle.Init.mS_OutstandingRequestLimit = 4;
        spi->dma_tx.handle.Init.mD_OutstandingRequestLimit = 4;
        spi->dma_tx.handle.Init.mS_AddrInc                 = DMA_INCREMENTAL;
        spi->dma_tx.handle.Init.mD_AddrInc                 = DMA_FIXED;
        spi->dma_tx.handle.Init.mChannelPriority           = DMA_MIN_CHANNEL_PRIORITY;
        spi->dma_tx.handle.Init.mTransferType_FlowControl  = DMA_TT_MEM_TO_PER_DMAC;
        spi->dma_tx.handle.Init.mS_Peripheral              = spi->config->dma_tx->S_Peripheral;
        spi->dma_tx.handle.Init.mD_Peripheral              = spi->config->dma_tx->D_Peripheral;
        spi->dma_tx.handle.Init.mEnable = DMA_DISABLE;
        HAL_DMA_Init(&spi->dma_tx.handle);

        __HAL_DMA_CHX_DISABLE_IT(&spi->dma_tx.handle, DMA_CH_INT_ALL);
        __HAL_DMA_CHX_ENABLE_IT(&spi->dma_tx.handle, DMA_CH_INT_DMA_TFR_DONE);
        rt_dma_node_register(&spi->dma_tx.handle);
    }
    if(spi->dma_flag & RT_DEVICE_FLAG_DMA_RX)
    {
        /*---RX---------------------------------------------------------------------------------------------*/
        rt_memset(&spi->dma_rx.handle, 0, sizeof(DMA_HandleTypeDef));
        spi->dma_rx.handle.Instance = spi->config->dma_rx->Instance;
        HAL_DMA_StructInit(&(spi->dma_rx.handle.Init));
        __HAL_LINKDMA(&spi->handle, hdmarx, spi->dma_rx.handle);
        spi->dma_rx.handle.Init.mChannel                   = spi->config->dma_rx->channel;
        spi->dma_rx.handle.Init.mS_Address                 = 0;/*!< Specifies Source Address.             */
        spi->dma_rx.handle.Init.mD_Address                 = 0;/*!< Specifies Destination Address.        */
        spi->dma_rx.handle.Init.mBlockSize                 = 0;
        spi->dma_rx.handle.Init.mS_TransferWidth           = (spi->handle.Init.DataSize <= SPI_DATASIZE_8BIT ? DMA_TR_WIDTH_8bits : DMA_TR_WIDTH_16bits);
        spi->dma_rx.handle.Init.mD_TransferWidth           = (spi->handle.Init.DataSize <= SPI_DATASIZE_8BIT ? DMA_TR_WIDTH_8bits : DMA_TR_WIDTH_16bits);
        spi->dma_rx.handle.Init.mSBurstLength              = 0UL;
        spi->dma_rx.handle.Init.mDBurstLength              = 0UL;/*!< [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH]*/
        spi->dma_rx.handle.Init.mSBurstLength_EN           = DMA_ENABLE;
        spi->dma_rx.handle.Init.mDBurstLength_EN           = DMA_ENABLE;
        spi->dma_rx.handle.Init.mNonPostedLastWrite_EN     = DMA_DISABLE;
        spi->dma_rx.handle.Init.mS_BurstTransactionLen     = DMA_DATA_ITEMS_4;
        spi->dma_rx.handle.Init.mD_BurstTransactionLen     = DMA_DATA_ITEMS_4;
        spi->dma_rx.handle.Init.mS_OutstandingRequestLimit = 4;
        spi->dma_rx.handle.Init.mD_OutstandingRequestLimit = 4;
        spi->dma_rx.handle.Init.mS_AddrInc                 = DMA_FIXED;
        spi->dma_rx.handle.Init.mD_AddrInc                 = DMA_INCREMENTAL;
        spi->dma_rx.handle.Init.mChannelPriority           = spi->config->dma_rx->channel;
        spi->dma_rx.handle.Init.mTransferType_FlowControl  = DMA_TT_PER_TO_MEM_DMAC;
        spi->dma_rx.handle.Init.mS_Peripheral              = spi->config->dma_rx->S_Peripheral;
        spi->dma_rx.handle.Init.mD_Peripheral              = spi->config->dma_rx->D_Peripheral;
        spi->dma_rx.handle.Init.mEnable = DMA_DISABLE;
        HAL_DMA_Init(&spi->dma_rx.handle);

        __HAL_DMA_CHX_DISABLE_IT(&spi->dma_rx.handle, DMA_CH_INT_ALL);
        __HAL_DMA_CHX_ENABLE_IT(&spi->dma_rx.handle, DMA_CH_INT_DMA_TFR_DONE);
        rt_dma_node_register(&spi->dma_rx.handle);
    }
}
#endif /* BSP_SPI_USING_DMA */
static rt_err_t drv_configure(struct rt_spi_device *device, struct rt_spi_configuration *configuration)
{
    rt_err_t errcode = RT_EOK;
    struct rthw_spi *spi = NULL;
    SPI_InitTypeDef config;

    RT_ASSERT(device != RT_NULL);
    RT_ASSERT(configuration != RT_NULL);

    spi = rt_container_of(device->bus, struct rthw_spi, bus);
    RT_ASSERT(spi != RT_NULL);

    //HAL_SPI_StructInit(&spi->handle);
    /* SPI_InitTypeDef members default value */
    if(configuration->mode & RT_SPI_SLAVE)
    {
        config.Mode = SPI_MODE_SLAVE | SPI_MODE_NORMAL;
    } else {
        config.Mode = SPI_MODE_MASTER | SPI_MODE_NORMAL;
    }
    switch (configuration->data_width) {
    case 4: config.DataSize = SPI_DATASIZE_4BIT;
        break;
    case 5: config.DataSize = SPI_DATASIZE_5BIT;
        break;
    case 6: config.DataSize = SPI_DATASIZE_6BIT;
        break;
    case 7: config.DataSize = SPI_DATASIZE_7BIT;
        break;
    case 8: config.DataSize = SPI_DATASIZE_8BIT;
        break;
    case 9: config.DataSize = SPI_DATASIZE_9BIT;
        break;
    case 10: config.DataSize = SPI_DATASIZE_10BIT;
        break;
    case 11: config.DataSize = SPI_DATASIZE_11BIT;
        break;
    case 12: config.DataSize = SPI_DATASIZE_12BIT;
        break;
    case 13: config.DataSize = SPI_DATASIZE_13BIT;
        break;
    case 14: config.DataSize = SPI_DATASIZE_14BIT;
        break;
    case 15: config.DataSize = SPI_DATASIZE_15BIT;
        break;
    case 16: config.DataSize = SPI_DATASIZE_16BIT;
        break;
    default: LOG_E("not support this data width:%d", configuration->data_width);
        errcode = -RT_EINVAL;
        goto __exit;
    }
    if(configuration->mode & RT_SPI_CPOL)
    {
        config.SPO = SPI_SPO_HIGH;
    } else {
        config.SPO = SPI_SPO_LOW;
    }
    if(configuration->mode & RT_SPI_CPHA)
    {
        config.SPH = SPI_SPH_2EDGE;
    } else {
        config.SPH = SPI_SPH_1EDGE;
    }
    config.FrameFormat = SPI_FRF_MOTOROLA;
    if(spi->init_flag != 0xA5)
    {
        if(HAL_RCC_ConfigSPICLK(spi->id, configuration->max_hz, &config.CPSDVR, &config.SCR) != HAL_OK)
        {
            LOG_E("not support this max_hz:%d", configuration->max_hz);
            errcode = -RT_EINVAL;
            goto __exit;
        }

        rt_memcpy(&spi->cfg, &configuration, sizeof(struct rt_spi_configuration));
        rt_memcpy(&spi->handle.Init, &config, sizeof(SPI_InitTypeDef));
        HAL_SPI_RegisterCallback(&spi->handle, HAL_SPI_MSPINIT_CB_ID, DRV_HAL_SPI_MspInitCallback);
        HAL_SPI_Init(&spi->handle);
        HAL_SPI_RegisterCallback(&spi->handle, HAL_SPI_TX_COMPLETE_CB_ID, DRV_HAL_SPI_TXCpltCallback);
        HAL_SPI_RegisterCallback(&spi->handle, HAL_SPI_RX_COMPLETE_CB_ID, DRV_HAL_SPI_RXCpltCallback);
        HAL_SPI_RegisterCallback(&spi->handle, HAL_SPI_ERROR_CB_ID, DRV_HAL_SPI_ErrorCallback);
        ECLIC_Register_IRQ(spi->config->irq_type, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, spi->irq_handler);
#ifdef BSP_SPI_USING_DMA
        hw_spi_dma_config(spi);
#endif /* BSP_SPI_USING_DMA */
        spi->init_flag = 0xA5;
    } else {
        if(configuration->max_hz != spi->cfg.max_hz)
        {
            if(HAL_RCC_ConfigSPICLK(spi->id, configuration->max_hz, &config.CPSDVR, &config.SCR) != HAL_OK)
            {
                LOG_E("not support this max_hz:%d", configuration->max_hz);
                errcode = -RT_EINVAL;
                goto __exit;
            }
            if(spi->handle.Init.SPO != config.SPO)
            {
                spi->handle.Init.SPO = config.SPO;
                LL_SPI_SetClockPolarity(spi->handle.Instance, spi->handle.Init.SPO);
            }
            if(spi->handle.Init.SPH != config.SPH)
            {
                spi->handle.Init.SPH = config.SPH;
                LL_SPI_SetClockPhase(spi->handle.Instance, spi->handle.Init.SPH);
            }
        }
        if(spi->handle.Init.Mode != config.Mode)
        {
            spi->handle.Init.Mode = config.Mode;
            LL_SPI_SetMode(spi->handle.Instance, spi->handle.Init.Mode);
        }
        if(spi->handle.Init.DataSize != config.DataSize)
        {
            spi->handle.Init.DataSize = config.DataSize;
            LL_SPI_SetDataWidth(spi->handle.Instance, spi->handle.Init.DataSize);
#ifdef BSP_SPI_USING_DMA
            hw_spi_dma_config(spi);
#endif /* BSP_SPI_USING_DMA */
        }
        if(spi->handle.Init.CPSDVR != config.CPSDVR || spi->handle.Init.SCR != config.SCR)
        {
            spi->handle.Init.CPSDVR = config.CPSDVR;
            spi->handle.Init.SCR = config.SCR;
            LL_SPI_SetBaudRatePrescaler(spi->handle.Instance, spi->handle.Init.CPSDVR, spi->handle.Init.SCR );
        }
    }
__exit:
    return errcode;
}

static rt_ssize_t drv_xfer(struct rt_spi_device *device, struct rt_spi_message *message)
{
    rt_err_t errcode = RT_EOK;
    struct rthw_spi *spi = NULL;

    RT_ASSERT(device != RT_NULL);
    RT_ASSERT(message != RT_NULL);

    spi = rt_container_of(device->bus, struct rthw_spi, bus);
    RT_ASSERT(spi != RT_NULL);

    HAL_StatusTypeDef state;
    rt_size_t message_length, already_send_length;
    rt_uint16_t send_length;
    rt_uint8_t *recv_buf;
    rt_uint32_t recved;
    rt_uint32_t set_flag;
    const rt_uint8_t *send_buf;

    SPI_HandleTypeDef *spi_handle = &(spi->handle);

    LOG_D("%s transfer prepare and start", spi->config->name);
    LOG_D("%s sendbuf: %X, recvbuf: %X, length: %d", spi->config->name,
                                                     (uint32_t)message->send_buf,
                                                     (uint32_t)message->recv_buf, message->length);
    already_send_length = 0;
    message_length = message->length; // msg length
    send_buf = message->send_buf;
    recv_buf = message->recv_buf;
    set_flag =  (send_buf == NULL ? 0 : DRV_TX_CPLT_EVT_ID);
    set_flag |= (recv_buf == NULL ? 0 : DRV_RX_CPLT_EVT_ID);
    while (message_length)
    {
#ifdef BSP_SPI_USING_DMA
        if((spi->dma_flag & RT_DEVICE_FLAG_DMA_TX) || (spi->dma_flag & RT_DEVICE_FLAG_DMA_RX))
        {
            send_length = (message_length > 1024 ? 1024 : message_length);
            if(send_buf != NULL)
            {
                rt_memcpy(spi->psend, send_buf, send_length);
            }
            state = HAL_SPI_TransmitReceive_DMA(&spi->handle,
                                                (send_buf == NULL ? 0 : ((spi->dma_flag & RT_DEVICE_FLAG_DMA_TX) ? spi->psend : send_buf)),
                                                (recv_buf == NULL ? 0 : ((spi->dma_flag & RT_DEVICE_FLAG_DMA_RX) ? spi->precv : recv_buf)), send_length);
            if (state != HAL_OK)
            {
                LOG_E("device[%s] transfer error : %d", spi->config->name, state);
                goto __exit;
            }
            LOG_D("device[%s] transfer done", spi->config->name);
        }
        else
#endif
        {
            /* the HAL library use uint16 to save the data length */
            send_length = (message_length > 0xFFFF ? 0xFFFF : message_length);
            /* start once data exchange in it mode */
            state = HAL_SPI_TransmitReceive_IT(spi_handle, (uint8_t *)send_buf, (uint8_t *)recv_buf, send_length);
            if (state != HAL_OK)
            {
                LOG_E("device[%s] transfer error : %d", spi->config->name, state);
                goto __exit;
            }
        }
        errcode = rt_event_recv(&spi->evt_cplt, set_flag, RT_EVENT_FLAG_AND | RT_EVENT_FLAG_CLEAR,
                                                          rt_tick_from_millisecond(DRV_SPI_CMD_TIMEOUT_MS), &recved);
        if(errcode != RT_EOK)
        {
            LOG_E("device[%s] transfer timeout", spi->config->name);
            goto __exit;
        }
#ifdef BSP_SPI_USING_DMA
        if((spi->dma_flag & RT_DEVICE_FLAG_DMA_RX) && recv_buf != NULL && spi->precv != NULL)
        {
            rt_memcpy(recv_buf, spi->precv, send_length);
        }
#endif
        LOG_D("device[%s] transfer done", spi->config->name);
        already_send_length += send_length;
        message_length -= send_length;
        send_buf += (send_buf == NULL ? 0 : send_length);
        recv_buf += (recv_buf == NULL ? 0 : send_length);
    }
__exit:
    return already_send_length;
}

static const struct rt_spi_ops ops =
{
    .configure = drv_configure,
    .xfer      = drv_xfer,
};

int rt_hw_spi_init(void)
{
    rt_err_t err = RT_EOK;
    rt_size_t obj_num;
#if(defined(BSP_USING_SPI0) || \
    defined(BSP_USING_SPI1) || \
    defined(BSP_USING_SPI2) || \
    defined(BSP_USING_SPI3) || \
    defined(BSP_USING_SPI4))
    struct rthw_spi *spi = NULL;

    obj_num = sizeof(spi_obj) / sizeof(struct rthw_spi);
    rt_memset(spi_obj, 0, sizeof(spi_obj));
#ifdef BSP_SPI_USING_DMA
    spi_get_dma_config();
#endif
    for (int index = 0; index < obj_num; index++)
    {
        spi = &spi_obj[index];
        spi->id = index;
        spi->config = &spi_config[index];
        spi->irq_handler = spi_irq_handler[index];
        spi->handle.Instance = spi->config->Instance;
        rt_event_init(&spi->evt_cplt, spi->config->name, RT_IPC_FLAG_PRIO);
        /* register spi bus */
        err = rt_spi_bus_register(&spi->bus, spi->config->name, &ops);
        if(err == RT_EOK)
        {
            LOG_I("bus [%s] registered", spi->config->name);
        } else {
            LOG_E("bus [%s] register fail", spi->config->name);
            RT_ASSERT(err == RT_EOK);
        }
    }
#endif
    return RT_EOK;
}
INIT_DEVICE_EXPORT(rt_hw_spi_init);
#endif /* RT_USING_SPI */
