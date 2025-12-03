////////////////////////////////////////////////////////////////////////////////
// Company:
// Engineer:     AHMI Team
//
// Create Date:   2020/02/24
// File Name:     GeneralCom_sharememory.h
// Project Name:  ahmi_eb
//
// Revision: 1.00 - File Create 2020/02/24 by Chengbingbing
//
////////////////////////////////////////////////////////////////////////////////
#ifndef __GENERALCOM_SHAREMEMORY_H__
#define __GENERALCOM_SHAREMEMORY_H__

/******************************************************************************
* Include Files
******************************************************************************/
#include "gc90x_shmemmanage.h"
#include "stdio.h"
#include "string.h"

/******************************************************************************
* Macros
******************************************************************************/

/******************************************************************************
* Types
******************************************************************************/
typedef struct
{
    uint32_t mID;
    uint32_t mValue;
} ShmRegInfo_t;

#if defined(CHIP_GC9002)
/** 
  * @brief  state for sending frame and waiting for response.
  */      
 typedef enum ShareMemorySendState_Type
{
    SEND_NULL        = 0,           //no send request.
    SEND_SUCCESS,                   //send frame success.
    SEND_FAILED,                    //failed to send a freme
    SEND_WAITING,                   //waiting to send a frame.
    SEND_TIMEOUT,                   //time out for sending a frame.
    SEND_LENILLEGAL,                //frame's length is too big.
    SEND_NOBUFFER,                  //manage module has no buffer for frame. 
    SEND_BLOCKED,                   //send frame operation is blocked.
    RESPONSE_SUCCESS = 0x10000,     //get a respone.
    RESPONSE_WAITING = 0x20000,     //waiting for response.
    RESPONSE_TIMEOUT = 0x30000,     //time out for waiting the reponse.
    RESPONSE_NOBUFFER = 0x40000     //no buffer for waiting the reponse information.
}SHMemSendState;

typedef void(*ResponseCB)(SHMemSendState state, uint32_t * pData, uint32_t size);
typedef void(*SendFrameCB)(SHMemSendState state);
#endif

typedef void (*GetStrRegSuccCallback)(SHMemSendState state, uint32_t * pData, uint32_t size);
typedef void (*SetRegRespCallback)(SHMemSendState state, uint32_t * pData, uint32_t size);

/******************************************************************************
* Extern Functions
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
uint8_t GeneralComShm_SetReg(uint8_t req_resp, uint8_t num_of_reg, ShmRegInfo_t* reg, uint32_t timeout, SetRegRespCallback resp_cb);

/**
  * @brief  get ide register
  * @note
  * @param  num_of_reg: number of register
  * @param  reg_id: pointer of register id 
  * @param  timeout: the timeout of wait for cpu1 response
  * @param  resp_cb: callback of cpu1 response
  * @retval None
  */
void GeneralComShm_GetReg(uint32_t num_of_reg, uint32_t* reg_id, uint32_t timeout, SetRegRespCallback resp_cb);
                          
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
void GeneralComShm_SetStrReg(uint8_t req_resp, uint32_t reg_id, uint8_t* str, uint32_t str_len, uint32_t timeout, SetRegRespCallback resp_cb);

/**
  * @brief  get string register
  * @note
  * @param  num_of_reg: number of register
  * @param  reg_id: pointer of register id 
  * @param  timeout: the timeout of wait for cpu1 response
  * @param  resp_cb: callback of cpu1 response
  * @retval None
  */
void GeneralComShm_GetStrReg(uint32_t reg_id, uint32_t str_len, uint32_t timeout, GetStrRegSuccCallback resp_cb);

/**
  * @brief  set ide register using sharemenory raw function
  * @note   
  * @param  refer ShareMemory_SendDataFrame function
  * @retval refer ShareMemory_SendDataFrame function
  */
uint32_t GeneralComShm_SetRegRaw(uint32_t response, uint32_t DataNumber, ShmRegInfo_t* pData, uint32_t wait, 
                                 SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc);

/**
  * @brief  get ide register using sharemenory raw function
  * @note   
  * @param  refer ShareMemory_ReadDataFrame function
  * @retval refer ShareMemory_ReadDataFrame function
  */
uint32_t GeneralComShm_GetRegRaw(uint32_t DataNumber, uint32_t* pData, uint32_t wait, SendFrameCB sendFramecbfunc, 
                              ResponseCB responsecbfunc);

/**
  * @brief  set ide string register using sharemenory raw function
  * @note   
  * @param  refer ShareMemory_SendStringFrame function
  * @retval refer ShareMemory_SendStringFrame function
  */
uint32_t GeneralComShm_SetStrRegRaw(uint32_t response, uint32_t ID, uint32_t DataNumber, uint8_t* pData, 
                                  uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc);
#endif
