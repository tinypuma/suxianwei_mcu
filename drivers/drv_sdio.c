/*
 * Copyright (c) 2006-2018, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-11-24     huyt         the first version
 */
#include "drv_sdio.h"

#ifdef RT_USING_SDIO

#define DBG_TAG         "drv.sdio"
#define DBG_LVL         DRV_SDIO_DEBUG_LVL
#include <rtdbg.h>

/* gc90xx sdio config class */
struct rthw_sdio_config
{
    const char *name;
    SDIO_TypeDef Instance;
    IRQn_Type irq_type;
    struct rthw_pin_config pin_wp;
    struct rthw_pin_config pin_clk;
    struct rthw_pin_config pin_cmd;
    struct rthw_pin_config pin_d0;
    struct rthw_pin_config pin_d1;
    struct rthw_pin_config pin_d2;
    struct rthw_pin_config pin_d3;
    struct rthw_pin_config pin_cd;
};

/* gc90xx sdio dirver class */
typedef struct _SDIO_HandleTypeDef
{
    SDIO_TypeDef *Instance;
    uint32_t *BuffPtr;
    volatile uint32_t Blocks;
    SDIO_HostInitTypeDef HostInit;
    SDIO_DMAInitTypedef dmaInit;
    SDIO_InitTypeDef Init;
    SDIO_DataInitTypeDef Config;
}SDIO_HandleTypeDef;
struct rthw_sdio
{
    struct rt_mmcsd_host *host;
    SDIO_HandleTypeDef handle;
    struct rt_mmcsd_host_ops ops;
    struct rthw_sdio_config *config;
    struct rt_event event_cmd;
#if(DRV_SDIO_USE_EVENT)
    struct rt_event event_dat;
#else
    struct rt_semaphore sem_data;
#endif
    struct rt_mutex mutex_hw;
    struct sdio_pkg *pkg;
    rt_bool_t timeout;
};

#if(defined BSP_USING_SDIO0 || \
    defined BSP_USING_SDIO1 || \
    defined BSP_USING_SDIO2 || \
    defined BSP_USING_SDIO3)
enum
{
#ifdef BSP_USING_SDIO0
    SDIO0_INDEX,
#endif
#ifdef BSP_USING_SDIO1
    SDIO1_INDEX,
#endif
#ifdef BSP_USING_SDIO2
    SDIO2_INDEX,
#endif
#ifdef BSP_USING_SDIO3
    SDIO3_INDEX,
#endif
};

static struct rthw_sdio_config sdio_config[] =
{
#ifdef BSP_USING_SDIO0
    SDIO0_CONFIG,
#endif
#ifdef BSP_USING_SDIO1
    SDIO1_CONFIG,
#endif
#ifdef BSP_USING_SDIO2
    SDIO2_CONFIG,
#endif
#ifdef BSP_USING_SDIO3
    SDIO3_CONFIG,
#endif
};

static struct rthw_sdio *sdio_obj[sizeof(sdio_config) / sizeof(struct rthw_sdio_config)];
#endif /* (defined BSP_USING_SDIO0 || defined BSP_USING_SDIO1 || defined BSP_USING_SDIO2 || defined BSP_USING_SDIO3) */

#define RTHW_SDIO_LOCK(_sdio)   rt_mutex_take(&_sdio->mutex_hw, RT_WAITING_FOREVER)
#define RTHW_SDIO_UNLOCK(_sdio) rt_mutex_release(&_sdio->mutex_hw);

struct sdio_pkg
{
    struct rt_mmcsd_cmd *cmd;
    void *buff;
};
static void drv_sdio_irq_update(struct rt_mmcsd_host *host, rt_int32_t enable);
#if(defined DRV_SDIO_USE_STATIC_MEM && DRV_SDIO_USE_STATIC_MEM == 1U)
__attribute__((aligned(SDIO_ADMA2_BUFF_ALIGN_LEN))) static char _data_buff[DRV_SDIO_STATIC_DATA_SIZE];
__attribute__((aligned(SDIO_ADMA2_DSCP_ALIGN_LEN))) static char _desp_buff[DRV_SDIO_STATIC_DESP_SIZE];
#endif
/* 新增或移除SDIO Card时调用
  *  线程 mmcsd_detect 能及时处理 SDIO Card 的新增或移除
 * */
static void irq_mmcsd_change(struct rt_mmcsd_host *host)
{
    mmcsd_change(host);
}

/**
  * @brief SDIO MSP Initialization
  * This function configures the hardware resources used in this example
  * @param  SDIOx Pointer to SDMMC register base
  * @retval None
*/
static void DRV_SDIO_MspInit(SDIO_HandleTypeDef *handle)
{
    struct rthw_sdio *sdio = NULL;
    rt_err_t ret = RT_EOK;
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_TypeDef *port = NULL;
    uint32_t pin = 0;

    sdio = rt_container_of(handle, struct rthw_sdio, handle);
    RT_ASSERT(sdio != NULL);

    HAL_GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

    // SDIO WP pin
    ret = get_pin_by_name(sdio->config->pin_wp.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    GPIO_InitStruct.AltfMode = (uint32_t)(sdio->config->pin_wp.pin_AFM);
#endif
    GPIO_InitStruct.Alternate = (uint32_t)(sdio->config->pin_wp.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

    // SDIO CLK pin
    ret = get_pin_by_name(sdio->config->pin_clk.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    GPIO_InitStruct.AltfMode = (uint32_t)(sdio->config->pin_clk.pin_AFM);
#endif
    GPIO_InitStruct.Alternate = (uint32_t)(sdio->config->pin_clk.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

    // SDIO CMD pin
    ret = get_pin_by_name(sdio->config->pin_cmd.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    GPIO_InitStruct.AltfMode = (uint32_t)(sdio->config->pin_cmd.pin_AFM);
#endif
    GPIO_InitStruct.Alternate = (uint32_t)(sdio->config->pin_cmd.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

    // SDIO D0 pin
    ret = get_pin_by_name(sdio->config->pin_d0.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    GPIO_InitStruct.AltfMode = (uint32_t)(sdio->config->pin_d0.pin_AFM);
#endif
    GPIO_InitStruct.Alternate = (uint32_t)(sdio->config->pin_d0.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

    // SDIO D1 pin
    ret = get_pin_by_name(sdio->config->pin_d1.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    GPIO_InitStruct.AltfMode = (uint32_t)(sdio->config->pin_d1.pin_AFM);
#endif
    GPIO_InitStruct.Alternate = (uint32_t)(sdio->config->pin_d1.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

    // SDIO D2 pin
    ret = get_pin_by_name(sdio->config->pin_d2.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    GPIO_InitStruct.AltfMode = (uint32_t)(sdio->config->pin_d2.pin_AFM);
#endif
    GPIO_InitStruct.Alternate = (uint32_t)(sdio->config->pin_d2.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

    // SDIO D3 pin
    ret = get_pin_by_name(sdio->config->pin_d3.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    GPIO_InitStruct.AltfMode = (uint32_t)(sdio->config->pin_d3.pin_AFM);
#endif
    GPIO_InitStruct.Alternate = (uint32_t)(sdio->config->pin_d3.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

    // SDIO CD pin
    ret = get_pin_by_name(sdio->config->pin_cd.pin_name, &port, &pin);
    RT_ASSERT(ret == RT_EOK);
#if(defined BSP_GPIO_USE_AFMODE && BSP_GPIO_USE_AFMODE == 1U)
    GPIO_InitStruct.AltfMode = (uint32_t)(sdio->config->pin_cd.pin_AFM);
#endif
    GPIO_InitStruct.Alternate = (uint32_t)(sdio->config->pin_cd.pin_AFx);
    GPIO_InitStruct.Pin = pin;
    HAL_GPIO_Init(port, &GPIO_InitStruct);

#ifdef BSP_USING_SDIO0
    if(sdio == sdio_obj[SDIO0_INDEX])
    {
        __HAL_RCC_SDIO0_DELAY_ENABLE();
    }
#endif /* BSP_USING_SDIO0 */
#ifdef BSP_USING_SDIO1
    if(sdio == sdio_obj[SDIO1_INDEX])
    {
        __HAL_RCC_SDIO1_DELAY_ENABLE();
    }
#endif /* BSP_USING_SDIO1 */
}
static uint8_t rthw_sdio_get_slot_id(struct rthw_sdio *sdio)
{
    SDIO_HandleTypeDef *handle = &sdio->handle;
    if(handle->Instance->Slot == SDIO_Slot0)
    {
        return 0;
    }
    else if(handle->Instance->Slot == SDIO_Slot1)
    {
        return 1;
    }
    else if(handle->Instance->Slot == SDIO_Slot2)
    {
        return 2;
    }
    else if(handle->Instance->Slot == SDIO_Slot3)
    {
        return 3;
    }
    return 0xFF;
}
/**
  * @brief  This function wait sdio completed.
  * @param  sdio  rthw_sdio
  * @retval None
  */
static void rthw_sdio_wait_completed(struct rthw_sdio *sdio)
{
    rt_uint32_t status;
    rt_uint32_t tmpreg;

    RT_ASSERT(sdio != RT_NULL);

    struct rt_mmcsd_cmd *cmd = sdio->pkg->cmd;
    struct rt_mmcsd_data *data = cmd->data;
    SDIO_HandleTypeDef *handle = &sdio->handle;

    if (rt_event_recv(&sdio->event_cmd, 0xffffffff, RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR,
                      rt_tick_from_millisecond(DRV_SDIO_CMD_TIMEOUT_MS), &status) != RT_EOK)
    {
        LOG_E("Slot%d cmd:%02d arg:0x%08x rw:%c len:%d blksize:%d, wait resp completed timeout",
                rthw_sdio_get_slot_id(sdio),
                cmd->cmd_code,
                cmd->arg,
                data ? (data->flags & DATA_DIR_WRITE ?  'w' : 'r') : '-',
                data ? data->blks * data->blksize : 0,
                data ? data->blksize : 0);
        sdio->timeout = RT_TRUE;
        cmd->err = -RT_ETIMEOUT;
        return;
    }
    if(((handle->Instance->Slot->TMR & SD_TMR_CIR_RTS_Msk) >> SD_TMR_CIR_RTS_Pos) == 0x2U)
    {
        cmd->resp[0] = SDIO_GetResponse(handle->Instance, SDIO_RESP0);; //48-bit response
        cmd->resp[1] = 0;
        cmd->resp[2] = 0;
        cmd->resp[3] = 0;
    }
    else    //136-bit response
    {
        SDIO_GetResponse136(handle->Instance, (uint32_t *)cmd->resp);
    }

    if (status & HW_SDIO_FLAG_EINT)
    {
        if (status & HW_SDIO_FLAG_ECCRC)
        {
            if(resp_type(cmd) & (RESP_R3 | RESP_R4))
            {
                cmd->err = RT_EOK;
            }
            else
            {
                cmd->err = -RT_ERROR;
            }
        }
        if (status & (HW_SDIO_FLAG_ECT | HW_SDIO_FLAG_ECEB | HW_SDIO_FLAG_ECI))
        {
            cmd->err = -RT_ETIMEOUT;
        }
        if (status & (HW_SDIO_FLAG_EDCRC | HW_SDIO_FLAG_EDEB))
        {
            data->err = -RT_ERROR;
        }
        if (status & HW_SDIO_FLAG_EDT)
        {
            data->err = -RT_ETIMEOUT;
        }
        if (cmd->err == RT_EOK)
        {
            LOG_E("Slot%d cmd:%02d sta:0x%08X [%08X %08X %08X %08X]", rthw_sdio_get_slot_id(sdio), cmd->cmd_code, status, cmd->resp[0], cmd->resp[1], cmd->resp[2], cmd->resp[3]);
        }
        else
        {
            LOG_E("Slot%d err:0x%08x, %s%s%s%s%s%s%s%s cmd:%02d arg:0x%08x rw:%c len:%d blksize:%d",
                  rthw_sdio_get_slot_id(sdio),
                  status,
                  status & HW_SDIO_FLAG_ECCRC ? "CCRCFAIL "    : "",
                  status & HW_SDIO_FLAG_EDCRC ? "DCRCFAIL "    : "",
                  status & HW_SDIO_FLAG_ECT   ? "CTIMEOUT "    : "",
                  status & HW_SDIO_FLAG_EDT   ? "DTIMEOUT "    : "",
                  status & HW_SDIO_FLAG_EDEB  ? "EDENDBIT "    : "",
                  status & HW_SDIO_FLAG_EADMA ? "EADMA "       : "",
                  status & HW_SDIO_FLAG_EAC   ? "EACMD12 "     : "",
                  status == 0               ? "NULL"         : "",
                  cmd->cmd_code,
                  cmd->arg,
                  data ? (data->flags & DATA_DIR_WRITE ?  'w' : 'r') : '-',
                  data ? data->blks * data->blksize : 0,
                  data ? data->blksize : 0
                 );
            if(status & HW_SDIO_FLAG_EADMA)
            {
                tmpreg = handle->Instance->Slot->ADMA_ESR;
                LOG_E("EADMA err:0x%08X, %s%s%s%s",
                        tmpreg,
                        (tmpreg & SD_ADMA_ESR_ADMAL)  == 1  ? "Length Mismatch Error "      : "",
                        (tmpreg & SD_ADMA_ESR_ADMAES) == 0  ? "ESta:ADMA Stopped "          : "",
                        (tmpreg & SD_ADMA_ESR_ADMAES) == 1  ? "ESta:Fetching descriptor "   : "",
                        (tmpreg & SD_ADMA_ESR_ADMAES) == 3  ? "ESta:Transfer data "         : ""
                        );
                tmpreg = handle->Instance->Slot->BLOCK_CSR;
                LOG_E("Block Size:0x%08X, Block Count:0x%08X", tmpreg & SD_BLOCK_CSR_TBS_Msk, (tmpreg & SD_BLOCK_CSR_BCCT_Msk) >> SD_BLOCK_CSR_BCCT_Pos);
                if(handle->dmaInit.DMAx == SDIO_ADMA2)
                {
                    for (int i = 0; i < handle->dmaInit.table_size; ++i) {
                        LOG_E("Table[%d]: addr=0x%08X, size=%d, ACT=%d, END=%d, VAL=%d", i,
                                handle->dmaInit.ADMA2_DescriptorTable[i].PageAddress,
                                handle->dmaInit.ADMA2_DescriptorTable[i].PageLength,
                                handle->dmaInit.ADMA2_DescriptorTable[i].ACT,
                                handle->dmaInit.ADMA2_DescriptorTable[i].END,
                                handle->dmaInit.ADMA2_DescriptorTable[i].VAL);
                    }
                }
                __SDIO_CLEAR_FLAG(handle->Instance, HW_SDIO_FLAG_EADMA);
            }
            if(status & HW_SDIO_FLAG_EAC)
            {
                tmpreg = handle->Instance->Slot->AutoCMD12_ESR;
                LOG_E("EACMD12 err:0x%08X, %s%s%s%s%s%s",
                        tmpreg,
                        tmpreg & SD_AutoCMD12_ESR_ACNE   ? "NOTEXE "   : "",
                        tmpreg & SD_AutoCMD12_ESR_ACTE   ? "TIMEOUT "  : "",
                        tmpreg & SD_AutoCMD12_ESR_ACCE   ? "CRCFAIL "  : "",
                        tmpreg & SD_AutoCMD12_ESR_ACEBE  ? "ENDBIT "   : "",
                        tmpreg & SD_AutoCMD12_ESR_ACIE   ? "INDEXBIT " : "",
                        tmpreg & SD_AutoCMD12_ESR_CNIACE ? "CNIACE "   : ""
                        );
                if(handle->Instance->Slot->AutoCMD12_ESR & SD_AutoCMD12_ESR_ACNE)
                {
                    SDIO_ResetCMDLine(handle->Instance);
                    __SDIO_CLEAR_FLAG(handle->Instance, HW_SDIO_FLAG_CMD_ERROR);
//                    tmpreg = SDMMC_CmdStopTransfer(handle->Instance);
//                    if(tmpreg)
//                    {
//                        goto Non_recoverable_Error;
//                    }
                    goto END;
                }
            }
            if(status & HW_SDIO_FLAG_CMD_ERROR)
            {
                SDIO_ResetCMDLine(handle->Instance);
                __SDIO_CLEAR_FLAG(handle->Instance, HW_SDIO_FLAG_CMD_ERROR);
            }
            if(status & HW_SDIO_FLAG_DATA_ERROR)
            {
                SDIO_ResetDATLine(handle->Instance);
                __SDIO_CLEAR_FLAG(handle->Instance, HW_SDIO_FLAG_DATA_ERROR);
            }
//            tmpreg = SDMMC_CmdStopTransfer(handle->Instance);
//            if(tmpreg)
//            {
//                goto Non_recoverable_Error;
//            }
            // wait for 40us
            tmpreg = HAL_RCC_GetCPUFreq()/1000000*40;
            for(int i = 0; i < tmpreg; i++)
            {
                __NOP();
            }
            if((handle->Instance->Slot->PSR & SD_PSR_DATSL) != SD_PSR_DATSL)
            {
                goto Non_recoverable_Error;
            }
            Non_recoverable_Error:
            __NOP();
            END:
            __NOP();
        }
    }
    else
    {
        cmd->err = RT_EOK;
        LOG_D("Slot%d sta:0x%08X [%08X %08X %08X %08X]", rthw_sdio_get_slot_id(sdio), status, cmd->resp[0], cmd->resp[1], cmd->resp[2], cmd->resp[3]);
    }
}

/**
  * @brief  This function send command.
  * @param  sdio  rthw_sdio
  * @param  pkg   sdio package
  * @retval None
  */
static void rthw_sdio_send_command(struct rthw_sdio *sdio, struct sdio_pkg *pkg)
{
    RT_ASSERT(sdio != RT_NULL);
    RT_ASSERT(pkg != RT_NULL);

    struct rt_mmcsd_cmd *cmd = pkg->cmd;
    struct rt_mmcsd_data *data = cmd->data;
    SDIO_HandleTypeDef *handle = &sdio->handle;
    SDIO_CmdInitTypeDef sdmmc_cmdinit;

    /* save pkg */
    sdio->pkg = pkg;

    LOG_D("Slot%d CMD:%d ARG:0x%08x RES:%s%s%s%s%s%s%s%s%s rw:%c len:%d blksize:%d blks:%d",
          rthw_sdio_get_slot_id(sdio),
          cmd->cmd_code,
          cmd->arg,
          resp_type(cmd) == RESP_NONE ? "NONE"  : "",
          resp_type(cmd) == RESP_R1  ? "R1"  : "",
          resp_type(cmd) == RESP_R1B ? "R1B"  : "",
          resp_type(cmd) == RESP_R2  ? "R2"  : "",
          resp_type(cmd) == RESP_R3  ? "R3"  : "",
          resp_type(cmd) == RESP_R4  ? "R4"  : "",
          resp_type(cmd) == RESP_R5  ? "R5"  : "",
          resp_type(cmd) == RESP_R6  ? "R6"  : "",
          resp_type(cmd) == RESP_R7  ? "R7"  : "",
          data ? (data->flags & DATA_DIR_WRITE ?  'w' : 'r') : '-',
          data ? data->blks * data->blksize : 0,
          data ? data->blksize : 0,
          data ? data->blks : 0
         );

    /* Set Block Size for Card */
    sdmmc_cmdinit.Argument          = cmd->arg;
    sdmmc_cmdinit.CmdIndex          = cmd->cmd_code;
    sdmmc_cmdinit.CmdType           = SDIO_CMD_Type_Normal;
    sdmmc_cmdinit.CmdIndexCheckEn   = SDIO_ENABLE;
    sdmmc_cmdinit.CmdCRCCheckEn     = SDIO_ENABLE;
    sdmmc_cmdinit.DataEn            = (data != RT_NULL ? SDIO_ENABLE : SDIO_DISABLE);
    sdmmc_cmdinit.TransferDir       = 0;
    sdmmc_cmdinit.DMAEn             = 0;
    sdmmc_cmdinit.DataBlockSelect   = 0;
    sdmmc_cmdinit.AutoCmdSelect     = SDIO_Auto_CMD_No;
    sdmmc_cmdinit.BlockCountEn      = (data != RT_NULL ? SDIO_ENABLE : SDIO_DISABLE);

    if (resp_type(cmd) == RESP_NONE)
    {
        sdmmc_cmdinit.Response = SDIO_Response_No;
    }
    else if (resp_type(cmd) == RESP_R2)
    {
        sdmmc_cmdinit.Response = SDIO_Response_Bit136;
    }
    else
    {
        if(cmd->cmd_code == SDMMC_CMD_STOP_TRANSMISSION || cmd->cmd_code == SDMMC_CMD_SEL_DESEL_CARD)
        {
            sdmmc_cmdinit.Response = SDIO_Response_Bit48_Busy;
        }
        else
        {
            sdmmc_cmdinit.Response = SDIO_Response_Bit48;
        }
    }
    /* config data reg */
    if (data != RT_NULL)
    {
        handle->BuffPtr = (uint32_t *)pkg->buff;
        /* Configure the SD DPSM (Data Path State Machine) */
        handle->Config.DataTimeOut   = HW_SDIO_DATATIMEOUT;
        handle->Config.DataLength    = data->blksize * data->blks;
        handle->Config.DataBlockSize = data->blksize;
        sdmmc_cmdinit.DataBlockSelect = (data->blks > 1 ? SDIO_Block_Multi : SDIO_Block_Single);
        if(data->blks > 1)
        {
            if(sdmmc_cmdinit.CmdIndex != SDMMC_CMD_SD_APP_SEND_SCR &&
               sdmmc_cmdinit.CmdIndex != SDMMC_CMD_HS_SWITCH &&
               sdmmc_cmdinit.CmdIndex != SDMMC_CMD_SDMMC_RW_EXTENDED)
            {
                sdmmc_cmdinit.AutoCmdSelect = SDIO_Auto_CMD12;
            }
        }
        if((data->flags & DATA_DIR_READ) != RESET)
        {
            sdmmc_cmdinit.TransferDir = SDIO_Data_TFR_Dir_Read;
//            if(data->blks > 1)
//            {
//                *((volatile unsigned int *)(GPIOA_BASE + 4*0)) = 1;// PA0
//                *((volatile unsigned int *)(GPIOA_BASE + 4*0)) = 0;// PA0
//                handle->Blocks = data->blks;
//                handle->Instance->Slot->HCSR0 |= SD_HCSR0_RWC;
//                handle->Instance->Slot->HCSR0 |= (SD_HCSR0_SBGR | SD_HCSR0_IBG);
//                __SDIO_ENABLE_IT(handle->Instance, HW_SDIO_IT_BGE);
//            }
        }
        else
        {
            sdmmc_cmdinit.TransferDir = SDIO_Data_TFR_Dir_Write;
        }
#if(defined DRV_SDIO_WRITE_DMA_SELECT && DRV_SDIO_WRITE_DMA_SELECT == DRV_NO_DMA)
        if((data->flags & DATA_DIR_WRITE) != RESET)
        {
            __SDIO_ENABLE_IT(handle->Instance, SDIO_IT_BWR);
        } else {
#endif /* DRV_SDIO_WRITE_DMA_SELECT */
#if(DRV_SDIO_DMA_SELECT != DRV_NO_DMA)
            sdmmc_cmdinit.DMAEn = SDIO_ENABLE;
            __SDIO_DMA_SELECT(handle->Instance, handle->dmaInit.DMAx);

            if(handle->dmaInit.DMAx == SDIO_SDMA)
            {
                __SDIO_SDMA_SET_ADDR(handle->Instance, handle->dmaInit.SDMA_Descriptor->Address);
                __SDIO_SDMA_SET_BOUNDARY(handle->Instance, handle->dmaInit.SDMA_Descriptor->BufferBoundary);
            }
            else if (handle->dmaInit.DMAx == SDIO_ADMA1)
            {
                /* Set ADMA System Address */
                __SDIO_ADMA_SET_ADDR(handle->Instance, (uint32_t)handle->dmaInit.ADMA1_DescriptorTable);
            }
            else if (handle->dmaInit.DMAx == SDIO_ADMA2)
            {
                /* Set ADMA System Address */
                __SDIO_ADMA_SET_ADDR(handle->Instance, (uint32_t)handle->dmaInit.ADMA2_DescriptorTable);
            }
            /* Flush and invalidate Cache by addr */
            ccm_FlushInvalidateDCache_by_Addr(pkg->buff, data->blksize * data->blks);
            __SDIO_ENABLE_IT(handle->Instance, (HW_SDIO_IT_DMAINT | HW_SDIO_IT_EADMA));
#elif(DRV_SDIO_DMA_SELECT == DRV_NO_DMA)
            if((data->flags & DATA_DIR_READ) != RESET)
            {
                __SDIO_ENABLE_IT(handle->Instance, SDIO_IT_BRR);
            }
            else
            {
                __SDIO_ENABLE_IT(handle->Instance, SDIO_IT_BWR);
            }
#endif
#if(defined DRV_SDIO_WRITE_DMA_SELECT && DRV_SDIO_WRITE_DMA_SELECT == DRV_NO_DMA)
        }
#endif /* DRV_SDIO_WRITE_DMA_SELECT */
    }
    /* open irq */
    __SDIO_CLEAR_FLAG(handle->Instance, (HW_SDIO_STATIC_FLAGS | HW_SDIO_FLAG_ERRORS));
    __SDIO_ENABLE_IT(handle->Instance, (HW_SDIO_IT_CC | HW_SDIO_IT_ERRORS));
    if (data != RT_NULL)
    {
        __SDIO_ENABLE_IT(handle->Instance, HW_SDIO_IT_TC);
        SDIO_ConfigData(handle->Instance, &handle->Config);
    }

    /* send cmd */
    SDIO_SendCommand(handle->Instance, &sdmmc_cmdinit);

    /* wait completed */
    rthw_sdio_wait_completed(sdio);

    /* Waiting for data to be sent to completion */
    if (data != RT_NULL)
    {
        rt_uint32_t recved = 0;
#if(defined DRV_SDIO_USE_SEM && DRV_SDIO_USE_SEM)
#if(DRV_SDIO_USE_EVENT)
        if (rt_event_recv(&sdio->event_dat, 0xffffffff, RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR,
                          rt_tick_from_millisecond(DRV_SDIO_DAT_TIMEOUT_MS), &recved) != RT_EOK)
#else
        if (rt_sem_take(&sdio->sem_data, rt_tick_from_millisecond(DRV_SDIO_DATA_TIMEOUT_MS)) != RT_EOK)
#endif
        {
#if(DRV_SDIO_USE_IO_DEBUG)
            *((volatile unsigned int *)(0x40203000UL + 4*3)) = 1;// PA3
            *((volatile unsigned int *)(0x40203000UL + 4*3)) = 0;// PA3
#endif
            LOG_E("wait CMD%d event_dat timeout, blksize:%d, blks:%d", sdmmc_cmdinit.CmdIndex, data->blksize, data->blks);
//            __disable_irq();
//            while(1)
//            {
//                *((volatile unsigned int *)(GPIOA_BASE + 4*1)) = 1;// PA0
//                *((volatile unsigned int *)(GPIOA_BASE + 4*1)) = 0;// PA0
//            }
            SDIO_ResetDATLine(handle->Instance);
            SDIO_ResetCMDLine(handle->Instance);
            sdio->timeout = RT_TRUE;
            cmd->err = -RT_ERROR;
        }
//        handle->Instance->Slot->HCSR0 &= ~(SD_HCSR0_SBGR | SD_HCSR0_RWC | SD_HCSR0_IBG);
//        __SDIO_DISABLE_IT(handle->Instance, HW_SDIO_IT_BGE);
#else
        volatile rt_uint32_t count = DRV_SDIO_DATA_TIMEOUT_MS*rt_tick_get_millisecond();
        while (count && __SDIO_GET_STATE(handle->Instance, SDIO_STATE_DATLA))
        {
            count--;
        }
        if ((count == 0) || __SDIO_GET_FLAG(handle->Instance, HW_SDIO_IT_ERRORS))
        {
            cmd->err = -RT_ERROR;
        }
#endif /* DRV_SDIO_USE_SEM */
#if(defined DRV_SDIO_DATA_DEBUG && DRV_SDIO_DATA_DEBUG)
        if(pkg->cmd->data->blksize <= 64)
        {
            rt_kprintf("\r\n");
            rt_kprintf("0x%08X:\n", pkg->buff);
            for (int i = 0; i < pkg->cmd->data->blksize; ++i) {
                rt_kprintf("%02X,", ((rt_uint8_t *)(pkg->buff))[i]);
                if((i%8) == 7)
                    rt_kprintf("\n");
            }
            rt_kprintf("\r\n");
        }
#endif /* DRV_SDIO_DATA_DEBUG */
    }
    __SDIO_DISABLE_IT(handle->Instance, (HW_SDIO_IT_TC | SDIO_IT_DMAINT | HW_SDIO_STATIC_IT));
}

/**
  * @brief  This function send sdio request.
  * @param  sdio  rthw_sdio
  * @param  req   request
  * @retval None
  */
static void drv_sdio_request(struct rt_mmcsd_host *host, struct rt_mmcsd_req *req)
{
    RT_ASSERT(host != RT_NULL);
    RT_ASSERT(req != RT_NULL);

    struct sdio_pkg pkg;
    struct rthw_sdio *sdio = NULL;
    sdio = rt_container_of(host->ops, struct rthw_sdio, ops);
    RT_ASSERT(sdio != RT_NULL);
    SDIO_HandleTypeDef *handle = &sdio->handle;
    struct rt_mmcsd_data *data;
    rt_uint32_t size;
    rt_uint32_t m_size;
    rt_uint8_t *ptr_u8;

    RTHW_SDIO_LOCK(sdio);
    if(sdio->timeout)
    {
        rt_event_control(&sdio->event_cmd, RT_IPC_CMD_RESET, 0);
#if(DRV_SDIO_USE_EVENT)
        rt_event_control(&sdio->event_dat, RT_IPC_CMD_RESET, 0);
#else
        rt_sem_control(&sdio->sem_data, RT_IPC_CMD_RESET, 0);
#endif
        sdio->timeout = RT_FALSE;
    }
    if (req->cmd != RT_NULL)
    {
        data = req->cmd->data;
        pkg.cmd = req->cmd;
        pkg.buff = NULL;
#if(DRV_SDIO_DMA_SELECT == DRV_SDMA)
        handle->dmaInit.SDMA_Descriptor = NULL;
#elif(DRV_SDIO_DMA_SELECT == DRV_ADMA1)
#error DRV_SDIO ADMA1 NOT SUPPORT!
#elif(DRV_SDIO_DMA_SELECT == DRV_ADMA2)
        handle->dmaInit.ADMA2_DescriptorTable = NULL;
#endif
        if (data != RT_NULL && data->blks > 0 && data->blksize > 0)
        {
            size = data->blks * data->blksize;
            m_size = 0;
#if(defined DRV_SDIO_USE_STATIC_MEM && DRV_SDIO_USE_STATIC_MEM == 1U)
#else
            rt_uint32_t m_align = 0;
#endif
#if(DRV_SDIO_DMA_SELECT == DRV_ADMA1)
            m_size = ((size % SDIO_ADMA1_BUFF_ALIGN_LEN) > 0 ? \
                     ((size / SDIO_ADMA1_BUFF_ALIGN_LEN + 1)*SDIO_ADMA1_BUFF_ALIGN_LEN) : \
                     ((size / SDIO_ADMA1_BUFF_ALIGN_LEN)*SDIO_ADMA1_BUFF_ALIGN_LEN));
#else
            m_size = ((size % SDIO_ADMA2_BUFF_ALIGN_LEN) > 0 ? \
                     ((size / SDIO_ADMA2_BUFF_ALIGN_LEN + 1)*SDIO_ADMA2_BUFF_ALIGN_LEN) : \
                     ((size / SDIO_ADMA2_BUFF_ALIGN_LEN)*SDIO_ADMA2_BUFF_ALIGN_LEN));
#endif
#if(defined DRV_SDIO_USE_STATIC_MEM && DRV_SDIO_USE_STATIC_MEM == 0U)
            pkg.buff = data->buf;
#elif(defined DRV_SDIO_USE_STATIC_MEM && DRV_SDIO_USE_STATIC_MEM == 1U)
            pkg.buff = _data_buff;
            RT_ASSERT(m_size <= DRV_SDIO_STATIC_DATA_SIZE);
#elif(defined DRV_SDIO_USE_STATIC_MEM && DRV_SDIO_USE_STATIC_MEM == 2U)
            #if(DRV_SDIO_DMA_SELECT == DRV_ADMA1)
            m_align = SDIO_ADMA1_BUFF_ALIGN_LEN;
            #else
            m_align = SDIO_ADMA2_BUFF_ALIGN_LEN;
            #endif
            pkg.buff = rt_malloc_align(m_size, m_align);
            if(pkg.buff == RT_NULL)
            {
                LOG_E("malloc size:%d, align:%d", m_size, m_align);
                RT_ASSERT(pkg.buff != RT_NULL);
            }
#else
#error "DRV_SDIO_USE_STATIC_MEM is Invalid definition"
#endif
            if (data->flags & DATA_DIR_WRITE) {
#if(defined DRV_SDIO_WRITE_DMA_SELECT && DRV_SDIO_WRITE_DMA_SELECT == DRV_NO_DMA)
                pkg.buff = data->buf;
#else
                rt_memcpy(pkg.buff, data->buf, size);
#endif
            }
#if(defined DRV_SDIO_WRITE_DMA_SELECT && DRV_SDIO_WRITE_DMA_SELECT == DRV_NO_DMA)
            else {
#endif
#if(DRV_SDIO_DMA_SELECT == DRV_SDMA)
                handle->dmaInit.DMAx = SDIO_SDMA;
                handle->dmaInit.table_size = 1;
                m_size = sizeof(SDIO_SDMA_Descriptor);
                #if(defined DRV_SDIO_USE_STATIC_MEM && DRV_SDIO_USE_STATIC_MEM == 1U)
                handle->dmaInit.SDMA_Descriptor = (SDIO_SDMA_Descriptor *)_desp_buff;
                RT_ASSERT(m_size <= DRV_SDIO_STATIC_DESP_SIZE);
                #else
                m_align = SDIO_SDMA_DSCP_ALIGN_LEN;
                handle->dmaInit.SDMA_Descriptor = rt_malloc_align(m_size, m_align);
                if(handle->dmaInit.SDMA_Descriptor == RT_NULL)
                {
                    LOG_E("malloc size:%d, align:%d", m_size, m_align);
                    RT_ASSERT(handle->dmaInit.SDMA_Descriptor != RT_NULL);
                }
                #endif
                handle->dmaInit.SDMA_Descriptor->Address = (uint32_t)pkg.buff;
                handle->dmaInit.SDMA_Descriptor->BlockSize = data->blksize;
                handle->dmaInit.SDMA_Descriptor->BlockCount = data->blks;
                handle->dmaInit.SDMA_Descriptor->BurstLength = SDIO_Beats_4;
                handle->dmaInit.SDMA_Descriptor->BufferBoundary = SDIO_DMA_Buff_Boundary_512kB;
                /* Flush and invalidate Cache by addr */
                ccm_FlushDCache_by_Addr((uint32_t *)handle->dmaInit.SDMA_Descriptor, handle->dmaInit.table_size*sizeof(SDIO_SDMA_Descriptor));
#elif(DRV_SDIO_DMA_SELECT == DRV_ADMA1)
                #error DRV_SDIO ADMA1 NOT SUPPORT!
                handle->dmaInit.DMAx = SDIO_ADMA1;
                handle->dmaInit.table_size = 1;
                m_size = sizeof(SDIO_ADMA1_Descriptor)*2;
                #if(defined DRV_SDIO_USE_STATIC_MEM && DRV_SDIO_USE_STATIC_MEM == 1U)
                handle->dmaInit.ADMA1_DescriptorTable = (SDIO_SDMA_Descriptor *)_desp_buff;
                RT_ASSERT(m_size <= DRV_SDIO_STATIC_DESP_SIZE);
                #else
                m_align = SDIO_ADMA1_DSCP_ALIGN_LEN;
                handle->dmaInit.ADMA1_DescriptorTable = rt_malloc_align(m_size, m_align);
                if(handle->dmaInit.ADMA1_DescriptorTable == RT_NULL)
                {
                    LOG_E("malloc size:%d, align:%d", m_size, m_align);
                    RT_ASSERT(handle->dmaInit.ADMA1_DescriptorTable != RT_NULL);
                }
                #endif
                handle->dmaInit.ADMA1_DescriptorTable[0].PageAddress = (uint32_t)pkg.buff & 0xFFFFF000;
                handle->dmaInit.ADMA1_DescriptorTable[0].ACT = ADMA_TRAN;
                handle->dmaInit.ADMA1_DescriptorTable[0].INT = 0;
                handle->dmaInit.ADMA1_DescriptorTable[0].END = 1;
                handle->dmaInit.ADMA1_DescriptorTable[0].VAL = 1;
                handle->dmaInit.ADMA1_DescriptorTable[1].Length = data->blksize * data->blks;
                handle->dmaInit.ADMA1_DescriptorTable[1].ACT = ADMA_SET;
                handle->dmaInit.ADMA1_DescriptorTable[1].INT = 0;
                handle->dmaInit.ADMA1_DescriptorTable[1].END = 0;
                handle->dmaInit.ADMA1_DescriptorTable[1].VAL = 1;
                /* Flush and invalidate Cache by addr */
                ccm_FlushDCache_by_Addr((uint32_t *)handle->dmaInit.ADMA1_DescriptorTable, handle->dmaInit.table_size*sizeof(SDIO_ADMA1_Descriptor));
#elif(DRV_SDIO_DMA_SELECT == DRV_ADMA2)
                handle->dmaInit.DMAx = SDIO_ADMA2;
                handle->dmaInit.table_size = data->blks;
                m_size = handle->dmaInit.table_size*sizeof(SDIO_ADMA2_Descriptor);
                #if(defined DRV_SDIO_USE_STATIC_MEM && DRV_SDIO_USE_STATIC_MEM == 1U)
                handle->dmaInit.ADMA2_DescriptorTable = (SDIO_ADMA2_Descriptor *)_desp_buff;
                RT_ASSERT(m_size <= DRV_SDIO_STATIC_DESP_SIZE);
                #else
                m_align = SDIO_ADMA2_DSCP_ALIGN_LEN;
                handle->dmaInit.ADMA2_DescriptorTable = (SDIO_ADMA2_Descriptor *)rt_malloc_align(m_size, m_align);
                if(handle->dmaInit.ADMA2_DescriptorTable == RT_NULL)
                {
                    LOG_E("malloc size:%d, align:%d", m_size, m_align);
                    RT_ASSERT(handle->dmaInit.ADMA2_DescriptorTable != RT_NULL);
                }
                #endif

                ptr_u8 = pkg.buff;
                for (int i = 0; i < handle->dmaInit.table_size; ++i) {
                    handle->dmaInit.ADMA2_DescriptorTable[i].PageAddress = (uint32_t)&ptr_u8[i*data->blksize];
                    handle->dmaInit.ADMA2_DescriptorTable[i].PageLength = data->blksize;
                    handle->dmaInit.ADMA2_DescriptorTable[i].ACT = ADMA_TRAN;
                    handle->dmaInit.ADMA2_DescriptorTable[i].INT = 0;
                    handle->dmaInit.ADMA2_DescriptorTable[i].END = (i == (handle->dmaInit.table_size-1) ? 1 : 0);
                    handle->dmaInit.ADMA2_DescriptorTable[i].VAL = 1;
                }
                /* Flush and invalidate Cache by addr */
                ccm_FlushDCache_by_Addr((uint32_t *)handle->dmaInit.ADMA2_DescriptorTable, m_size);
#endif /* DRV_SDIO_DMA_SELECT */
#if(defined DRV_SDIO_WRITE_DMA_SELECT && DRV_SDIO_WRITE_DMA_SELECT == DRV_NO_DMA)
            }
#endif
        }
        rthw_sdio_send_command(sdio, &pkg);
        if (data != RT_NULL)
        {
#if(defined DRV_SDIO_USE_STATIC_MEM && DRV_SDIO_USE_STATIC_MEM == 1U)// static mem
            if((data->flags & DATA_DIR_READ) && (data->buf != RT_NULL))
            {
                rt_memcpy(data->buf, pkg.buff, data->blksize * data->blks);
            }
#elif(defined DRV_SDIO_USE_STATIC_MEM && DRV_SDIO_USE_STATIC_MEM == 2U)// malloc
            if(pkg.buff != NULL)
            {
                rt_free_align(pkg.buff);
            }
            #if(DRV_SDIO_DMA_SELECT == DRV_SDMA)
            if(handle->dmaInit.SDMA_Descriptor != NULL)
            {
                rt_free_align(handle->dmaInit.SDMA_Descriptor);
            }
            #elif(DRV_SDIO_DMA_SELECT == DRV_ADMA1)
            #error DRV_SDIO ADMA1 NOT SUPPORT!
            if(handle->dmaInit.ADMA1_DescriptorTable != NULL)
            {
                rt_free_align(handle->dmaInit.ADMA1_DescriptorTable);
            }
            #elif(DRV_SDIO_DMA_SELECT == DRV_ADMA2)
            if(handle->dmaInit.ADMA2_DescriptorTable != NULL)
            {
                rt_free_align(handle->dmaInit.ADMA2_DescriptorTable);
            }
            #endif
#endif
        }
    }
#if(defined USE_AUTO_CMD12 && USE_AUTO_CMD12 != 1)
    if (req->stop != RT_NULL)
    {
        rt_memset(&pkg, 0, sizeof(pkg));
        pkg.cmd = req->stop;
        rthw_sdio_send_command(sdio, &pkg);
    }
#endif
    RTHW_SDIO_UNLOCK(sdio);
    mmcsd_req_complete(sdio->host);
}

/**
  * @brief  This function config sdio.
  * @param  host    rt_mmcsd_host
  * @param  io_cfg  rt_mmcsd_io_cfg
  * @retval None
  */
static void drv_sdio_iocfg(struct rt_mmcsd_host *host, struct rt_mmcsd_io_cfg *io_cfg)
{
    struct rthw_sdio *sdio = NULL;
    SDIO_HandleTypeDef *handle = NULL;
    rt_uint32_t clkcr, div, clk_src;
    rt_uint32_t clk;

    RT_ASSERT(host != RT_NULL);
    RT_ASSERT(io_cfg != RT_NULL);

    sdio = rt_container_of(host->ops, struct rthw_sdio, ops);
    RT_ASSERT(sdio != RT_NULL);
    handle = &sdio->handle;

    clk = io_cfg->clock;
    clk_src = HAL_RCC_GetAPBClock();
    if (clk_src < 400 * 1000)
    {
        LOG_E("The clock rate is too low! rata:%d", clk_src);
        return;
    }
    if (clk > host->freq_max)
    {
        clk = host->freq_max;
    }
    else if(clk < host->freq_min)
    {
        clk = host->freq_min;
    }
    if (clk > clk_src)
    {
        LOG_W("Setting rate is greater than clock source rate.");
        clk = clk_src;
    }
    LOG_D("clk:%d width:%s%s%s power:%s%s%s",
          clk,
          io_cfg->bus_width == MMCSD_BUS_WIDTH_8 ? "8" : "",
          io_cfg->bus_width == MMCSD_BUS_WIDTH_4 ? "4" : "",
          io_cfg->bus_width == MMCSD_BUS_WIDTH_1 ? "1" : "",
          io_cfg->power_mode == MMCSD_POWER_OFF ? "OFF" : "",
          io_cfg->power_mode == MMCSD_POWER_UP ? "UP" : "",
          io_cfg->power_mode == MMCSD_POWER_ON ? "ON" : ""
         );
    RTHW_SDIO_LOCK(sdio);
    div = clk_src / clk;
    if (io_cfg->bus_width == MMCSD_BUS_WIDTH_8)
    {
        handle->Init.BusWide = SDIO_BUS_WIDE_8B;
    }
    else if (io_cfg->bus_width == MMCSD_BUS_WIDTH_4)
    {
        handle->Init.BusWide = SDIO_BUS_WIDE_4B;
    }
    else
    {
        handle->Init.BusWide = SDIO_BUS_WIDE_1B;
    }
#if(defined BSP_SDIO_HIGH_SPEED_ENABLE)
    handle->Init.SpeedMode = SDIO_Speed_Mode_High;// High Speed mode endable
#else
    handle->Init.SpeedMode = SDIO_Speed_Mode_Full;// High Speed mode endable
#endif
    handle->Init.ClockMode = SDIO_Clock_Mode_Programmable;
    if(div > (2*SDIO_INIT_CLK_DIV) || div == 0)
    {
        LOG_E("The div is invalid! div:%d", div);
        return;
    }
    else if(div == 1)
    {
        handle->Init.ClockDiv = 0;
    }
    else
    {
        handle->Init.ClockDiv = div/2;
    }
    DRV_SDIO_MspInit(handle);
    SDIO_Init(handle->Instance, handle->Init);
    /* Disable SDIO Clock */
    __SDIO_DISABLE(handle->Instance);
    switch (io_cfg->power_mode)
    {
    case MMCSD_POWER_OFF:
        SDIO_PowerState_OFF(handle->Instance);
        break;
    case MMCSD_POWER_UP:
        SDIO_PowerState_UP(handle->Instance);
        break;
    case MMCSD_POWER_ON:
        SDIO_PowerState_ON(handle->Instance);
        break;
    default:
        LOG_W("unknown power_mode %d", io_cfg->power_mode);
        break;
    }
    /* Enable SDIO Clock */
    __SDIO_ENABLE(handle->Instance);
    drv_sdio_irq_update(host, 1);
    RTHW_SDIO_UNLOCK(sdio);
}

/**
  * @brief  This function update sdio interrupt.
  * @param  host    rt_mmcsd_host
  * @param  enable
  * @retval None
  */
static void drv_sdio_irq_update(struct rt_mmcsd_host *host, rt_int32_t enable)
{
    struct rthw_sdio *sdio = NULL;
    SDIO_HandleTypeDef *handle = NULL;

    RT_ASSERT(host != RT_NULL);

    sdio = rt_container_of(host->ops, struct rthw_sdio, ops);
    RT_ASSERT(sdio != RT_NULL);
    handle = &sdio->handle;

    if (enable)
    {
        __SDIO_ENABLE_IT(handle->Instance, HW_SDIO_IT_CINT);
//        LOG_D("slot%d enable card irq", rthw_sdio_get_slot_id(sdio));
    }
    else
    {
        __SDIO_DISABLE_IT(handle->Instance, HW_SDIO_IT_CINT);
        __SDIO_IT_STATE_DISABLE(handle->Instance, HW_SDIO_IT_CINT);
        __SDIO_CLEAR_FLAG(handle->Instance, HW_SDIO_IT_CINT);
//        LOG_D("slot%d disable card irq", rthw_sdio_get_slot_id(sdio));
    }
}

/**
  * @brief  This function delect sdcard.
  * @param  host    rt_mmcsd_host
  * @retval 0x01
  */
static rt_int32_t drv_sdio_get_card_status(struct rt_mmcsd_host *host)
{
    return host->card->flags;
}

/**
  * @brief  This function interrupt process function.
  * @param  host  rt_mmcsd_host
  * @retval None
  */
void rthw_sdio_irq_process(struct rt_mmcsd_host *host)
{
    struct rthw_sdio *sdio = NULL;
    SDIO_HandleTypeDef *handle = NULL;
    rt_bool_t resp_complete = RT_FALSE;
    rt_uint32_t isrflags = 0;

    RT_ASSERT(host != RT_NULL);

    sdio = rt_container_of(host->ops, struct rthw_sdio, ops);
    RT_ASSERT(sdio != RT_NULL);
    handle = &sdio->handle;

    isrflags = handle->Instance->Slot->ISR;
    if(isrflags == 0) {
        return;
    }
//    LOG_D("Slot%d isr:0x%08X", rthw_sdio_get_slot_id(sdio), isrflags);
//    LOG_D("ier:0x%08X", handle->Instance->Slot->IER);
//    LOG_D("iser:0x%08X", handle->Instance->Slot->ISER);
    if (isrflags & HW_SDIO_FLAG_EINT)
    {
        /* Clear all the error flags */
        __SDIO_CLEAR_FLAG(handle->Instance, HW_SDIO_IT_ERRORS | HW_SDIO_IT_CC | HW_SDIO_IT_TC);
        resp_complete = RT_TRUE;
    }
    else
    {
        if (isrflags & HW_SDIO_FLAG_CINT)
        {
            sdio_irq_wakeup(host);
        }
        if (isrflags & HW_SDIO_FLAG_BGE)
        {
            if(handle->Blocks > 1)
            {
                handle->Instance->Slot->HCSR0 &= ~SD_HCSR0_SBGR;
                handle->Instance->Slot->HCSR0 |= SD_HCSR0_CR;
                handle->Blocks--;
                handle->Instance->Slot->HCSR0 |= SD_HCSR0_SBGR;
            }
            __SDIO_CLEAR_FLAG(handle->Instance, HW_SDIO_FLAG_BGE);
        }
        if (isrflags & HW_SDIO_FLAG_DMAINT)
        {
            if(sdio->handle.dmaInit.DMAx == SDIO_SDMA)
            {
                //update SDMA System Address, to resume the SDMA transaction.
//                __SDIO_TRANSFER_CONTINUE_REQUEST(handle->Instance);
            }
            __SDIO_CLEAR_FLAG(handle->Instance, HW_SDIO_FLAG_DMAINT);
        }
        if (isrflags & HW_SDIO_FLAG_CC)
        {
            __SDIO_DISABLE_IT(handle->Instance, HW_SDIO_IT_CC);
            __SDIO_CLEAR_FLAG(handle->Instance, HW_SDIO_FLAG_CC);
            resp_complete = RT_TRUE;
        }
        if (isrflags & HW_SDIO_FLAG_TC)
        {
            __SDIO_DISABLE_IT(handle->Instance, HW_SDIO_IT_TC | HW_SDIO_IT_EDCRC | HW_SDIO_IT_EDT | HW_SDIO_IT_EDEB);
            __SDIO_CLEAR_FLAG(handle->Instance, HW_SDIO_FLAG_TC);
#if(DRV_SDIO_USE_EVENT)
            rt_event_send(&sdio->event_dat, HW_SDIO_IT_TC);
#else
            rt_sem_release(&sdio->sem_data);
#endif
#if(DRV_SDIO_USE_IO_DEBUG)
            *((volatile unsigned int *)(0x40203000UL + 4*2)) = 1;// PA2
            *((volatile unsigned int *)(0x40203000UL + 4*2)) = 0;// PA2
#endif
        }
        else if (isrflags & HW_SDIO_FLAG_BWR)
        {
            __SDIO_CLEAR_FLAG(handle->Instance, HW_SDIO_FLAG_BWR);
            uint32_t write_cnt = sdio->handle.Config.DataBlockSize / 4;
            uint32_t* tmp;
            tmp = sdio->handle.BuffPtr;
            /* Write data to SDIO Tx FIFO */
            for(uint32_t count = 0U; count < write_cnt; count++)
            {
                SDIO_WriteFIFO(handle->Instance, (tmp + count));
            }
            sdio->handle.BuffPtr += write_cnt;
        }
        else if (isrflags & HW_SDIO_FLAG_BRR)
        {
            __SDIO_READ_WAIT_ENABLE(handle->Instance);
            __SDIO_CLEAR_FLAG(handle->Instance, HW_SDIO_FLAG_BRR);
            uint32_t read_cnt = sdio->handle.Config.DataBlockSize / 4;
            uint32_t* tmp;
            tmp = sdio->handle.BuffPtr;
            /* Write data to SDIO Tx FIFO */
            for(uint32_t count = 0U; count < read_cnt; count++)
            {
                SDIO_ReadFIFO(handle->Instance, (tmp + count));
            }
            sdio->handle.BuffPtr += read_cnt;
            __SDIO_READ_WAIT_DISABLE(handle->Instance);
        }
        if(isrflags & (HW_SDIO_FLAG_CIN | HW_SDIO_FLAG_CR))
        {
            irq_mmcsd_change(host);
            __SDIO_CLEAR_FLAG(handle->Instance, HW_SDIO_FLAG_CIN | HW_SDIO_FLAG_CR);
        }
    }
    if (resp_complete)
    {
        rt_event_send(&sdio->event_cmd, isrflags);
    }
}

static const struct rt_mmcsd_host_ops ops =
{
    .request         = drv_sdio_request,
    .set_iocfg       = drv_sdio_iocfg,
    .get_card_status = drv_sdio_get_card_status,
    .enable_sdio_irq = drv_sdio_irq_update,
};

/**
  * @brief  This function create mmcsd host.
  * @param  handle  SDIO_HandleTypeDef
  * @retval rt_mmcsd_host
  */
struct rt_mmcsd_host *sdio_host_create(SDIO_HandleTypeDef *handle)
{
    struct rt_mmcsd_host *host;
    struct rthw_sdio *sdio = RT_NULL;

    if ((handle == RT_NULL))
    {
        LOG_E("F:%s", (handle == RT_NULL ? "handle is NULL" : ""));
        return RT_NULL;
    }

    sdio = rt_malloc(sizeof(struct rthw_sdio));
    if (sdio == RT_NULL)
    {
        LOG_E("L:%d F:%s malloc rthw_sdio fail");
        return RT_NULL;
    }
    rt_memset(sdio, 0, sizeof(struct rthw_sdio));

    host = mmcsd_alloc_host();
    if (host == RT_NULL)
    {
        LOG_E("L:%d F:%s mmcsd alloc host fail");
        rt_free(sdio);
        return RT_NULL;
    }

    rt_memcpy(&sdio->handle, handle, sizeof(SDIO_HandleTypeDef));
    rt_event_init(&sdio->event_cmd, "evtcmd", RT_IPC_FLAG_PRIO);
#if(DRV_SDIO_USE_EVENT)
    rt_event_init(&sdio->event_dat, "evtdat", RT_IPC_FLAG_PRIO);
#else
    rt_sem_init(&sdio->sem_data, "tcsem", 0, RT_IPC_FLAG_PRIO);
#endif
    rt_mutex_init(&sdio->mutex_hw, "muthw", RT_IPC_FLAG_PRIO);

    /* set host defautl attributes */
    rt_memcpy(&sdio->ops, &ops, sizeof(struct rt_mmcsd_host_ops));
    host->ops = &sdio->ops;
    host->freq_min = 400 * 1000;
    if(BSP_SDIO_CLOCK_HZ <= SDIO_MAX_FREQ)
    {
        host->freq_max = BSP_SDIO_CLOCK_HZ;
    } else {
        host->freq_max = SDIO_MAX_FREQ;
    }
    host->valid_ocr = 0X00FFFF80;/* The voltage range supported is 1.65v-3.6v */
#ifndef SDIO_USING_1_BIT
    host->flags = MMCSD_BUSWIDTH_4 | MMCSD_MUTBLKWRITE | MMCSD_SUP_SDIO_IRQ;
#else
    host->flags = MMCSD_MUTBLKWRITE | MMCSD_SUP_SDIO_IRQ;
#endif
    host->max_seg_size = SDIO_BUFF_SIZE;
    host->max_dma_segs = 1;
    host->max_blk_size = 512;
    host->max_blk_count = 512;

    /* link up host and sdio */
    sdio->host = host;
    return sdio->host;
}

/**
  * @brief  This function get gc9005 sdio clock.
  * @retval PCLK2Freq
  */
static rt_uint32_t sdio_clock_get(void)
{
    return HAL_RCC_GetAPBClock();
}
static void DRV_SDIO_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    uint32_t isr = SDIO_Slot0->C_ISR;
    //LOG_D("isr:0x%08X", isr);
    /* Process All SDIO Interrupt Sources */
#ifdef BSP_USING_SDIO0
    if(isr & (0x1 << 0))
    {
        if(sdio_obj[SDIO0_INDEX] != NULL && sdio_obj[SDIO0_INDEX]->host != NULL)
        {
            rthw_sdio_irq_process(sdio_obj[SDIO0_INDEX]->host);
        }
    }
#endif
#ifdef BSP_USING_SDIO1
    if(isr & (0x1 << 1))
    {
        if(sdio_obj[SDIO1_INDEX] != NULL && sdio_obj[SDIO1_INDEX]->host != NULL)
        {
            rthw_sdio_irq_process(sdio_obj[SDIO1_INDEX]->host);
        }
    }
#endif
#ifdef BSP_USING_SDIO2
    if(isr & (0x1 << 2))
    {
        if(sdio_obj[SDIO2_INDEX] != NULL && sdio_obj[SDIO2_INDEX]->host != NULL)
        {
            rthw_sdio_irq_process(sdio_obj[SDIO2_INDEX]->host);
        }
    }
#endif
#ifdef BSP_USING_SDIO3
    if(isr & (0x1 << 3))
    {
        if(sdio_obj[SDIO3_INDEX] != NULL && sdio_obj[SDIO3_INDEX]->host != NULL)
        {
            rthw_sdio_irq_process(sdio_obj[SDIO3_INDEX]->host);
        }
    }
#endif

    /* leave interrupt */
    rt_interrupt_leave();
}

int rt_hw_sdio_init(void)
{
#if(defined BSP_USING_SDIO0 || \
    defined BSP_USING_SDIO1 || \
    defined BSP_USING_SDIO2 || \
    defined BSP_USING_SDIO3)
    rt_size_t obj_num;
    struct rt_mmcsd_host *host = NULL;
    SDIO_HandleTypeDef handle;
    SDIO_HostInitTypeDef HostInit;
    struct rthw_sdio *sdio = NULL;

    rt_memset(&handle, 0, sizeof(SDIO_HandleTypeDef));
    rt_memset(&sdio_obj, 0, DRV_SDIO_SLOT_COUNT*sizeof(struct rthw_sdio *));

    SDIO_Host_Struct_Init(&HostInit);
    HostInit.DebouncePeriod = 0x40;
    HostInit.BurstLength = SDIO_Beats_8;
    HostInit.CPRMClkEn = SDIO_DISABLE;
    HostInit.CPRMEn = SDIO_DISABLE;

    if(SDIO_HostReset(DRV_SDIO_HOST_INSTANCE) == HAL_OK)
    {
        /* Peripheral clock enable */
        __HAL_RCC_SDIO_CLK_ENABLE();
        SDIO_HostInit(DRV_SDIO_HOST_INSTANCE, HostInit);
        ECLIC_Register_IRQ(SDIO_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 1, DRV_SDIO_IRQHandler);
    }

    obj_num = sizeof(sdio_config) / sizeof(struct rthw_sdio_config);
    for (int index = 0; index < obj_num; index++)
    {
        rt_memset(&handle.dmaInit, 0, sizeof(SDIO_DMAInitTypedef));
        rt_memcpy(&handle.HostInit, &HostInit, sizeof(SDIO_HostInitTypeDef));
        host = sdio_host_create(&handle);
        if (host == RT_NULL)
        {
            LOG_E("host%d create fail", index);
            return -RT_ERROR;
        }
        // Tips: use host pointer cannot get sdio address
        sdio = rt_container_of(host->ops, struct rthw_sdio, ops);
        RT_ASSERT(sdio != RT_NULL);
        sdio->config = &sdio_config[index];
        sdio->handle.Instance = &sdio->config->Instance;
        LOG_I("device [%s] registered", sdio->config->name);
        sdio_obj[index] = sdio;
        drv_sdio_irq_update(host, 1);
        /* ready to change */
        mmcsd_change(host);
    }
#endif /* (defined BSP_USING_SDIO0 || defined BSP_USING_SDIO1 || defined BSP_USING_SDIO2 || defined BSP_USING_SDIO3) */
    return RT_EOK;
}
INIT_DEVICE_EXPORT(rt_hw_sdio_init);

#include <dfs_fs.h>
#define SD_CARD_DEVICE_NAME "sd"
int mount_sd(int argc, char *argv[])
{
    if(MMCSD_HOST_PLUGED == mmcsd_wait_cd_changed(1000))
    {
        rt_device_t sd_card = rt_device_find(SD_CARD_DEVICE_NAME);
        if (sd_card != RT_NULL && sd_card->type == RT_Device_Class_Block)
        {
            rt_device_init(sd_card);
        } else {
            LOG_E("device %s is NULL", SD_CARD_DEVICE_NAME);
        }
        //dfs_mkfs("elm", SD_DEVICE_NAME);//格式化文件系统
        if (sd_card != RT_NULL && dfs_mount(SD_CARD_DEVICE_NAME, "/", "elm", 0, 0) == 0)
        {
            LOG_I("Filesystem(sd card) mount success!");
            return RT_EOK;
        } else {
            LOG_E("Failed to mount filesystem(sd card)!");
        }
    } else {
        LOG_E("Wait sd card insert timeout");
    }
    return -RT_ERROR;
}
MSH_CMD_EXPORT(mount_sd, mount sd card.);
#endif

