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
#include "gc90x_shmemtransport.h"
#include "gc90x_shmemport.h"
#include "gc90x_shmemmanage.h"

QueueManageInfo queueManage1 = 
{
    StartAddrOfQueue1,
    StartAddrOfQueue1,
    MaxSizeOfQueueq1,
    StartAddrOfQueue1,
    EndAddrOfQueue1,
    MaxSizeOfQueueq1,
    (uint32_t*)QueueWritePointer1,
    (uint32_t*)QueueReadPointer1,
    SendBlockStateReset,
};

QueueManageInfo queueManage2 = 
{
    StartAddrOfQueue2,
    StartAddrOfQueue2,
    MaxSizeOfQueueq2,
    StartAddrOfQueue2,
    EndAddrOfQueue2,
    MaxSizeOfQueueq2,
    (uint32_t*)QueueWritePointer2,
    (uint32_t*)QueueReadPointer2,
    SendBlockStateReset,
};

//static uint32_t SendBlockState = 0;

//static uint16_t UnionFrameID = 0;
//extern CommonBuffer_t CommonBuffer;

void InitShMemTransportQueueStruct(void)
{
    *(queueManage1.pReadPointer) = queueManage1.mReadPosition;
    *(queueManage2.pReadPointer) = queueManage2.mReadPosition;
    
    /* Set 0 to the queue 2. */
    rt_memset((void *)(queueManage1.mQueueStartAddr), 0, queueManage1.mQueueMaxSize);
    
    AllocMemoryForManageInfoBuffer();
//    AllocMemoryForResponseInfoArrayBuffer();
    AllocMemoryForReceiveInfoBuffer();
}

//void InitCMDInfo(CMDInfoForTransport* pInfo, uint32_t opCode, uint32_t FrameID, ResponseCB responsecbfunc, uint32_t responseFlag, SendFrameCB sendFramecbfunc, uint32_t* pframeHead)   
//{
//    if(pInfo == NULL)
//        return;
//    
//    pInfo->mOpCode = opCode;
//    pInfo->mFrameID = FrameID;
//    pInfo->mResponseCB = responsecbfunc;
//    pInfo->mResponseFlag = responseFlag;
//    pInfo->mSendFrameCB = sendFramecbfunc;
//    
//    /* Set opcode. */
//    *pframeHead = (opCode << 16) | FrameID;
//    
//    /* Set response flag. */
//    if(responseFlag == NeedResponse)
//    {
//        *pframeHead |= ResponseFlagMask;
//    }
//}


/**
  * @brief  Get free size of a queue.
  * @param  pQueueManage: pointer to a queue control struct.
  * @retval free size
  */
uint32_t GetQueueFreeSize(QueueManageInfo *pQueueManage)
{
//    uint32_t oldFreesize = 0;

    /* If the pointer equal 0. */
    if(pQueueManage == NULL)
        return 0;
    
//    oldFreesize = pQueueManage->mQueueFreeSize;
    
    /* Get new read position.*/
    pQueueManage->mReadPosition = *(pQueueManage->pReadPointer);
    
    /* If write position is greater than read position. */
    if(pQueueManage->mWritePosition >  pQueueManage->mReadPosition)
    {
        /* Get free size of the queue. */
        pQueueManage->mQueueFreeSize = pQueueManage->mReadPosition + pQueueManage->mQueueMaxSize - pQueueManage->mWritePosition;
    }
    /* If write position is less than read position. */
    else if(pQueueManage->mWritePosition <  pQueueManage->mReadPosition)
    {
        /* Get free size of the queue. */
        pQueueManage->mQueueFreeSize = pQueueManage->mReadPosition - pQueueManage->mWritePosition;
    }
    /* If write position is equal read position*/
    else
    {
        if(*(uint32_t *)(pQueueManage->mReadPosition) == 0)
        {
            pQueueManage->mQueueFreeSize = pQueueManage->mQueueMaxSize;
        }
        else
        {
            pQueueManage->mQueueFreeSize = 0;
        }
        
//        /* The queue is empty. */
//        if((oldFreesize > 0) && (oldFreesize < pQueueManage->mQueueMaxSize))
//        {
//            pQueueManage->mQueueFreeSize = pQueueManage->mQueueMaxSize;
//        }
//        /* The queue is full. */
//        else if((oldFreesize == 0) || (oldFreesize == pQueueManage->mQueueMaxSize))
//        {
//            if(*(uint32_t *)(pQueueManage->mReadPosition) == 0)
//            {
//                pQueueManage->mQueueFreeSize = pQueueManage->mQueueMaxSize;
//            }
//            else
//            {
//                pQueueManage->mQueueFreeSize = 0;
//            }
//        }
//        else
//        {
//            
//        }
            
        
        
//        oldFreesize = *(uint32_t *)(pQueueManage->mReadPosition);
//        
//        /* The queue is empty. */
//        if(oldFreesize == 0)
//            pQueueManage->mQueueFreeSize = pQueueManage->mQueueMaxSize;
//        /* The queue is full. */
//        else
//            pQueueManage->mQueueFreeSize = 0;
    }
    
    /* Return free size of the queue. */
    return pQueueManage->mQueueFreeSize;
}

/**
  * @brief  Get block state.
  * @param  NULL.
  * @retval state
  */
uint32_t GetBlockState(QueueManageInfo* pQueue)
{
    if(pQueue == NULL)
        return SendBlockStateError;
    
//    GetSendBlockState(100);
    
    return pQueue->mSendBlockState;
}

/**
  * @brief  Set blocked state.
  * @param  NULL.
  * @retval state
  */
void SetBlockState(QueueManageInfo* pQueue)
{
    if(pQueue == NULL)
        return;
    
    pQueue->mSendBlockState = SendBlockStateSet;
}

/**
  * @brief  Reset blocked state.
  * @param  NULL.
  * @retval NULL
  */
void ResetBlockState(QueueManageInfo* pQueue)
{
    if(pQueue == NULL)
        return;
    
    pQueue->mSendBlockState = SendBlockStateReset;
}

/* Send frame manage infomation struct array. */
SendManageInfo ManageInfoArray[SlotNumberOfBuffer] = {0};

/* CMD frame information with SendManageInfo. */
extern CMDInfoForTransport CMDInfoArray[SlotNumberOfCMDInfo];

/* Response manage infomation struct array. */
extern ResponseInfo ResponseInfoArray[SlotNumberOfResponseInfo]; 

void AllocMemoryForManageInfoBuffer(void)
{
    int i = 0;
    uint8_t* pointer = NULL;
    
    for(i = 0;i < SlotNumberOfBuffer; i++)
    {
        pointer = (uint8_t*)malloc(MaxSizeOfBuffer);
        
        if(pointer != NULL)
        {
            ManageInfoArray[i].mBuffer = pointer;
            
            /* Set 0 to the buffer. */
            rt_memset(ManageInfoArray[i].mBuffer,0,MaxSizeOfBuffer);
        }
            
    }
}

//void AllocMemoryForResponseInfoArrayBuffer(void)
//{
//    int i = 0;
//    uint32_t* pointer = NULL;
//    
//    for(i = 0;i < SlotNumberOfResponseInfo; i++)
//    {
//        pointer = (uint32_t*)malloc(MaxSizeOfQueueq2);
//        
//        if(pointer != NULL)
//        {
//            ResponseInfoArray[i].pData = pointer;
//            
//            /* Set 0 to the buffer. */
//            rt_memset(pointer,0,MaxSizeOfQueueq2);
//        }
//            
//    }
//}

/* Get write address of a queue. */
uint32_t GetQueueWriteAddress(QueueManageInfo *pQueueManage, uint32_t size)
{  
    /* Return the write address. */
    return pQueueManage->mWritePosition;
}


/**
  * @brief  Get unnsed buffer slot's index.
  * @param  size: size of frame.
  * @param  pslot: pointer to slot pointer.
  * @retval state.
  */
uint32_t GetBufferSlot(uint32_t size, uint32_t* pslot)
{
    uint32_t i = 0;
    
    /* If the size is greater than buffer size. */
    if(size > MaxSizeOfBuffer)
        return SEND_NOBUFFER;
    
    /* Get unused buffer. */
    for(i = 0; i < SlotNumberOfBuffer; i++)
    {
        /* If the buffer is unuesd. */
        if( ManageInfoArray[i].mState == SEND_NULL)
            /* Get the index of the buffer. */
            *pslot =  i;
    }
    
    return 0;
}


/**
  * @brief  Write frame to transport layer.
  * @param  size: size of frame.
  * @param  response: response flag.
  * @param  opCode: opration code.
  * @param  HeadSize: size of frame head.
  * @param  pFrameHead: pointer to frame head buffer.
  * @param  ByteNumber: size of buffer.
  * @param  pData: pointer to slot pointer.
  * @param  wait: wait time.
  * @param  sendFramecbfunc: pointer to the send frame call back function.
  * @param  responsecbfunc: pointer to the response call back function.
  * @param  pIndex: pointer to the index.
  * @retval state.
  */
uint32_t WriteCMDFrameToTransport(QueueManageInfo* pQueue, uint32_t size, uint32_t HeadSize,  uint32_t* pFrameHead, uint32_t ByteNumber, uint8_t* pData, uint32_t wait, CMDInfoForTransport *pCMDInfo)
{
    uint32_t i = 0;
    uint32_t address = 0;
    uint32_t* pword = 0;
    uint8_t* pbyte = 0;
    uint32_t reminder = 0;
    uint32_t freesize = 0;
    uint32_t result = 0;
    
    if((pQueue == NULL) || (pCMDInfo == NULL))
        return SEND_FAILED;
    
    reminder = ByteNumber % ALIGNSIZE;
    
    /* If the number is not a multiple of 4 bytes. */
    if(reminder)
    {
        /* Calculate number of byte needed add to buffer. */
        reminder = ALIGNSIZE - reminder;
         
        size += reminder;
    }
    
    size += TransportFrameHeadSize;
    
    /* If the frame size is grater than buffer size. */
    if(size > pQueue->mQueueMaxSize)
    {
        /* Return SEND_NOBUFFER state.*/
        return SEND_LENILLEGAL;
    }
    
    /* Get freesize of the queue*/
    freesize = GetQueueFreeSize(pQueue);
        
    /* If the free size is greater than or equal frame size. */
    if(freesize >= size)
    {
        /* if the queue is blocked,return blocked state.*/
        result = GetBlockState(pQueue);
        if(result != SendBlockStateReset)
            return result;
    
        /* Set the queue blocked state. */
        SetBlockState(pQueue);
        
		/* Get write address. */
        address = GetQueueWriteAddress(pQueue, size);
        
        pword = (uint32_t *)address;
        
        /* Set transport layer frame head. */
        *(pword++) = FRAMEHEAD | size;
        
        if((uint32_t)pword >= pQueue->mQueueEndAddr + 1)
        {
            /* Change write address to the start address of the queue. */
		    pword = (uint32_t*)(pQueue->mQueueStartAddr);
        }
        
        *(pword++) = 0;
        
        if((uint32_t)pword >= pQueue->mQueueEndAddr + 1)
        {
            /* Change write address to the start address of the queue. */
		    pword = (uint32_t*)(pQueue->mQueueStartAddr);
        }
        
        /* Copt app frame head to share memory. */
        for(i = 0; i < HeadSize; i++)
        {
            *(pword++) = pFrameHead[i];
        
            if((uint32_t)pword >= pQueue->mQueueEndAddr + 1)
            {
                /* Change write address to the start address of the queue. */
		        pword = (uint32_t*)(pQueue->mQueueStartAddr);
            }
        }
        
        pbyte = (uint8_t *)pword;
        
        /* Copy app fraame data to share memory. */
        for(i = 0; i < ByteNumber; i++)
        {
            *(pbyte++) = pData[i];
        
            if((uint32_t)pbyte >= pQueue->mQueueEndAddr + 1)
            {
                /* Change write address to the start address of the queue. */
		        pbyte = (uint8_t*)(pQueue->mQueueStartAddr);
            }
        }
        
        reminder = ByteNumber % ALIGNSIZE;
        
        /* If the number is not a multiple of 4 bytes. */
        if(reminder)
        {
            /* Calculate number of byte needed add to buffer. */
            reminder = ALIGNSIZE - reminder;
            
            /* Add bytes to Complete a multiple of 4 bytes.*/
            /* Add bytes. */
            rt_memset(pbyte, 0, reminder);
            
            pbyte += reminder;
            
            if((uint32_t)pbyte >= pQueue->mQueueEndAddr + 1)
            {
                /* Change write address to the start address of the queue. */
		        pbyte = (uint8_t*)(pQueue->mQueueStartAddr);
            }
        }
        
        pword = (uint32_t * )pbyte;
        
        *(pword++) = FRAMETAIL;
        
        if((uint32_t)pword >= pQueue->mQueueEndAddr + 1)
        {
            /* Change write address to the start address of the queue. */
		    pword = (uint32_t*)(pQueue->mQueueStartAddr);
        }
            
        /* Calculate free size. */
        pQueue->mQueueFreeSize -= size;
            
        /* Calculate write position. */
        pQueue->mWritePosition = (uint32_t)pword;
                   
        /* Send interrupt flag to cpu1, and change write operation. */
        ShareMemory_SendITFlagWithWriteAddress((uint32_t)pword);
        
        /* Reset blocked state. */
        ResetBlockState(pQueue);
        
        result = SEND_SUCCESS;
        
        /* if the frame need response.*/
        if(pCMDInfo->mResponseFlag == NeedResponse)
        {
            /* Get unused response info struct index and set the struct. */
            i = GetUnusedResponseInfoIndex(pCMDInfo->mOpCode, pCMDInfo->mFrameID, pCMDInfo->mResponseCB, MaxTimeForResponse);
            
            /*if the index is invalid. */
            if(i < SlotNumberOfResponseInfo)
            {
                /* Return state. */
                result = SEND_SUCCESS | RESPONSE_WAITING;
            }
            else
            {
                result = SEND_SUCCESS | RESPONSE_NOBUFFER;
            }
        }
        
        if(pCMDInfo->mSendFrameCB != NULL)
        {
            /* Execute the callback function of send frame successful. */
            pCMDInfo->mSendFrameCB((SHMemSendState)result);
        }
        
        return result;
    }
    else
    {
        /* If send wait time is equal 0. */
        if(wait == 0)
        {
            /* Return SEND_FAILED state.*/
			ShareMemory_SendITFlagWithWriteAddress(*(uint32_t*)(0x41000FFC));
            return SEND_FAILED;
        }
        
        /* If the frame size is greater than buffer size.*/
        if(size > MaxSizeOfBuffer)
        {
            /* Return SEND_NOBUFFER state.*/
            return SEND_NOBUFFER;
        }
        
        /* if the queue is blocked,return blocked state.*/
        result = GetBlockState(pQueue);
        if(result != SendBlockStateReset)
            return result;
    
        /* Set the queue blocked state. */
        SetBlockState(pQueue);
        
        /* Send frame to buffer.*/
        result = WriteFrameToBufferForCMD(size, HeadSize, pFrameHead, ByteNumber, (uint8_t *)pData, wait, pCMDInfo);
        
        /* Reset blocked state. */
        ResetBlockState(pQueue);
        
        /* If failed send frame to buffer.*/
        if(result ==  SEND_NOBUFFER)
        {
            /* Return SEND_NOBUFFER state. */
            return SEND_NOBUFFER;
        }
        
        return SEND_WAITING;   
    }
    
}


/**
  * @brief  Write frame to buffer.
  * @param  size: size of frame.
  * @param  response: response flag.
  * @param  opCode: opration code.
  * @param  HeadSize: size of frame head.
  * @param  pFrameHead: pointer to frame head buffer.
  * @param  ByteNumber: size of buffer.
  * @param  pData: pointer to slot pointer.
  * @param  wait: wait time.
  * @param  sendFramecbfunc: pointer to the send frame call back function.
  * @param  responsecbfunc: pointer to the response call back function.
  * @param  pIndex: pointer to the index.
  * @retval state.
  */
uint32_t WriteFrameToBufferForCMD(uint32_t size, uint32_t HeadSize,  uint32_t* pFrameHead, uint32_t ByteNumber, uint8_t* pData, uint32_t wait, CMDInfoForTransport *pCMDInfo)
{
    uint32_t i = 0;
    uint32_t address = 0;
    uint32_t* pword = 0;
    uint8_t* pbyte = 0;
    uint32_t reminder = 0;
    
    /* If the frame size is grater than buffer size. */
    if(size > MaxSizeOfBuffer)
    {
        /* Return SEND_NOBUFFER state.*/
        return SEND_NOBUFFER;
    }
    
    /* Find a unuesd buffer slot. */
    for(i = 0; i< SlotNumberOfBuffer;i++)
    {
        if(ManageInfoArray[i].mState == SEND_NULL)
            break;
    }
    
    /* if the slot is useful. */
    if(i < SlotNumberOfBuffer)
    {
        i = GetUnusedCMDInfoSlotByIndex(pCMDInfo);
        
        if(i >= SlotNumberOfCMDInfo)
            return SEND_NOBUFFER;
        
        ManageInfoArray[i].mAppInfoIndex = i;
        
        /* Set App frame type. */
        ManageInfoArray[i].mAppFrameType = AppFrameTypeCMD;
        
        /* Set wait time. */
        ManageInfoArray[i].mWaitTime = wait;
        
        /* Set frame size. */
        ManageInfoArray[i].mSize = size;
        
        /* Set awiting state. */
        ManageInfoArray[i].mState = SEND_WAITING;
        
        /* Get frame buffer's address. */
        address = (uint32_t)(ManageInfoArray[i].mBuffer);
        
        pword = (uint32_t *)address;
        
        /* Set frame head to the frame. */      
        *(pword++) = FRAMEHEAD | size;
        
        *(pword++) = 0;
    
        /* Copt app frame head to buffer. */
        for(i = 0; i < HeadSize; i++)
        {
            *(pword++) = pFrameHead[i];
        }
        
        pbyte = (uint8_t *)pword;
        
        /* Copy app fraame data to share memory. */
        for(i = 0; i < ByteNumber; i++)
        {
            *(pbyte++) = pData[i];
        }
        
        reminder = ByteNumber % ALIGNSIZE;
        
        /* If the number is not a multiple of 4 bytes. */
        if(reminder)
        {
            /* Calculate number of byte needed add to buffer. */
            reminder = ALIGNSIZE - reminder;
            
            /* Add bytes to Complete a multiple of 4 bytes.*/
            /* Add bytes. */
            rt_memset(pbyte, 0, reminder);
            
            pbyte += reminder;
        }
        
        pword = (uint32_t * )pbyte;
        
        *(pword++) = FRAMETAIL;
           
        /* Return SEND_WAITING state. */
        return SEND_WAITING;
    }
     
    /* Return SEND_NOBUFFER state. */
     return SEND_NOBUFFER;   
}


/**
  * @brief  Clear a send buffer by index.
  * @param  size: size of frame.
  * @param  pslot: pointer to slot pointer.
  * @retval state.
  */
uint32_t ClearSendBufferSlotByIndex(uint32_t index)
{
    uint8_t* pointer = NULL;
    
    if(index >= SlotNumberOfBuffer)
        return FAILURE;
    
    pointer = ManageInfoArray[index].mBuffer;
    
    /* Set 0 to the struct. */
    rt_memset(&(ManageInfoArray[index]), 0, sizeof(SendManageInfo));
    
    ManageInfoArray[index].mBuffer = pointer;
    
    if(pointer != NULL)
    {
        /* Set 0 to the struct. */
        rt_memset(pointer, 0, MaxSizeOfBuffer);
    }
    
    return SUCCESS;
}


///**
//  * @brief  Get unnsed response slot's index.
//  * @param  size: size of frame.
//  * @param  pslot: pointer to slot pointer.
//  * @retval state.
//  */
//uint32_t GetUnusedResponseInfoIndex(uint32_t opCode, uint32_t frameID, ResponseCB cbfunc, uint32_t waitTime)
//{
//    uint32_t i = 0;
//    
//    /* Find a unuesd response struct slot. */
//    for(i = 0; i < SlotNumberOfResponseInfo; i++)
//    {
//        /* If the slot is unused. */
//        if(ResponseInfoArray[i].mState == SEND_NULL)
//        {
//            /* Set response struct infomation. */
//            ResponseInfoArray[i].mFrameID = frameID;
//            ResponseInfoArray[i].mOpcode = opCode;
//            ResponseInfoArray[i].mWaitTime = waitTime/10;
//            ResponseInfoArray[i].mResponseCB = cbfunc;
//            ResponseInfoArray[i].mState = RESPONSE_WAITING;
//            
//            /* retrn the index. */
//            return i;
//        }
//    }
//    
//    /* return a invalied value. */
//    return 0xFFFFFFFF;
//}

/**
  * @brief  Get send state by index.
  * @param  index: index of send buffer.
  * @param  pState: pointer to state.
  * @retval failed or succed.
  */
uint32_t GetSendingStateByIndex(uint32_t index, SHMemSendState* pState)
{
    /* if the index is incalied, return FAILURE. */
    if(index > SlotNumberOfBuffer)
        return FAILURE;
    
    /* Get the state. */
    *pState = ManageInfoArray[index].mState;
    
    /* Return SUCCESS*/
    return SUCCESS;
}


/**
  * @brief  Get response state by index.
  * @param  index: index of send buffer.
  * @param  pState: pointer to state.
  * @retval failed or succed.
  */
//uint32_t GetResponseStateByIndex(uint32_t index,  SHMemSendState* pState)
//{
//    /* if the index is incalied, return FAILURE. */
//    if(index > SlotNumberOfResponseInfo)
//        return FAILURE;
//    
//    /* Get the state. */
//    *pState = ResponseInfoArray[index].mState;
//    
//    /* Return SUCCESS*/
//    return SUCCESS;
//}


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
//uint32_t ClearResponseInfoSlotByIndex(uint32_t index)
//{
//    uint32_t* pointer = NULL;
//    /* if the index is incalied, return FAILURE. */
//    if(index >= SlotNumberOfResponseInfo)
//        return FAILURE;
//    
//    pointer = ResponseInfoArray[index].pData;
//    
//    /* Set 0 to the struct. */
//    rt_memset(&ResponseInfoArray[index],0,sizeof(ResponseInfo));
//    
//    ResponseInfoArray[index].pData = pointer;
//    
//    /* Set 0 to the buffer. */
//    rt_memset(pointer,0,MaxSizeOfQueueq2);
//    
//    /* Return SUCCESS*/
//    return SUCCESS;
//}


/**
  * @brief  Clear a CMD frame infomation struct by index.
  * @param  index: index of the struct.
  * @retval failed or succed.
  */
//uint32_t ClearCMDInfoSlotByIndex(uint32_t index)
//{
//    /* if the index is incalied, return FAILURE. */
//    if(index >= SlotNumberOfCMDInfo)
//        return FAILURE;
//    
//    /* Set 0 to the struct. */
//    rt_memset(&CMDInfoArray[index],0,sizeof(CMDInfoForTransport));
//    
//    /* Return SUCCESS*/
//    return SUCCESS;
//}

/**
  * @brief  Clear a CMD frame infomation struct by index.
  * @param  index: index of the struct.
  * @retval failed or succed.
  */
//uint32_t GetUnusedCMDInfoSlotByIndex(CMDInfoForTransport *pCMDInfo)
//{
//    uint32_t i = 0;
//    
//    if(pCMDInfo == NULL)
//        return 0xFFFFFFFF;

//    /* Find a unuesd CMD frame information struct slot. */
//    for(i = 0; i < SlotNumberOfCMDInfo; i++)
//    {
//        if(CMDInfoArray[i].mOpCode == 0)
//        {
//            CMDInfoArray[i].mOpCode = pCMDInfo->mOpCode;
//            CMDInfoArray[i].mFrameID = pCMDInfo->mFrameID;
//            CMDInfoArray[i].mResponseCB = pCMDInfo->mResponseCB;
//            CMDInfoArray[i].mResponseFlag = pCMDInfo->mResponseFlag;
//            CMDInfoArray[i].mSendFrameCB = pCMDInfo->mSendFrameCB;
//        }
//        
//        /* retrn the index. */
//        return i;
//    }

//    /* return a invalied value. */
//    return 0xFFFFFFFF;
//}


/**
  * @brief  Wait for response,execute once by once.
  * @retval failed or succed.
  */
//uint32_t WaitForResponse(void)
//{
//    uint32_t i;
//    
//    /* Check all response infomation struct. */
//    for(i = 0; i < SlotNumberOfResponseInfo; i++)
//    {
//        /* If get response or time out. */
//        if((ResponseInfoArray[i].mState == RESPONSE_SUCCESS) || (ResponseInfoArray[i].mState == RESPONSE_TIMEOUT))
//        {
//            /* The the frame has reaponse call back function. */
//            if(ResponseInfoArray[i].mResponseCB != 0)
//            {
//                /* Execute the call back function. */
//                ResponseInfoArray[i].mResponseCB(ResponseInfoArray[i].mState, ResponseInfoArray[i].pData, ResponseInfoArray[i].mSize);
//                
//                /* Clear the struct. */
//                ClearResponseInfoSlotByIndex(i);
//            }
//        }
//    }
//    
//    return SUCCESS;
//}

/**
  * @brief  Send frame poll,execute once by once.
  * @param  pQueueManage: pointer to the queue manage struct.
  * @retval NONE.
  */
void ShareMemoryPoll(QueueManageInfo *pQueueManage)
{
    uint32_t i = 0;
    uint32_t j = 0;
    uint32_t freesize = 0;
    uint32_t address = 0;
    uint8_t* p = 0;
    uint32_t index = 0;
    uint32_t AppInfoIndex = 0;
    uint32_t result = 0;
    
    if(pQueueManage == NULL)
        return;
    
    /* if the queue is blocked,return blocked state.*/
    result = GetBlockState(pQueueManage);
    if(result != SendBlockStateReset)
        return;
    
    /* Set the queue blocked state. */
    SetBlockState(pQueueManage);
    
    /*check all send buffer. */
    for(i = 0; i < SlotNumberOfBuffer; i++)
    {
        /* If the buffer if used. */
        if(ManageInfoArray[i].mState == SEND_WAITING)
        {
            /* Get freesize of the queue*/
            freesize = GetQueueFreeSize(pQueueManage);
            
            /* If the free size is greater than or equal frame size. */
            if(freesize >= ManageInfoArray[i].mSize)
            {
				/* Get write address. */
                address = GetQueueWriteAddress(pQueueManage, ManageInfoArray[i].mSize);
                
                /* Copy date from buffer to the queue.*/
                p = (uint8_t *)address;
                for(j = 0; j < ManageInfoArray[i].mSize; j++)
                {
                    *(p++) = ManageInfoArray[i].mBuffer[j];
					
					/* If write to the end address of the queue. */
					if((uint32_t)p >= pQueueManage->mQueueEndAddr + 1)
					{
						/* Change write address to the start address of the queue. */
						p = (uint8_t*)(pQueueManage->mQueueStartAddr);
					}
                }
                
                /* Change send state to SEND_SUCCESS. */
                ManageInfoArray[i].mState = SEND_SUCCESS;
                
                /* Calculate free size. */
                pQueueManage->mQueueFreeSize -= ManageInfoArray[i].mSize;
                
                /* Calculate write position. */
                pQueueManage->mWritePosition = (uint32_t)p;
                
                /* Send interrupt to another cpu. */
                ShareMemory_SendITFlagWithWriteAddress((uint32_t)p);
                
                if(ManageInfoArray[i].mAppFrameType == AppFrameTypeCMD)
                {
                    if(ManageInfoArray[i].mAppInfoIndex < SlotNumberOfCMDInfo)
                    {
                        AppInfoIndex = ManageInfoArray[i].mAppInfoIndex;
                        
                        /* If the frame need response. */
                        if(CMDInfoArray[AppInfoIndex].mResponseFlag == NeedResponse)
                        {
                            /* Get and set response infomation struct.*/
                            index = GetUnusedResponseInfoIndex(CMDInfoArray[AppInfoIndex].mOpCode, CMDInfoArray[AppInfoIndex].mFrameID , CMDInfoArray[AppInfoIndex].mResponseCB, MaxTimeForResponse);
                            
                            /* If the index is valid. */
                            if(index < SlotNumberOfResponseInfo)
                            {
                                /* Set RESPONSE_WAITING and SEND_SUCCESS state. */
                                ManageInfoArray[i].mState = (SHMemSendState)(RESPONSE_WAITING | SEND_SUCCESS);
                                
                            }
                            /* If the index is invalid. */
                            else
                            {
                                /* Set RESPONSE_NOBUFFER and SEND_SUCCESS state. */
                                ManageInfoArray[i].mState = (SHMemSendState)(RESPONSE_NOBUFFER | SEND_SUCCESS);
                                
                            }
                            
                        }
                        
                        if(CMDInfoArray[AppInfoIndex].mSendFrameCB != NULL)
                        {
                            /* Execute send frame call back function. */
                            CMDInfoArray[AppInfoIndex].mSendFrameCB(ManageInfoArray[i].mState);
                        }
                        
                        ClearCMDInfoSlotByIndex(AppInfoIndex);
                    }                    
                }
                
                /* Clear the send buffer. */
                ClearSendBufferSlotByIndex(i);
            }
            /* If the free size is less than frame size. */
            else
            {
                /* if waiting for sending frame time out. */
                if(ManageInfoArray[i].mWaitTime == 0)
                {
                    /* Set SEND_TIMEOUT state.*/
                    ManageInfoArray[i].mState = SEND_TIMEOUT;
                    
                    if(ManageInfoArray[i].mAppFrameType == AppFrameTypeCMD)
                    {
                        if(ManageInfoArray[i].mAppInfoIndex < SlotNumberOfCMDInfo)
                        {
                            AppInfoIndex = ManageInfoArray[i].mAppInfoIndex;
                            
                            if(CMDInfoArray[AppInfoIndex].mSendFrameCB != NULL)
                            {
                                /* Execute send frame call back function. */
                                CMDInfoArray[AppInfoIndex].mSendFrameCB(ManageInfoArray[i].mState);
                            }
                            
                            ClearCMDInfoSlotByIndex(AppInfoIndex);
                        }
                    
                        
                    }
                    
                    /* Clear the send buffer. */
                    ClearSendBufferSlotByIndex(i);
                }
            }
        }
        
        else if(ManageInfoArray[i].mState == SEND_TIMEOUT)
        {
            if(ManageInfoArray[i].mAppFrameType == AppFrameTypeCMD)
            {
                if(ManageInfoArray[i].mAppInfoIndex < SlotNumberOfCMDInfo)
                {
                    AppInfoIndex = ManageInfoArray[i].mAppInfoIndex;
                    
                    if(CMDInfoArray[AppInfoIndex].mSendFrameCB != NULL)
                    {
                        /* Execute send frame call back function. */
                        CMDInfoArray[AppInfoIndex].mSendFrameCB(ManageInfoArray[i].mState);
                    }
                    
                    ClearCMDInfoSlotByIndex(AppInfoIndex);
                }
            }
            
            /* Clear the send buffer. */
            ClearSendBufferSlotByIndex(i);
        }
       
        
        if((pQueueManage->mSendBlockState == SendBlockStateReset) && (GetQueueFreeSize(pQueueManage)  < pQueueManage->mQueueMaxSize))
        {
			/* Send a interrupt flag to anpther cpu. */
            ShareMemory_SendITFlagWithWriteAddress(pQueueManage->mWritePosition);
        }
    }
    
    /* Reset blocked state. */
    ResetBlockState(pQueueManage);
}


/**
  * @brief  Timer function for share memory.
  * @param  NONE.
  * @retval NONE.
  */
void SHMEM_Timer()
{
    int i = 0;
    
    /* Change used send buffer's wait time. */
    for(i = 0; i < SlotNumberOfBuffer; i++)
    {
        if(ManageInfoArray[i].mState == SEND_WAITING)
        {
            ManageInfoArray[i].mWaitTime--;
            
            if(ManageInfoArray[i].mWaitTime == 0)
            {
                ManageInfoArray[i].mState = SEND_TIMEOUT;
            }
        }
    }
    
    /* Change used reponse buffer's wait time. */
    for(i = 0; i < SlotNumberOfResponseInfo; i++)
    {
        if(ResponseInfoArray[i].mState == RESPONSE_WAITING)
        {
            ResponseInfoArray[i].mWaitTime--;
            
            if(ResponseInfoArray[i].mWaitTime == 0)
            {
                ResponseInfoArray[i].mState = RESPONSE_TIMEOUT;
            }
        }
    }
}

/* Array for receive data infomation. */ 
ReceiveDataInfo ReceiveInfo[SlotNumberOfReceiveInfo] = {0};

void AllocMemoryForReceiveInfoBuffer(void)
{
    uint32_t i = 0;
    uint32_t* pointer = NULL;
    
    for(i = 0; i < SlotNumberOfReceiveInfo; i++)
    {
        pointer = (uint32_t*)malloc(MaxSizeOfQueueq2);
        
        if(pointer != NULL)
        {
           ReceiveInfo[i].pData = pointer;
        
            /* Set 0 to the buffer. */
            rt_memset(ReceiveInfo[i].pData,0,MaxSizeOfQueueq2);
        }
    }
}

/**
  * @brief  Read data from queue to buffer.
  * @param  pQueueManage: pointer to a queue manage struct.
  * @param  pReceiveData: pointer to a buffer struct.
  * @param  pReadAddr: pointer to read address..
  * @retval None.
  */
void ReadDataFromQueue(QueueManageInfo *pQueueManage, ReceiveDataInfo* pReceiveData, uint32_t* pReadAddr)
{
    uint32_t readAddr = 0;
    uint32_t writeAddr = 0;
    uint32_t size = 0;
    uint32_t reminder = 0;
    uint32_t i = 0;
    uint8_t* pointer = 0;
    uint8_t* tempointer = 0;
    uint8_t* readPointer = 0;
    
    /* Get read address. */
    readAddr = pQueueManage->mReadPosition;
    
    /* Get write address. */
    writeAddr = *(pQueueManage->pWritePointer);
    
     if((writeAddr < StartAddrOfQueue2) || (writeAddr > EndAddrOfQueue2))
        return;
    
    if(((readAddr & 0xFF000000) != 0x41000000) || (((readAddr & 0xFF) % 4) != 0))
	{
		readAddr  = writeAddr;
        pQueueManage->mReadPosition = writeAddr;
	}
     
    /* Get read size. */
    if(writeAddr > readAddr)
    {
        size = writeAddr - readAddr;
    }
    else if(writeAddr < readAddr)
    {
        size = writeAddr + pQueueManage->mQueueMaxSize - readAddr;
    }
    else
    {
		if(*((uint32_t *)readAddr) != 0)
			size = pQueueManage->mQueueMaxSize;
		else
		{
			size = 0;
			return;
		}
    }
    
    
//    /* If the index is invalid. */
//    if(i >= SlotNumberOfReceiveInfo)
//    {
//        /* Return the read address. */
//        *pReadAddr = readAddr;
//        return;
//    }
    
    /* Malloc space for buffer. */
//    pointer = malloc(size);
    pointer = (uint8_t *)pReceiveData->pData;
    
    /* If get space for buffer.*/
    if(pointer != 0)
    {
        if((readAddr + size) <= pQueueManage->mQueueEndAddr)
        {
//            /* Copy date from queue to buffer. */
//            memcpy(pointer, (uint8_t*)readAddr, size);
            
            tempointer = pointer;
            
            readPointer = (uint8_t*)readAddr;
            for(i = 0; i < size; i++)
            {
                *(tempointer++) = *(readPointer);
				*(readPointer++) = 0;
            }
            
            /* Calculate new read address. */
            readAddr += size;
        }
        else
        {
            tempointer = pointer;
            
            reminder = pQueueManage->mQueueEndAddr - readAddr + 1;
            
//            /* Copy date from queue to buffer. */
//            memcpy(tempointer, (uint8_t*)readAddr, reminder);
            
            readPointer = (uint8_t*)readAddr;
            for(i = 0; i < reminder; i++)
            {
                *(tempointer++) = *(readPointer);
				*(readPointer++) = 0;
            }
            
//            tempointer += reminder;
            
            reminder = size - reminder;
            
//            /* Copy date from queue to buffer. */
//            memcpy(tempointer, (uint8_t*)pQueueManage->mQueueStartAddr, reminder);
            readPointer = (uint8_t*)pQueueManage->mQueueStartAddr;
            for(i = 0; i < reminder; i++)
            {
                *(tempointer++) = *(readPointer);
				*(readPointer++) = 0;
            }
            
            readAddr = pQueueManage->mQueueStartAddr + reminder;
        }
        
        *(uint32_t *)(pQueueManage->mReadPosition) = 0;
		
        pQueueManage->mWritePosition = writeAddr ;
        
        if((readAddr & 0xFF000000) != 0x41000000)
		{
			readAddr  = writeAddr;
		}
        
        pQueueManage->mReadPosition = readAddr ;
        
        /* Set new read address. */
        *pReadAddr = readAddr;
        
        /* Set buffer pointer to the struct. */
        pReceiveData->pData = (uint32_t *)pointer;
        
        /* Set word size of te buffer. */ 
        pReceiveData->mSize = size / 4;
        
        pReceiveData->mOffset = 0;
        
        /* Set used flag. */
        pReceiveData->mOK = RECIVEBUFFERUSED;
    }
    /* If don't get space for buffer.*/
    else
    {
        /* Return read address. */
        *pReadAddr = readAddr;
    }
    
}

/**
  * @brief  Get a transport frame from buffer.
  * @param  pReceiveData: pointer to a buffer struct.
  * @param  pQueueManage: pointer to a frame pointer.
  * @param  pFramesize: pointer to frame size.
  * @retval None.
  */
void GetTransportFrameFromBuffer(ReceiveDataInfo* pReceiveData, uint32_t** pFramebuffer, uint32_t* pFramesize)
{
    uint32_t* pointer;
    uint32_t frameSize = 0;
    uint32_t wordsize = 0;
    uint32_t i = 0;
    uint32_t len = 0;
    
    /* Get the buffer pointer. */
    pointer = &(pReceiveData->pData[pReceiveData->mOffset]);
    
    /* Get the buffer word size. */
    wordsize = pReceiveData->mSize;
    
    /* Get a frame. */
    for(i = 0; i < wordsize; i++)
    {
        /* If the word is the start of a frame.*/
        if(((*(pointer) & FRAMEHEADMASK) == FRAMEHEAD) && (frameSize == 0))
        {
            len = *(pointer) & FRAMESIZEMASK;
            
            if((len > TransportFrameHeadSize) && (len <= (wordsize * 4)))
            {
                len /=4;
                if((*(pointer + len - 1) & FRAMETAILMASK) == FRAMETAIL)
                {
                    frameSize = len;
                    
                    /*Get start pointer.*/
                    *pFramebuffer = pointer;
                    
                    pReceiveData->mSize -= len;
                    
                    pReceiveData->mOffset += len;
                    
                    break;
                }
            }
        }
        
        pointer++;
        /* calculate remainder size of buffer. */
        pReceiveData->mSize--;
        
        pReceiveData->mOffset++;
    }

    /* Get size of the frame. */
    *pFramesize = frameSize;
}

/**
  * @brief  Get a App frame from buffer.
  * @param  pReceiveData: pointer to a buffer struct.
  * @param  pQueueManage: pointer to a frame pointer.
  * @param  pFramesize: pointer to frame size.
  * @retval None.
  */
void GetAppFrameFromBuffer(ReceiveDataInfo* pReceiveData, uint32_t *pAppFrameType, uint32_t** pFramebuffer, uint32_t* pFramesize)
{
    uint32_t* pointer;
    uint32_t frameSize = 0;
    uint32_t transportFrameType = 0;
    uint32_t frameCtrl = 0;
    
    if((pReceiveData == NULL) || (pFramebuffer == NULL) || (pFramesize == NULL))
        return;
    
    *pFramebuffer = NULL;
    *pFramesize = 0;
    
    /* Get a tranport frame. */
    GetTransportFrameFromBuffer(pReceiveData, &pointer, &frameSize);
    
    if((frameSize > 0) && (pointer != 0))
    {
        frameCtrl = *(pointer + 1);
    
        *pAppFrameType = frameCtrl & AppFrameTypeMASK;
        
        transportFrameType = frameCtrl & TransportFrameTypeMASK;
        
        /* Get App frame type. */
        *pAppFrameType >>= 24;
        
        /* Get transport layer frame type. */
        transportFrameType >>= 16;
        
        /* Single transport frame. */
        if(transportFrameType == TransportFrameTypeSingle)
        {
            *pFramesize = frameSize - (TransportFrameHeadSize / 4);
                    
            /*Get start pointer.*/
            *pFramebuffer = pointer + (AppFrameHeadOffset / 4);
        }             
    }

}


/**
  * @brief  Clear receive infomation struct by index.
  * @param  index: index for the  struct.
  * @retval FAILURE or SUCCESS.
  */
uint32_t ClearReceiveDataSlotByIndex(uint32_t index)
{
    /* If the index is invalid, return FAILURE*/ 
    if(index >= SlotNumberOfReceiveInfo)
        return FAILURE;
    
    /* Free buffer space. */
    if(ReceiveInfo[index].pData != NULL)
        rt_memset(ReceiveInfo[index].pData, 0, MaxSizeOfQueueq2);
    
//    /* Set 0 to the struct space.*/
//    rt_memset(&ReceiveInfo[index], 0, sizeof(ReceiveDataInfo));
    
    ReceiveInfo[index].mSize = 0;
    ReceiveInfo[index].mOffset = 0;
    ReceiveInfo[index].mOK = RECIVEBUFFERUNUSED;
    
    /* Return SUCCESS. */
    return SUCCESS;
}

/**
  * @brief  Receive data poll, execute once by once.
  * @param  None.
  * @retval None.
  */
void ReceiveDataPoll(void)
{
    uint32_t i = 0;
    uint32_t frameSize = 0;
    uint32_t* pFrameBuffer = 0;
    uint32_t AppFrameType = 0;
    
    i = GetReceiveBufferReadSlot();
    /* Cehsk all receive infomation struct. */
    while(i < SlotNumberOfReceiveInfo)
    {
        /* If the struct is uesd. */
        if(ReceiveInfo[i].mSize > 0)
        {
            /* If the receive buffer pointer is valid. */
            if(ReceiveInfo[i].pData != 0)
            {
                /* While data is unused.*/
                while(ReceiveInfo[i].mSize > 0)
                {
                    /* Get frame from the buffer. */
                    GetAppFrameFromBuffer(&ReceiveInfo[i], &AppFrameType, &pFrameBuffer, &frameSize);
                    
                    if((pFrameBuffer != NULL) || (frameSize > 0))
                    {
                        if(AppFrameType == AppFrameTypeCMD)
                        {
                            /*If the size of frame if greater than 0.*/ 
                            if(frameSize >= MinimumFrameWordSize)
                            {
                                /* Execute receive data call back funcyion. */
                                ReceiveDataCBForQueue(pFrameBuffer, frameSize);
                            }
                        } 
                    }
                };
            }
            
            /* Clear the receive struct. */
            ClearReceiveDataSlotByIndex(i);
        }
              
		ModifyReceiveBufferReadSlot();
		
		i = GetReceiveBufferReadSlot();
    }
    
}


/**
  * @brief  function for share memory interrupt
  * @note
  * @param  None
  * @retval None
  */
void HAL_SharedRAM_InterruptCallback(void )
{
//    uint32_t writeAddr = 0;    //operation code value
    uint32_t readAddr = 0;    //operation code value
//    uint32_t state = 0;     //state value
//    uint32_t size = 0;
    uint32_t i = 0;
   
    i = GetReceiveBufferFreeSlot();
    
    if(i < SlotNumberOfReceiveInfo)
    {
        /* Read data from the queue. */
        ReadDataFromQueue(&queueManage2,&ReceiveInfo[i], &readAddr);
        
        SetReceiveBufferWriteSlot(i);
    }
    
    
//    for(i = 0; i < SlotNumberOfReceiveInfo; i++)
//    {     
//        /* If the struct is unused. */
//        if((ReceiveInfo[i].mSize == 0) && (ReceiveInfo[i].pData != 0) && (ReceiveInfo[i].mOK == RECIVEBUFFERUNUSED))
//        {
//            /* Read data from the queue. */
//            ReadDataFromQueue(&queueManage2, &ReceiveInfo[i], &readAddr);
//            break;
//        }
//    } 
		
	if (i >= SlotNumberOfReceiveInfo)
	{
		queueManage2.mReadPosition = *(queueManage2.pWritePointer);	
		*((uint32_t*)queueManage2.mReadPosition) = 0;		
	}   
		
    /* Clear interrupt flag. */
    ShareMemory_ClearITFlagWithWriteAddress(queueManage2.mReadPosition); 
}

