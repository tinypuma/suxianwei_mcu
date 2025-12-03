/**
  ******************************************************************************
  * @file    gc90x_shmemCB.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    05-February-2020
  * @brief   This file contains all the functions prototypes for the ShareMemory 
  *          firmware library.
  ******************************************************************************
  */
  
#ifndef __GC900x_SHMEMCB_H
#define __GC900x_SHMEMCB_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stdlib.h>
#include <string.h>
#include "gc90x_shmemmanage.h"

void WriteTagStringResponseCB(SHMemSendState state, uint32_t * pData, uint32_t size);
void ReadTagValueResponseCB(SHMemSendState state, uint32_t * pData, uint32_t size);
void ReadTagStringResponseCB(SHMemSendState state, uint32_t * pData, uint32_t size);
void SendRegsAndReadbackResponseCB(SHMemSendState state, uint32_t * pData, uint32_t size);
void SendStringAndReadBackResponseCB(SHMemSendState state, uint32_t * pData, uint32_t size);


#ifdef __cplusplus
}
#endif

#endif /* __GC900x_SHMEMCB_H */
