#ifndef __APP_TAG_PROCESS_H__
#define __APP_TAG_PROCESS_H__

#include "stdint.h"
#include "string.h"
#include "stdlib.h"
#include "gc90x_shmemmanage.h"
#include "gc90x_shmemtransport.h"

#ifndef BOOLE_TRUE
   #define BOOLE_TRUE  1
#endif
#ifndef BOOLE_FALSE
   #define BOOLE_FALSE 0
#endif

//#define TAGHANDLER_TAG_TRANSMIT_CHANGED/*寄存器值改变才传输*/

#define TAGHANDLER_SET_TAG_INDEX_END   512/*设置寄存器最大个数*/
#define TAGHANDLER_GET_TAG_INDEX_END   256/*读寄存器最大个数*/

#define TAGHANDLER_MAX_STRING_SET_LENTH         480/*字符串最大长度*/
#define TAGHANDLER_SET_STRING_TAG_INDEX_END     60/*字符串寄存器最大个数*/

#define TAGHANDLER_MAX_GET_TAG_NUM_BY_SHAREMEMORY     10/*读寄存器一次sharememory通讯最大个数*/
#define TAGHANDLER_MAX_SET_TAG_NUM_BY_SHAREMEMORY     20/*设置寄存器一次sharememory通讯最大个数*/

#define TAGHANDLER_INVALID_INDEX  0xFFFF
typedef struct
{
    uint16_t  index;
    uint16_t reg_id;
    uint16_t delay_cnt;

} SetTagType;

typedef struct
{
    uint16_t  index;
    uint16_t reg_id;
    uint16_t delay_cnt;
} GetTagType;




typedef struct
{
    uint16_t  index;
    uint16_t reg_id;
    uint16_t delay_cnt;
} SetStringTagType;


typedef struct
{
	uint32_t mRegId;
    uint32_t mRegLen;
	uint8_t mStr[TAGHANDLER_MAX_STRING_SET_LENTH];
}StrCtx_Typedef;


#define   WRITE_STR_REG_FLAG  1
#define   READ_STR_REG_FLAG   2

typedef struct
{
    int32_t *SetRegDataArr;
    int32_t *SetRegPreDataArr;
    uint8_t *RefreshRegFlag;
    uint16_t *SetRegDelayCnt;
    SetTagType *SetTagTab;
    
    int32_t *GetRegDataArr;
    uint8_t *GetRegDelayCnt; 
    uint8_t *RefreshGetRegFlag;
    GetTagType *GetTagTab; 

    StrCtx_Typedef *StrCtx;
    uint8_t *StringRefreshFlag;
    SetStringTagType *SetStringTagTab;


}TagHandler_tsBuffer;

typedef struct
{
   uint8_t startControlBuzzerFlag;
   uint32_t BuzzerOnDurationUnit10ms;
   TagHandler_tsBuffer tsBuffer;
}TagHandler_tsWorkBuf;

uint8_t TagHandler_u8Init(void);
void TagHandler_vAHMIUsrDef_SetReg(uint32_t regId, uint32_t regNum); 
void TagHandler_vAHMIUsrDef_GetTag(uint32_t regId);
int32_t TagHandler_int32GetGetTagValue(uint32_t regId);
void TagHandler_vAHMIUsrDef_SetStringReg(uint32_t id, uint8_t* str, uint32_t strlen );
void TagHandler_vAHMIUsrDef_GetStringReg(uint32_t id,  uint16_t strlen );
void TagHandler_vGetGetStrValue(uint32_t regId, uint8_t *pReadBuf);
void TagHandler_GetWriteRegValue(uint32_t RegId, uint32_t RegValue);
void TagHandler_GetWriteStrRegValue(uint32_t reg_id, uint8_t *pData, uint32_t size);
void TagHandler_vAHMIUsrDef_beep_control(uint8_t on_off, uint32_t on_duration_unit10ms);
void TagHandler_vAHMIUsrDef_SetStringRegToBlank(uint32_t id, uint32_t strlen);
void TagHandler_vErrProcess(uint32_t err_code);
uint8_t TagHandler_vMain(void);







#endif
