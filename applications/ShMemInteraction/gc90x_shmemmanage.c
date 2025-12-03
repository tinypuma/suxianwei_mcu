/**
  ******************************************************************************
  * @file    gc90x_sharememory.c
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    12-April-2019
  * @brief   This file provides all the ShareMemory firmware functions.
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include "gc90x_shmemmanage.h"
//#include "shmem_touch.h"
#include "UserInterface.h"

extern QueueManageInfo queueManage1;
extern QueueManageInfo queueManage2;
WriteReg_RespCallback WriteRegRespCbfunc;
WriteStrReg_RespCallback WriteStrRegRespCbfunc;


//static uint32_t SendBlockState = 0;

static uint16_t UnionFrameID = 0;
//extern CommonBuffer_t CommonBuffer;
/**
  * @brief  Prepare Data to be send.
  * @param  OPCode: Operation code number
  *        This parameter can be: READWRITE or To be expanded.
	* @param  DataNumber: Number of data transferred
	* @param  *pID: An array pointing to the ID
	* @param  *pData: An array pointing to data corresponding ID
	* @retval None
  */
void ShareMemory_PrepareData(uint32_t OPCode, uint32_t DataNumber, uint16_t* pID, uint32_t* pData)
{

}

void InitQueues(void)
{
    InitShMemTransportQueueStruct();
  
    AllocMemoryForResponseInfoArrayBuffer();
}

#ifdef RT_USING_AHMI_COM
void ShareMemory_RegisterWriteRegCallback(WriteReg_RespCallback func)
{
    WriteRegRespCbfunc = func;
}

void ShareMemory_RegisterWriteStrRegCallback(WriteStrReg_RespCallback func)
{
    WriteStrRegRespCbfunc = func;
}
#endif

void InitCMDInfo(CMDInfoForTransport* pInfo, uint32_t opCode, uint32_t FrameID, ResponseCB responsecbfunc, uint32_t responseFlag, SendFrameCB sendFramecbfunc, uint32_t* pframeHead)   
{
    if(pInfo == NULL)
        return;
    
    pInfo->mOpCode = opCode;
    pInfo->mFrameID = FrameID;
    pInfo->mResponseCB = responsecbfunc;
    pInfo->mResponseFlag = responseFlag;
    pInfo->mSendFrameCB = sendFramecbfunc;
    
    /* Set opcode. */
    *pframeHead = (opCode << 16) | FrameID;
    
    /* Set response flag. */
    if(responseFlag == NeedResponse)
    {
        *pframeHead |= ResponseFlagMask;
    }
}

/**
  * @brief  Send a tag frame to send data queue.
  * @param  OPCode: Operation code number
  *        This parameter can be: READWRITE or To be expanded.
	* @param  DataNumber: Number of data transferred
	* @param  *pID: An array pointing to the ID
	* @param  *pData: An array pointing to data corresponding ID
	* @retval None
  */
uint32_t ShareMemory_SendDataFrame(uint32_t response, uint32_t DataNumber, SendValueType* pData, uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    uint32_t size = 0;
    CMDInfoForTransport cmdInfo = {0};
    uint32_t frameheadbuffer[FrameFirsIDWordOffSet];
    
    /* If the size is greater than return queue, return length illegal state. */
    if(DataNumber > MaxNumberOfReadTags)
        return SEND_LENILLEGAL;
    
    /* Get frame size. */
    size = DataNumber * TagValueStructSize + TagValueHeadSize;
    
    /* Set frame head value.*/
    UnionFrameID++;
    
    /* Set CMD information structor. */
    InitCMDInfo(&cmdInfo, opSendTags, UnionFrameID, responsecbfunc, response, sendFramecbfunc, frameheadbuffer);
    
    /* Set number of tag. */
    frameheadbuffer[FrameTagNumWordOffSet] = DataNumber;
    
    /* Send App frame to transport layer. */
    return WriteCMDFrameToTransport(&queueManage1, size, TagValueHeadSize / 4,  frameheadbuffer, DataNumber * TagValueStructSize, (uint8_t*)pData, wait, &cmdInfo);
}

/**
  * @brief  Prepare Data to be send.
  * @param  OPCode: Operation code number
  *        This parameter can be: READWRITE or To be expanded.
	* @param  DataNumber: Number of data transferred
	* @param  *pID: An array pointing to the ID
	* @param  *pData: An array pointing to data corresponding ID
	* @retval None
  */
uint32_t ShareMemory_ReadDataFrame(uint32_t DataNumber, uint32_t* pData, uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    uint32_t size = 0;
    CMDInfoForTransport cmdInfo = {0};
    uint32_t frameheadbuffer[FrameFirsIDWordOffSet];
	
    /* If the size is greater than return queue, return length illegal state. */
    if(DataNumber > MaxNumberOfReadTags)
        return SEND_LENILLEGAL;
    
    /* Get frame size. */
    size = DataNumber * TagIDStructSize + ReadTagsHeadSize;
   
    /* Set frame head value.*/
    UnionFrameID++;
    
    /* Set CMD information structor. */
    InitCMDInfo(&cmdInfo, opReadTags, UnionFrameID, responsecbfunc, NeedResponse, sendFramecbfunc, frameheadbuffer);
    
    /* Set number of tag. */
    frameheadbuffer[FrameTagNumWordOffSet] = DataNumber;
    
    /* Send App frame to transport layer. */
    return WriteCMDFrameToTransport(&queueManage1, size, TagValueHeadSize / 4,  frameheadbuffer, DataNumber * TagIDStructSize, (uint8_t*)pData, wait, &cmdInfo);
}

/**
  * @brief  Prepare Data to be send.
  * @param  OPCode: Operation code number
  *        This parameter can be: READWRITE or To be expanded.
	* @param  DataNumber: Number of data transferred
	* @param  *pID: An array pointing to the ID
	* @param  *pData: An array pointing to data corresponding ID
	* @retval None
  */
uint32_t ShareMemory_SendStringFrame(uint32_t response, uint32_t ID, uint32_t DataNumber, uint8_t* pData, uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    uint32_t size = 0;
    CMDInfoForTransport cmdInfo = {0};
    uint32_t frameheadbuffer[FrameFirsCharWordOffSet];
	
    /* If the size is greater than return queue, return length illegal state. */
    if(DataNumber > SHMEMStringBufferMaxSize)
        return SEND_LENILLEGAL;
    
    /* Get frame size. */
    size = DataNumber + SendStringHeadSize;
    
    /* Set frame head value.*/
    UnionFrameID++;
    
    /* Set CMD information structor. */
    InitCMDInfo(&cmdInfo, opSendString, UnionFrameID, responsecbfunc, response, sendFramecbfunc, frameheadbuffer);  
        
    /* Set number of tag. */
    frameheadbuffer[FrameStringTagIDWordOffSet] = ID;
    
    /* Set number of tag. */
    frameheadbuffer[FrameStringLengthWordOffSet] = DataNumber;
    
    /* Send App frame to transport layer. */
    return WriteCMDFrameToTransport(&queueManage1, size, SendStringHeadSize / 4,  frameheadbuffer, DataNumber, pData, wait, &cmdInfo);
}

/**
  * @brief  Prepare Data to be send.
  * @param  OPCode: Operation code number
  *        This parameter can be: READWRITE or To be expanded.
	* @param  DataNumber: Number of data transferred
	* @param  *pID: An array pointing to the ID
	* @param  *pData: An array pointing to data corresponding ID
	* @retval None
  */
uint32_t ShareMemory_ReadStringFrame( uint32_t ID, uint32_t DataNumber, uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    uint32_t size = 0;
    CMDInfoForTransport cmdInfo = {0};
    uint32_t frameheadbuffer[FrameFirsCharWordOffSet];

    /* If the size is greater than return queue, return length illegal state. */
    if(DataNumber > SHMEMStringBufferMaxSize)
        return SEND_LENILLEGAL;
    
    /* Get frame size. */
    size = ReadStringFrameSize;
    
    /* Set frame head value.*/
    UnionFrameID++;
    
    /* Set CMD information structor. */
    InitCMDInfo(&cmdInfo, opReadString, UnionFrameID, responsecbfunc, NeedResponse, sendFramecbfunc, frameheadbuffer);  
        
    /* Set number of tag. */
    frameheadbuffer[FrameStringTagIDWordOffSet] = ID;
    
    /* Set number of tag. */
    frameheadbuffer[FrameStringLengthWordOffSet] = DataNumber;
    
    /* Send App frame to transport layer. */
    return WriteCMDFrameToTransport(&queueManage1, size, ReadStringFrameSize / 4,  frameheadbuffer, 0, NULL, wait, &cmdInfo);
}

/**
  * @brief  Send touch screen infomation to cpu1.
  * @param  posiX: Operation code number
  *        
  * @param  DataNumber: Number of data transferred
  * @param  *pID: An array pointing to the ID
  * @param  *pData: An array pointing to data corresponding ID
  * @retval None
  */
uint32_t ShareMemory_SendTouchInfoFrame( uint32_t posiX, uint32_t posiY, uint32_t touchState, uint32_t wait, SendFrameCB sendFramecbfunc)
{
    uint32_t size = 0;
    CMDInfoForTransport cmdInfo = {0};
    uint32_t frameheadbuffer[SendTouchInfoFrameWordSize];
    
    /* Get frame size. */
    size = SendTouchInfoFrameSize;
    
    /* Set frame head value.*/
    UnionFrameID++;
    
    /* Set CMD information structor. */
    InitCMDInfo(&cmdInfo, opSendTouchInfo, UnionFrameID, NULL, NoResponse, sendFramecbfunc, frameheadbuffer);
    
    /* Set position X. */
    frameheadbuffer[FramePosiXWordOffset] = posiX;
           
    /* Set position Y. */
    frameheadbuffer[FramePosiYWordOffset] = posiY;
    
    /* Set Touch state. */
    frameheadbuffer[FrameTouchStateWordOffset] = touchState;
    
    /* Send App frame to transport layer. */
    return WriteCMDFrameToTransport(&queueManage1, size, SendTouchInfoFrameSize / 4,  frameheadbuffer, 0, NULL, wait, &cmdInfo);
}

/**
  * @brief  Send a tag frame to send data queue.
  * @param  OPCode: Operation code number
  *        This parameter can be: READWRITE or To be expanded.
	* @param  DataNumber: Number of data transferred
	* @param  *pID: An array pointing to the ID
	* @param  *pData: An array pointing to data corresponding ID
	* @retval None
  */
uint32_t ShareMemory_PeripheralConfigFrame(uint32_t response, uint32_t opCode, uint32_t peripheralID, uint32_t paraType, uint32_t LenOfPara, uint32_t* pPara, uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    uint32_t size = 0;
    CMDInfoForTransport cmdInfo = {0};
    uint32_t frameheadbuffer[FrameParaStartWordOffSet];
    
    /* Get frame size. */
    size = LenOfPara * PeripheralConfigStructSize + PeripheralConfigHeadSize;
    
    /* Set frame head value.*/
    UnionFrameID++;
    
    /* Set CMD information structor. */
    InitCMDInfo(&cmdInfo, opCode, UnionFrameID, responsecbfunc, response, sendFramecbfunc, frameheadbuffer);
    
    /* Set peripheral ID. */
    frameheadbuffer[FramePeripheralIDWordOffSet] = peripheralID;
    
    /* Set parameter type. */
    frameheadbuffer[FrameParaTypeWordOffSet] = paraType;
    
    /* Set parameter length. */
    frameheadbuffer[FrameParaLenWordOffSet] = LenOfPara;   
    
    /* Send App frame to transport layer. */
    return WriteCMDFrameToTransport(&queueManage1, size, PeripheralConfigHeadSize / 4,  frameheadbuffer, LenOfPara * PeripheralConfigStructSize, (uint8_t *)pPara, wait, &cmdInfo);
}


/**
  * @brief  Send a tag frame to send reg data queue.
  * @param  OPCode: Operation code number
  *        This parameter can be: READWRITE or To be expanded.
	* @param  DataNumber: Number of data transferred
	* @param  *pID: An array pointing to the ID
	* @param  *pData: An array pointing to data corresponding ID
	* @retval None
  */
uint32_t ShareMemory_SendRegsFrame(uint32_t response, uint32_t DataNumber, SendValueType* pData, uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    uint32_t size = 0;
    CMDInfoForTransport cmdInfo = {0};
    uint32_t frameheadbuffer[FrameFirsIDWordOffSet];
    
    /* Get frame size. */
    size = DataNumber * TagValueStructSize + TagValueHeadSize;
    
    /* Set frame head value.*/
    UnionFrameID++;
    
    /* Set CMD information structor. */
    InitCMDInfo(&cmdInfo, opSendRegs, UnionFrameID, responsecbfunc, response, sendFramecbfunc, frameheadbuffer);
    
    /* Set number of tag. */
    frameheadbuffer[FrameTagNumWordOffSet] = DataNumber;
    
    /* Send App frame to transport layer. */
    return WriteCMDFrameToTransport(&queueManage1, size, TagValueHeadSize / 4,  frameheadbuffer, DataNumber * TagValueStructSize, (uint8_t *)pData, wait, &cmdInfo);
}

/**
    * @brief  Send a string and read back.
    * @param  OPCode: Operation code number
    *        This parameter can be: READWRITE or To be expanded.
    * @param  DataNumber: Number of data transferred
    * @param  *pID: An array pointing to the ID
    * @param  *pData: An array pointing to data corresponding ID
    * @retval None
  */
uint32_t ShareMemory_SendStringRegFrame(uint32_t ID, uint32_t DataNumber, uint8_t* pData, uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    uint32_t size = 0;
    CMDInfoForTransport cmdInfo = {0};
    uint32_t frameheadbuffer[FrameFirsCharWordOffSet];
    
    /* Get frame size. */
    size = DataNumber + SendStringHeadSize;
    
    /* Set frame head value.*/
    UnionFrameID++;
    
    /* Set CMD information structor. */
    InitCMDInfo(&cmdInfo, opSendStringReg, UnionFrameID, responsecbfunc, NeedResponse, sendFramecbfunc, frameheadbuffer);
        
    /* Set number of tag. */
    frameheadbuffer[FrameStringTagIDWordOffSet] = ID;
    
    /* Set number of tag. */
    frameheadbuffer[FrameStringLengthWordOffSet] = DataNumber;
    
    /* Send App frame to transport layer. */
    return WriteCMDFrameToTransport(&queueManage1, size, SendStringHeadSize / 4,  frameheadbuffer, DataNumber, pData, wait, &cmdInfo);
}


uint32_t ShareMemory_BuzzerConfigFrame(uint32_t response, uint32_t paraType, uint32_t para, uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    return ShareMemory_PeripheralConfigFrame(response, opConfigBuzzer, 0, paraType, 1, &para, wait, sendFramecbfunc, responsecbfunc);
}

uint32_t ShareMemory_TouchSceenConfigFrame(uint32_t response, uint32_t paraType, uint32_t para, uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    return ShareMemory_PeripheralConfigFrame(response, opConfigTouchSceen, 0, paraType, 1, &para, wait, sendFramecbfunc, responsecbfunc);
}

uint32_t ShareMemory_PlaySoundControlFrame(uint32_t response, uint32_t paraType, uint32_t para, uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    return ShareMemory_PeripheralConfigFrame(response, opPlaySoundControl, 0, paraType, 1, &para, wait, sendFramecbfunc, responsecbfunc);
}

uint32_t ShareMemory_DisplayConfigFrame(uint32_t response, uint32_t paraType, uint32_t para, uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    return ShareMemory_PeripheralConfigFrame(response, opConfigDisplay, 0, paraType, 1, &para, wait, sendFramecbfunc, responsecbfunc);
}

uint32_t ShareMemory_CopyPasteFrame(uint32_t response, uint32_t paraType, uint32_t* para, uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    return ShareMemory_PeripheralConfigFrame(response, opCopyPaste, 0, paraType, sizeof(CopyPasteType)/4, para, wait, sendFramecbfunc, responsecbfunc);
}

/**
  * @brief  Prepare Data to be send.
  * @param  OPCode: Operation code number
  *        This parameter can be: READWRITE or To be expanded.
	* @param  DataNumber: Number of data transferred
	* @param  *pID: An array pointing to the ID
	* @param  *pData: An array pointing to data corresponding ID
	* @retval None
  */
uint32_t ShareMemory_SendTestCpu1Frame(uint32_t wait, SendFrameCB sendFramecbfunc, ResponseCB responsecbfunc)
{
    uint32_t size = 0;
    CMDInfoForTransport cmdInfo = {0};
    uint32_t frameheadbuffer[TestCpu1FrameWordSize];
    
    /* Get frame size. */
    size = TestCpu1FrameSize;
    
    /* Set frame head value.*/
    UnionFrameID++;
    
    /* Set CMD information structor. */
    InitCMDInfo(&cmdInfo, opTestCpu1ForSLT, UnionFrameID, responsecbfunc, NoResponse, sendFramecbfunc, frameheadbuffer);
    
    /* Send App frame to transport layer. */
    return WriteCMDFrameToTransport(&queueManage1, size, TestCpu1FrameSize / 4,  frameheadbuffer, 0, NULL, wait, &cmdInfo);
}

/**
  * @brief  Prepare Data to be send.
  * @param  OPCode: Operation code number
  *        This parameter can be: READWRITE or To be expanded.
	* @param  DataNumber: Number of data transferred
	* @param  *pID: An array pointing to the ID
	* @param  *pData: An array pointing to data corresponding ID
	* @retval None
  */
uint32_t ShareMemory_SendPeripheralParaFrame(uint32_t response, uint32_t opCode, uint32_t DevideType, uint32_t ParaType, uint8_t* pData,  uint32_t wait)
{
    
    return 0;
}


///* Send frame manage infomation struct array. */
//SendManageInfo ManageInfoArray[SlotNumberOfBuffer] = {0};

/* CMD frame information with SendManageInfo. */
CMDInfoForTransport CMDInfoArray[SlotNumberOfCMDInfo] = {0};

/* Response manage infomation struct array. */
ResponseInfo ResponseInfoArray[SlotNumberOfResponseInfo] = {0}; 

void AllocMemoryForResponseInfoArrayBuffer(void)
{
    int i = 0;
    uint32_t* pointer = NULL;
    
    for(i = 0;i < SlotNumberOfResponseInfo; i++)
    {
        pointer = (uint32_t*)malloc(MaxSizeOfQueueq2);
        
        if(pointer != NULL)
        {
            ResponseInfoArray[i].pData = pointer;
            
            /* Set 0 to the buffer. */
            rt_memset(pointer,0,MaxSizeOfQueueq2);
        }
            
    }
}


/**
  * @brief  Get unnsed response slot's index.
  * @param  size: size of frame.
  * @param  pslot: pointer to slot pointer.
  * @retval state.
  */
uint32_t GetUnusedResponseInfoIndex(uint32_t opCode, uint32_t frameID, ResponseCB cbfunc, uint32_t waitTime)
{
    uint32_t i = 0;
    
    /* Find a unuesd response struct slot. */
    for(i = 0; i < SlotNumberOfResponseInfo; i++)
    {
        /* If the slot is unused. */
        if(ResponseInfoArray[i].mState == SEND_NULL)
        {
            /* Set response struct infomation. */
            ResponseInfoArray[i].mFrameID = frameID;
            ResponseInfoArray[i].mOpcode = opCode;
            ResponseInfoArray[i].mWaitTime = waitTime/10;
            ResponseInfoArray[i].mResponseCB = cbfunc;
            ResponseInfoArray[i].mState = RESPONSE_WAITING;
            
            /* retrn the index. */
            return i;
        }
    }
    
    /* return a invalied value. */
    return 0xFFFFFFFF;
}



/**
  * @brief  Get response state by index.
  * @param  index: index of send buffer.
  * @param  pState: pointer to state.
  * @retval failed or succed.
  */
uint32_t GetResponseStateByIndex(uint32_t index,  SHMemSendState* pState)
{
    /* if the index is incalied, return FAILURE. */
    if(index > SlotNumberOfResponseInfo)
        return FAILURE;
    
    /* Get the state. */
    *pState = ResponseInfoArray[index].mState;
    
    /* Return SUCCESS*/
    return SUCCESS;
}


///**
//  * @brief  Get response index by send index.
//  * @param  sendIndex: index of send buffer.
//  * @param  pResponseIndex: pointer to the response index.
//  * @retval failed or succed.
//  */
//uint32_t GetResponseIndexBySendIndex(uint32_t sendIndex, uint32_t* pResponseIndex)
//{
//     /* if the send index is incalied, return FAILURE. */
//    if(sendIndex > SlotNumberOfBuffer)
//        return FAILURE;
//    
//    /* Get response index. */
//    *pResponseIndex = ManageInfoArray[sendIndex].mResponseIndex;
//    
//    /* Return SUCCESS*/
//    return SUCCESS;
//}


/**
  * @brief  Clear a response infomation struct by index.
  * @param  index: index of the struct.
  * @retval failed or succed.
  */
uint32_t ClearResponseInfoSlotByIndex(uint32_t index)
{
    uint32_t* pointer = NULL;
    /* if the index is incalied, return FAILURE. */
    if(index >= SlotNumberOfResponseInfo)
        return FAILURE;
    
    pointer = ResponseInfoArray[index].pData;
    
    /* Set 0 to the struct. */
    rt_memset(&ResponseInfoArray[index],0,sizeof(ResponseInfo));
    
    ResponseInfoArray[index].pData = pointer;
    
    /* Set 0 to the buffer. */
    rt_memset(pointer,0,MaxSizeOfQueueq2);
    
    /* Return SUCCESS*/
    return SUCCESS;
}


/**
  * @brief  Clear a CMD frame infomation struct by index.
  * @param  index: index of the struct.
  * @retval failed or succed.
  */
uint32_t ClearCMDInfoSlotByIndex(uint32_t index)
{
    /* if the index is incalied, return FAILURE. */
    if(index >= SlotNumberOfCMDInfo)
        return FAILURE;
    
    /* Set 0 to the struct. */
    rt_memset(&CMDInfoArray[index],0,sizeof(CMDInfoForTransport));
    
    /* Return SUCCESS*/
    return SUCCESS;
}

/**
  * @brief  Clear a CMD frame infomation struct by index.
  * @param  index: index of the struct.
  * @retval failed or succed.
  */
uint32_t GetUnusedCMDInfoSlotByIndex(CMDInfoForTransport *pCMDInfo)
{
    uint32_t i = 0;
    
    if(pCMDInfo == NULL)
        return 0xFFFFFFFF;

    /* Find a unuesd CMD frame information struct slot. */
    for(i = 0; i < SlotNumberOfCMDInfo; i++)
    {
        if(CMDInfoArray[i].mOpCode == 0)
        {
            CMDInfoArray[i].mOpCode = pCMDInfo->mOpCode;
            CMDInfoArray[i].mFrameID = pCMDInfo->mFrameID;
            CMDInfoArray[i].mResponseCB = pCMDInfo->mResponseCB;
            CMDInfoArray[i].mResponseFlag = pCMDInfo->mResponseFlag;
            CMDInfoArray[i].mSendFrameCB = pCMDInfo->mSendFrameCB;
        }
        
        /* retrn the index. */
        return i;
    }

    /* return a invalied value. */
    return 0xFFFFFFFF;
}


/**
  * @brief  Wait for response,execute once by once.
  * @retval failed or succed.
  */
uint32_t WaitForResponse(void)
{
    uint32_t i;
    
    /* Check all response infomation struct. */
    for(i = 0; i < SlotNumberOfResponseInfo; i++)
    {
        /* If get response or time out. */
        if((ResponseInfoArray[i].mState == RESPONSE_SUCCESS) || (ResponseInfoArray[i].mState == RESPONSE_TIMEOUT))
        {
            /* The the frame has reaponse call back function. */
            if(ResponseInfoArray[i].mResponseCB != 0)
            {
                /* Execute the call back function. */
                ResponseInfoArray[i].mResponseCB(ResponseInfoArray[i].mState, ResponseInfoArray[i].pData, ResponseInfoArray[i].mSize);
                
                /* Clear the struct. */
                ClearResponseInfoSlotByIndex(i);
            }
        }
    }
    
    return SUCCESS;
}


/**
  * @brief  Call back function for SendData.
  * @param  responseFlag: response flag.
  * @param  state: state of result.
  * @retval FALURE or SUCCESS.
  */
uint32_t SendDataResponse(uint32_t frameID, uint32_t DataNumber, uint32_t state , uint32_t wait)
{
    uint32_t size = 0;
    CMDInfoForTransport cmdInfo = {0};
    uint32_t frameheadbuffer[FrameResponseStateOffSet + 1] = {0};
    
    size = TagValueHeadSize + 4;
    
    /* Set CMD information structor. */
    InitCMDInfo(&cmdInfo, opResponseCPU1SendTag, frameID, NULL, NoResponse, NULL, frameheadbuffer);
    
    /* Set number of tag. */
    frameheadbuffer[FrameTagNumWordOffSet] = DataNumber;
    
    /* Set number of tag. */
    frameheadbuffer[FrameResponseStateOffSet] = state;
    
    /* Send App frame to transport layer. */
    return WriteCMDFrameToTransport(&queueManage1, size, size / 4,  frameheadbuffer, 0, NULL, wait, &cmdInfo);
}

/**
  * @brief  Call back function for SendLog.
  * @param  responseFlag: response flag.
  * @param  state: state of result.
  * @retval FALURE or SUCCESS.
  */
uint32_t SendLogResponse(uint32_t frameID, uint32_t DataNumber, uint32_t state , uint32_t wait)
{
    uint32_t size = 0;
    CMDInfoForTransport cmdInfo = {0};
    uint32_t frameheadbuffer[FrameResponseStateOffSet + 1] = {0};
    
    size = TagValueHeadSize + 4;
    
    /* Set CMD information structor. */
    InitCMDInfo(&cmdInfo, opResponseSendLog, frameID, NULL, NoResponse, NULL, frameheadbuffer);
    
    /* Set number of tag. */
    frameheadbuffer[FrameTagNumWordOffSet] = DataNumber;
    
    /* Set number of tag. */
    frameheadbuffer[FrameResponseStateOffSet] = state;
    
    /* Send App frame to transport layer. */
    return WriteCMDFrameToTransport(&queueManage1, size, size / 4,  frameheadbuffer, 0, NULL, wait, &cmdInfo);
}

/**
  * @brief  Call back function for send string response.
  * @param  state: result.
  * @param  wait: wait time.
  * @param  pIndex: pointer to index.
  * @retval send state.
  */
uint32_t SendStringResponse(uint32_t frameID, uint32_t ID, uint32_t state, uint32_t wait)
{
    uint32_t size = 0;
    CMDInfoForTransport cmdInfo = {0};
    uint32_t frameheadbuffer[FrameFirsCharWordOffSet] = {0};
    
    /* Get frame size. */
    size = ReadStringFrameSize;
    
    /* Set CMD information structor. */
    InitCMDInfo(&cmdInfo, opResponseCPU1SendStrTag, frameID, NULL, NoResponse, NULL, frameheadbuffer);
        
    /* Set id of tag. */
    frameheadbuffer[FrameStringTagIDWordOffSet] = ID;
    
    /* Set number of tag. */
    frameheadbuffer[FrameStringLengthWordOffSet] = state;
    
    /* Send App frame to transport layer. */
    return WriteCMDFrameToTransport(&queueManage1, size, ReadStringFrameSize / 4,  frameheadbuffer, 0, NULL, wait, &cmdInfo);
}

/**
  * @brief  Call back function for SendDrawDone.
  * @param  responseFlag: response flag.
  * @param  buffer: pointer to frame.
  * @param  size: size of the frame.
  * @retval FALURE or SUCCESS.
  */
uint32_t SendDrawDoneCB(uint32_t frameID, uint32_t responseFlag, uint32_t* buffer, uint32_t size)
{
	uint32_t DataNumber = 0;
//    uint32_t ID = 0;
//    uint32_t value = 0;
//    uint32_t index = 0;
//    uint32_t i = 0;
	
    /* Get number of tags. */
    DataNumber = buffer[0];
    
    /* Check frame size. */
    if((DataNumber *2 + 1) == size)
    {
//		if (buffer[2])
//		{
//			GPIOB_SetBits(GPIO_Pin_10);
//		}
//		else
//		{
//			GPIOB_ResetBits(GPIO_Pin_10);
//		}
	
        if(responseFlag)
        {
            /* Return success response. */
            SendDataResponse(frameID, ExecuteSuccess, DataNumber, 1000);
        }
    }
    /* Frame size error. */
    else
    {
        if(responseFlag)
        {
            /* Return frame size error response. */
            SendDataResponse(frameID, ExecuteFrameError, DataNumber, 1000);
        }
            
    }
       
	return 0;
}

/**
  * @brief  Call back function for SendData.
  * @param  responseFlag: response flag.
  * @param  buffer: pointer to frame.
  * @param  size: size of the frame.
  * @retval FALURE or SUCCESS.
  */
uint32_t SendDataCB(uint32_t frameID, uint32_t responseFlag, uint32_t* buffer, uint32_t size)
{
	uint32_t DataNumber = 0;
    uint32_t ID = 0;
    uint32_t value = 0;
    uint32_t i = 0;
    
    /* Get number of tags. */
    DataNumber = buffer[0];
    
    /* Check frame size. */
    if((DataNumber *2 + 1) == size)
    {
        if (DataNumber > 16)
        {
            DataNumber = 16;
        }

#ifdef RT_USING_AHMI_COM
        if (WriteRegRespCbfunc)
        {
            SendValueType reg[16];
            for (i = 0; i < DataNumber; i++)
            {
                reg[i].mID = buffer[1 + 2*i];
                reg[i].mValue = buffer[2 + 2*i];
            }
            WriteRegRespCbfunc(DataNumber, reg);
        }
#else
        for (i = 0; i < DataNumber; i++)
        {
            ID = buffer[1 + 2*i];
            value = buffer[2 + 2*i];

            if (pUserInterface->write_num_reg_callback)
            {
                pUserInterface->write_num_reg_callback(ID, value);
            }

            if (pUserInterface->write_num_reg_callback_extend)
            {
                pUserInterface->write_num_reg_callback_extend(ID, value);
            }
        }
#endif
        
        if(responseFlag)
        {
            /* Return success response. */
            SendDataResponse(frameID, ExecuteSuccess, DataNumber, 1000);
        }
    }
    /* Frame size error. */
    else
    {
        if(responseFlag)
        {
            /* Return frame size error response. */
            SendDataResponse(frameID, ExecuteFrameError, DataNumber, 1000);
        }
            
    }
       
	return 0;
}

/**
  * @brief  Call back function for SendLog.
  * @param  responseFlag: response flag.
  * @param  buffer: pointer to frame.
  * @param  size: size of the frame.
  * @retval FALURE or SUCCESS.
  */
uint32_t SendLogCB(uint32_t frameID, uint32_t responseFlag, uint32_t* buffer, uint32_t size)
{
	uint32_t DataNumber = 0;
//    uint32_t Date = 0;
//    uint32_t Time = 0;
//    uint32_t index = 0;

#ifdef FF13_EXIST
    uint32_t i = 0;
    uint32_t ID[3] = {0};
    uint32_t value[3] = {0};
    FATFS log_file;
    FIL mylog_file;
    FRESULT mylogfileres;
#endif
    
    /* Get number of tags. */
    DataNumber = buffer[0];
    
    /* Check frame size. */
    if((DataNumber *2 + 1) == size)
    {
        
#ifdef FF13_EXIST
        for(i = 0; i < DataNumber; i++)
        {
            /* Get id and value. */
            ID[i] = buffer[1 + 2*i];
            value[i] = buffer[2 + 2*i];
        }
 
         
        /* Get current time. */
        Date = ID[0];
        Time = value[0];
        
        /* Write Log. */
        mylogfileres = f_open(&mylog_file, "log.csv", FA_OPEN_ALWAYS | FA_WRITE); 
        
        if(mylogfileres == FR_OK)
        {
            f_lseek(&mylog_file, f_size(&mylog_file));
            
            f_printf(&mylog_file,"date: %X, time: %X, tag1RegID:0x%X, tag1Value:0x%X, tag2RegID:0x%X, tag2Value:0x%X\n",Date,Time,ID[1],value[1],ID[2],value[2]);
            
            f_close(&mylog_file); 
        }
#endif
        
        if(responseFlag)
        {
            /* Return success response. */
            SendDataResponse(frameID, ExecuteSuccess, DataNumber, 1000);
        }
    }
    /* Frame size error. */
    else
    {
        if(responseFlag)
        {
            /* Return frame size error response. */
            SendDataResponse(frameID, ExecuteFrameError, DataNumber, 1000);
        }
            
    }
    
    
	return 0;
}

/**
  * @brief  Call back function for CPU1 send string.
  * @param  responseFlag: response flag.
  * @param  buffer: pointer to frame.
  * @param  size: size of the frame.
  * @retval FALURE or SUCCESS.
  */
uint32_t SendStringCB(uint32_t frameID, uint32_t responseFlag, uint32_t* buffer, uint32_t size)
{
	uint32_t DataNumber = 0;
    uint32_t ID = 0;


    ID = *(buffer++);

    DataNumber = *(buffer++);

    /* Check data number. */
    if(((DataNumber + 3) / 4 + 2) == size)
    {        
#ifdef RT_USING_AHMI_COM
        if (WriteStrRegRespCbfunc)
        {
            WriteStrRegRespCbfunc(DataNumber, ID, (uint8_t*)buffer);
        }
#else
        if (pUserInterface->write_str_reg_callback)
        {
            pUserInterface->write_str_reg_callback(ID, (uint8_t*)buffer, DataNumber);
        }

        if (pUserInterface->write_str_reg_callback_extend)
        {
            pUserInterface->write_str_reg_callback_extend(ID, (uint8_t*)buffer, DataNumber);
        }
#endif
        /* Response frame.*/
        if(responseFlag)
        {
            SendStringResponse(frameID, ID, ExecuteSuccess, 1000);
        }
    }
    else
    {
        if(responseFlag)
        {
            SendStringResponse(frameID, ID, ExecuteFrameError, 1000);
        }
    }

	return 0;
}

/**
  * @brief  Call back function for ConfigUART.
  * @param  responseFlag: response flag.
  * @param  buffer: pointer to frame.
  * @param  size: size of the frame.
  * @retval FALURE or SUCCESS.
  */
uint32_t ConfigUARTCB(uint32_t frameID, uint32_t responseFlag, uint32_t* buffer, uint32_t size)
{
	
	return 0;
}


/**
  * @brief  Call back function for ConfigCAN.
  * @param  responseFlag: response flag.
  * @param  buffer: pointer to frame.
  * @param  size: size of the frame.
  * @retval FALURE or SUCCESS.
  */
uint32_t ConfigCANCB(uint32_t frameID, uint32_t responseFlag, uint32_t* buffer, uint32_t size)
{
	
	return 0;
}

/**
  * @brief  Prepare Data to be send.
  * @param  OPCode: Operation code number
  *        This parameter can be: READWRITE or To be expanded.
	* @param  DataNumber: Number of data transferred
	* @param  *pID: An array pointing to the ID
	* @param  *pData: An array pointing to data corresponding ID
	* @retval None
  */
uint32_t ReadCPU0StringInfoResponse(uint32_t frameID, uint32_t infoType, uint32_t DataNumber, uint8_t* pData, uint32_t state, uint32_t wait)
{
    uint32_t size = 0;
    uint32_t headSize = 0;
    CMDInfoForTransport cmdInfo = {0};
    uint32_t frameheadbuffer[FrameFirsCharWordOffSet + 1];

    
    if(state == ExecuteSuccess)
    {
        /* Get frame size. */
        size = DataNumber + SendStringHeadSize;
        
        headSize = SendStringHeadSize;
    }
    else
    {
        /* Get frame size. */
        size = 4 + SendStringHeadSize;
        
        headSize = size;
        
        /* Set number of tag. */
        DataNumber = 0;
        
        /* Set number of tag. */
        frameheadbuffer[FrameStringLengthWordOffSet + 1] = state;
    }
    
   /* Set CMD information structor. */
    InitCMDInfo(&cmdInfo, opResponseReadCPU0StringInfo, frameID, NULL, NoResponse, NULL, frameheadbuffer);
    
    /* Set number of tag. */
    frameheadbuffer[FrameStringTagIDWordOffSet] = infoType;
    
    /* Set number of tag. */
    frameheadbuffer[FrameStringLengthWordOffSet] = DataNumber;
    
    /* Send App frame to transport layer. */
    return WriteCMDFrameToTransport(&queueManage1, size, headSize / 4,  frameheadbuffer, DataNumber, pData, wait, &cmdInfo);
}

/**
  * @brief  Call back function for read cpu0 string information.
  * @param  responseFlag: response flag.
  * @param  buffer: pointer to frame.
  * @param  size: size of the frame.
  * @retval FALURE or SUCCESS.
  */
uint32_t ReadCPU0StringInfoCB(uint32_t frameID, uint32_t responseFlag, uint32_t* buffer, uint32_t size)
{
//	uint32_t infoType = 0;
//    uint32_t dataNumber = 0;
//    uint32_t index = 0;
//    uint8_t  temp[SHMEMStringBufferMaxSize] = {0};
//
//    if(2 == size)
//    {
//        infoType = buffer[0];
//        dataNumber = buffer[1];
//
//        if(infoType == CPU0StringInfoSoftVersion)
//        {
//			for(index = 0; index < 32; index++)
//			{
//				temp[index] = cpu0version[index];
//				temp[32+index] = *(char *)(0x08001000 + index);
//			}
//            ReadCPU0StringInfoResponse(frameID, infoType, dataNumber, (uint8_t*)temp, ExecuteSuccess, 1000);
//        }
//        else
//        {
//            ReadCPU0StringInfoResponse(frameID, infoType, 0, 0, ExecuteFailed, 1000);
//        }
//    }
//    else
//    {
//        ReadCPU0StringInfoResponse(frameID, infoType, 0, 0, ExecuteFrameError, 1000);
//    }
    return 0;
}


/**
  * @brief  Call back function for Receive Data.
  * @param  buffer: pointer to buffer.
  * @param  size: size of the buffer.
  * @retval None.
  */
void ReceiveDataCBForQueue(uint32_t* buffer, uint32_t size)
{
    uint32_t* pointer;
    uint32_t opCode = 0;
//    uint32_t frameSize = 0;
//    uint32_t wordsize = 0;
	uint32_t responseFlag = 0;
    uint32_t i;
    uint16_t frameID;
    
    /* word size of the buffer. */
//    wordsize = size;
    
    /* Get the pointer of thebuffer. */
    pointer = (uint32_t*)buffer;

    /*If the first word if the frame head.*/
//    if((*(pointer) & FRAMEHEADMASK) == FRAMEHEAD)
    {
        /* Get opCode and response flag. */
        opCode = *(pointer++);
		
        /* Get response flag. */
		responseFlag = opCode & ResponseFlagMask;
        
        /* Get frame ID. */
        frameID = opCode & FRAMEIDMASK;
        
        /* Get opCode. */
        opCode &= OpCodeMask;
        
        opCode >>= 16;
		
        /* If the frame is a response. */
		if((opCode % 2) == 0)
		{
			for(i = 0; i < SlotNumberOfResponseInfo; i++)
			{
				if((ResponseInfoArray[i].mState == RESPONSE_WAITING) && (frameID == ResponseInfoArray[i].mFrameID) && (opCode == (ResponseInfoArray[i].mOpcode + 1)))
				{
					if(ResponseInfoArray[i].pData != NULL)
                    {
//                        ResponseInfoArray[i].pData = pointer;
                        memcpy(ResponseInfoArray[i].pData, pointer, (size - 1) * 4);
                        ResponseInfoArray[i].mSize = size - 1;
                        ResponseInfoArray[i].mState = RESPONSE_SUCCESS;
                        break;
                    }
				}
			}
		}
        else
		{
			switch(opCode)
			{
				/* Send draw done, CPU1 send data to CPU0. */
				case opSendDrawDone:
				{
                    /* Excute send data call back function. */
					SendDrawDoneCB(frameID, responseFlag, pointer, size - MinimumFrameWordSize);
					break;
				}
                /* Send data, CPU1 send data to CPU0. */
				case opCPU1SendTag:
				{
                    /* Excute send data call back function. */
					SendDataCB(frameID, responseFlag, pointer, size - MinimumFrameWordSize);
					break;
				}
                /* Send Log, CPU1 send Log to CPU0. */
				case opSendLog:
				{
                    /* Excute send data call back function. */
					SendLogCB(frameID, responseFlag, pointer, size - MinimumFrameWordSize);
					break;
				}
                /* Send string tag, CPU1 send string data to CPU0. */
				case opCPU1SendStrTag:
				{
                    /* Excute send string call back function. */
					SendStringCB(frameID, responseFlag, pointer, size - MinimumFrameWordSize);
					break;
				}
                /* Config UART. */
				case opConfigUART:
				{
                    /* Excute Config UART call back function. */
					ConfigUARTCB(frameID, responseFlag, pointer, size - MinimumFrameWordSize);
					break;
				}
                /* Config CAN. */
				case opConfigCAN:
				{
                    /* Excute Config CAN call back function. */
					ConfigCANCB(frameID, responseFlag, pointer, size - MinimumFrameWordSize);
					break;
				}
                case opReadCPU0StringInfo:
                {
                    ReadCPU0StringInfoCB(frameID, responseFlag, pointer, size - MinimumFrameWordSize);
                    break;
                }
				default:
				{
					break;
				}
						
			}
		}
        
        
    }
}


/**
  * @brief  function for share memory poll
  * @note
  * @param  None
  * @retval None
  */
void SHMEM_Function(void)
{
    /* get state */
	WaitForResponse();
        
    /* receive data poll */
    ReceiveDataPoll();
        
	/* poll */
	ShareMemoryPoll(&queueManage1);
}

