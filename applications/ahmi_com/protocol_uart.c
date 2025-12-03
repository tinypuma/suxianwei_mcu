////////////////////////////////////////////////////////////////////////////////
// Company:
// Engineer:     AHMI Team
//
// Create Date:   2018/11/15
// File Name:     protocol_uart.c
// Project Name:  ahmi_eb
//
// Revision: 1.00 - File Create 2018/11/15 by Chengbingbing
// Revision: 1.02 - Add set string register 2018/11/20 by Chengbingbing
//
////////////////////////////////////////////////////////////////////////////////
/******************************************************************************
* Include Files
******************************************************************************/
#include "protocol_uart.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "dwin_crc.h"
#include "generalcomexe.h"

/******************************************************************************
* Variable
******************************************************************************/
FrameRegion_t SlaveRegion;
//static ProtUartConfig_t SlaveConfig = {PROT_VERSION_SUPPORT, DATA_VERIFY_TYPE_NONE};
AHMIProtInitPara_t AHMIProtInitPara =
{
    NULL, //pResponseCallbackFunc
    0,    //mConfigParaFlashAddr
    PROT_VERSION_NOT_SUPPORT,   //mProtVersion
    DATA_VERIFY_TYPE_NONE,   //DataVerify
};
ProtUartFrameData_t SlaveRecvFrame;

/******************************************************************************
* Local Functions
******************************************************************************/
static void ProtUart_SlaveFrameStructRst(ProtUartFrameData_t *frame);
static ProtUartDecodeResult_t ProtUart_SlaveFrameAnalysis(uint8_t dat, ProtUartFrameData_t *frame);
static ProtUartDecodeResult_t ProtUart_SlaveDataRegionAnalysis(uint8_t dat, ProtUartFrameData_t *frame);
static ProtUartDecodeResult_t ProtUart_SlaveVerifyRegionAnalysis(uint8_t dat, ProtUartFrameData_t *frame);
static uint16_t ProtUart_SlaveHandle(ProtUartFrameData_t *frame);
static uint16_t ProtUart_SlaveEncode(ProtUartFrameData_t *frame);
static void ProtUart_SlaveSetStrReg(uint8_t req_resp, uint16_t id, uint16_t num, uint8_t *str);
static void ProtUart_SlaveSetRegBatch(uint8_t req_resp, uint8_t num_of_reg, SetReg_t* reg);
static void ProtUart_SlaveGetRegBatch(uint8_t num_of_reg, uint32_t *reg_id);
static uint16_t ProtUart_CRC( uint8_t *dat, uint16_t len );
static uint16_t ProtUart_ChecksumGenerate( uint8_t *dat, uint16_t len );
static uint8_t ProtUart_ChecksumCheck( uint8_t *dat, uint16_t len);
static void ProtUart_ConfigLoad(uint32_t config_para_flash_addr, ProtUartConfig_t *config);
static void ProtUart_SlaveGetStrReg(uint16_t id, uint16_t num);
static ProtUartDecodeResult_t ProtUart_DataRegionAnalysis_SetReg(uint8_t dat, ProtUartFrameData_t *frame);
static ProtUartDecodeResult_t ProtUart_DataRegionAnalysis_GetReg(uint8_t dat, ProtUartFrameData_t *frame);
static ProtUartDecodeResult_t ProtUart_DataRegionAnalysis_SetStrReg(uint8_t dat, ProtUartFrameData_t *frame);
static ProtUartDecodeResult_t ProtUart_DataRegionAnalysis_GetStrReg(uint8_t dat, ProtUartFrameData_t *frame);
static ProtUartDecodeResult_t ProtUart_DataRegionAnalysis_SetLongStrReg(uint8_t dat, ProtUartFrameData_t *frame);
static ProtUartDecodeResult_t ProtUart_DataRegionAnalysis_GetLongStrReg(uint8_t dat, ProtUartFrameData_t *frame);

/**
  * @brief  Initialization AHMI protocol compatibility and conversion function
  * @note
  * @param  para: initial parameter of ahmi protocol process
  * @retval None
  */
void ProtUart_Init( AHMIProtInitPara_t *para )
{
    AHMIProtInitPara.mConfigParaFlashAddr = para->mConfigParaFlashAddr;
    AHMIProtInitPara.DataVerify = para->DataVerify;
    AHMIProtInitPara.mProtVersion = para->mProtVersion;
    AHMIProtInitPara.pResponseCallbackFunc = para->pResponseCallbackFunc;
    //ProtUart_ConfigLoad(AHMIProtInitPara.mConfigParaFlashAddr, &SlaveConfig);
    ProtUart_FrameDataInit(&SlaveRecvFrame);
}

/**
  * @brief  uart receive data decode
  * @note
  * @param  buffer: data
  * @param  len: data lenght
  * @param  ext_info: input external information
  * @retval None
  */
void ProtUart_Decode(uint8_t *buffer, uint16_t len, AHMIProtDecodeExtInfo_t *ext_info)
{
    uint16_t i;
    ProtUartDecodeResult_t res;
    uint16_t resp_data_len = 0;

    if (len == 0)
    {
        return;
    }

    for (i = 0; i < len; i++)
    {
        res = ProtUart_SlaveFrameAnalysis(buffer[i], &SlaveRecvFrame);
        if (res == PROT_UART_DECODE_UNCOMPLETE)
        {
            // do nothing
        }
        else if (res == PROT_UART_DECODE_SUCCESS)
        {
            resp_data_len = ProtUart_SlaveHandle(&SlaveRecvFrame);
            if ((resp_data_len != 0) && (AHMIProtInitPara.pResponseCallbackFunc != NULL))
            {
                AHMIProtInitPara.pResponseCallbackFunc(SlaveRecvFrame.pBuffer, resp_data_len);
            }

            ProtUart_SlaveFrameStructRst(&SlaveRecvFrame);
        }
        else if (res == PROT_UART_DECODE_VERIFY_ERR)
        {
            //SlaveRecvFrame.mFrameErr |= PROTOCOL_UART_FRAME_ERR_CRC;
            resp_data_len = ProtUart_SlaveHandle(&SlaveRecvFrame);
            if ((resp_data_len != 0) && (AHMIProtInitPara.pResponseCallbackFunc != NULL))
            {
                AHMIProtInitPara.pResponseCallbackFunc(SlaveRecvFrame.pBuffer, resp_data_len);
            }

            ProtUart_SlaveFrameStructRst(&SlaveRecvFrame);
        }
        else
        {
            ProtUart_SlaveFrameStructRst(&SlaveRecvFrame);
        }
    }
}

/**
  * @brief  Reset frame struct
  * @note
  * @param  frame
  * @retval
  */
static void ProtUart_SlaveFrameStructRst(ProtUartFrameData_t *frame)
{
    if (frame == NULL)
    {
        return;
    }

    memset(frame, 0, sizeof(ProtUartFrameData_t));
}

/**
  * @brief  Frame data analysis
  * @note
  * @param  dat: input data
  * @param  frame: the buffer of frame analysis
  * @retval PROT_UART_DECODE_UNCOMPLETE: Decode uncomplete
  *         PROT_UART_DEOCDE_FUNC_CODE_UNSUPPORT: Decode error, unsupport this function code
  *         PROT_UART_DECODE_SUCCESS: Deocde compplete and no error
  *         PROT_UART_DEOCDE_OUT_RANGE: Decode error, the data out of range
  *         PROT_UART_DECODE_DATA_TOO_LARGE: Decode eroor, length of the data is too long
  */
static ProtUartDecodeResult_t ProtUart_SlaveFrameAnalysis(uint8_t dat, ProtUartFrameData_t *frame)
{
    ProtUartDecodeResult_t ret = PROT_UART_DECODE_UNCOMPLETE;
    uint8_t i;

    if (frame == NULL)
    {
        ret = PROT_UART_DEOCDE_OUT_RANGE;
        return ret;
    }

    frame->pBuffer[frame->mRecvCnt++] = dat;

    switch (frame->mDecodeState)
    {
        case SLAVE_DECODE_STATE_NONE:
            ProtUart_SlaveFrameStructRst(frame);
            frame->mDecodeState = SLAVE_DECODE_STATE_HEAD;
            //break;

        case SLAVE_DECODE_STATE_HEAD:
            if (dat == PROTOCOL_UART_M2S_FRAME_HEAD)
            {
                frame->mRecvCnt = 0;
                frame->pBuffer[frame->mRecvCnt++] = dat;

                if (AHMIProtInitPara.mProtVersion == PROT_VERSION_NOT_SUPPORT)
                {
                    frame->mDecodeState = SLAVE_DECODE_STATE_CMD;
                }
                else
                {
                    frame->mDecodeState = SLAVE_DECODE_STATE_VERSION;
                }
                frame->mCalcLen++;
            }
            else
            {
                frame->mRecvCnt = 0;
            }
            break;

        case SLAVE_DECODE_STATE_VERSION:
            frame->mVersion = dat;
            frame->mDecodeState = SLAVE_DECODE_STATE_CMD;
            frame->mCalcLen++;
            break;

        case SLAVE_DECODE_STATE_CMD:
            if (dat & 0x80)
            {
                frame->mReqRespFlag = 1;
            }
            else
            {
                frame->mReqRespFlag = 0;
            }

            frame->mFunc = dat & 0x70;

            if ((frame->mFunc == PROTOCOL_UART_M2S_FUNC_SET_STR_REG)
            || (frame->mFunc == PROTOCOL_UART_M2S_FUNC_GET_STR_REG)
            || (frame->mFunc == PROTOCOL_UART_M2S_FUNC_SET_LONG_STR_REG)
            || (frame->mFunc == PROTOCOL_UART_M2S_FUNC_GET_LONG_STR_REG))
            {
                frame->mOpRegNum = 1;
            }
            else
            {
                frame->mOpRegNum = (dat & 0x0F) + 1;
            }
            frame->mCalcLen++;
            frame->mDecodeState = SLAVE_DECODE_STATE_DATA;
            frame->mDataAnalysisStep.mSetReg = SET_REG_DATA_ANALYSIS_STEP_INIT;
            break;

        case SLAVE_DECODE_STATE_DATA:
            ret = ProtUart_SlaveDataRegionAnalysis(dat, frame);
            if (ret == PROT_UART_DECODE_SUCCESS)
            {
                if (AHMIProtInitPara.DataVerify == DATA_VERIFY_TYPE_NONE)
                {
                    frame->mDecodeState = SLAVE_DECODE_STATE_TAIL;
                }
                else
                {
                    frame->mDecodeState = SLAVE_DECODE_STATE_VERIFY;
                    frame->mTmpCnt = 0;
                }
                ret = PROT_UART_DECODE_UNCOMPLETE;
            }
            else if (ret == PROT_UART_DECODE_UNCOMPLETE)
            {
                // do nothing
            }
            else // decode error
            {
                frame->mDecodeState = SLAVE_DECODE_STATE_NONE;
                return ret;
            }
            break;

        case SLAVE_DECODE_STATE_VERIFY:
            frame->mCalcLen++;
            ret = ProtUart_SlaveVerifyRegionAnalysis(dat, frame);
            if (ret == PROT_UART_DECODE_SUCCESS)
            {
                frame->mDecodeState = SLAVE_DECODE_STATE_TAIL;
                ret = PROT_UART_DECODE_UNCOMPLETE;;
            }
            else if (ret == PROT_UART_DECODE_UNCOMPLETE)
            {
                // do nothing
            }
            else // decode error
            {
                //frame->mDecodeState = SLAVE_DECODE_STATE_NONE;
                //return ret;
                frame->mDecodeState = SLAVE_DECODE_STATE_TAIL;
                ret = PROT_UART_DECODE_UNCOMPLETE;;
            }
            break;

        case SLAVE_DECODE_STATE_TAIL:
            frame->mCalcLen++;
            if (dat == PROTOCOL_UART_FRAME_TAIL)
            {
                if (frame->mFrameErr & PROTOCOL_UART_FRAME_ERR_CRC)
                {
                    ret = PROT_UART_DECODE_VERIFY_ERR;
                }
                else
                {
                    ret = PROT_UART_DECODE_SUCCESS;
                }
            }
            else
            {
                ret = PROT_UART_DECODE_DATA_TOO_LARGE;
            }
            break;

        default:
            frame->mDecodeState = SLAVE_DECODE_STATE_NONE;
            break;
    }

    return ret;
}

/**
  * @brief  Data region of salve frame analysis
  * @note
  * @param  dat: data of input
  * @param  frame: the buffer of frame deocde
  * @retval PROT_UART_DECODE_UNCOMPLETE: Decode uncomplete
  *         PROT_UART_DEOCDE_FUNC_CODE_UNSUPPORT: Decode error, unsupport this function code
  *         PROT_UART_DECODE_SUCCESS: Deocde compplete and no error
  *         PROT_UART_DEOCDE_OUT_RANGE: Decode error, the data out of range
  *         PROT_UART_DECODE_DATA_TOO_LARGE: Decode eroor, length of the data is too long
  */
static ProtUartDecodeResult_t ProtUart_SlaveDataRegionAnalysis(uint8_t dat, ProtUartFrameData_t *frame)
{
    uint8_t func = 0;
    ProtUartDecodeResult_t ret = PROT_UART_DECODE_UNCOMPLETE;

    if (frame->mFunc == PROTOCOL_UART_M2S_FUNC_SET_REG_FORCE_RESP)
    {
        if (frame->mReqRespFlag == 0)
        {
            func = PROTOCOL_UART_M2S_FUNC_SET_REG;
        }
        else
        {
            func = PROTOCOL_UART_M2S_FUNC_SET_STR_REG;
        }
    }
    else
    {
        func = frame->mFunc;
    }

    switch (func)
    {
        case PROTOCOL_UART_M2S_FUNC_SET_REG:
            ret = ProtUart_DataRegionAnalysis_SetReg(dat, frame);
            break;

        case PROTOCOL_UART_M2S_FUNC_GET_REG:
            ret = ProtUart_DataRegionAnalysis_GetReg(dat, frame);
            break;

        case PROTOCOL_UART_M2S_FUNC_SET_STR_REG:
            ret = ProtUart_DataRegionAnalysis_SetStrReg(dat, frame);
            break;

        case PROTOCOL_UART_M2S_FUNC_GET_STR_REG:
            ret = ProtUart_DataRegionAnalysis_GetStrReg(dat, frame);
            break;

        case PROTOCOL_UART_M2S_FUNC_SET_LONG_STR_REG:
            ret = ProtUart_DataRegionAnalysis_SetLongStrReg(dat, frame);
            break;

        case PROTOCOL_UART_M2S_FUNC_GET_LONG_STR_REG:
            ret = ProtUart_DataRegionAnalysis_GetLongStrReg(dat, frame);
            break;

        default:
            ret = PROT_UART_DEOCDE_FUNC_CODE_UNSUPPORT;
            break;
    }

    return ret;
}

/**
  * @brief  Verify region of salve frame analysis
  * @note
  * @param  dat: data of input
  * @param  frame: the buffer of frame deocde
  * @retval PROT_UART_DECODE_UNCOMPLETE: Decode uncomplete
  *         PROT_UART_DECODE_SUCCESS: Deocde compplete and no error
  *         PROT_UART_DECODE_VERIFY_ERR: Decode error, verify error
  *         PROT_UART_DECODE_VERIFY_UNSUPPORT: Decode error, unsupport this verify type
  */
static ProtUartDecodeResult_t ProtUart_SlaveVerifyRegionAnalysis(uint8_t dat, ProtUartFrameData_t *frame)
{
    uint16_t verify = 0;
    ProtUartDecodeResult_t ret = PROT_UART_DECODE_UNCOMPLETE;

    switch (AHMIProtInitPara.DataVerify)
    {
        case DATA_VERIFY_TYPE_NONE:
            ret = PROT_UART_DECODE_VERIFY_UNSUPPORT;
            break;

        case DATA_VERIFY_TYPE_CRC16_MODBUS:
            frame->mVerify[frame->mTmpCnt++] = dat;
            //frame->mDecodePosi++;
            //frame->mDeocdeLen++;

            if (frame->mTmpCnt >= 2)
            {
                verify = ProtUart_CRC(&frame->pBuffer[1], frame->mRecvCnt - 3);
                if ((frame->mVerify[0] == (uint8_t)verify)
                    && (frame->mVerify[1] == (uint8_t)(verify >> 8)))
                {
                    ret = PROT_UART_DECODE_SUCCESS;
                    frame->mFrameErr &= ~PROTOCOL_UART_FRAME_ERR_CRC;
                }
                else
                {
                    ret = PROT_UART_DECODE_VERIFY_ERR;
                    frame->mFrameErr |= PROTOCOL_UART_FRAME_ERR_CRC;
                }
            }
            break;

        case DATA_VERIFY_TYPE_CHECKSUM16:
            frame->mVerify[frame->mTmpCnt++] = dat;
            //frame->mDecodePosi++;
            //frame->mDeocdeLen++;

            if (frame->mTmpCnt >= 2)
            {
                verify = ProtUart_ChecksumCheck(&frame->pBuffer[1], frame->mRecvCnt - 1);
                if (verify == 1)
                {
                    ret = PROT_UART_DECODE_SUCCESS;
                    frame->mFrameErr &= ~PROTOCOL_UART_FRAME_ERR_CRC;
                }
                else
                {
                    ret = PROT_UART_DECODE_VERIFY_ERR;
                    frame->mFrameErr |= PROTOCOL_UART_FRAME_ERR_CRC;
                }
            }
            break;

        default:
            ret = PROT_UART_DECODE_VERIFY_UNSUPPORT;
            break;
    }

    return ret;
}

/**
  * @brief  Slave frame data encoding
  * @note
  * @param  frame: frame data
  * @retval data lenght
  */
/*static uint16_t ProtUart_SlaveEncode(ProtUartFrameData_t *frame)
{
    uint8_t i;
    uint16_t verify = 0;

    if ((frame == NULL)
        || (frame->mOpRegNum > PROTOCOL_UART_REG_NUM_MAX)
        || (frame->mOpRegNum == 0))
    {
        return 0;
    }

    frame->mDecodePosi = 0;

    frame->pBuffer[frame->mDecodePosi++] = PROTOCOL_UART_S2M_FRAME_HEAD;
    if (AHMIProtInitPara.mProtVersion != PROT_VERSION_NOT_SUPPORT)
    {
        frame->pBuffer[frame->mDecodePosi++] = PROTOCOL_UART_VERSION;
    }

    switch (frame->mFunc)
    {
        case PROTOCOL_UART_S2M_FUNC_RESP_STATE:
            frame->pBuffer[frame->mDecodePosi++] = PROTOCOL_UART_S2M_FUNC_RESP_STATE | (frame->mOpRegNum - 1);
            frame->pBuffer[frame->mDecodePosi++] = frame->mState;
            frame->pBuffer[frame->mDecodePosi++] = frame->mFrameErr;
            for (i = 0; i < frame->mOpRegNum; i++)
            {
                frame->pBuffer[frame->mDecodePosi++] = frame->mOpRegErr[i];
            }
            break;

#if 0
        case PROTOCOL_UART_S2M_FUNC_RESP_REG:
            frame->pBuffer[frame->mDecodePosi++] = PROTOCOL_UART_S2M_FUNC_RESP_REG | (frame->mOpRegNum - 1);
            for (i = 0; i < frame->mOpRegNum; i++)
            {
                frame->pBuffer[frame->mDecodePosi] = (uint8_t)(frame->mRegID[i] >> 8);
                frame->pBuffer[frame->mDecodePosi + 1] = (uint8_t)frame->mRegID[i];
                frame->pBuffer[frame->mDecodePosi + 2] = (uint8_t)(frame->mRegValue[i] >> 24);
                frame->pBuffer[frame->mDecodePosi + 3] = (uint8_t)(frame->mRegValue[i] >> 16);
                frame->pBuffer[frame->mDecodePosi + 4] = (uint8_t)(frame->mRegValue[i] >> 8);
                frame->pBuffer[frame->mDecodePosi + 5] = (uint8_t)frame->mRegValue[i];
                frame->mDecodePosi += PROTOCOL_UART_REG_RESP_SIZE;
            }
            break;
#endif

        case PROTOCOL_UART_S2M_FUNC_RESP_STATE_WITH_ID:
            frame->pBuffer[frame->mDecodePosi++] = PROTOCOL_UART_S2M_FUNC_RESP_STATE_WITH_ID | (frame->mOpRegNum - 1);
            frame->pBuffer[frame->mDecodePosi++] = frame->mState;
            frame->pBuffer[frame->mDecodePosi++] = frame->mFrameErr;
            for (i = 0; i < frame->mOpRegNum; i++)
            {
                frame->pBuffer[frame->mDecodePosi] = (uint8_t)(frame->mRegID[i] >> 8);
                frame->pBuffer[frame->mDecodePosi + 1] = (uint8_t)frame->mRegID[i];
                frame->pBuffer[frame->mDecodePosi + 2] = frame->mOpRegErr[i];
                frame->mDecodePosi += PROTOCOL_UART_REG_RESP_WITH_ID_SIZE;
            }
            break;

        default:
            return 0;
    }

    switch (AHMIProtInitPara.DataVerify)
    {
        case DATA_VERIFY_TYPE_NONE:
            break;

        case DATA_VERIFY_TYPE_CRC16_MODBUS:
            verify = ProtUart_CRC(&frame->pBuffer[1], frame->mDecodePosi - 1);
            frame->pBuffer[frame->mDecodePosi++] = (uint8_t)verify;
            frame->pBuffer[frame->mDecodePosi++] = (uint8_t)(verify >> 8);
            break;

        case DATA_VERIFY_TYPE_CHECKSUM16:
            verify = ProtUart_ChecksumGenerate(&frame->pBuffer[1], frame->mDecodePosi - 1);
            frame->pBuffer[frame->mDecodePosi++] = (uint8_t)verify;
            frame->pBuffer[frame->mDecodePosi++] = (uint8_t)(verify >> 8);
            break;

        default:
            return 0;
    }

    frame->pBuffer[frame->mDecodePosi++] = PROTOCOL_UART_FRAME_TAIL;

    return frame->mDecodePosi;
}*/


/**
  * @brief  Slave receive data handle
  * @note
  * @param  frame: frame data
  * @retval respond data lenght
  */
uint16_t ProtUart_SlaveHandle(ProtUartFrameData_t *frame)
{
    uint8_t i;
    uint16_t ret = 0;

    if (frame->mFrameErr != 0)  // Frame decode error.
    {
        RespState_t state;
        RespRegState_t reg[PROTOCOL_UART_REG_NUM_MAX];

        state.pReg = &reg[0];
        state.mRegNum = frame->mOpRegNum;
        state.mFrameErr = frame->mFrameErr;
        for (i = 0; i < state.mRegNum; i++)
        {
            switch (frame->mFunc)
            {
                case PROTOCOL_UART_M2S_FUNC_SET_REG:
                    reg[i].mID = frame->mOpera.SetReg[i].mID;
                    break;
                case PROTOCOL_UART_M2S_FUNC_SET_STR_REG:
                case PROTOCOL_UART_M2S_FUNC_SET_LONG_STR_REG:
                    reg[i].mID = frame->mOpera.SetStrReg.mID;
                    break;
                case PROTOCOL_UART_M2S_FUNC_SET_REG_FORCE_RESP:
                    if (frame->mReqRespFlag)
                    {
                        reg[i].mID = frame->mOpera.SetStrReg.mID;
                    }
                    else
                    {
                        reg[i].mID = frame->mOpera.SetReg[i].mID;
                    }
                    break;

                default:
                    return 0;
                    break;
            }
            
            reg[i].mState = 0;
        }
        
        ret = ProtUart_RespStateEncode(frame->pBuffer, &state);
        return ret;
    }

    switch (frame->mFunc)
    {
        case PROTOCOL_UART_M2S_FUNC_SET_REG:
            ProtUart_SlaveSetRegBatch(frame->mReqRespFlag, frame->mOpRegNum, &frame->mOpera.SetReg[0]);
            break;

        case PROTOCOL_UART_M2S_FUNC_GET_REG:
            ProtUart_SlaveGetRegBatch(frame->mOpRegNum, &frame->mOpera.GetReg[0].mID);
            break;
            
        case PROTOCOL_UART_M2S_FUNC_SET_STR_REG:
        case PROTOCOL_UART_M2S_FUNC_SET_LONG_STR_REG:
            ProtUart_SlaveSetStrReg(frame->mReqRespFlag, frame->mOpera.SetStrReg.mID, 
                                    frame->mOpera.SetStrReg.mNum,frame->mOpera.SetStrReg.pStr);
            break;

        case PROTOCOL_UART_M2S_FUNC_GET_STR_REG:
        case PROTOCOL_UART_M2S_FUNC_GET_LONG_STR_REG:
            ProtUart_SlaveGetStrReg(frame->mOpera.SetStrReg.mID, frame->mOpera.SetStrReg.mNum);
            break;

        case PROTOCOL_UART_M2S_FUNC_SET_REG_FORCE_RESP:
            if (frame->mReqRespFlag)
            {
                ProtUart_SlaveSetStrReg(frame->mReqRespFlag, frame->mOpera.SetStrReg.mID, 
                                    frame->mOpera.SetStrReg.mNum,frame->mOpera.SetStrReg.pStr);
            }
            else
            {
                ProtUart_SlaveSetRegBatch(frame->mReqRespFlag, frame->mOpRegNum, frame->mOpera.SetReg);
            }
            break;

        default:
            break;
    }
    
    return 0;
}

/**
  * @brief  Set register batch
  * @note
  * @param  req_resp: request response type, 0: not need response, 1: need response state info, 2: need response state
  *                   info with reg id
  * @param  num_of_reg: number of register
  * @param  reg: register infomation
  * @param  ret_err_code: return error code of set reg
  * @retval 0: set correct, other: occur error
  */
static void ProtUart_SlaveSetRegBatch(uint8_t req_resp, uint8_t num_of_reg, SetReg_t* reg)
{
    GeneralCom_SetReg(req_resp, num_of_reg, (RegInfo_t*)reg);
}

/**
  * @brief  Get register
  * @note
  * @param  req_resp: request response type, 0: not need response, 1: need response state info
  * @param  num_of_reg: number of register
  * @param  id: register id
  * @retval Error code of getting register,ref: ModuleInfoRegOperaErrType_t, 0: no error
  */
static void ProtUart_SlaveGetRegBatch(uint8_t num_of_reg, uint32_t *reg_id)
{
    GeneralCom_GetReg(num_of_reg, reg_id);
}

/**
  * @brief  Set string register
  * @note
  * @param  req_resp: request response type, 0: not need response, 1: need response state info, 2: need response state
  *                   info with reg id
  * @param  id: register id
  * @param  num: number of characters in the string
  * @param  str: address of string
  * @retval 0: set correct, other: occur error
  */
static void ProtUart_SlaveSetStrReg(uint8_t req_resp, uint16_t id, uint16_t num, uint8_t *str)
{
    GeneralCom_SetStrReg(req_resp, id, num, str);
}

/**
  * @brief  Get string register
  * @note
  * @param  id: register id
  * @param  num: number of characters in the string
  * @param  str: address of string
  * @retval 0: set correct, other: occur error
  */
static void ProtUart_SlaveGetStrReg(uint16_t id, uint16_t num)
{
    GeneralCom_GetStrReg(id, num);
}

/**
  * @brief  Extract frame
  * @note
  * @param  buffer: valid data buffer
  * @param  dat: input data
  * @param  buffer_size: size of buffer
  * @param  timeout_flag: frame receive timeout flag
  * @retval 0: no valid frame, other: length of valid frame.
  */
uint16_t ProtUart_SlaveFrameExtract(uint8_t *buffer, uint8_t dat, uint16_t buffer_size, uint8_t timeout_flag)
{
    uint16_t ret = 0;
    uint8_t cmd = 0;

    static FrameExtraState_t SlaveFrameExtraState = FRAME_EXTRA_STATE_HEAD;
    static uint16_t SlaveFrameExtraPosi = 0;
    static uint16_t SlaveFrameExtraLen = 0;

    if (buffer_size == 0)
    {
        return 0;
    }

    switch (SlaveFrameExtraState)
    {
        case FRAME_EXTRA_STATE_HEAD:
            if (dat == PROTOCOL_UART_M2S_FRAME_HEAD)
            {
                buffer[0] = PROTOCOL_UART_M2S_FRAME_HEAD;
                SlaveFrameExtraPosi = 1;
                SlaveFrameExtraState = FRAME_EXTRA_STATE_LEN;
            }
            break;

        case FRAME_EXTRA_STATE_LEN:
            if (timeout_flag)
            {
                ret = SlaveFrameExtraPosi;
                SlaveFrameExtraPosi = 0;
                SlaveFrameExtraLen = 0;
                SlaveFrameExtraState = FRAME_EXTRA_STATE_HEAD;
                break;
            }

            buffer[SlaveFrameExtraPosi++] = dat;
            cmd = dat & PROTOCOL_UART_M2S_FUNC_MASK;
            switch (cmd)
            {
                case PROTOCOL_UART_M2S_FUNC_GET_REG:
                    SlaveFrameExtraLen = ((dat & 0x0F) + 1) * PROTOCOL_UART_REG_ID_SIZE + 5;
                    SlaveFrameExtraState = FRAME_EXTRA_STATE_DATA;
                    break;

                case PROTOCOL_UART_M2S_FUNC_SET_REG:
                    SlaveFrameExtraLen = ((dat & 0x0F) + 1) * (PROTOCOL_UART_REG_ID_SIZE + PROTOCOL_UART_REG_VALUE_SIZE) + 5;
                    SlaveFrameExtraState = FRAME_EXTRA_STATE_DATA;
                    break;

                case PROTOCOL_UART_M2S_FUNC_SET_STR_REG:
                    SlaveFrameExtraState = FRAME_EXTRA_STATE_STR_LEN;
                    break;

                case PROTOCOL_UART_M2S_FUNC_GET_STR_REG:
                    SlaveFrameExtraLen = ((dat & 0x0F) + 1) * PROTOCOL_UART_STR_REG_GET_SIZE + 5;
                    SlaveFrameExtraState = FRAME_EXTRA_STATE_DATA;
                    break;

                default:
                    ret = SlaveFrameExtraPosi;
                    SlaveFrameExtraPosi = 0;
                    SlaveFrameExtraLen = 0;
                    SlaveFrameExtraState = FRAME_EXTRA_STATE_HEAD;
                    break;
            }
            break;

        case FRAME_EXTRA_STATE_STR_LEN:
            buffer[SlaveFrameExtraPosi++] = dat;
            SlaveFrameExtraLen = dat + 6;
            SlaveFrameExtraState = FRAME_EXTRA_STATE_DATA;
            break;

        case FRAME_EXTRA_STATE_DATA:
            if (timeout_flag)
            {
                ret = SlaveFrameExtraPosi;
                SlaveFrameExtraPosi = 0;
                SlaveFrameExtraLen = 0;
                SlaveFrameExtraState = FRAME_EXTRA_STATE_HEAD;
                break;
            }

            buffer[SlaveFrameExtraPosi++] = dat;
            if (SlaveFrameExtraPosi >= buffer_size)
            {
                SlaveFrameExtraPosi--; // if received data is full, then override the last one data
                SlaveFrameExtraPosi = 0;
                SlaveFrameExtraLen = 0;
                SlaveFrameExtraState = FRAME_EXTRA_STATE_HEAD;
            }

            if ((dat == PROTOCOL_UART_FRAME_TAIL)
                && (SlaveFrameExtraPosi == SlaveFrameExtraLen))
            {
                ret = SlaveFrameExtraLen;
                SlaveFrameExtraPosi = 0;
                SlaveFrameExtraLen = 0;
                SlaveFrameExtraState = FRAME_EXTRA_STATE_HEAD;
            }
            else if (SlaveFrameExtraPosi == SlaveFrameExtraLen)
            {
                SlaveFrameExtraPosi = 0;
                SlaveFrameExtraLen = 0;
                SlaveFrameExtraState = FRAME_EXTRA_STATE_HEAD;
            }
            break;

        default:
            SlaveFrameExtraPosi = 0;
            SlaveFrameExtraLen = 0;
            SlaveFrameExtraState = FRAME_EXTRA_STATE_HEAD;
            break;
    }

    return ret;
}

/**
  * @brief  init of frame data
  * @note
  * @param  frame: frame data
  * @retval None
  */
void ProtUart_FrameDataInit(ProtUartFrameData_t *frame)
{
    if (frame == NULL)
    {
        return;
    }

    memset(frame, 0, sizeof(frame));
}

/**
  * @brief  CRC generation or verification
  * @note   Select the check or generate according to the data length. If len is the valid data length, choose to
  *         generate the CRC check code function. If len is the valid data length + 2, select the check function.
  * @param  dat: Address of the data to be generated or to be verified
  * @param  1. When used as a CRC check, len contains the length of the valid data + 2 bytes CRC check code
  *         2. When generating the CRC check code, len is the valid data length, and the function return value is the generated 2-byte CRC check code.
  * @retval 1. When used as a CRC check, the return value is 0 means the CRC check is successful, otherwise the test fails.
  *         2. When generated as a CRC check code, the return value is a 2-byte CRC check code.
  */
static uint16_t ProtUart_CRC( uint8_t *dat, uint16_t len )
{
    return CRC_Crc16Modbus(dat, len);
}

/**
  * @brief  Generate checksum
  * @note
  * @param  dat: Address of the data to be generated
  * @param  len: The size of data

  * @retval 2-byte CRC check code.
  */
static uint16_t ProtUart_ChecksumGenerate( uint8_t *dat, uint16_t len )
{
    uint16_t sum = 0;
    uint16_t i;

    if (len == 0)
    {
        return 0;
    }

    for (i = 0; i < len; i++)
    {
        sum += dat[i];
    }

    return sum;
}

/**
  * @brief  check checksum
  * @note
  * @param  dat: Address of the data to be checked
  * @param  len: The size of data
  * @retval 0: check error
  *         1: check ok
  */
static uint8_t ProtUart_ChecksumCheck( uint8_t *dat, uint16_t len)
{
    uint16_t sum = 0;
    uint16_t i;

    if (len <= 2)
    {
        return 0;
    }

    for (i = 0; i < len - 2; i++)
    {
        sum += dat[i];
    }

    if ((dat[len - 2] == (uint8_t)sum)
        && (dat[len - 1] == (uint8_t)(sum >> 8)))
    {
        return 1;
    }

    return 0;
}

/**
  * @brief  Load the ahmi protocol configure data from flash
  * @note
  * @param  config_para_flash_addr: address of config parameter restore in flash,
  *         0: has no valid config
  *         other: address of valid config
  * @param  config: the config data pointer which will be store
  * @retval None
  */
static void ProtUart_ConfigLoad(uint32_t config_para_flash_addr, ProtUartConfig_t *config)
{
    uint32_t valid_flag = *(uint32_t *)config_para_flash_addr;

    if (config_para_flash_addr != 0)
    {
        uint32_t tmp = 0;
        uint8_t prot_version;
        uint8_t verify_type;
        uint8_t resp_mode;

        tmp = *(uint32_t *)config_para_flash_addr;
        prot_version = (uint8_t)tmp;
        verify_type = (uint8_t)(tmp >> 8);
        resp_mode = (uint8_t)(tmp >> 16);

        if (prot_version >= PROT_VERSION_ERR)
        {
            config->mProtVersion = PROT_VERSION_NOT_SUPPORT;
        }
        else
        {
            config->mProtVersion = prot_version;
        }

        if (config->DataVerify >= DATA_VERIFY_TYPE_ERR)
        {
            config->DataVerify = DATA_VERIFY_TYPE_CRC16_MODBUS;
        }
        else
        {
            config->DataVerify = verify_type;
        }

        if (config->mRespMode >= RESP_MODE_ERR)
        {
            config->mRespMode = RESP_MODE_SYNC;
        }
        else
        {
            config->mRespMode = resp_mode;
        }
    }
    else
    {
        config->mProtVersion = PROT_VERSION_NOT_SUPPORT;
        config->DataVerify = DATA_VERIFY_TYPE_CRC16_MODBUS;
        config->mRespMode = RESP_MODE_SYNC;
    }
}

static ProtUartDecodeResult_t ProtUart_DataRegionAnalysis_SetReg(uint8_t dat, ProtUartFrameData_t *frame)
{
    ProtUartDecodeResult_t ret = PROT_UART_DECODE_UNCOMPLETE;

    switch (frame->mDataAnalysisStep.mSetReg)
    {
        case SET_REG_DATA_ANALYSIS_STEP_INIT:
            frame->mTmpCnt = 0;
            frame->mOpRegCnt = 0;
            frame->mOpera.SetReg[0].mID = 0;
            frame->mDataAnalysisStep.mSetReg = SET_REG_DATA_ANALYSIS_STEP_ID;
            frame->mCalcLen += frame->mOpRegNum*PROTOCOL_UART_REG_SET_SIZE;

            //break;
        case SET_REG_DATA_ANALYSIS_STEP_ID:
            frame->mOpera.SetReg[frame->mOpRegCnt].mID |= dat;
            frame->mTmpCnt++;
            if (frame->mTmpCnt >= PROTOCOL_UART_REG_ID_SIZE)
            {
                frame->mTmpCnt = 0;
                frame->mOpera.SetReg[frame->mOpRegCnt].mVal = 0;
                frame->mDataAnalysisStep.mSetReg = SET_REG_DATA_ANALYSIS_STEP_VAL;
                break;
            }
            frame->mOpera.SetReg[frame->mOpRegCnt].mID <<= 8;
            break;

        case SET_REG_DATA_ANALYSIS_STEP_VAL:
            frame->mOpera.SetReg[frame->mOpRegCnt].mVal |= dat;
            frame->mTmpCnt++;
            if (frame->mTmpCnt >= PROTOCOL_UART_REG_VALUE_SIZE)
            {
                frame->mTmpCnt = 0;
                frame->mOpRegCnt++;
                if (frame->mOpRegCnt >= frame->mOpRegNum)
                {
                    frame->mDataAnalysisStep.mSetReg = SET_REG_DATA_ANALYSIS_STEP_INIT;
                    ret = PROT_UART_DECODE_SUCCESS;
                }
                else
                {
                    frame->mOpera.SetReg[frame->mOpRegCnt].mID = 0;
                    frame->mDataAnalysisStep.mSetReg = SET_REG_DATA_ANALYSIS_STEP_ID;
                }
                break;
            }
            frame->mOpera.SetReg[frame->mOpRegCnt].mVal <<= 8;
            break;

        default:
            ret = PROT_UART_DECODE_OTHER_FAULT;
            break;
    }

    return ret;
}

static ProtUartDecodeResult_t ProtUart_DataRegionAnalysis_GetReg(uint8_t dat, ProtUartFrameData_t *frame)
{
    ProtUartDecodeResult_t ret = PROT_UART_DECODE_UNCOMPLETE;

    switch (frame->mDataAnalysisStep.mGetReg)
    {
        case GET_REG_DATA_ANALYSIS_STEP_INIT:
            frame->mTmpCnt = 0;
            frame->mOpRegCnt = 0;
            frame->mOpera.GetReg[0].mID = 0;
            frame->mDataAnalysisStep.mGetReg = GET_REG_DATA_ANALYSIS_STEP_ID;
            frame->mCalcLen += frame->mOpRegNum*PROTOCOL_UART_REG_GET_SIZE;

            //break;
        case GET_REG_DATA_ANALYSIS_STEP_ID:
            frame->mOpera.GetReg[frame->mOpRegCnt].mID |= dat;
            frame->mTmpCnt++;
            if (frame->mTmpCnt >= PROTOCOL_UART_REG_ID_SIZE)
            {
                frame->mTmpCnt = 0;
                frame->mOpRegCnt++;
                if (frame->mOpRegCnt >= frame->mOpRegNum)
                {
                    frame->mDataAnalysisStep.mGetReg = GET_REG_DATA_ANALYSIS_STEP_INIT;
                    ret = PROT_UART_DECODE_SUCCESS;
                }
                else
                {
                    frame->mOpera.GetReg[frame->mOpRegCnt].mID = 0;
                }
                break;
            }
            frame->mOpera.GetReg[frame->mOpRegCnt].mID <<= 8;
            break;

        default:
            ret = PROT_UART_DECODE_OTHER_FAULT;
            break;
    }

    return ret;
}

static ProtUartDecodeResult_t ProtUart_DataRegionAnalysis_SetStrReg(uint8_t dat, ProtUartFrameData_t *frame)
{
    ProtUartDecodeResult_t ret = PROT_UART_DECODE_UNCOMPLETE;

    switch (frame->mDataAnalysisStep.mSetStrReg)
    {
        case SET_STR_REG_DATA_ANALYSIS_STEP_INIT:
            frame->mTmpCnt = 0;
            frame->mOpRegCnt = 0;
            frame->mOpera.SetStrReg.mID = 0;
            frame->mDataAnalysisStep.mSetStrReg = SET_STR_REG_DATA_ANALYSIS_STEP_RESERVED;

        case SET_STR_REG_DATA_ANALYSIS_STEP_RESERVED:
            frame->mDataAnalysisStep.mSetStrReg = SET_STR_REG_DATA_ANALYSIS_STEP_ID;
            break;

            //break;
        case SET_STR_REG_DATA_ANALYSIS_STEP_ID:
            frame->mOpera.SetStrReg.mID |= dat;
            frame->mTmpCnt++;
            if (frame->mTmpCnt >= PROTOCOL_UART_REG_ID_SIZE)
            {
                frame->mTmpCnt = 0;
                frame->mOpera.SetStrReg.mNum = 0;
                frame->mDataAnalysisStep.mSetStrReg = SET_STR_REG_DATA_ANALYSIS_STEP_NUM;
                break;
            }
            frame->mOpera.SetStrReg.mID <<= 8;
            break;

        case SET_STR_REG_DATA_ANALYSIS_STEP_NUM:
            frame->mOpera.SetStrReg.mNum = dat;
            if (dat > PROTOCOL_UART_SET_STR_REG_MAX)
            {
                ret = PROT_UART_DEOCDE_OUT_RANGE;
                break;
            }
            frame->mTmpCnt = 0;
            frame->mDataAnalysisStep.mSetStrReg = SET_STR_REG_DATA_ANALYSIS_STEP_STR;
            frame->mCalcLen += frame->mOpera.SetStrReg.mNum + PROTOCOL_UART_REG_SET_STR_SIZE;
            break;

        case SET_STR_REG_DATA_ANALYSIS_STEP_STR:
            if (frame->mTmpCnt == 0)
            {
                frame->mOpera.SetStrReg.pStr = &frame->pBuffer[frame->mRecvCnt - 1];
            }

            frame->mTmpCnt++;
            if (frame->mTmpCnt >= frame->mOpera.SetStrReg.mNum)
            {
                frame->mTmpCnt = 0;
                frame->mDataAnalysisStep.mSetStrReg = SET_STR_REG_DATA_ANALYSIS_STEP_INIT;
                ret = PROT_UART_DECODE_SUCCESS;
            }
            break;

        default:
            ret = PROT_UART_DECODE_OTHER_FAULT;
            break;
    }

    return ret;
}

static ProtUartDecodeResult_t ProtUart_DataRegionAnalysis_GetStrReg(uint8_t dat, ProtUartFrameData_t *frame)
{
    ProtUartDecodeResult_t ret = PROT_UART_DECODE_UNCOMPLETE;

    switch (frame->mDataAnalysisStep.mGetStrReg)
    {
        case GET_STR_REG_DATA_ANALYSIS_STEP_INIT:
            frame->mTmpCnt = 0;
            frame->mOpRegCnt = 0;
            frame->mOpera.GetStrReg.mID = 0;
            frame->mDataAnalysisStep.mGetStrReg = GET_STR_REG_DATA_ANALYSIS_STEP_ID;

            //break;
        case GET_STR_REG_DATA_ANALYSIS_STEP_ID:
            frame->mOpera.GetStrReg.mID |= dat;
            frame->mTmpCnt++;
            if (frame->mTmpCnt >= PROTOCOL_UART_REG_ID_SIZE)
            {
                frame->mTmpCnt = 0;
                frame->mOpera.GetStrReg.mNum = 0;
                frame->mDataAnalysisStep.mGetStrReg = GET_STR_REG_DATA_ANALYSIS_STEP_NUM;
                break;
            }
            frame->mOpera.SetStrReg.mID <<= 8;
            break;

        case GET_STR_REG_DATA_ANALYSIS_STEP_NUM:
            frame->mOpera.GetStrReg.mNum = dat;
            frame->mTmpCnt = 0;
            frame->mDataAnalysisStep.mGetReg = SET_STR_REG_DATA_ANALYSIS_STEP_INIT;
            frame->mCalcLen += PROTOCOL_UART_REG_GET_STR_SIZE;
            if (dat > PROTOCOL_UART_SET_STR_REG_MAX)
            {
                ret = PROT_UART_DEOCDE_OUT_RANGE;
            }
            else
            {
                ret = PROT_UART_DECODE_SUCCESS;
            }
            break;

        default:
            ret = PROT_UART_DECODE_OTHER_FAULT;
            break;
    }

    return ret;
}

static ProtUartDecodeResult_t ProtUart_DataRegionAnalysis_SetLongStrReg(uint8_t dat, ProtUartFrameData_t *frame)
{
    ProtUartDecodeResult_t ret = PROT_UART_DECODE_UNCOMPLETE;

    switch (frame->mDataAnalysisStep.mSetStrReg)
    {
        case SET_LONG_STR_REG_DATA_ANALYSIS_STEP_INIT:
            frame->mTmpCnt = 0;
            frame->mOpRegCnt = 0;
            frame->mOpera.SetStrReg.mID = 0;
            frame->mDataAnalysisStep.mSetStrReg = SET_LONG_STR_REG_DATA_ANALYSIS_STEP_ID;

            //break;
        case SET_LONG_STR_REG_DATA_ANALYSIS_STEP_ID:
            frame->mOpera.SetStrReg.mID |= dat;
            frame->mTmpCnt++;
            if (frame->mTmpCnt >= PROTOCOL_UART_REG_ID_SIZE)
            {
                frame->mTmpCnt = 0;
                frame->mOpera.SetStrReg.mNum = 0;
                frame->mDataAnalysisStep.mSetStrReg = SET_LONG_STR_REG_DATA_ANALYSIS_STEP_NUM;
                break;
            }
            frame->mOpera.SetStrReg.mID <<= 8;
            break;

        case SET_LONG_STR_REG_DATA_ANALYSIS_STEP_NUM:
            frame->mOpera.SetStrReg.mNum |= dat;
            frame->mTmpCnt ++;
            if (frame->mTmpCnt >= PROTOCOL_UART_LONG_STR_LEN_SIZE)
            {
                frame->mTmpCnt = 0;
                frame->mDataAnalysisStep.mSetStrReg = SET_LONG_STR_REG_DATA_ANALYSIS_STEP_STR;
                frame->mCalcLen += frame->mOpera.SetStrReg.mNum + PROTOCOL_UART_REG_SET_LONG_STR_SIZE;
                if (frame->mOpera.SetStrReg.mNum > PROTOCOL_UART_LONG_STR_SIZE_MAX)
                {
                    ret = PROT_UART_DEOCDE_OUT_RANGE;
                }
                break;
            }
            frame->mOpera.SetStrReg.mNum <<= 8;
            break;

        case SET_LONG_STR_REG_DATA_ANALYSIS_STEP_STR:
            if (frame->mTmpCnt == 0)
            {
                frame->mOpera.SetStrReg.pStr = &frame->pBuffer[frame->mRecvCnt - 1];
            }

            frame->mTmpCnt++;
            if (frame->mTmpCnt >= frame->mOpera.SetStrReg.mNum)
            {
                frame->mTmpCnt = 0;
                frame->mDataAnalysisStep.mGetReg = SET_LONG_STR_REG_DATA_ANALYSIS_STEP_INIT;
                ret = PROT_UART_DECODE_SUCCESS;
            }
            break;

        default:
            ret = PROT_UART_DECODE_OTHER_FAULT;
            break;
    }

    return ret;
}

static ProtUartDecodeResult_t ProtUart_DataRegionAnalysis_GetLongStrReg(uint8_t dat, ProtUartFrameData_t *frame)
{
    ProtUartDecodeResult_t ret = PROT_UART_DECODE_UNCOMPLETE;

    switch (frame->mDataAnalysisStep.mGetStrReg)
    {
        case GET_STR_REG_DATA_ANALYSIS_STEP_INIT:
            frame->mTmpCnt = 0;
            frame->mOpRegCnt = 0;
            frame->mOpera.GetStrReg.mID = 0;
            frame->mDataAnalysisStep.mGetStrReg = GET_STR_REG_DATA_ANALYSIS_STEP_ID;

            //break;
        case GET_STR_REG_DATA_ANALYSIS_STEP_ID:
            frame->mOpera.GetStrReg.mID |= dat;
            frame->mTmpCnt++;
            if (frame->mTmpCnt >= PROTOCOL_UART_REG_ID_SIZE)
            {
                frame->mTmpCnt = 0;
                frame->mOpera.GetStrReg.mNum = 0;
                frame->mDataAnalysisStep.mGetStrReg = GET_STR_REG_DATA_ANALYSIS_STEP_NUM;
                break;
            }
            frame->mOpera.SetStrReg.mID <<= 8;
            break;

        case GET_STR_REG_DATA_ANALYSIS_STEP_NUM:
            frame->mOpera.GetStrReg.mNum |= dat;
            frame->mTmpCnt++;
            if (frame->mTmpCnt >= PROTOCOL_UART_LONG_STR_LEN_SIZE)
            {
                frame->mTmpCnt = 0;
                frame->mDataAnalysisStep.mGetReg = GET_STR_REG_DATA_ANALYSIS_STEP_INIT;
                frame->mCalcLen += PROTOCOL_UART_REG_GET_LONG_STR_SIZE;
                if (frame->mOpera.SetStrReg.mNum > PROTOCOL_UART_LONG_STR_SIZE_MAX)
                {
                    ret = PROT_UART_DEOCDE_OUT_RANGE;
                }
                else
                {
                    ret = PROT_UART_DECODE_SUCCESS;
                }
                break;
            }
            frame->mOpera.GetStrReg.mNum <<= 8;
            break;

        default:
            ret = PROT_UART_DECODE_OTHER_FAULT;
            break;
    }

    return ret;
}

uint16_t ProtUart_RespStateEncode(uint8_t* buffer, RespState_t* resp)
{
    uint16_t cnt = 0;
    uint16_t verify;
    uint8_t i;

    if ((buffer == NULL)
    || (resp->mRegNum == 0)
    || (resp->mRegNum > PROTOCOL_UART_REG_NUM_MAX))
    {
        return 0;
    }
    
    buffer[cnt++] = PROTOCOL_UART_S2M_FRAME_HEAD;
    if (AHMIProtInitPara.mProtVersion != PROT_VERSION_NOT_SUPPORT)
    {
        buffer[cnt++] = PROTOCOL_UART_VERSION;
    }
    
    buffer[cnt++] = PROTOCOL_UART_S2M_FUNC_RESP_STATE_WITH_ID | (resp->mRegNum - 1);
    buffer[cnt++] = 0x00;
    buffer[cnt++] = resp->mFrameErr;
    for (i = 0; i < resp->mRegNum; i++)
    {
        buffer[cnt++] = (uint8_t)(resp->pReg[i].mID >> 8);
        buffer[cnt++] = (uint8_t)resp->pReg[i].mID;
        buffer[cnt++] = (uint8_t)resp->pReg[i].mState;
    }
        
    switch (AHMIProtInitPara.DataVerify)
    {
        case DATA_VERIFY_TYPE_NONE:
            break;

        case DATA_VERIFY_TYPE_CRC16_MODBUS:
            verify = ProtUart_CRC(&buffer[1], cnt - 1);
            buffer[cnt++] = (uint8_t)verify;
            buffer[cnt++] = (uint8_t)(verify >> 8);
            break;

        case DATA_VERIFY_TYPE_CHECKSUM16:
            verify = ProtUart_ChecksumGenerate(&buffer[1], cnt - 1);
            buffer[cnt++] = (uint8_t)verify;
            buffer[cnt++] = (uint8_t)(verify >> 8);
            break;

        default:
            return 0;
    }
    
    buffer[cnt++] = PROTOCOL_UART_FRAME_TAIL;
    
    return cnt;
}

uint16_t ProtUart_RespRegEncode(uint8_t* buffer, RespReg_t* resp)
{
    uint16_t cnt = 0;
    uint16_t verify;
    uint8_t i;

    if ((buffer == NULL)
    || (resp->mRegNum == 0)
    || (resp->mRegNum > PROTOCOL_UART_REG_NUM_MAX))
    {
        return 0;
    }
    
    buffer[cnt++] = PROTOCOL_UART_S2M_FRAME_HEAD;
    if (AHMIProtInitPara.mProtVersion != PROT_VERSION_NOT_SUPPORT)
    {
        buffer[cnt++] = PROTOCOL_UART_VERSION;
    }
    
    buffer[cnt++] = PROTOCOL_UART_S2M_FUNC_RESP_REG | (resp->mRegNum - 1);
    for (i = 0; i < resp->mRegNum; i++)
    {
        buffer[cnt++] = (uint8_t)(resp->pReg[i].mID >> 8);
        buffer[cnt++] = (uint8_t)resp->pReg[i].mID;
        buffer[cnt++] = (uint8_t)(resp->pReg[i].mVal >> 24);
        buffer[cnt++] = (uint8_t)(resp->pReg[i].mVal >> 16);
        buffer[cnt++] = (uint8_t)(resp->pReg[i].mVal >> 8);
        buffer[cnt++] = (uint8_t)resp->pReg[i].mVal;
    }
        
    switch (AHMIProtInitPara.DataVerify)
    {
        case DATA_VERIFY_TYPE_NONE:
            break;

        case DATA_VERIFY_TYPE_CRC16_MODBUS:
            verify = ProtUart_CRC(&buffer[1], cnt - 1);
            buffer[cnt++] = (uint8_t)verify;
            buffer[cnt++] = (uint8_t)(verify >> 8);
            break;

        case DATA_VERIFY_TYPE_CHECKSUM16:
            verify = ProtUart_ChecksumGenerate(&buffer[1], cnt - 1);
            buffer[cnt++] = (uint8_t)verify;
            buffer[cnt++] = (uint8_t)(verify >> 8);
            break;

        default:
            return 0;
    }
    
    buffer[cnt++] = PROTOCOL_UART_FRAME_TAIL;
    
    return cnt;
}

uint16_t ProtUart_RespStrRegEncode(uint8_t* buffer, RespStrReg_t* resp)
{
    uint16_t cnt = 0;
    uint16_t verify;

    if ((buffer == NULL) || (resp->mNum > PROTOCOL_UART_LONG_STR_SIZE_MAX))
    {
        return 0;
    }
    
    buffer[cnt++] = PROTOCOL_UART_S2M_FRAME_HEAD;
    if (AHMIProtInitPara.mProtVersion != PROT_VERSION_NOT_SUPPORT)
    {
        buffer[cnt++] = PROTOCOL_UART_VERSION;
    }
    
    buffer[cnt++] = PROTOCOL_UART_S2M_FUNC_RESP_STR_REG;
    buffer[cnt++] = (uint8_t)(resp->mID >> 8);
    buffer[cnt++] = (uint8_t)resp->mID;
    buffer[cnt++] = (uint8_t)(resp->mNum >> 8);
    buffer[cnt++] = (uint8_t)resp->mNum;
    memcpy(&buffer[cnt], resp->pStr, resp->mNum);
    cnt += resp->mNum;
        
    switch (AHMIProtInitPara.DataVerify)
    {
        case DATA_VERIFY_TYPE_NONE:
            break;

        case DATA_VERIFY_TYPE_CRC16_MODBUS:
            verify = ProtUart_CRC(&buffer[1], cnt - 1);
            buffer[cnt++] = (uint8_t)verify;
            buffer[cnt++] = (uint8_t)(verify >> 8);
            break;

        case DATA_VERIFY_TYPE_CHECKSUM16:
            verify = ProtUart_ChecksumGenerate(&buffer[1], cnt - 1);
            buffer[cnt++] = (uint8_t)verify;
            buffer[cnt++] = (uint8_t)(verify >> 8);
            break;

        default:
            return 0;
    }
    
    buffer[cnt++] = PROTOCOL_UART_FRAME_TAIL;
    
    return cnt;
}
