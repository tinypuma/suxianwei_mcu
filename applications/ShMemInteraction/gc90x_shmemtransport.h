/**
  ******************************************************************************
  * @file    gc90x_sharememory.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    12-April-2019
  * @brief   This file contains all the functions prototypes for the ShareMemory 
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC900x_SHMEMTRANSPORT_H
#define __GC900x_SHMEMTRANSPORT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <string.h>
#include <stdint.h>
#include "gc9005_hal_sharedRam.h"


#define  SHAREMEMORY_SENDFRAME_MAXDELAYCOUNT  0xFFFFFFFF


#define FAILURE 0
#define SUCCESS 1

#define ALIGNSIZE                   (4)


//#define STRINGMAXSIZE               (468)


#define FRAMEHEAD                           (0xA55A0000)
#define FRAMEHEADMASK                       (0xFFFF0000)

#define FRAMESIZEMASK                       (0x0000FFFF)

#define FRAMETAIL                           (0x00005A5A)
#define FRAMETAILMASK                       (0x0000FFFF)


#define StartAddrOfShareMemory  (0x41000000)
    
#define StartAddrOfQueue1       (StartAddrOfShareMemory)                //cpu0->cpu1
#define EndAddrOfQueue1         (StartAddrOfShareMemory + 0x1FF)        //cpu0->cpu1
#define StartAddrOfQueue2       (StartAddrOfShareMemory + 0x200)        //cpu1->cpu0
#define EndAddrOfQueue2         (StartAddrOfShareMemory + 0x3FF)        //cpu1->cpu0

#define QueueWritePointer1      (StartAddrOfShareMemory + 0xFFC)
#define QueueReadPointer1       (StartAddrOfShareMemory + 0xFF8)
#define QueueWritePointer2      (StartAddrOfShareMemory + 0xFF4)
#define QueueReadPointer2       (StartAddrOfShareMemory + 0xFF0)

#define MaxSizeOfQueueq1         (0x200)
#define MaxSizeOfQueueq2         (0x200)

#define TransportFrameHeadSize     (12)
#define AppFrameHeadOffset         (8)

#define MaxSizeForAppOfQueueq1         (MaxSizeOfQueueq1 - TransportFrameHeadSize)
#define MaxSizeForAppOfQueueq2         (MaxSizeOfQueueq2 - TransportFrameHeadSize)

//#define MaxSizeOfBuffer             (64)
#define MaxSizeOfBuffer             MaxSizeOfQueueq1
#define SlotNumberOfBuffer          (6)
#define SlotNumberOfReceiveInfo     (8)

//#define MaxTimeForResponse          (2000)      //2000ms = 2s

#define RECIVEBUFFERUNUSED          (0)
#define RECIVEBUFFERUSED            (1)

#define SendBlockStateReset         (0)
#define SendBlockStateSet           (1)
#define SendBlockStateError         (2)

#define AppFrameTypeCMD             (0)
//#define AppFrameTypeTransfer         (1)

#define AppFrameTypeMASK            (0x0F000000)

#define TransportFrameTypeSingle    (0)
#define TransportFrameTypeStart     (1)
#define TransportFrameTypeInter     (2)
#define TransportFrameTypeEnd       (3)
#define TransportFrameTypeMASK      (0x00FF0000)
 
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

/** 
  * @brief  send value data struct by share memory.
  */  
typedef struct QueueManageInfoType
{
    uint32_t  mWritePosition;
    uint32_t  mReadPosition;
    uint32_t  mQueueMaxSize;
    uint32_t  mQueueStartAddr;
	uint32_t  mQueueEndAddr;
    uint32_t  mQueueFreeSize;
    uint32_t* pWritePointer;
    uint32_t* pReadPointer;
    uint32_t  mSendBlockState;
} QueueManageInfo;

/** 
  * @brief  CMD information for transport layer.
  */  
typedef struct CMDInfoForTransportDef
{
    uint32_t                mOpCode;
    uint32_t                mFrameID;
    ResponseCB              mResponseCB;
    uint32_t                mResponseFlag;
    SendFrameCB             mSendFrameCB;
}CMDInfoForTransport;

/** 
  * @brief  send value data struct by share memory.
  */  
typedef struct ShareMemorySendManageDef
{
    uint8_t*                mBuffer;
    uint32_t                mWaitTime;
    uint32_t                mSize;
//    uint32_t                mResponseIndex;
    SHMemSendState          mState;
    uint32_t                mAppFrameType;
    uint32_t                mAppInfoIndex;
}SendManageInfo;


//typedef struct ShareMemoryResponseDef
//{
//    uint32_t                mOpcode;
//    uint32_t                mFrameID;
//    ResponseCB              mResponseCB;
//    uint32_t                mWaitTime;
//    SHMemSendState          mState;
//    uint32_t*               pData;
//    uint32_t                mSize;
//}ResponseInfo;


typedef struct ShareMemoryReceiveDef
{
    uint32_t*               pData;
    uint32_t                mSize;
    uint32_t                mOffset;
    uint32_t                mOK;
}ReceiveDataInfo;
	
/** @defgroup GPIO_Exported_Functions
  * @{
  */
void InitShMemTransportQueueStruct(void);
void AllocMemoryForManageInfoBuffer(void);
//void AllocMemoryForResponseInfoArrayBuffer(void);
void AllocMemoryForReceiveInfoBuffer(void);

uint32_t GetBlockState(QueueManageInfo* pQueue);
void SetBlockState(QueueManageInfo* pQueue);
void ResetBlockState(QueueManageInfo* pQueue);
uint32_t GetQueueWriteAddress(QueueManageInfo *pQueueManage, uint32_t size);
uint32_t GetQueueFreeSize(QueueManageInfo *pQueueManage);
uint32_t GetBufferSlot(uint32_t size, uint32_t* pslot);

uint32_t WriteCMDFrameToTransport(QueueManageInfo* pQueue, uint32_t size, uint32_t HeadSize,  uint32_t* pFrameHead, uint32_t ByteNumber, uint8_t* pData, uint32_t wait, CMDInfoForTransport *pCMDInfo);
uint32_t WriteFrameToBufferForCMD(uint32_t size, uint32_t HeadSize,  uint32_t* pFrameHead, uint32_t ByteNumber, uint8_t* pData, uint32_t wait, CMDInfoForTransport *pCMDInfo);
	
//uint32_t GetUnusedResponseInfoIndex(uint32_t opCode, uint32_t frameID, ResponseCB cbfunc, uint32_t waitTime);
uint32_t GetSendingStateByIndex(uint32_t index, SHMemSendState* pState);
//uint32_t GetResponseStateByIndex(uint32_t index,  SHMemSendState* pState);

//uint32_t ClearCMDInfoSlotByIndex(uint32_t index);
//uint32_t GetUnusedCMDInfoSlotByIndex(CMDInfoForTransport *pCMDInfo);
    
void ShareMemory_InterruptDISABLE(void);
void ShareMemory_InterruptENABLE(void);
//void ShareMemory_PrepareData(uint32_t OPCode, uint32_t DataNumber, uint16_t* pID, uint32_t* pData);


//uint32_t WaitForResponse(void);
void ReceiveDataPoll(void);
void ShareMemoryPoll(QueueManageInfo *pQueueManage);
//void SHMEM_Function(void);

void SHMEM_Timer();

#ifdef __cplusplus
}
#endif

#endif /* __GC900x_SHAREMEMORY_H */
