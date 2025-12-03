////////////////////////////////////////////////////////////////////////////////
// Company:
// Engineer:     AHMI Team
//
// Create Date:   2020/02/24
// File Name:     GeneralComExe.c
// Project Name:  ahmi_eb
//
// Revision: 1.00 - File Create 2020/02/24 by Chengbingbing
//
////////////////////////////////////////////////////////////////////////////////
/******************************************************************************
* Include Files
******************************************************************************/
#include "generalcomexe.h"
#include "generalcom_sharememory.h"
#include "generalcom_moduleinfo.h"
#include "protocol_uart.h"

/******************************************************************************
* Variable
******************************************************************************/
extern AHMIProtInitPara_t AHMIProtInitPara;
#if (__INDICATOR_LIGHT_AUTO_FLASHING_SUPPORT__ == 1)
extern indicator_light_config_t indicator_light_cfg_para;
extern indicator_light_t *indicator_light_para;
#endif

CommonBuffer_t CommonBuffer;
GeneralComTest_t tst;
#if (__INDICATOR_LIGHT_AUTO_FLASHING_SUPPORT__ == 1)
SendValueType *fill_reg = NULL;
#endif

/******************************************************************************
* Local Functions
******************************************************************************/
static void GeneralCom_SetRegResponseCallback(SHMemSendState state, uint32_t *pData, uint32_t size);
static void GeneralCom_SetStrRegResponseCallback(SHMemSendState state, uint32_t *pData, uint32_t size);
static void GeneralCom_GetRegResponseCallback(SHMemSendState state, uint32_t *pData, uint32_t size);
static void GeneralCom_GetStrRegResponseCallback(SHMemSendState state, uint32_t *pData, uint32_t size);

/**
  * @brief  general communicate execute function initial
  * @note
  * @param  None
  * @retval None
  */
void GeneralCom_ExeInit( void )
{
#if (__INDICATOR_LIGHT_AUTO_FLASHING_SUPPORT__ == 1)
    fill_reg = (SendValueType *)malloc(sizeof(SendValueType) * NUM_OF_SET_REG_PER_ONCE_MAX);
    if (fill_reg != NULL)
    {
        memset(fill_reg, 0, sizeof(SendValueType)* NUM_OF_SET_REG_PER_ONCE_MAX);
    }
#endif
}

/**
  * @brief  callback function of set ide register
  * @note
  * @param  state: state of response
  * @param  pData: the data of response
  * @param  size:  size of response data
  * @retval None
  */
static void GeneralCom_SetRegResponseCallback(SHMemSendState state, uint32_t *pData, uint32_t size)
{
    uint32_t frameByteSize = 0;

    //If get a response frame
    if (RESPONSE_SUCCESS == state)
    {
        /* Get frame byte size. */
        frameByteSize = *(pData++);

        //Get a useful frame
        if ((frameByteSize * 2) == (size - 1))
        {
            uint8_t i;

            if (frameByteSize > 16)
            {
                frameByteSize = 16;
            }
            CommonBuffer.resp_set_reg.resp.mFrameErr = 0;
            CommonBuffer.resp_set_reg.resp.mRegNum = frameByteSize;
            CommonBuffer.resp_set_reg.resp.pReg = CommonBuffer.resp_set_reg.reg_info;
            for (i = 0; i < CommonBuffer.resp_set_reg.resp.mRegNum; i++)
            {
                CommonBuffer.resp_set_reg.reg_info[i].mID = *(pData++);
                if (*(pData++) == 0x00000001)
                {
                    CommonBuffer.resp_set_reg.reg_info[i].mState = 0;
                }
                else
                {
                    CommonBuffer.resp_set_reg.reg_info[i].mState = 0;
                }
            }

            GeneralCom_SetRegRespState(&CommonBuffer.resp_set_reg.resp);
        }
        else        //Get a wrong frame.
        {
        }
    }
    else if (RESPONSE_TIMEOUT == state)    //time out for waiting the reponse.
    {
    }
}

/**
  * @brief  callback function of set ide string register
  * @note
  * @param  state: state of response
  * @param  pData: the data of response
  * @param  size:  size of response data
  * @retval None
  */
static void GeneralCom_SetStrRegResponseCallback(SHMemSendState state, uint32_t *pData, uint32_t size)
{
    uint32_t frameByteSize = 0;
    uint32_t executeResult = 0;
    uint32_t id = 0;

    //If get a response frame
    if (RESPONSE_SUCCESS == state)
    {
        //Get a useful frame
        if (size == 2)
        {
            /* Get frame byte size. */
            id = *(pData++);

            /* Get execute result*/
            executeResult =  *(pData++);

            CommonBuffer.resp_set_str_reg.resp.mFrameErr = 0;
            CommonBuffer.resp_set_str_reg.resp.mRegNum = 1;
            CommonBuffer.resp_set_str_reg.resp.pReg = &CommonBuffer.resp_set_str_reg.reg_info;
            CommonBuffer.resp_set_str_reg.reg_info.mID = id;

            if (executeResult == 1)
            {
                CommonBuffer.resp_set_str_reg.reg_info.mState = 0;
            }
            else if (executeResult == 2)
            {
                CommonBuffer.resp_set_str_reg.reg_info.mState = 0;
            }
            else if (executeResult == 3)
            {
                CommonBuffer.resp_set_str_reg.reg_info.mState = 0;
            }
            else
            {
                CommonBuffer.resp_set_str_reg.reg_info.mState = 0;
            }
            GeneralCom_SetRegRespState(&CommonBuffer.resp_set_reg.resp);
        }
        else        //Get a wrong frame.
        {
        }
    }
    else if (RESPONSE_TIMEOUT == state)    //time out for waiting the reponse.
    {
    }
}

/**
  * @brief  callback function of get ide register
  * @note
  * @param  state: state of response
  * @param  pData: the data of response
  * @param  size:  size of response data
  * @retval None
  */
static void GeneralCom_GetRegResponseCallback(SHMemSendState state, uint32_t *pData, uint32_t size)
{
    uint32_t frameByteSize = 0;

    //If get a response frame
    if (RESPONSE_SUCCESS == state)
    {
        /* Get frame byte size. */
        frameByteSize = *(pData++);

        //Get a useful frame
        if ((frameByteSize * 2) == (size - 1))
        {
            uint8_t i;
            if (frameByteSize > 16)
            {
                frameByteSize = 16;
            }
            CommonBuffer.resp_get_reg.resp.mRegNum = frameByteSize;
            CommonBuffer.resp_get_reg.resp.pReg = CommonBuffer.resp_get_reg.reg_info;
            for (i = 0; i < CommonBuffer.resp_get_reg.resp.mRegNum; i++)
            {
                CommonBuffer.resp_get_reg.reg_info[i].mID = *(pData++);
                CommonBuffer.resp_get_reg.reg_info[i].mVal = *(pData++);
            }

            GeneralCom_GetRegResp(&CommonBuffer.resp_get_reg.resp);
        }
        else        //Get a wrong frame.
        {
        }
    }
    else if (RESPONSE_TIMEOUT == state)    //time out for waiting the reponse.
    {
    }
}

/**
  * @brief  callback function of get ide string register
  * @note
  * @param  state: state of response
  * @param  pData: the data of response
  * @param  size:  size of response data
  * @retval None
  */
static void GeneralCom_GetStrRegResponseCallback(SHMemSendState state, uint32_t *pData, uint32_t size)
{
    uint32_t frameByteSize = 0;
    uint32_t id = 0;
    uint32_t sizeOfString = 0;
    uint8_t *pString = NULL;
    uint16_t i;

    //If get a response frame
    if (RESPONSE_SUCCESS == state)
    {
        id = *(pData++);

        /* Get frame byte size. */
        frameByteSize = *(pData++);

        //Get a useful frame
        if (((frameByteSize + 3) / 4) == (size - 2))
        {
            sizeOfString = frameByteSize;
            //Get ID and value

            pString = (uint8_t *)pData;

            CommonBuffer.resp_get_str_reg.resp.mID = id;
            CommonBuffer.resp_get_str_reg.resp.mNum = sizeOfString;
            CommonBuffer.resp_get_str_reg.resp.pStr = pString;
            GeneralCom_GetStrRegResp(&CommonBuffer.resp_get_str_reg.resp);
        }
        else        //Get a wrong frame.
        {
        }
    }
    else if (RESPONSE_TIMEOUT == state)    //time out for waiting the reponse.
    {
    }
}

void GeneralCom_WriteRegRespCbfunc(uint32_t num, RegInfo_t* pReg)
{
    uint8_t i;
    if (num > 16)
    {
        num = 16;
    }
    
    CommonBuffer.resp_get_reg.resp.mRegNum = num;
    CommonBuffer.resp_get_reg.resp.pReg = CommonBuffer.resp_get_reg.reg_info;
    for (i = 0; i < CommonBuffer.resp_get_reg.resp.mRegNum; i++)
    {
        CommonBuffer.resp_get_reg.reg_info[i].mID = pReg[i].mID;
        CommonBuffer.resp_get_reg.reg_info[i].mVal = pReg[i].mValue;
    }

    GeneralCom_GetRegResp(&CommonBuffer.resp_get_reg.resp);
}

void GeneralCom_WriteStrRegRespCbfunc(uint32_t num, uint32_t id, uint8_t* str)
{
    CommonBuffer.resp_get_str_reg.resp.mID = id;
    CommonBuffer.resp_get_str_reg.resp.mNum = num;
    CommonBuffer.resp_get_str_reg.resp.pStr = str;
    GeneralCom_GetStrRegResp(&CommonBuffer.resp_get_str_reg.resp);
}


void GeneralCom_SetReg(uint8_t req_resp, uint8_t num_of_reg, RegInfo_t *reg)
{
    uint8_t i;
    uint8_t state;
    uint8_t cnt = 0;
    static uint32_t trans_cnt = 0;

    if (!num_of_reg)
    {
        return;
    }

    if (req_resp)
    {
        req_resp = 1;
    }

    // check module id and respond
    CommonBuffer.resp_set_reg.resp.mRegNum = 0;
    CommonBuffer.resp_set_reg.resp.pReg = CommonBuffer.resp_set_reg.reg_info;
    for (i = 0; i < num_of_reg; i++)
    {
        if ((reg[i].mID >= MODULE_INFO_REG_START) && (reg[i].mID <= MODULE_INFO_REG_END))
        {
            state = GeneralComMod_SetReg((ModuleInfoReg_t)reg[i].mID, reg[i].mValue);
            CommonBuffer.resp_set_reg.resp.mFrameErr = 0;
            CommonBuffer.resp_set_reg.resp.pReg[CommonBuffer.resp_set_reg.resp.mRegNum].mID = reg[i].mID;
            CommonBuffer.resp_set_reg.resp.pReg[CommonBuffer.resp_set_reg.resp.mRegNum].mState = state;
            CommonBuffer.resp_set_reg.resp.mRegNum++;
        }
//#if defined(CHIP_GC9002)
        else
        {
            CommonBuffer.resp_set_reg.resp.mFrameErr = 0;
            CommonBuffer.resp_set_reg.resp.pReg[CommonBuffer.resp_set_reg.resp.mRegNum].mID = reg[i].mID;
            CommonBuffer.resp_set_reg.resp.pReg[CommonBuffer.resp_set_reg.resp.mRegNum].mState = 0;
            CommonBuffer.resp_set_reg.resp.mRegNum++;
        }
//#endif
    }
    if (req_resp && CommonBuffer.resp_set_reg.resp.mRegNum)
    {
        GeneralCom_SetRegRespState(&CommonBuffer.resp_set_reg.resp);
    }

    cnt = 0;
    for (i = 0; i < num_of_reg; i++)
    {
        if ((reg[i].mID < MODULE_INFO_REG_START) || (reg[i].mID > MODULE_INFO_REG_END))
        {
            CommonBuffer.set_reg[cnt].mID = reg[i].mID;
            CommonBuffer.set_reg[cnt].mVal = reg[i].mValue;
            cnt++;
        }
    }

    if (cnt)
    {
        //printf("%d, %d, %d\r\n", trans_cnt++, CommonBuffer.set_reg[0].mID, CommonBuffer.set_reg[0].mVal);
#if (__INDICATOR_LIGHT_AUTO_FLASHING_SUPPORT__ == 1)
        if ((req_resp) || (fill_reg == NULL))
        {
            ShareMemory_SendDataFrame(req_resp, cnt, (SendValueType *)CommonBuffer.set_reg, 100, NULL,
                                      GeneralCom_SetRegResponseCallback);
        }
        else
        {
            uint8_t fill_cnt = 0;
            uint8_t i;

            memcpy(fill_reg, (SendValueType *)CommonBuffer.set_reg, sizeof(SendValueType)*cnt);
            fill_cnt = cnt;
            for (i = 0; i < indicator_light_cfg_para.num; i++)
            {
                if (indicator_light_para->light[i].refresh_flag)
                {
                    indicator_light_para->light[i].refresh_flag = 0;
                    fill_reg[fill_cnt].mID = indicator_light_cfg_para.start_reg_id + i;
                    if (indicator_light_para->light[i].on_off_state)
                    {
                        fill_reg[fill_cnt].mValue = indicator_light_para->light[i].index;
                    }
                    else
                    {
                        fill_reg[fill_cnt].mValue = 0;
                    }
                    fill_cnt++;
                    if (fill_cnt >= NUM_OF_SET_REG_PER_ONCE_MAX)
                    {
                        ShareMemory_SendDataFrame(0, fill_cnt, fill_reg, 100, NULL, NULL);
                        indicator_light_para->trans_tick = GCCOM_Tick_Read();
                        fill_cnt = 0;
                    }
                }
            }

            if (fill_cnt != 0)
            {
                ShareMemory_SendDataFrame(0, fill_cnt, fill_reg, 100, NULL, NULL);
                indicator_light_para->trans_tick = GCCOM_Tick_Read();
            }
        }
#else
        //ShareMemory_SendDataFrame(req_resp, cnt, (SendValueType *)CommonBuffer.set_reg, 100, NULL,
        //                          GeneralCom_SetRegResponseCallback);
        GeneralComShm_SetReg(req_resp, cnt, (ShmRegInfo_t *)CommonBuffer.set_reg, 0, NULL);
#endif
    }
    else
    {
        uint8_t fill_cnt = 0;
        uint8_t i;

#if (__INDICATOR_LIGHT_AUTO_FLASHING_SUPPORT__ == 1)
        cnt = 0;
        for (i = 0; i < num_of_reg; i++)
        {
            if ((reg[i].mID >= MODULE_INFO_REG_INDICATOR_LIGHT_START) && (reg[i].mID <= MODULE_INFO_REG_INDICATOR_LIGHT_END))
            {
                cnt++;
            }
        }

        if (cnt)
        {
            fill_cnt = cnt;
            for (i = 0; i < indicator_light_cfg_para.num; i++)
            {
                if (indicator_light_para->light[i].refresh_flag)
                {
                    indicator_light_para->light[i].refresh_flag = 0;
                    fill_reg[fill_cnt].mID = indicator_light_cfg_para.start_reg_id + i;
                    if (indicator_light_para->light[i].on_off_state)
                    {
                        fill_reg[fill_cnt].mValue = indicator_light_para->light[i].index;
                    }
                    else
                    {
                        fill_reg[fill_cnt].mValue = 0;
                    }
                    fill_cnt++;
                    if (fill_cnt >= NUM_OF_SET_REG_PER_ONCE_MAX)
                    {
                        ShareMemory_SendDataFrame(0, fill_cnt, fill_reg, 100, NULL, NULL);
                        indicator_light_para->trans_tick = GCCOM_Tick_Read();
                        fill_cnt = 0;
                    }
                }
            }

            if (fill_cnt != 0)
            {
                ShareMemory_SendDataFrame(0, fill_cnt, fill_reg, 100, NULL, NULL);
                indicator_light_para->trans_tick = GCCOM_Tick_Read();
            }
        }
#endif
    }

}

void GeneralCom_GetReg(uint8_t num_of_reg, uint32_t *id)
{
    uint8_t i;
    uint8_t state;
    uint8_t cnt = 0;
    uint32_t val;

    if (!num_of_reg)
    {
        return;
    }

    // check module id and respond
    CommonBuffer.resp_get_reg.resp.mRegNum = 0;
    CommonBuffer.resp_get_reg.resp.pReg = CommonBuffer.resp_get_reg.reg_info;
    for (i = 0; i < num_of_reg; i++)
    {
        if ((id[i] >= MODULE_INFO_REG_START) && (id[i] <= MODULE_INFO_REG_END))
        {
            if ((id[i] == MODULE_INFO_REG_LCD_CONTRAST)
                || (id[i] == MODULE_INFO_REG_LCD_SATURATION)
                || (id[i] == MODULE_INFO_REG_LCD_BRIGHTNESS))
            {
                continue;
            }

            state = GeneralComMod_GetReg(id[i], &val);
            CommonBuffer.resp_get_reg.resp.pReg[CommonBuffer.resp_get_reg.resp.mRegNum].mID = id[i];
            if (state)
            {
                CommonBuffer.resp_get_reg.resp.pReg[CommonBuffer.resp_get_reg.resp.mRegNum].mVal = 0;
            }
            else
            {
                CommonBuffer.resp_get_reg.resp.pReg[CommonBuffer.resp_get_reg.resp.mRegNum].mVal = val;
            }
            CommonBuffer.resp_get_reg.resp.mRegNum++;
        }
#if defined(CHIP_GC9002)
        else
        {
            val = csi_ahmi_GetTagValue(csi_ahmi_RegID2TagID(id[i]));
            CommonBuffer.resp_get_reg.resp.pReg[CommonBuffer.resp_get_reg.resp.mRegNum].mID = id[i];
            if (state)
            {
                CommonBuffer.resp_get_reg.resp.pReg[CommonBuffer.resp_get_reg.resp.mRegNum].mVal = 0;
            }
            else
            {
                CommonBuffer.resp_get_reg.resp.pReg[CommonBuffer.resp_get_reg.resp.mRegNum].mVal = val;
            }
            CommonBuffer.resp_get_reg.resp.mRegNum++;
        }
#endif
    }
    
    if (CommonBuffer.resp_get_reg.resp.mRegNum)
    {
        GeneralCom_GetRegResp(&CommonBuffer.resp_get_reg.resp);
    }

    cnt = 0;
    for (i = 0; i < num_of_reg; i++)
    {
        if ((id[i] < MODULE_INFO_REG_START) || (id[i] > MODULE_INFO_REG_END)
            || (id[i] == MODULE_INFO_REG_LCD_CONTRAST)
            || (id[i] == MODULE_INFO_REG_LCD_SATURATION)
            || (id[i] == MODULE_INFO_REG_LCD_BRIGHTNESS))
        {
            CommonBuffer.get_reg[cnt].mID = id[i];
            cnt++;
        }
    }
    if (cnt)
    {
#if !defined(CHIP_GC9002)
        ShareMemory_ReadDataFrame(cnt, (uint32_t *)CommonBuffer.get_reg, 100, NULL, GeneralCom_GetRegResponseCallback);
#endif
    }
}

void GeneralCom_SetStrReg(uint8_t req_resp, uint32_t reg_id, uint32_t num, uint8_t *str)
{
    uint8_t state;

    if (req_resp)
    {
        req_resp = 1;
    }

    // check module id and respond
    CommonBuffer.resp_set_str_reg.resp.mRegNum = 0;
    CommonBuffer.resp_set_str_reg.resp.pReg = &CommonBuffer.resp_set_str_reg.reg_info;
    if ((reg_id >= MODULE_INFO_REG_START) && (reg_id <= MODULE_INFO_REG_END))
    {
        state = GeneralComMod_SetStrReg(reg_id, num, str);
        CommonBuffer.resp_set_str_reg.resp.mFrameErr = 0;
        CommonBuffer.resp_set_str_reg.resp.pReg[CommonBuffer.resp_set_str_reg.resp.mRegNum].mID = reg_id;
        CommonBuffer.resp_set_str_reg.resp.pReg[CommonBuffer.resp_set_str_reg.resp.mRegNum].mState = state;
        CommonBuffer.resp_set_str_reg.resp.mRegNum++;
        if (req_resp && CommonBuffer.resp_set_str_reg.resp.mRegNum)
        {
            GeneralCom_SetRegRespState(&CommonBuffer.resp_set_str_reg.resp);
        }
    }
    else
    {
#if defined(CHIP_GC9002)
        CommonBuffer.resp_set_str_reg.resp.mFrameErr = 0;
        CommonBuffer.resp_set_str_reg.resp.pReg[CommonBuffer.resp_set_str_reg.resp.mRegNum].mID = reg_id;
        CommonBuffer.resp_set_str_reg.resp.pReg[CommonBuffer.resp_set_str_reg.resp.mRegNum].mState = 0;
        CommonBuffer.resp_set_str_reg.resp.mRegNum++;
        if (req_resp && CommonBuffer.resp_set_str_reg.resp.mRegNum)
        {
            GeneralCom_SetRegRespState(&CommonBuffer.resp_set_str_reg.resp);
        }
        GeneralComShm_SetStrReg(req_resp, reg_id, str,num,  100, NULL);
#else
        ShareMemory_SendStringFrame(req_resp, reg_id, num, str, 100, NULL, GeneralCom_SetStrRegResponseCallback);
#endif
    }
}

void GeneralCom_GetStrReg(uint32_t reg_id, uint16_t str_len)
{
    uint8_t state;

    // check module id and respond
    CommonBuffer.resp_get_str_reg.resp.mID = reg_id;
    CommonBuffer.resp_get_str_reg.resp.mNum = str_len;
    if ((reg_id >= MODULE_INFO_REG_START) && (reg_id <= MODULE_INFO_REG_END))
    {
        CommonBuffer.resp_get_str_reg.resp.pStr = &CommonBuffer.resp_get_str_reg.reserved[200];
        state = GeneralComMod_GetStrReg(reg_id, str_len, CommonBuffer.resp_get_str_reg.resp.pStr);
        if (state == 0)
        {
            CommonBuffer.resp_get_str_reg.resp.mNum = str_len;
            if (CommonBuffer.resp_get_str_reg.resp.mNum)
            {
                GeneralCom_GetStrRegResp(&CommonBuffer.resp_get_str_reg.resp);
            }
        }
    }
    else
    {
#if defined(CHIP_GC9002)
        CommonBuffer.resp_get_str_reg.resp.pStr = &CommonBuffer.resp_get_str_reg.reserved[200];
        csi_ahmi_GetStrRegValue(reg_id, CommonBuffer.resp_get_str_reg.resp.pStr);
        CommonBuffer.resp_get_str_reg.resp.mNum = str_len;
        if (CommonBuffer.resp_get_str_reg.resp.mNum)
        {
            GeneralCom_GetStrRegResp(&CommonBuffer.resp_get_str_reg.resp);
        }
#else
        ShareMemory_ReadStringFrame(reg_id, str_len, 100, NULL, GeneralCom_GetStrRegResponseCallback);
#endif
    }
}

void GeneralCom_SetRegRespState(RespState_t *resp)
{
    CommonBuffer.buffer.size = ProtUart_RespStateEncode(CommonBuffer.buffer.dat, resp);

    if (CommonBuffer.buffer.size && AHMIProtInitPara.pResponseCallbackFunc)
    {
        AHMIProtInitPara.pResponseCallbackFunc(CommonBuffer.buffer.dat, CommonBuffer.buffer.size);
    }
}

void GeneralCom_GetRegResp(RespReg_t *resp)
{
    CommonBuffer.buffer.size = ProtUart_RespRegEncode(CommonBuffer.buffer.dat, resp);

    if (CommonBuffer.buffer.size && AHMIProtInitPara.pResponseCallbackFunc)
    {
        AHMIProtInitPara.pResponseCallbackFunc(CommonBuffer.buffer.dat, CommonBuffer.buffer.size);
    }
}

void GeneralCom_GetStrRegResp(RespStrReg_t *resp)
{
    CommonBuffer.buffer.size = ProtUart_RespStrRegEncode(CommonBuffer.buffer.dat, resp);

    if (CommonBuffer.buffer.size && AHMIProtInitPara.pResponseCallbackFunc)
    {
        AHMIProtInitPara.pResponseCallbackFunc(CommonBuffer.buffer.dat, CommonBuffer.buffer.size);
    }
}
