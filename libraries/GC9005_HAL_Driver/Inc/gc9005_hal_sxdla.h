/**
  ******************************************************************************
  * @file    gc9005_hal_sxdla.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-18
  * @brief   This file contains all the functions prototypes for the SXDLA
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_SXDLA_H__
#define __GC9005_HAL_SXDLA_H__

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_SXDLA_MODULE_ENABLED

typedef struct
{
    __IO uint32_t CTRL;
    __IO uint32_t START;
    __IO uint32_t INTR_MASK;
    __IO uint32_t INTR_STAT;
    __IO uint32_t CMD_ADDR;
    __IO uint32_t MAX_CMD;
    __IO uint32_t ADDR_OFFSET;
    __IO uint32_t MAX_RTIME;
    __IO uint32_t CH1_RD_CNT;
    __IO uint32_t CH2_RD_CNT;
    __IO uint32_t CH3_RD_CNT;
    __IO uint32_t SUMB_RD_CNT;
    __IO uint32_t SUMC_RD_CNT;
    __IO uint32_t WB_CNT;
    __IO uint32_t SUM_CNT;
    __IO uint32_t CHNL_CNT;
    __IO uint32_t RUM_CMD_ADDR;
    __IO uint32_t VERSION;
}sxdla_TypeDef;

#define GC_SXDLA_BASE (0x41006000)

enum
{
    //CTRL
    SXDLA_BUSY = 0x80000000,
    SXDLA_EN = 0x1,

    //START
    SXDLA_START = 0x1,

    //RESET
    SXDLA_NORMAL = 0,
    SXDLA_RESET  = 0x2,

    //INTR
    SXDLA_DONE = 0x1,
    SXDLA_TIMEOUT = 0x2,
    SXDLA_CMDOVER = 0x4,
    SXDLA_CMDERR = 0x8

};

typedef struct
{
    uint32_t cmd_addr;
    uint32_t addr_offset;
    uint8_t  intrEn;
    uint8_t  ClearCnt;
}SXDLA_InitStruct;

typedef struct
{
    uint32_t ch1_rd_cnt;
    uint32_t ch2_rd_cnt;
    uint32_t ch3_rd_cnt;
    uint32_t sumb_rd_cnt;
    uint32_t sumc_rd_cnt;
    uint32_t wb_cnt;
    uint32_t sum_cnt;
    uint32_t cur_chnl;
    uint32_t run_cmd_addr;
}SXDLA_RunCounters;


void SXDLA_StructInitDome(SXDLA_InitStruct* initStruct, uint32_t cmd_addr);
void SXDLA_init(SXDLA_InitStruct* initStruct);
uint32_t SXDLA_Start();
void SXDLA_Reset();
void SXDLA_SetIntrMask(uint32_t masks);
void SXDLA_ClearIntrStatus(uint32_t masks);
uint32_t SXDLA_GetIntrStatus();
uint32_t SXDLA_GetWorkingStatus();
void SXDLA_SetErrorParam(uint32_t MaxCmdLen, uint32_t MaxRunCycle);
void SXDLA_GetCounters(SXDLA_RunCounters* sxdla_counters); 

#endif /* HAL_SXDLA_MODULE_ENABLED */
#ifdef __cplusplus
 }
#endif
#endif /* __GC9005_HAL_SXDLA_H__ */
