/*
 * Copyright (c) 2006-2021, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-08     huyt         the first version
 */
#include "drv_audio.h"

#ifdef RT_USING_AUDIO

#define DBG_TAG     "drv.audio"
#define DBG_LVL     DRV_AUDIO_DEBUG_LVL
#include <rtdbg.h>

#if(!defined(BSP_USING_AUDIO))
    #error "Please define BSP_USING_AUDIO"
#endif

/* gc90xx audio config class */
struct rthw_audio_config
{
    const char *name;
    I2S_TypeDef *Instance;
    IRQn_Type irq_type;
#ifdef BSP_AUDIO_USE_HARD_CODEC
    CODEC_TypeDef *Instance_codec;
#if(defined BSP_AUDIO_USING_EN_PIN)
    struct rthw_pin_config pin_en;
#endif /* BSP_AUDIO_USING_EN_PIN */
#endif /* BSP_AUDIO_USE_HARD_CODEC */
#ifdef BSP_AUDIO_USING_DMA
    struct dma_config *dma_rx;      // RX DMA配置信息
    struct dma_config *dma_tx;      // TX DMA配置信息
#endif /* BSP_AUDIO_USING_DMA */
    struct rthw_pin_config pin_clk;
    struct rthw_pin_config pin_ws;
    struct rthw_pin_config pin_data;
};

struct sound
{
    struct rt_audio_configure replay_config;
    int volume;
    __attribute__((aligned(CACHE_LINE_SIZE))) rt_uint8_t tx_fifo[DRV_I2S_TX_DMA_FIFO_SIZE];
};

/* gc90xx audio dirver class */
struct rthw_audio
{
    struct rt_audio_device audio;    // RTThread audio组件设备对象
    I2S_HandleTypeDef handle;        // HAL 库外设 I2S 句柄对象
#ifdef BSP_AUDIO_USE_HARD_CODEC
    CODEC_HandleTypeDef hcodec;
#endif
    struct rthw_audio_config *config;// 配置信息指针
    struct sound sound;
#ifdef BSP_AUDIO_USING_DMA
    struct
    {
        DMA_HandleTypeDef handle;   // HAL 库外设 DMA 句柄对象
    } dma_rx;
    struct
    {
        DMA_HandleTypeDef handle;   // HAL 库外设 DMA 句柄对象
    } dma_tx;
#endif
    rt_uint16_t dma_flag;
    rt_uint16_t dma_stop_flag;
    void *irq_handler;
};

enum
{
#ifdef BSP_USING_AUDIO
    I2S0_INDEX,
#endif
};
static struct rthw_audio_config audio_config[] =
{
#ifdef BSP_USING_AUDIO
    I2S0_CONFIG,
#endif
};
struct rthw_audio audio_obj[sizeof(audio_config) / sizeof(struct rthw_audio_config)] = {0};

static void DRV_I2S_IRQHandler(void)
{
    rt_interrupt_enter();

    HAL_I2S_IRQHandler(&audio_obj[I2S0_INDEX].handle);

    rt_interrupt_leave();
}
/* gc90xx i2s irq handler array */
static void *i2s_irq_handler[] =
{
#ifdef BSP_USING_AUDIO
    DRV_I2S_IRQHandler,
#endif
};
static void I2S_Freq_Config(I2S_HandleTypeDef *hi2s)
{
    // clock is set by rcc
    uint32_t byte_cycles = 0;
    /* configuration of prescaler */
    if(hi2s->Init.DataFormat == I2S_WSS_CLOCK_CYCLES_16)
    {
        byte_cycles = 16;
    }
    else if(hi2s->Init.DataFormat == I2S_WSS_CLOCK_CYCLES_24)
    {
        byte_cycles = 24;
    }
    else if(hi2s->Init.DataFormat == I2S_WSS_CLOCK_CYCLES_32)
    {
        byte_cycles = 32;
    }
    HAL_RCC_ConfigI2SCLK(hi2s->Init.AudioFreq, byte_cycles);
}
static void DRV_HAL_I2S_MspInitCallback(I2S_HandleTypeDef *hi2s)
{
    struct rthw_audio *audio = NULL;
    rt_err_t ret = RT_EOK;
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_TypeDef *port = NULL;
    uint32_t pin = 0;

    audio = rt_container_of(hi2s, struct rthw_audio, handle);

    HAL_GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

    // clk pin
#ifdef BSP_AUDIO_USING_BCLK_PIN
    ret = get_pin_by_name(audio->config->pin_clk.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
    GPIO_InitStruct.Alternate = (uint32_t)(audio->config->pin_clk.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);
#endif /* BSP_AUDIO_USING_BCLK_PIN */

    // ws pin
#ifdef BSP_AUDIO_USING_WS_PIN
    ret = get_pin_by_name(audio->config->pin_ws.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
    GPIO_InitStruct.Alternate = (uint32_t)(audio->config->pin_ws.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);
#endif /* BSP_AUDIO_USING_WS_PIN */

    // data pin
#ifdef BSP_AUDIO_USING_SD0_PIN
    ret = get_pin_by_name(audio->config->pin_data.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
    GPIO_InitStruct.Alternate = (uint32_t)(audio->config->pin_data.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);
#endif /* BSP_AUDIO_USING_SD0_PIN */

    // en pin
#if (defined BSP_AUDIO_USE_HARD_CODEC)
#if (defined BSP_AUDIO_USING_EN_PIN)
    ret = get_pin_by_name(audio->config->pin_en.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Alternate = GPIO_AF0;
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);
    HAL_GPIO_WritePin(port, GPIO_InitStruct.Pin, GPIO_PIN_RESET);
#endif /* BSP_AUDIO_USING_EN_PIN */
#endif /* BSP_AUDIO_USE_HARD_CODEC */
    I2S_Freq_Config(hi2s);
}
static void DRV_HAL_I2S_TxCpltCallback(I2S_HandleTypeDef *hi2s)
{
    struct rthw_audio *audio = rt_container_of(hi2s, struct rthw_audio, handle);
    if(audio->dma_stop_flag == 0)
    {
        rt_audio_tx_complete(&audio->audio);
    }
}
static void DRV_HAL_I2S_RxCpltCallback(I2S_HandleTypeDef *hi2s)
{
    struct rthw_audio *audio = rt_container_of(hi2s, struct rthw_audio, handle);
    rt_audio_rx_done(&audio->audio, 0, 0);
}

static void hw_audio_get_dma_config(void)
{
#ifdef BSP_USING_AUDIO
    audio_obj[I2S0_INDEX].dma_flag = 0;
#ifdef BSP_AUDIO_TX_USING_DMA
    audio_obj[I2S0_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_TX;
    static struct dma_config i2s0_dma_tx = AUDIO_DMA_TX_CONFIG;
    audio_config[I2S0_INDEX].dma_tx = &i2s0_dma_tx;
#endif
#ifdef BSP_AUDIO_RX0_USING_DMA
    audio_obj[I2S0_INDEX].dma_flag |= RT_DEVICE_FLAG_DMA_RX;
    static struct dma_config i2s0_dma_rx = AUDIO_DMA_RX0_CONFIG;
    audio_config[I2S0_INDEX].dma_rx = &i2s0_dma_rx;
#endif
#endif /* BSP_USING_AUDIO */
}

#ifdef BSP_AUDIO_USING_DMA
static void hw_audio_dma_config(struct rthw_audio *audio)
{
    I2S_HandleTypeDef *hi2s = &audio->handle;
    DMA_HandleTypeDef *DMA_Handle;
    struct dma_config *dma_config;

    //时钟使能...
    if (RT_DEVICE_FLAG_DMA_RX == audio->dma_flag)
    {
        __HAL_LINKDMA(hi2s, hdmarx, audio->dma_rx.handle);
    }
    if (RT_DEVICE_FLAG_DMA_TX & audio->dma_flag)
    {
        DMA_Handle = &audio->dma_tx.handle;
        dma_config = audio->config->dma_tx;
        __HAL_LINKDMA(hi2s, hdmatx, audio->dma_tx.handle);
    }
    else {
        return;
    }
    DMA_Handle->Instance = dma_config->Instance;
    HAL_DMA_StructInit(&(DMA_Handle->Init));
    DMA_Handle->Init.mChannel                   = (uint64_t)dma_config->channel;
    DMA_Handle->Init.mS_Address                 = 0UL;/*!< Specifies Source Address.             */
    DMA_Handle->Init.mD_Address                 = 0;/*!< Specifies Destination Address.        */
    DMA_Handle->Init.mBlockSize                 = 0UL;/*!<[1 ~ 1024]                             */
    DMA_Handle->Init.mS_TransferWidth           = DMA_TR_WIDTH_16bits;
    DMA_Handle->Init.mD_TransferWidth           = DMA_TR_WIDTH_16bits;
    DMA_Handle->Init.mS_BurstTransactionLen     = DMA_DATA_ITEMS_4;
    DMA_Handle->Init.mD_BurstTransactionLen     = DMA_DATA_ITEMS_4;
    DMA_Handle->Init.mSBurstLength              = 0UL;
    DMA_Handle->Init.mDBurstLength              = 0UL;/*!< [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH]*/
    DMA_Handle->Init.mSBurstLength_EN           = DMA_ENABLE;
    DMA_Handle->Init.mDBurstLength_EN           = DMA_ENABLE;
    DMA_Handle->Init.mNonPostedLastWrite_EN     = DMA_DISABLE;
    DMA_Handle->Init.mChannelPriority           = DMA_MIN_CHANNEL_PRIORITY;
    DMA_Handle->Init.mS_Peripheral              = (uint64_t)dma_config->S_Peripheral;
    DMA_Handle->Init.mD_Peripheral              = (uint64_t)dma_config->D_Peripheral;
    DMA_Handle->Init.mS_OutstandingRequestLimit = 4;
    DMA_Handle->Init.mD_OutstandingRequestLimit = 4;
    DMA_Handle->Init.mEnable                    = DMA_DISABLE;

    DMA_Handle->Init.mS_AddrInc         = DMA_INCREMENTAL;
    DMA_Handle->Init.mD_AddrInc         = DMA_FIXED;
    DMA_Handle->Init.mTransferType_FlowControl = DMA_TT_MEM_TO_PER_DMAC;

    __HAL_DMA_CHX_DISABLE_IT(DMA_Handle, DMA_CH_INT_ALL);
    __HAL_DMA_CHX_ENABLE_IT(DMA_Handle, DMA_CH_INT_DMA_TFR_DONE);

    if (HAL_DMA_Init(DMA_Handle) != HAL_OK)
    {
        RT_ASSERT(0);
    }
    rt_dma_node_register(DMA_Handle);
}
#endif /* BSP_AUDIO_USING_DMA */

static rt_err_t hw_audio_set_conf_samplerate(struct rthw_audio *audio, int samplerate)
{
    if(samplerate < I2S_AUDIOFREQ_8K || I2S_AUDIOFREQ_96K < samplerate)
    {
        LOG_E("not support %d hz", samplerate);
        return -RT_EINVAL;
    }
    audio->handle.Init.AudioFreq = samplerate;
    LOG_D("config sample rate: %d hz", audio->handle.Init.AudioFreq);
    return RT_EOK;
}
static rt_err_t hw_audio_set_conf_samplebits(struct rthw_audio *audio, int samplebits)
{
    if(samplebits == 12) {
        audio->handle.Init.RxResolution = I2S_WLEN_RESOLUTION_12_BIT;
        audio->handle.Init.TxResolution = I2S_WLEN_RESOLUTION_12_BIT;
    } else if(samplebits == 16) {
        audio->handle.Init.RxResolution = I2S_WLEN_RESOLUTION_16_BIT;
        audio->handle.Init.TxResolution = I2S_WLEN_RESOLUTION_16_BIT;
    } else if(samplebits == 20) {
        audio->handle.Init.RxResolution = I2S_WLEN_RESOLUTION_20_BIT;
        audio->handle.Init.TxResolution = I2S_WLEN_RESOLUTION_20_BIT;
    } else if(samplebits == 24) {
        audio->handle.Init.RxResolution = I2S_WLEN_RESOLUTION_24_BIT;
        audio->handle.Init.TxResolution = I2S_WLEN_RESOLUTION_24_BIT;
    } else if(samplebits == 32) {
        audio->handle.Init.RxResolution = I2S_WLEN_RESOLUTION_32_BIT;
        audio->handle.Init.TxResolution = I2S_WLEN_RESOLUTION_32_BIT;
    } else {
        LOG_E("config samplebits err");
    }
    LOG_D("config sample bits:%d", samplebits);
    return RT_EOK;
}

static rt_err_t drv_audio_getcaps(struct rt_audio_device *audio, struct rt_audio_caps *caps)
{
    rt_err_t ret = RT_EOK;
    struct sound *sound = RT_NULL;

    RT_ASSERT(audio != RT_NULL);
    sound = (struct sound *)audio->parent.user_data; (void)sound;

    switch(caps->main_type)
    {
    case AUDIO_TYPE_QUERY:
    {
        switch (caps->sub_type)
        {
        case AUDIO_TYPE_QUERY:
            caps->udata.mask = AUDIO_TYPE_OUTPUT | AUDIO_TYPE_MIXER;
            break;
        default:
            ret = -RT_ERROR;
            break;
        }
        break;
    }
    case AUDIO_TYPE_OUTPUT:
    {
        switch(caps->sub_type)
        {
        case AUDIO_DSP_PARAM:
            caps->udata.config.channels   = sound->replay_config.channels;
            caps->udata.config.samplebits = sound->replay_config.samplebits;
            caps->udata.config.samplerate = sound->replay_config.samplerate;
            break;
        default:
            ret = -RT_ERROR;
            break;
        }
        break;
    }
    case AUDIO_TYPE_MIXER:
    {
        switch (caps->sub_type)
        {
        case AUDIO_MIXER_QUERY:
            caps->udata.mask = AUDIO_MIXER_VOLUME | AUDIO_MIXER_LINE;
            break;
        case AUDIO_MIXER_VOLUME:
            caps->udata.value = sound->volume;
            break;
        case AUDIO_MIXER_LINE:
            break;
        default:
            ret = -RT_ERROR;
            break;
        }
        break;
    }
    default:
        ret = -RT_ERROR;
        break;
    }
    return ret;
}

static rt_err_t drv_audio_configure(struct rt_audio_device *audio_dev, struct rt_audio_caps *caps)
{
    rt_err_t ret = RT_EOK;
    struct rthw_audio *audio = RT_NULL;
    struct sound *sound = RT_NULL;

    RT_ASSERT(audio_dev != RT_NULL);
    RT_ASSERT(caps != RT_NULL);

    audio = rt_container_of(audio_dev, struct rthw_audio, audio);

    sound = &audio->sound;
    switch(caps->main_type)
    {
    case AUDIO_TYPE_MIXER: // 混合模式 输入+输出
    {
        switch(caps->sub_type)
        {
        case AUDIO_MIXER_VOLUME:
        {
            int volume = caps->udata.value;
            LOG_D("set audio volume = %d", volume);
#ifdef BSP_AUDIO_USE_HARD_CODEC
            HAL_CODEC_SetVolume(&audio->hcodec, volume);
#endif
            break;
        }
        default:ret = -RT_ERROR;
            break;
        }
        break;
    }
    case AUDIO_TYPE_OUTPUT: // 输出
    {
        switch(caps->sub_type)
        {
        case AUDIO_DSP_PARAM:
        {
            sound->replay_config.samplerate = caps->udata.config.samplerate;
            sound->replay_config.channels = caps->udata.config.channels;
            sound->replay_config.samplebits = caps->udata.config.samplebits;
            hw_audio_set_conf_samplerate(audio, sound->replay_config.samplerate);
            hw_audio_set_conf_samplebits(audio, sound->replay_config.samplebits);
            I2S_Freq_Config(&audio->handle);
            if(HAL_I2S_Init(&audio->handle) != HAL_OK)
            {
                LOG_E("set param, samplerate = %d, channels = %d, samplebits = %d, err!",
                        sound->replay_config.samplerate,
                        sound->replay_config.channels,
                        sound->replay_config.samplebits);
                return -RT_ERROR;
            }
            LOG_D("set param, samplerate = %d, channels = %d, samplebits = %d",
                    sound->replay_config.samplerate,
                    sound->replay_config.channels,
                    sound->replay_config.samplebits);
            break;
        }
        case AUDIO_DSP_SAMPLERATE:
        {
            sound->replay_config.samplerate = caps->udata.config.samplerate;
            hw_audio_set_conf_samplerate(audio, sound->replay_config.samplerate);
            I2S_Freq_Config(&audio->handle);
            if(HAL_I2S_Init(&audio->handle) != HAL_OK)
            {
                LOG_E("set samplerate = %d, err!", sound->replay_config.samplerate);
                return -RT_ERROR;
            }
            LOG_D("set samplerate = %d", sound->replay_config.samplerate);
            break;
        }
        case AUDIO_DSP_CHANNELS:
        {
            sound->replay_config.channels = caps->udata.config.channels;
            LOG_D("set channels = %d", sound->replay_config.channels);
            break;
        }
        case AUDIO_DSP_SAMPLEBITS:
        {
            sound->replay_config.samplebits = caps->udata.config.samplebits;
            hw_audio_set_conf_samplebits(audio, sound->replay_config.samplebits);
            I2S_Freq_Config(&audio->handle);
            if(HAL_I2S_Init(&audio->handle) != HAL_OK)
            {
                LOG_E("set samplebits = %d, err!", sound->replay_config.samplebits);
                return -RT_ERROR;
            }
            LOG_D("set samplebits = %d", sound->replay_config.samplebits);
            break;
        }
        default: break;
        }
        break;
    }
    default: break;
    }
    return ret;
}

static rt_err_t drv_audio_init(struct rt_audio_device *audio_dev)
{
    struct rthw_audio *audio = RT_NULL;
    struct sound *sound = RT_NULL;

    LOG_D("audio init");
    RT_ASSERT(audio_dev != RT_NULL);

    audio = rt_container_of(audio_dev, struct rthw_audio, audio);

    sound = &audio->sound;
#ifdef BSP_AUDIO_USE_HARD_CODEC
    HAL_CODEC_StructInit(&audio->hcodec);
    HAL_CODEC_Init(&audio->hcodec);
    HAL_CODEC_SetVolume(&audio->hcodec, 50);
    //close mute
    __HAL_CODEC_DAC_Data_Mute_Enable(&audio->hcodec);
#endif

    HAL_I2S_StructInit(&audio->handle.Init);
#ifdef BSP_AUDIO_USING_DMA
    audio->handle.Init.RxTriggerLevel = I2S_TRIGGER_LEVEL_1;
    audio->handle.Init.TxTriggerLevel = I2S_TRIGGER_LEVEL_8;
#else
    audio->handle.Init.RxTriggerLevel = I2S_TRIGGER_LEVEL_1;
    audio->handle.Init.TxTriggerLevel = I2S_TRIGGER_LEVEL_1;
#endif
    audio->handle.Init.AudioFreq = I2S_AUDIOFREQ_96K;
    HAL_I2S_RegisterCallback(&audio->handle, HAL_I2S_MSPINIT_CB_ID, DRV_HAL_I2S_MspInitCallback);
    if(HAL_I2S_Init(&audio->handle) != HAL_OK)
    {
        return -RT_ERROR;
    }
    HAL_I2S_RegisterCallback(&audio->handle, HAL_I2S_TX_COMPLETE_CB_ID, DRV_HAL_I2S_TxCpltCallback);
    HAL_I2S_RegisterCallback(&audio->handle, HAL_I2S_RX_COMPLETE_CB_ID, DRV_HAL_I2S_RxCpltCallback);
    ECLIC_Register_IRQ(audio->config->irq_type, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, audio->irq_handler);

#ifdef BSP_AUDIO_USING_DMA
    hw_audio_dma_config(audio);
#endif
    return RT_EOK;
}

/* 启动dma 和 关mute 相关的处理 */
static rt_err_t drv_audio_start(struct rt_audio_device *audio_dev, int stream)
{
    rt_err_t ret = RT_EOK;
    struct sound *sound = RT_NULL;
    struct rthw_audio *audio = RT_NULL;

    RT_ASSERT(audio_dev != RT_NULL);
    audio = rt_container_of(audio_dev, struct rthw_audio, audio);
    sound = &audio->sound;
    LOG_I("audio start, stream:%d.", stream);
    if(stream == AUDIO_STREAM_REPLAY)
    {
#ifdef BSP_AUDIO_USE_HARD_CODEC
        //open mute
        __HAL_CODEC_DAC_Data_Mute_Disable(&audio->hcodec);
#endif /* BSP_AUDIO_USE_HARD_CODEC */
        audio->dma_stop_flag = 0;
        rt_audio_tx_complete(audio_dev);
    }
    return ret;
}

/* 关闭 dma 和 开mute 相关的处理的 */
static rt_err_t drv_audio_stop(struct rt_audio_device *audio_dev, int stream)
{
    rt_err_t ret = RT_EOK;
    struct sound *sound = RT_NULL;
    struct rthw_audio *audio = RT_NULL;
    LOG_I("audio stop");

    RT_ASSERT(audio_dev != RT_NULL);
    audio = rt_container_of(audio_dev, struct rthw_audio, audio);
    sound = &audio->sound;
    if(stream == AUDIO_STREAM_REPLAY)
    {
#ifdef BSP_AUDIO_USE_HARD_CODEC
        //close mute
        __HAL_CODEC_DAC_Data_Mute_Enable(&audio->hcodec);
#endif /* BSP_AUDIO_USE_HARD_CODEC */
#ifdef BSP_AUDIO_TX_USING_DMA
        //stop DMA
        //HAL_I2S_DMAStop(&audio->handle);
        audio->dma_stop_flag = 1;
#else
        __HAL_I2S_CHX_TX_DISABLE(&audio->handle, audio->handle.Init.Channel);
        /* Disable TXE and ERR interrupt */
        __HAL_I2S_CHX_DISABLE_IT(&audio->handle, audio->handle.Init.Channel, I2S_IT_TXFEM);
        audio->handle.State &= ~HAL_I2S_STATE_BUSY_TX;
#endif /* BSP_AUDIO_TX_USING_DMA */
    }
    return ret;
}
rt_ssize_t drv_audio_transmit(struct rt_audio_device *audio_dev, const void *wb, void *rb, rt_size_t size)
{
    rt_err_t ret = RT_EOK;
    struct sound *sound = RT_NULL;
    struct rthw_audio *audio = RT_NULL;

    RT_ASSERT(audio_dev != RT_NULL);
    RT_ASSERT(wb != RT_NULL);
    RT_ASSERT(size != 0);
    audio = rt_container_of(audio_dev, struct rthw_audio, audio);
    sound = &audio->sound;

#ifdef BSP_AUDIO_TX_USING_DMA
    if(HAL_I2S_Transmit_DMA(&audio->handle, (uint8_t *)wb, size) != HAL_OK)
#else
    if(HAL_I2S_Transmit_IT(&audio->handle, (uint8_t *)wb, size) != HAL_OK)
#endif
    {
        LOG_E("transmit fail");
        return 0;
    }
    LOG_D("transmit size:%d", size);
    return size;
}

static void drv_audio_buffer_info(struct rt_audio_device *audio_dev, struct rt_audio_buf_info *info)
{
    rt_err_t ret = RT_EOK;
    struct sound *sound = RT_NULL;
    struct rthw_audio *audio = RT_NULL;

    RT_ASSERT(audio_dev != RT_NULL);
    RT_ASSERT(info != RT_NULL);
    audio = rt_container_of(audio_dev, struct rthw_audio, audio);
    sound = &audio->sound;

    /**
     *               TX_FIFO
     * +----------------+----------------+
     * |     block1     |     block2     |
     * +----------------+----------------+
     *  \  block_size  /
     */
    info->buffer      = sound->tx_fifo;
    info->total_size  = DRV_I2S_TX_DMA_FIFO_SIZE;
    info->block_size  = DRV_I2S_TX_DMA_FIFO_SIZE;
    info->block_count = 1;
}

static struct rt_audio_ops ops =
{
    .getcaps     = drv_audio_getcaps,
    .configure   = drv_audio_configure,
    .init        = drv_audio_init,
    .start       = drv_audio_start,
    .stop        = drv_audio_stop,
    .transmit    = drv_audio_transmit,
    .buffer_info = drv_audio_buffer_info,
};

static int rt_hw_audio_init(void)
{
#if(defined BSP_USING_AUDIO)
    rt_size_t obj_num;
    rt_err_t result = 0;
    struct rthw_audio *audio = NULL;
    struct rt_audio_configure replay_config = RT_AUDIO_CONFIG_DEFAULT;

    obj_num = sizeof(audio_obj) / sizeof(struct rthw_audio);
    rt_memset(audio_obj, 0, sizeof(audio_obj));

    hw_audio_get_dma_config();
    for (int index = 0; index < obj_num; index++)
    {
        audio = &audio_obj[index];
        /* init audio object */
        audio->config = &audio_config[index];
        audio->irq_handler = i2s_irq_handler[index];
        audio->handle.Instance = audio->config->Instance;
#ifdef BSP_AUDIO_USE_HARD_CODEC
        audio->hcodec.Instance = audio->config->Instance_codec;
#endif
        audio->audio.ops = &ops;
        rt_memcpy(&audio->sound.replay_config, &replay_config, sizeof(struct rt_audio_configure));

        /* register AUDIO device */
        result = rt_audio_register(&audio->audio,
                                    audio->config->name,
                                    RT_DEVICE_FLAG_WRONLY |
                                    RT_DEVICE_FLAG_INT_RX |
                                    RT_DEVICE_FLAG_INT_TX |
                                    audio->dma_flag,
                                    audio);
        RT_ASSERT(result == RT_EOK);
        LOG_I("device [%s] registered", audio->config->name);
    }
#endif /* BSP_USING_AUDIO */
    return RT_EOK;
}
INIT_DEVICE_EXPORT(rt_hw_audio_init);

#endif /* RT_USING_AUDIO */
