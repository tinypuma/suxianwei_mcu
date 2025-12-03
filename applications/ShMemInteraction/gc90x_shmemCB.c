/**
  ******************************************************************************
  * @file    gc90x_shmemCB.c
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    12-April-2019
  * @brief   This file provides all the ShareMemory firmware functions.
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/

#include "gc90x_shmemCB.h"


/**
  * @brief  Call back function for write a string.
  * @param  state: state for response.
  * @param  pData: pointer to the response frame.
  * @param  size: size of the response frame.
  * @retval None.
  */
void WriteTagStringResponseCB(SHMemSendState state, uint32_t * pData, uint32_t size)
{
    uint32_t executeResult = 0;
    uint32_t sizeOfString = 0;
    uint32_t id = 0;
    char* pString = NULL;
    uint32_t i = 0;
    
    //If get a response frame
    if(RESPONSE_SUCCESS == state)          
    {
        //Get a useful frame
        if(size ==  2) 
        {
            /* Get frame byte size. */
            sizeOfString = *(pData++);
            
            /* Get execute result*/
            executeResult =  *(pData++);
            
            if(executeResult == ExecuteSuccess)
            {
                //TODO
            }
            else if(executeResult == ExecuteFrameError)
            {
                //TODO
            }
            else if(executeResult == ExecuteFailed)
            {
                //TODO
            }
            
        }
        else        //Get a wrong frame.
        {
            //TODO
        }
    }
    else if(RESPONSE_TIMEOUT == state)     //time out for waiting the reponse.
    {
        //TODO
        
    }
}


/**
  * @brief  Call back function for read tags' value.
  * @param  state: state for response.
  * @param  pData: pointer to the response frame.
  * @param  size: size of the response frame.
  * @retval None.
  */
void ReadTagValueResponseCB(SHMemSendState state, uint32_t * pData, uint32_t size)
{
    uint32_t frameByteSize = 0;
    uint32_t numberOfValue = 0;
    uint32_t id = 0;
    uint32_t value = 0;
    uint32_t i = 0;
    
    //If get a response frame
    if(RESPONSE_SUCCESS == state)          
    {
        /* Get frame byte size. */
        frameByteSize = *(pData++);
        
        //Get a useful frame
        if((frameByteSize * 2) == (size - 1)) 
        {
            numberOfValue = frameByteSize;
            for(i = 0; i < numberOfValue; i++)
            {
                //Get ID and value
                id = *(pData++);
                value = *(pData++);
                
                //TODO
            }
        }
        else        //Get a wrong frame.
        {
            //TODO
        }
    }
    else if(RESPONSE_TIMEOUT == state)     //time out for waiting the reponse.
    {
        //TODO
        
    }
}


/**
  * @brief  Call back function for read a string.
  * @param  state: state for response.
  * @param  pData: pointer to the response frame.
  * @param  size: size of the response frame.
  * @retval None.
  */
void ReadTagStringResponseCB(SHMemSendState state, uint32_t * pData, uint32_t size)
{
    uint32_t frameByteSize = 0;
    uint32_t sizeOfString = 0;
    uint32_t id = 0;
    char* pString = NULL;
    uint32_t i = 0;
    
    //If get a response frame
    if(RESPONSE_SUCCESS == state)          
    {
        id = *(pData++);
        
        /* Get frame byte size. */
        frameByteSize = *(pData++);
        
        //Get a useful frame
        if(((frameByteSize + 3) / 4) == (size - 2)) 
        {
            sizeOfString = frameByteSize;
            //Get ID and value
           
            pString = (char*)pData;
                
            //TODO
            
        }
        else        //Get a wrong frame.
        {
            //TODO
        }
    }
    else if(RESPONSE_TIMEOUT == state)     //time out for waiting the reponse.
    {
        //TODO
        
    }
}


/**
  * @brief  Call back function for send regs value.
  * @param  state: state for response.
  * @param  pData: pointer to the response frame.
  * @param  size: size of the response frame.
  * @retval None.
  */
void SendRegsAndReadbackResponseCB(SHMemSendState state, uint32_t * pData, uint32_t size)
{
    uint32_t frameByteSize = 0;
    uint32_t numberOfValue = 0;
    uint32_t id = 0;
    uint32_t value = 0;
    uint32_t i = 0;
    
    //If get a response frame
    if(RESPONSE_SUCCESS == state)          
    {
        /* Get frame byte size. */
        frameByteSize = *(pData++);
        
        //Get a useful frame
        if((frameByteSize * 2) == (size - 1)) 
        {
            numberOfValue = frameByteSize;
            for(i = 0; i < numberOfValue; i++)
            {
                //Get ID and value
                id = *(pData++);
                value = *(pData++);
                
                //TODO
            }
        }
        else        //Get a wrong frame.
        {
            //TODO
        }
    }
    else if(RESPONSE_TIMEOUT == state)     //time out for waiting the reponse.
    {
        //TODO
        
    }
}

/**
  * @brief  Call back function for send a string and read back.
  * @param  state: state for response.
  * @param  pData: pointer to the response frame.
  * @param  size: size of the response frame.
  * @retval None.
  */
void SendStringAndReadBackResponseCB(SHMemSendState state, uint32_t * pData, uint32_t size)
{
    uint32_t frameByteSize = 0;
    uint32_t sizeOfString = 0;
    uint32_t id = 0;
    char* pString = NULL;
    uint32_t i = 0;
    
    //If get a response frame
    if(RESPONSE_SUCCESS == state)          
    {
        id = *(pData++);
        
        /* Get frame byte size. */
        frameByteSize = *(pData++);
        
        //Get a useful frame
        if(((frameByteSize + 3) / 4) == (size - 2)) 
        {
            sizeOfString = frameByteSize;
            //Get ID and value
           
            pString = (char*)pData;
                
            //TODO
            
        }
        else        //Get a wrong frame.
        {
            //TODO
        }
    }
    else if(RESPONSE_TIMEOUT == state)     //time out for waiting the reponse.
    {
        //TODO
        
    }
}

