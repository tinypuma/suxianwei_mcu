/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-08-06     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <drv_dma.h>
#include "gc90xx.h"

#define DBG_TAG         "T.I2C"
#define DBG_LVL         DBG_INFO
#include <rtdbg.h>

static void TEST_HAL_I2C_MspInit(I2C_HandleTypeDef *hi2c)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    HAL_GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    if(hi2c->Instance == I2C0)
    {
        __HAL_RCC_I2C0_CLK_ENABLE();
        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF3;
        GPIO_InitStruct.Pin = GPIO_PIN_4 | GPIO_PIN_5;
        HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
    }
    else if(hi2c->Instance == I2C1)
    {
        __HAL_RCC_I2C1_CLK_ENABLE();
        GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF1;
        GPIO_InitStruct.Pin = GPIO_PIN_18 | GPIO_PIN_19;
        HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
    }
}
static rt_sem_t tx_done_sem = RT_NULL;
static rt_sem_t rx_done_sem = RT_NULL;
#define USE_SEM_FLAG  1
#define TEST_LENGTH     16
/* 0-Slaver TX    Master RX
 * 0-Slaver RX    Master TX
 * */
#define TEST_MODE       1

static I2C_HandleTypeDef hi2c_master;
static I2C_HandleTypeDef hi2c_slaver;
static DMA_HandleTypeDef hdma_master;
static DMA_HandleTypeDef hdma_slaver;
static void gc9005_dma_config(void);
#define RTTFLAG  1
static volatile uint8_t tx_done_flag = 0;
static volatile uint8_t rx_done_flag = 0;

static void TEST_I2C0_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();
    HAL_I2C_IRQHandler(&hi2c_master);
    /* leave interrupt */
    rt_interrupt_leave();
}
static void TEST_I2C1_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();
    HAL_I2C_IRQHandler(&hi2c_slaver);
    /* leave interrupt */
    rt_interrupt_leave();
}
static void TEST_HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
    if(hi2c->Instance == I2C0)
    {
        rt_kprintf("i2c0 err\n");
    } else {
        rt_kprintf("i2c1 err\n");
    }
    tx_done_flag = 1;
#if(USE_SEM_FLAG)
    rt_sem_release(tx_done_sem);
#endif
}
static void TEST_HAL_I2C_DMAXferCpltCallback(I2C_HandleTypeDef *hi2c)
{
    tx_done_flag = 1;
}
static void TEST_HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    LOG_I("MT");
    tx_done_flag = 1;
#if(USE_SEM_FLAG)
    rt_sem_release(tx_done_sem);
#endif
}
static void TEST_HAL_I2C_SlaverTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    LOG_I("ST");
    tx_done_flag = 1;
#if(USE_SEM_FLAG)
    rt_sem_release(tx_done_sem);
#endif
}
static void TEST_HAL_I2C_MasterRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    LOG_I("MR");
    rx_done_flag = 1;
#if(USE_SEM_FLAG)
    rt_sem_release(rx_done_sem);
#endif
}
static void TEST_HAL_I2C_SlaverRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    LOG_I("SR");
    rx_done_flag = 1;
#if(USE_SEM_FLAG)
    rt_sem_release(rx_done_sem);
#endif
}
#define Addr_Master  0x56
#define Addr_Slaver  0x57
DMA_DATA_ALIGNMENT static uint16_t TX_Buff[64] = {0x32, 0x33, 0x34, 0x35, 0x32, 0x33, 0x34, 0x35, 0x32, 0x33, 0x34, 0x35, 0x32, 0x33, 0x34, 0x35,};
DMA_DATA_ALIGNMENT static uint16_t RX_Buff[64];


static void TEST_HAL_I2C_ListenCallback(I2C_HandleTypeDef *hi2c)
{
    LOG_I("Lis");
    HAL_I2C_Slave_Transmit_DMA(&hi2c_slaver, (uint8_t *)TX_Buff, TEST_LENGTH);
}
static void gc9005_dma_config(void)
{
    DMA_HandleTypeDef *DMA_Handle;
    /*----Master RX---------------------------------------------------------------------*/
#if(TEST_MODE == 0)
    __HAL_LINKDMA(&hi2c_master, hdmarx, hdma_master);
    DMA_Handle = hi2c_master.hdmarx;
#else
    __HAL_LINKDMA(&hi2c_master, hdmatx, hdma_master);
    DMA_Handle = hi2c_master.hdmatx;
#endif
    //时钟使能...
    DMA_Handle->Instance = DMA;
    HAL_DMA_StructInit(&(DMA_Handle->Init));
    DMA_Handle->Init.mChannel                   = (uint64_t)DMA_CHANNEL0;
    DMA_Handle->Init.mS_Address                 = 0UL;/*!< Specifies Source Address.             */
    DMA_Handle->Init.mD_Address                 = 0UL;/*!< Specifies Destination Address.        */
    DMA_Handle->Init.mBlockSize                 = 0UL;/*!<[1 ~ 1024]                             */
    DMA_Handle->Init.mSBurstLength              = 0UL;
    DMA_Handle->Init.mDBurstLength              = 0UL;/*!< [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH]*/
    DMA_Handle->Init.mSBurstLength_EN           = DMA_ENABLE;
    DMA_Handle->Init.mDBurstLength_EN           = DMA_ENABLE;
    DMA_Handle->Init.mNonPostedLastWrite_EN     = DMA_DISABLE;
    DMA_Handle->Init.mChannelPriority           = DMA_MIN_CHANNEL_PRIORITY;
    DMA_Handle->Init.mS_OutstandingRequestLimit = 4;
    DMA_Handle->Init.mD_OutstandingRequestLimit = 4;
    DMA_Handle->Init.mEnable                    = DMA_DISABLE;
#if(TEST_MODE == 0)
    DMA_Handle->Init.mS_TransferWidth           = DMA_TR_WIDTH_8bits;
    DMA_Handle->Init.mD_TransferWidth           = DMA_TR_WIDTH_8bits;
    DMA_Handle->Init.mS_BurstTransactionLen     = DMA_DATA_ITEM_1;
    DMA_Handle->Init.mD_BurstTransactionLen     = DMA_DATA_ITEM_1;
    DMA_Handle->Init.mTransferType_FlowControl  = DMA_TT_PER_TO_MEM_DMAC;
    DMA_Handle->Init.mS_Peripheral              = (uint64_t)DMA_HS_I2C0_RX;
    DMA_Handle->Init.mD_Peripheral              = (uint64_t)DMA_HS_MEMORY;
    DMA_Handle->Init.mS_AddrInc                 = DMA_FIXED;
    DMA_Handle->Init.mD_AddrInc                 = DMA_INCREMENTAL;
#else
    DMA_Handle->Init.mS_TransferWidth           = DMA_TR_WIDTH_16bits;
    DMA_Handle->Init.mD_TransferWidth           = DMA_TR_WIDTH_16bits;
    DMA_Handle->Init.mS_BurstTransactionLen     = DMA_DATA_ITEMS_4;
    DMA_Handle->Init.mD_BurstTransactionLen     = DMA_DATA_ITEMS_4;
    DMA_Handle->Init.mTransferType_FlowControl  = DMA_TT_MEM_TO_PER_DMAC;
    DMA_Handle->Init.mS_Peripheral              = (uint64_t)DMA_HS_MEMORY;
    DMA_Handle->Init.mD_Peripheral              = (uint64_t)DMA_HS_I2C0_TX;
    DMA_Handle->Init.mS_AddrInc                 = DMA_INCREMENTAL;
    DMA_Handle->Init.mD_AddrInc                 = DMA_FIXED;
#endif

    __HAL_DMA_CHX_DISABLE_IT(DMA_Handle, DMA_CH_INT_ALL);
    __HAL_DMA_CHX_ENABLE_IT(DMA_Handle, DMA_CH_INT_DMA_TFR_DONE);
    if (HAL_DMA_Init(DMA_Handle) != HAL_OK)
    {
        RT_ASSERT(0);
    }
    rt_dma_node_register(DMA_Handle);
    /*----Slaver TX---------------------------------------------------------------------*/
#if(TEST_MODE == 0)
    __HAL_LINKDMA(&hi2c_slaver, hdmatx, hdma_slaver);
    DMA_Handle = hi2c_slaver.hdmatx;
#else
    __HAL_LINKDMA(&hi2c_slaver, hdmarx, hdma_slaver);
    DMA_Handle = hi2c_slaver.hdmarx;
#endif
    //时钟使能...
    DMA_Handle->Instance = DMA;
    HAL_DMA_StructInit(&(DMA_Handle->Init));
    DMA_Handle->Init.mChannel                   = (uint64_t)DMA_CHANNEL1;
    DMA_Handle->Init.mS_Address                 = 0UL;/*!< Specifies Source Address.             */
    DMA_Handle->Init.mD_Address                 = 0UL;/*!< Specifies Destination Address.        */
    DMA_Handle->Init.mBlockSize                 = 0UL;/*!<[1 ~ 1024]                             */
    DMA_Handle->Init.mSBurstLength              = 0UL;
    DMA_Handle->Init.mDBurstLength              = 0UL;/*!< [0 ~ DMAX_CHx_MAX_AMBA_BURST_LENGTH]*/
    DMA_Handle->Init.mSBurstLength_EN           = DMA_ENABLE;
    DMA_Handle->Init.mDBurstLength_EN           = DMA_ENABLE;
    DMA_Handle->Init.mNonPostedLastWrite_EN     = DMA_DISABLE;
    DMA_Handle->Init.mChannelPriority           = DMA_MIN_CHANNEL_PRIORITY;
    DMA_Handle->Init.mS_OutstandingRequestLimit = 4;
    DMA_Handle->Init.mD_OutstandingRequestLimit = 4;
    DMA_Handle->Init.mEnable                    = DMA_DISABLE;
#if(TEST_MODE == 0)
    DMA_Handle->Init.mS_TransferWidth           = DMA_TR_WIDTH_16bits;
    DMA_Handle->Init.mD_TransferWidth           = DMA_TR_WIDTH_16bits;
    DMA_Handle->Init.mS_BurstTransactionLen     = DMA_DATA_ITEMS_4;
    DMA_Handle->Init.mD_BurstTransactionLen     = DMA_DATA_ITEMS_4;
    DMA_Handle->Init.mTransferType_FlowControl  = DMA_TT_MEM_TO_PER_DMAC;
    DMA_Handle->Init.mS_Peripheral              = (uint64_t)DMA_HS_MEMORY;
    DMA_Handle->Init.mD_Peripheral              = (uint64_t)DMA_HS_I2C1_TX;
    DMA_Handle->Init.mS_AddrInc                 = DMA_INCREMENTAL;
    DMA_Handle->Init.mD_AddrInc                 = DMA_FIXED;
#else
    DMA_Handle->Init.mS_TransferWidth           = DMA_TR_WIDTH_8bits;
    DMA_Handle->Init.mD_TransferWidth           = DMA_TR_WIDTH_8bits;
    DMA_Handle->Init.mS_BurstTransactionLen     = DMA_DATA_ITEM_1;
    DMA_Handle->Init.mD_BurstTransactionLen     = DMA_DATA_ITEM_1;
    DMA_Handle->Init.mTransferType_FlowControl  = DMA_TT_PER_TO_MEM_DMAC;
    DMA_Handle->Init.mS_Peripheral              = (uint64_t)DMA_HS_I2C1_RX;
    DMA_Handle->Init.mD_Peripheral              = (uint64_t)DMA_HS_MEMORY;
    DMA_Handle->Init.mS_AddrInc                 = DMA_FIXED;
    DMA_Handle->Init.mD_AddrInc                 = DMA_INCREMENTAL;
#endif

    __HAL_DMA_CHX_DISABLE_IT(DMA_Handle, DMA_CH_INT_ALL);
    __HAL_DMA_CHX_ENABLE_IT(DMA_Handle, DMA_CH_INT_DMA_TFR_DONE);
    if (HAL_DMA_Init(DMA_Handle) != HAL_OK)
    {
        RT_ASSERT(0);
    }
    rt_dma_node_register(DMA_Handle);
}

int test_i2c_dma(int argc, char *argv[])
{
    tx_done_sem = rt_sem_create("txsem", 0, RT_IPC_FLAG_PRIO);
    rx_done_sem = rt_sem_create("rxsem", 0, RT_IPC_FLAG_PRIO);
    rt_err_t result = 0;
    /*----Master------------------------------------------------------------------------------------*/
    hi2c_master.Instance = I2C0;
    HAL_I2C_StructInit(&hi2c_master);
    hi2c_master.Init.tx_fifo_depth = BSP_I2C_TX_FIFO_DEPTH;
    hi2c_master.Init.rx_fifo_depth = 0;
    hi2c_master.Init.OwnAddress1 = Addr_Master;
    hi2c_master.Init.OwnAddress2 = Addr_Master;
    HAL_I2C_RegisterCallback(&hi2c_master, HAL_I2C_MSPINIT_CB_ID, TEST_HAL_I2C_MspInit);
    HAL_I2C_Init(&hi2c_master);
    HAL_I2C_RegisterCallback(&hi2c_master, HAL_I2C_MASTER_TX_COMPLETE_CB_ID, TEST_HAL_I2C_MasterTxCpltCallback);
    HAL_I2C_RegisterCallback(&hi2c_master, HAL_I2C_SLAVE_TX_COMPLETE_CB_ID, TEST_HAL_I2C_SlaverTxCpltCallback);
    HAL_I2C_RegisterCallback(&hi2c_master, HAL_I2C_MASTER_RX_COMPLETE_CB_ID, TEST_HAL_I2C_MasterRxCpltCallback);
    HAL_I2C_RegisterCallback(&hi2c_master, HAL_I2C_SLAVE_RX_COMPLETE_CB_ID, TEST_HAL_I2C_SlaverRxCpltCallback);
    HAL_I2C_RegisterCallback(&hi2c_master, HAL_I2C_ERROR_CB_ID, TEST_HAL_I2C_ErrorCallback);
    HAL_I2C_RegisterCallback(&hi2c_master, HAL_I2C_LISTEN_COMPLETE_CB_ID, TEST_HAL_I2C_ListenCallback);

    /*----Slaver------------------------------------------------------------------------------------*/
    hi2c_slaver.Instance = I2C1;
    HAL_I2C_StructInit(&hi2c_slaver);
    hi2c_slaver.Init.tx_fifo_depth = BSP_I2C_TX_FIFO_DEPTH;
    hi2c_slaver.Init.rx_fifo_depth = 0;
    hi2c_slaver.Init.OwnAddress1 = Addr_Slaver;
    hi2c_slaver.Init.OwnAddress2 = Addr_Slaver;
    HAL_I2C_RegisterCallback(&hi2c_slaver, HAL_I2C_MSPINIT_CB_ID, TEST_HAL_I2C_MspInit);
    HAL_I2C_Init(&hi2c_slaver);
    HAL_I2C_RegisterCallback(&hi2c_slaver, HAL_I2C_MASTER_TX_COMPLETE_CB_ID, TEST_HAL_I2C_MasterTxCpltCallback);
    HAL_I2C_RegisterCallback(&hi2c_slaver, HAL_I2C_SLAVE_TX_COMPLETE_CB_ID, TEST_HAL_I2C_SlaverTxCpltCallback);
    HAL_I2C_RegisterCallback(&hi2c_slaver, HAL_I2C_MASTER_RX_COMPLETE_CB_ID, TEST_HAL_I2C_MasterRxCpltCallback);
    HAL_I2C_RegisterCallback(&hi2c_slaver, HAL_I2C_SLAVE_RX_COMPLETE_CB_ID, TEST_HAL_I2C_SlaverRxCpltCallback);
    HAL_I2C_RegisterCallback(&hi2c_slaver, HAL_I2C_ERROR_CB_ID, TEST_HAL_I2C_ErrorCallback);
    HAL_I2C_RegisterCallback(&hi2c_slaver, HAL_I2C_LISTEN_COMPLETE_CB_ID, TEST_HAL_I2C_ListenCallback);


    gc9005_dma_config();
    ECLIC_Register_IRQ(I2C0_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, TEST_I2C0_IRQHandler);
    ECLIC_Register_IRQ(I2C1_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, TEST_I2C1_IRQHandler);

    while(1)
    {
        LOG_I("start");
        for (int i = 0; i < TEST_LENGTH; ++i) {
            TX_Buff[i] = i & 0xFF;
            RX_Buff[i] = 0;
        }
#if(TEST_MODE == 0)
        HAL_I2C_Slave_Transmit_DMA(&hi2c_slaver, (uint8_t *)TX_Buff, TEST_LENGTH);
        HAL_I2C_Master_Receive_DMA(&hi2c_master, Addr_Slaver, (uint8_t *)RX_Buff, TEST_LENGTH);
#else
        HAL_I2C_Slave_Receive_DMA(&hi2c_slaver, (uint8_t *)RX_Buff, TEST_LENGTH);
        HAL_I2C_Master_Transmit_DMA(&hi2c_master, Addr_Slaver, (uint8_t *)TX_Buff, TEST_LENGTH);
#endif
        rt_sem_take(tx_done_sem, RT_WAITING_FOREVER);
        rt_sem_take(rx_done_sem, RT_WAITING_FOREVER);
        LOG_I("done");
        for (int i = 0; i < TEST_LENGTH; ++i) {
            rt_kprintf("%04x, ", RX_Buff[i]);
        }
        rt_kprintf("\r\n");
    }
    return 0;
}
MSH_CMD_EXPORT(test_i2c_dma, test i2c in mode dma.);
