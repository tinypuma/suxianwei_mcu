////////////////////////////////////////////////////////////////////////////////
// Company:
// Engineer:     AHMI Team
//
// Create Date:   2020/02/24
// File Name:     GeneralCom_sharememory.c
// Project Name:  ahmi_eb
//
// Revision: 1.00 - File Create 2020/02/24 by Chengbingbing
//
////////////////////////////////////////////////////////////////////////////////
/******************************************************************************
* Include Files
******************************************************************************/
#include "generalcom_sharememory.h"

/******************************************************************************
* Variable
******************************************************************************/

/******************************************************************************
* Local Functions
******************************************************************************/

/**
  * @brief  set ide register
  * @note
  * @param  req_resp: request cpu1 response flag, 0: not need response,1 : need response
  * @param  num_of_reg: number of register
  * @param  reg: pointer of register information 
  * @param  timeout: the timeout of wait for cpu1 response when req_resp = 1. if req_resp=0, the timeout can be set to any value
  * @param  resp_cb: callback of cpu1 response when req_resp=1. If req_resp=0, the resp_cb can be set to any value
  * @retval 
  */
uint8_t GeneralComShm_SetReg(uint8_t req_resp, uint8_t num_of_reg, ShmRegInfo_t* reg, uint32_t timeout, SetRegRespCallback resp_cb)
{
    uint8_t i;
    if (num_of_reg == 0)
    {
        return 0;
    }

#if defined(CHIP_GC9002)
    for (i = 0; i < num_of_reg; i++)
    {
        csi_ahmi_SetRegValue(reg[i].mID, reg[i].mValue);
    }
#else
    if (req_resp)
    {
        ShareMemory_SendDataFrame(1, num_of_reg, (SendValueType*)reg, timeout, NULL, (ResponseCB)resp_cb);
    }
    else
    {
        ShareMemory_SendDataFrame(0, num_of_reg, (SendValueType*)reg, 100, NULL, NULL);
    }
#endif

    return 1;
}

/**
  * @brief  get ide register
  * @note
  * @param  num_of_reg: number of register
  * @param  reg_id: pointer of register id 
  * @param  timeout: the timeout of wait for cpu1 response
  * @param  resp_cb: callback of cpu1 response
  * @retval None
  */
void GeneralComShm_GetReg(uint32_t num_of_reg, uint32_t* reg_id, uint32_t timeout, SetRegRespCallback resp_cb)
{
    if ((num_of_reg == 0)
        || (resp_cb == NULL))
    {
        return;
    }

#if defined(CHIP_GC9002)

#else
    ShareMemory_ReadDataFrame(num_of_reg, reg_id, timeout, NULL, resp_cb);
#endif
}

/**
  * @brief  set ide string register
  * @note   only set one string register once
  * @param  req_resp: request cpu1 response flag, 0: not need response,1 : need response
  * @param  reg_id: register id
  * @param  str: pointer of string 
  * @param  str_len: length of string
  * @param  timeout: the timeout of wait for cpu1 response when req_resp = 1. if req_resp=0, the timeout can be set to any value
  * @param  resp_cb: callback of cpu1 response when req_resp=1. If req_resp=0, the resp_cb can be set to any value
  * @retval None
  */
void GeneralComShm_SetStrReg(uint8_t req_resp, uint32_t reg_id, uint8_t* str, uint32_t str_len, uint32_t timeout, SetRegRespCallback resp_cb)
{
    if (!str_len)
    {
        return;
    }

#if defined(CHIP_GC9002)
    csi_ahmi_SetStrRegValue(reg_id, str, str_len);
#else
    if (req_resp)
    {
        ShareMemory_SendStringFrame(1, reg_id, str_len, str, timeout, NULL, (ResponseCB)resp_cb);
    }
    else
    {
        ShareMemory_SendStringFrame(0, reg_id, str_len, str, 0, NULL, NULL);
    }
#endif
}

/**
  * @brief  get string register
  * @note
  * @param  num_of_reg: number of register
  * @param  reg_id: pointer of register id 
  * @param  timeout: the timeout of wait for cpu1 response
  * @param  resp_cb: callback of cpu1 response
  * @retval None
  */
void GeneralComShm_GetStrReg(uint32_t reg_id, uint32_t str_len, uint32_t timeout, GetStrRegSuccCallback resp_cb)
{
    if ((str_len == 0)
        || (resp_cb == NULL))
    {
        return;
    }

    ShareMemory_ReadStringFrame(reg_id, str_len, timeout, NULL, resp_cb);
}


/**
  * @brief  set ide register using sharemenory raw function
  * @note   
  * @param  refer ShareMemory_SendDataFrame function
  * @retval refer ShareMemory_SendDataFrame function
  */
uint32_t GeneralComShm_SetRegRaw(uint32_t response, uint32_t DataNumber, ShmRegInfo_t* pData, uint32_t wait, 
                                 SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    return ShareMemory_SendDataFrame(response, DataNumber, (SendValueType*)pData, wait, sendFramecbfunc, responsecbfunc);
}

/**
  * @brief  get ide register using sharemenory raw function
  * @note   
  * @param  refer ShareMemory_ReadDataFrame function
  * @retval refer ShareMemory_ReadDataFrame function
  */
uint32_t GeneralComShm_GetRegRaw(uint32_t DataNumber, uint32_t* pData, uint32_t wait, SendFrameCB sendFramecbfunc, 
                                 ResponseCB responsecbfunc)
{
    return ShareMemory_ReadDataFrame(DataNumber, pData, wait, sendFramecbfunc, responsecbfunc);
}

/**
  * @brief  set ide string register using sharemenory raw function
  * @note   
  * @param  refer ShareMemory_SendStringFrame function
  * @retval refer ShareMemory_SendStringFrame function
  */
uint32_t GeneralComShm_SetStrRegRaw(uint32_t response, uint32_t ID, uint32_t DataNumber, uint8_t* pData, 
                                    uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    return ShareMemory_SendStringFrame(response, ID, DataNumber, pData, wait, sendFramecbfunc, responsecbfunc);
}
