/**
  ******************************************************************************
  * @file    gc90x_sharememory.c
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    15-07-2022
  * @brief   This file provides all the ShareMemory firmware functions.
  ******************************************************************************
*/

#ifndef GC90X_SHMEMPORT_H
#define GC90X_SHMEMPORT_H

#include <string.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
     
typedef struct ReceiveQueueDef
{
    uint32_t                mReadSlot;
    uint32_t                mWriteSlot;
    uint32_t                mMaxSize;
	uint32_t                mFreeSize;
}ReceiveQueue;

void InitShmemPortStruct(void);
uint32_t ShmemGetTickCounter(void);
void ShmemDelay(uint32_t ms);
uint32_t GetSendBlockState(uint32_t timeout);
uint32_t SetSendBlockState(void);
uint32_t ResetSendBlockState(void);

uint32_t GetReceiveBufferFreeSlot(void);
uint32_t GetReceiveBufferReadSlot(void);
void ModifyReceiveBufferReadSlot(void);
uint32_t SetReceiveBufferWriteSlot(uint32_t slot);
     
#ifdef __cplusplus
}
#endif

#endif
