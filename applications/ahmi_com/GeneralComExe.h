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
#ifndef __GENERAL_COM_EXE_H__
#define __GENERAL_COM_EXE_H__

/******************************************************************************
* Include Files
******************************************************************************/
#include "protocol_uart.h"

/******************************************************************************
* Macros
******************************************************************************/
#define MODULE_INFO_REG_ID_START            10000
#define MODULE_INFO_REG_ID_END              11000
#define MAX_NUM_OF_REG_IN_ONE_OPERATION     16
#define NUM_OF_GET_REG_FIFO                 10
#define NUM_OF_STRING_MAX                   32
#define REG_OPERA_BUFFER_SIZE               40
#define MAX_NUM_OF_SINGLE_STR_LEN           480

#if (MAX_NUM_OF_SINGLE_STR_LEN > MAX_NUM_OF_REG_IN_ONE_OPERATION * NUM_OF_STRING_MAX)
#define MAX_NUM_OF_STR_LEN                  MAX_NUM_OF_SINGLE_STR_LEN
#else
#define MAX_NUM_OF_STR_LEN                  (MAX_NUM_OF_REG_IN_ONE_OPERATION * NUM_OF_STRING_MAX)
#endif

#define NUM_OF_SET_REG_PER_ONCE_MAX         60

/******************************************************************************
* Types
******************************************************************************/
typedef struct
{
    uint32_t mID;
    uint32_t mValue;
} RegInfo_t;

typedef struct
{
    uint32_t mID;
    uint16_t mLen;
    uint8_t* mStr;
    uint16_t mOffset;
} StrRegInfo_t;

typedef enum
{
    REQ_RESP_TYPE_NONE,     // not need response
    REQ_RESP_TYPE_NORMAL,   // need response with normal(without reg id)
    REQ_RESP_TYPE_WITH_ID,  // need response with reg id
} ReqRespType_enum;

typedef void (*GetRegCallback)(uint32_t num_of_reg, uint32_t* reg_id, uint32_t* reg_val);

typedef union
{
    struct 
    {
        uint16_t size;
        uint8_t dat[510];
    }buffer;

    SetReg_t set_reg[16];
    GetReg_t get_reg[16];
    SetStrReg_t set_str_reg;
    SetStrReg_t get_str_reg;
    
    struct 
    {
        uint8_t reserved[200];
        RespState_t resp;
        RespRegState_t reg_info[16];
    }resp_set_reg;
    
    struct 
    {
        uint8_t reserved[200];
        RespReg_t resp;
        SetReg_t reg_info[16];
    }resp_get_reg;
    
    struct 
    {
        uint8_t reserved[200];
        RespState_t resp;
        RespRegState_t reg_info;
    }resp_set_str_reg;

    struct 
    {
        uint8_t reserved[1490];
        RespStrReg_t resp;
    }resp_get_str_reg;
} CommonBuffer_t;

typedef struct
{
    uint8_t* str;
    uint16_t str_num;
    uint8_t* long_str;
    uint16_t long_str_num;
} GeneralComTest_t;
/******************************************************************************
* Extern Functions
******************************************************************************/
/**
  * @brief  general communicate execute function initial
  * @note
  * @param  None
  * @retval None
  */
void GeneralCom_ExeInit( void );
void GeneralCom_SetReg(uint8_t req_resp, uint8_t num_of_reg, RegInfo_t* reg);
void GeneralCom_GetReg(uint8_t num_of_reg, uint32_t *id);
void GeneralCom_GetStrReg(uint32_t reg_id, uint16_t str_len);
void GeneralCom_SetStrReg(uint8_t req_resp, uint32_t reg_id,uint32_t num, uint8_t *str);
void GeneralCom_SetRegRespState(RespState_t* resp);
void GeneralCom_GetRegResp(RespReg_t* resp);
void GeneralCom_GetStrRegResp(RespStrReg_t* resp);
void GeneralCom_WriteRegRespCbfunc(uint32_t num, RegInfo_t* pReg);
void GeneralCom_WriteStrRegRespCbfunc(uint32_t num, uint32_t id, uint8_t* str);

#endif
