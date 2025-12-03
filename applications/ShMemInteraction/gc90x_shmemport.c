/**
  ******************************************************************************
  * @file    gc90x_sharememory.c
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    15-07-2022
  * @brief   This file provides all the ShareMemory firmware functions.
  ******************************************************************************
  */

#include "gc90x_shmemport.h"
#include "gc90x_shmemtransport.h"


ReceiveQueue cpu0ReceiveQueue =
{
	0,
	0,
	SlotNumberOfReceiveInfo,
	SlotNumberOfReceiveInfo
};


//void InitShmemPortStruct(void)
//{
//    /* Create Semaphore for page refresh. */
//    semaphore_ShMemSend  = xSemaphoreCreateBinary();
//}



uint32_t ShmemGetTickCounter(void)
{
//    return xTaskGetTickCount();
}

void ShmemDelay(uint32_t ms)
{
//    vTaskDelay(ms / portTICK_RATE_MS);
}

uint32_t GetSendBlockState(uint32_t timeout)
{
//    BaseType_t xStatus;
//    
//    if(semaphore_ShMemSend != NULL) 
//    {
//        xStatus = xSemaphoreTake(semaphore_ShMemSend, timeout);
//        if(xStatus == pdPASS)
//        {
//            return SendBlockStateReset;
//        }
//        else
//        {
//            return SendBlockStateSet;
//        }
//    }
//    
//    return SendBlockStateError;
}

uint32_t SetSendBlockState(void)
{
    return SendBlockStateSet;
}

uint32_t ResetSendBlockState(void)
{
//    BaseType_t xStatus;
//    
//    if(semaphore_ShMemSend != NULL) 
//    {        
//        xStatus = xSemaphoreGive(semaphore_ShMemSend);
//        if(xStatus == pdPASS)
//        {
//            return SendBlockStateReset;
//        }
//    }
//    
//    return SendBlockStateError;
}

extern ReceiveDataInfo ReceiveInfo[SlotNumberOfReceiveInfo];
//uint32_t GetReceiveBufferFreeSlot(void)
//{
//    uint32_t i = 0;
//    
//    for(i = 0; i < SlotNumberOfReceiveInfo; i++)
//    {
//        /* If the struct is unused. */
//        if((ReceiveInfo[i].mSize == 0) && (ReceiveInfo[i].pData != 0) && (ReceiveInfo[i].mOK == RECIVEBUFFERUNUSED))
//        {
//            return i;
//        }
//    }
//    
//	return 0xFFFFFFFF;
//}

ReceiveQueue* pQueue = &cpu0ReceiveQueue;
uint32_t GetReceiveBufferFreeSlot(void)
{
	uint32_t i;
	while(pQueue->mFreeSize > 0)
	{
		i = pQueue->mWriteSlot;
		if((ReceiveInfo[i].mSize == 0) && (ReceiveInfo[i].pData != 0) && (ReceiveInfo[i].mOK == RECIVEBUFFERUNUSED))
		{
			pQueue->mWriteSlot++;
			if(pQueue->mWriteSlot >= SlotNumberOfReceiveInfo)
			{
				pQueue->mWriteSlot = 0;
			}
			
			pQueue->mFreeSize--;
			
			return i;
		}
		
		pQueue->mWriteSlot++;
		if(pQueue->mWriteSlot >= SlotNumberOfReceiveInfo)
		{
			pQueue->mWriteSlot = 0;
		}
			
		pQueue->mFreeSize--;
	}
	
	return 0xFFFFFFFF;
}

//uint32_t GetReceiveBufferReadSlot(void)
//{
//    BaseType_t xStatus;
//    uint32_t slot = 0;

// 	xStatus=xQueueReceive( shmemRecivebufferSlotQueue, (void*)&slot, portMAX_DELAY);
// 	if(xStatus!=pdPASS)
// 	{
// 		return 0xFFFFFFFF;
// 	}
//	
//	return slot;
//}

uint32_t GetReceiveBufferReadSlot(void)
{
	uint32_t i;
	if(pQueue->mFreeSize < SlotNumberOfReceiveInfo)
	{
		i = pQueue->mReadSlot;
		
		return i;
	}
	
	return 0xFFFFFFFF;
}

void ModifyReceiveBufferReadSlot(void)
{
		
	pQueue->mReadSlot++;
	if(pQueue->mReadSlot >= SlotNumberOfReceiveInfo)
	{
		pQueue->mReadSlot = 0;
	}
			
	pQueue->mFreeSize++;
			
	return;
}

uint32_t SetReceiveBufferWriteSlot(uint32_t slot)
{
//    static BaseType_t xHigherPriorityTaskWoken;
//    BaseType_t xReturn = pdFAIL;
//    
//    xReturn = xQueueSendToBackFromISR(shmemRecivebufferSlotQueue, &slot, &xHigherPriorityTaskWoken);
//    
//    if(xReturn == pdTRUE)
//        return SUCCESS;
//    
//    return FAILURE;
    
    return SUCCESS;
}


