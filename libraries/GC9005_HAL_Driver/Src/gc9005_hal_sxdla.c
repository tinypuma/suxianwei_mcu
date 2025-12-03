/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-07-22     mazy         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_SXDLA_MODULE_ENABLED

 /**
  * @brief  A demo to initilize sxdla struct
  * @param  initStruct: A sturct where stores SXDLA base parameters.
  *         cmd_addr  : sxdla command start address
  * @retval void
  */
void SXDLA_StructInitDome(SXDLA_InitStruct* initStruct, uint32_t cmd_addr)
{

    initStruct->intrEn = SXDLA_DONE | SXDLA_TIMEOUT | SXDLA_CMDOVER | SXDLA_CMDERR;
    initStruct->addr_offset = 0x20000000;
    initStruct->cmd_addr = cmd_addr;
    initStruct->ClearCnt = 1;
    return;
}
          


/**
  * @brief  Initialize SXDLA register
  * @param  initStruct: A sturct where stores SXDLA base parameters.
  * @retval void
  */
void SXDLA_init(SXDLA_InitStruct* initStruct)
{
   sxdla_TypeDef * SXDLAreg;

   SXDLAreg = (sxdla_TypeDef*) GC_SXDLA_BASE;

   SXDLAreg->CTRL = SXDLA_NORMAL | SXDLA_EN;
   SXDLAreg->INTR_MASK = initStruct->intrEn;
   SXDLAreg->INTR_STAT = 0;
   SXDLAreg->CMD_ADDR  = initStruct->cmd_addr;
   SXDLAreg->ADDR_OFFSET = initStruct->addr_offset;
   if(initStruct->ClearCnt)
   {
       SXDLAreg->CH1_RD_CNT = 0;
       SXDLAreg->CH2_RD_CNT = 0;
       SXDLAreg->CH3_RD_CNT = 0;
       SXDLAreg->SUMB_RD_CNT = 0;
       SXDLAreg->SUMC_RD_CNT = 0;
       SXDLAreg->WB_CNT = 0;
       SXDLAreg->SUM_CNT = 0;
   }
   return;
}


/**
  * @brief  send a start flag to SXDLA
  * @param  
  * @retval 1: Success to start SXDLA
  *         0: Fail to start SXDLA
  */
uint32_t SXDLA_Start()
{

    sxdla_TypeDef * SXDLAreg;
    int retry = 0;

    SXDLAreg = (sxdla_TypeDef*) GC_SXDLA_BASE;

    // return 1 means SXDLA busy
    if(SXDLA_GetWorkingStatus()) return 0;


    SXDLAreg->START = SXDLA_START;

    // if START not go to 0, SXDLA is not be started.
    while(SXDLAreg->START == 1 && retry<1000)
    {
        retry++;
    }


    if(retry == 1000 && SXDLAreg->START == 1) return 0;

    return 1;
}


/**
  * @brief  send a reset flag to SXDLA
  * @param  
  * @retval 
  */
void SXDLA_Reset()
{

   sxdla_TypeDef * SXDLAreg;

   SXDLAreg = (sxdla_TypeDef*) GC_SXDLA_BASE;

   SXDLAreg->CTRL = SXDLAreg->CTRL | SXDLA_RESET;

   SXDLAreg->CTRL = SXDLAreg->CTRL & (~SXDLA_RESET);

}

 /**
  * @brief  set intr mask of SXDLA
  * @param  intr mask
  * @retval 
  */
void SXDLA_SetIntrMask(uint32_t masks)
{

   sxdla_TypeDef * SXDLAreg;

   SXDLAreg = (sxdla_TypeDef*) GC_SXDLA_BASE;

   SXDLAreg->INTR_MASK = masks;
}        

  /**
  * @brief  clear intr status of SXDLA
  * @param  intr mask
  * @retval 
  */
void SXDLA_ClearIntrStatus(uint32_t masks)
{

   sxdla_TypeDef * SXDLAreg;

   SXDLAreg = (sxdla_TypeDef*) GC_SXDLA_BASE;

   SXDLAreg->INTR_STAT = SXDLAreg->INTR_STAT & (~masks);
}     


  /**
  * @brief  get intr status of SXDLA
  * @param 
  * @retval interrupt status
  */
uint32_t SXDLA_GerIntrStatus()
{

   sxdla_TypeDef * SXDLAreg;

   SXDLAreg = (sxdla_TypeDef*) GC_SXDLA_BASE;

   return SXDLAreg->INTR_STAT;
}     
            
  /**
  * @brief  get working status of SXDLA
  * @param 
  * @retval 0: SXDLA idle
  *         1: SXDLA busy
  */
uint32_t SXDLA_GetWorkingStatus()
{

   sxdla_TypeDef * SXDLAreg;

   SXDLAreg = (sxdla_TypeDef*) GC_SXDLA_BASE;

   if((SXDLAreg->CTRL & SXDLA_BUSY)!=0) return 1;
   else return 0;

}          


  /**
  * @brief  set max commmand lenght and max run cycles of SXDLA.
  *         This two parameter is for debug, and fault state quit.
  * @param  MaxCmdLen: max command length
  *         MAXRunCycle: max run cycle
  * @retval 
  */
void SXDLA_SetErrorParam(uint32_t MaxCmdLen, uint32_t MaxRunCycle)
{

   sxdla_TypeDef * SXDLAreg;

   SXDLAreg = (sxdla_TypeDef*) GC_SXDLA_BASE;


   SXDLAreg->MAX_CMD = MaxCmdLen;
   SXDLAreg->MAX_RTIME = MaxRunCycle;

}

  /**
  * @brief  Get debug counter of SXDLA.
  * @param  SXDLA_counters->ch1_rd_cnt: channel 1 of linebuffer read data count.
  *         SXDLA_counters->ch2_rd_cnt: channel 2 of linebuffer read data count.
  *         SXDLA_counters->ch3_rd_cnt: channel 3 of linebuffer read data count.
  *         SXDLA_counters->sumb_rd_cnt: sum b of SUM3 read data count.
  *         SXDLA_counters->sumc_rd_cnt: sum c of SUM3 read data count.
  *         SXDLA_counters->wb_cnt: write back module write data count.
  *         SXDLA_counters->sum_cnt: sum module processing data count.
  *         SXDLA_counters->cur_chnl: current processing channel number.
  *         SXDLA_counters->run_cmd_addr: current processing commmand address.
  * @retval 
  */
void SXDLA_GetCounters(SXDLA_RunCounters* sxdla_counters)
{

   sxdla_TypeDef * SXDLAreg;

   SXDLAreg = (sxdla_TypeDef*) GC_SXDLA_BASE;

   sxdla_counters->ch1_rd_cnt = SXDLAreg->CH1_RD_CNT;
   sxdla_counters->ch2_rd_cnt = SXDLAreg->CH2_RD_CNT;
   sxdla_counters->ch3_rd_cnt = SXDLAreg->CH3_RD_CNT;
   sxdla_counters->sumb_rd_cnt = SXDLAreg->SUMB_RD_CNT;
   sxdla_counters->sumc_rd_cnt = SXDLAreg->SUMC_RD_CNT;
   sxdla_counters->wb_cnt = SXDLAreg->WB_CNT;
   sxdla_counters->sum_cnt = SXDLAreg->SUM_CNT;
   sxdla_counters->cur_chnl = SXDLAreg->CHNL_CNT;
   sxdla_counters->run_cmd_addr = SXDLAreg->RUM_CMD_ADDR;
}
#endif
