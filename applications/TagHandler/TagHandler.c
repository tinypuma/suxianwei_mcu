#include "TagHandler.h"

TagHandler_tsWorkBuf TagHandler_WorkBuf;

/**
  * @name       TagHandler_u8Init
  * @brief      malloc buffer and initial  values for tag handler
  * @note       
  * @param      none
  * @retval     The result: BOOLE_TRUE or BOOLE_FALSE
  * @author     Xia Tengfei
  * @date       2022-08-08
  */
uint8_t TagHandler_u8Init(void)
{
    uint16_t i;
    uint8_t ret = BOOLE_TRUE;
    
    TagHandler_WorkBuf.tsBuffer.SetRegDataArr = malloc(sizeof(int32_t)*TAGHANDLER_SET_TAG_INDEX_END);
    TagHandler_WorkBuf.tsBuffer.SetRegPreDataArr = malloc(sizeof(int32_t)*TAGHANDLER_SET_TAG_INDEX_END);
    TagHandler_WorkBuf.tsBuffer.SetRegDelayCnt = malloc(sizeof(uint16_t)*TAGHANDLER_SET_TAG_INDEX_END);
    TagHandler_WorkBuf.tsBuffer.RefreshRegFlag = malloc(sizeof(uint8_t)*TAGHANDLER_SET_TAG_INDEX_END);
    TagHandler_WorkBuf.tsBuffer.SetTagTab = malloc(sizeof(SetTagType)*TAGHANDLER_SET_TAG_INDEX_END);	

    
    TagHandler_WorkBuf.tsBuffer.GetRegDataArr = malloc(sizeof(int32_t)*TAGHANDLER_GET_TAG_INDEX_END);
    TagHandler_WorkBuf.tsBuffer.GetRegDelayCnt = malloc(sizeof(uint16_t)*TAGHANDLER_GET_TAG_INDEX_END);
    TagHandler_WorkBuf.tsBuffer.RefreshGetRegFlag = malloc(sizeof(uint8_t)*TAGHANDLER_GET_TAG_INDEX_END);
    TagHandler_WorkBuf.tsBuffer.GetTagTab = malloc(sizeof(GetTagType)*TAGHANDLER_GET_TAG_INDEX_END);
    
    TagHandler_WorkBuf.tsBuffer.StrCtx = malloc(sizeof(StrCtx_Typedef)*TAGHANDLER_SET_STRING_TAG_INDEX_END);
    TagHandler_WorkBuf.tsBuffer.StringRefreshFlag = malloc(sizeof(uint8_t)*TAGHANDLER_SET_STRING_TAG_INDEX_END);
    TagHandler_WorkBuf.tsBuffer.SetStringTagTab = malloc(sizeof(SetStringTagType)*TAGHANDLER_SET_STRING_TAG_INDEX_END);
    
    if (TagHandler_WorkBuf.tsBuffer.SetRegDataArr
        && TagHandler_WorkBuf.tsBuffer.SetRegDelayCnt
            && TagHandler_WorkBuf.tsBuffer.RefreshRegFlag
                && TagHandler_WorkBuf.tsBuffer.SetTagTab
    
                    && TagHandler_WorkBuf.tsBuffer.GetRegDataArr
                        && TagHandler_WorkBuf.tsBuffer.GetRegDelayCnt
                            && TagHandler_WorkBuf.tsBuffer.RefreshGetRegFlag
                                && TagHandler_WorkBuf.tsBuffer.GetTagTab
    
                                    && TagHandler_WorkBuf.tsBuffer.StrCtx
                                        && TagHandler_WorkBuf.tsBuffer.StringRefreshFlag
                                            && TagHandler_WorkBuf.tsBuffer.SetStringTagTab
    )
    {
        memset(TagHandler_WorkBuf.tsBuffer.SetRegDataArr, 0xff, (sizeof(int32_t)*TAGHANDLER_SET_TAG_INDEX_END));
        memset(TagHandler_WorkBuf.tsBuffer.SetRegPreDataArr, 0xdd, (sizeof(int32_t)*TAGHANDLER_SET_TAG_INDEX_END));
        memset(TagHandler_WorkBuf.tsBuffer.SetRegDelayCnt, 0, (sizeof(uint8_t)*TAGHANDLER_SET_TAG_INDEX_END));
        memset(TagHandler_WorkBuf.tsBuffer.RefreshRegFlag, 0, (sizeof(uint8_t)*TAGHANDLER_SET_TAG_INDEX_END));
        memset(TagHandler_WorkBuf.tsBuffer.SetTagTab, 0xff, (sizeof(SetTagType)*TAGHANDLER_SET_TAG_INDEX_END));  
        
        for (i=0; i<TAGHANDLER_SET_TAG_INDEX_END; i++)
        {
            TagHandler_WorkBuf.tsBuffer.SetTagTab[i].delay_cnt = 0;
        }
		

        memset(TagHandler_WorkBuf.tsBuffer.GetRegDataArr, 0, (sizeof(int32_t)*TAGHANDLER_GET_TAG_INDEX_END));
        memset(TagHandler_WorkBuf.tsBuffer.GetRegDelayCnt, 0, (sizeof(uint8_t)*TAGHANDLER_GET_TAG_INDEX_END));
        memset(TagHandler_WorkBuf.tsBuffer.GetTagTab, 0xff, (sizeof(GetTagType)*TAGHANDLER_GET_TAG_INDEX_END));
        
        
        memset(TagHandler_WorkBuf.tsBuffer.StringRefreshFlag, 0, (sizeof(uint8_t)*TAGHANDLER_SET_STRING_TAG_INDEX_END));
        memset(TagHandler_WorkBuf.tsBuffer.StrCtx, 0, (sizeof(StrCtx_Typedef)*TAGHANDLER_SET_STRING_TAG_INDEX_END));
        memset(TagHandler_WorkBuf.tsBuffer.SetStringTagTab, 0xff, (sizeof(SetStringTagType)*TAGHANDLER_SET_STRING_TAG_INDEX_END));
    }
    else
    {
        ret = BOOLE_FALSE;
        while(1);
    }
    
    return ret;
}


/**
  * @name       TagHandler_u8SetTagHandler
  * @brief      set tag by sharememory
  * @note       
  * @param      none
  * @retval     The result: BOOLE_TRUE or BOOLE_FALSE
  * @author     Xia Tengfei
  * @date       2022-08-08
  */
uint8_t TagHandler_u8SetTagHandler(void)
{
    static uint16_t index = 0;
    static uint8_t send_flag = 0;
    uint16_t data_cnt = 0;
    uint16_t index2 = 0;
    static uint8_t switch_page_flag = 0;
    static uint32_t page_id = 0;
    uint8_t result = SEND_NULL;

	SendValueType SendValue[TAGHANDLER_MAX_SET_TAG_NUM_BY_SHAREMEMORY]={0};
    
    while((TagHandler_WorkBuf.tsBuffer.SetTagTab[index].index != TAGHANDLER_INVALID_INDEX) && (send_flag == 0))
    {    
        if(TagHandler_WorkBuf.tsBuffer.SetRegDelayCnt[index] < TagHandler_WorkBuf.tsBuffer.SetTagTab[index].delay_cnt)
        {      
            TagHandler_WorkBuf.tsBuffer.SetRegDelayCnt[index] ++;
            
            if (TagHandler_WorkBuf.tsBuffer.SetRegDelayCnt[index] == TagHandler_WorkBuf.tsBuffer.SetTagTab[index].delay_cnt)
            {
                TagHandler_WorkBuf.tsBuffer.RefreshRegFlag[index] = 1;
            }
        }
        else
        {       
            TagHandler_WorkBuf.tsBuffer.SetRegDelayCnt[index] = 0;  
            
            if (TagHandler_WorkBuf.tsBuffer.RefreshRegFlag[index] == 1)
            {
                if (TagHandler_WorkBuf.tsBuffer.SetTagTab[index].reg_id == 2)
                {
                    switch_page_flag = 1;
                    page_id = TagHandler_WorkBuf.tsBuffer.SetRegDataArr[index]; 
                    TagHandler_WorkBuf.tsBuffer.RefreshRegFlag[index] = 0;		                    
                } 
                else
                {
                    SendValue[data_cnt].mID = TagHandler_WorkBuf.tsBuffer.SetTagTab[index].reg_id;
                    SendValue[data_cnt].mValue = TagHandler_WorkBuf.tsBuffer.SetRegDataArr[index]; 
                    TagHandler_WorkBuf.tsBuffer.RefreshRegFlag[index] = 0;							
                    data_cnt ++;   
                }
            }
            
            if(data_cnt == TAGHANDLER_MAX_SET_TAG_NUM_BY_SHAREMEMORY)
            {              
                send_flag = 1;
            }
        }
				
        index ++;
    }

    if(data_cnt != 0)
    {
        send_flag = 1; 
    }
    
    if(TagHandler_WorkBuf.tsBuffer.SetTagTab[index].index == TAGHANDLER_INVALID_INDEX)
    {        
        index = 0;  
        
        if (switch_page_flag == 1)
        {
            switch_page_flag = 0;
            SendValue[data_cnt].mID = 2;
            SendValue[data_cnt].mValue = page_id;   
            data_cnt ++;  
            if(data_cnt != 0)
            {
                send_flag = 1; 
            } 
        }     
    }

    if(send_flag == 1)
    {  
	    result = ShMemSendRegs(0, data_cnt, SendValue, 20, 0, 0);
        send_flag = 0;    
    }   

    return result;
}



/**
  * @name   TagHandler_GetRegResponseCallback
  * @brief  callback function of get ide register
  * @note
  * @param  state: state of response
  * @param  pData: the data of response
  * @param  size:  size of response data
  * @retval None
  * @author Xia Tengfei
  * @date   2022-08-08
  */
void TagHandler_GetRegResponseCallback(SHMemSendState state, uint32_t *pData, uint32_t size)
{
    uint32_t frameByteSize = 0;
    uint32_t numberOfValue = 0;
    uint32_t i = 0;
    uint32_t index = 0;
    uint32_t regId = 0;
    
    //If get a response frame
    if (RESPONSE_SUCCESS == state)
    {
        /* Get frame byte size. */
        frameByteSize = *(pData++);

        //Get a useful frame
        if ((frameByteSize * 2) == (size - 1))
        {
            numberOfValue = frameByteSize;

            for (i = 0; i < numberOfValue; i++)
            {
                //Get ID and value
                regId = *(pData++);
                
                index = 0;
                while(TagHandler_WorkBuf.tsBuffer.GetTagTab[index].index != TAGHANDLER_INVALID_INDEX)
                {   
                    if (TagHandler_WorkBuf.tsBuffer.GetTagTab[index].reg_id == regId)
                    {
                        TagHandler_WorkBuf.tsBuffer.GetRegDataArr[TagHandler_WorkBuf.tsBuffer.GetTagTab[index].index] = *(pData++);
                        break;
                    }

                    index ++;
                }
            }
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
  * @name   TagHandler_GetRegResponseCallback
  * @brief  get regvalue by writereg cmd
  * @note
  * @param  
  * @param  
  * @param  
  * @retval None
  * @author Xia Tengfei
  * @date   2023-01-31
  */
void TagHandler_GetWriteRegValue(uint32_t RegId, uint32_t RegValue)
{
    uint32_t index = 0;
    uint8_t findIndexFlag = 0;

    index = 0;
    while(TagHandler_WorkBuf.tsBuffer.GetTagTab[index].index != TAGHANDLER_INVALID_INDEX)
    {   
        if (TagHandler_WorkBuf.tsBuffer.GetTagTab[index].reg_id == RegId)
        {
            findIndexFlag = 1;
            TagHandler_WorkBuf.tsBuffer.GetRegDataArr[TagHandler_WorkBuf.tsBuffer.GetTagTab[index].index] = RegValue;
            break;
        }

        index ++;
    }    

    if (findIndexFlag == 0)
    {
        if (index < TAGHANDLER_GET_TAG_INDEX_END-1)
        {
            TagHandler_WorkBuf.tsBuffer.GetTagTab[index].index = index;
            TagHandler_WorkBuf.tsBuffer.GetTagTab[index].reg_id = RegId;
            TagHandler_WorkBuf.tsBuffer.GetRegDataArr[TagHandler_WorkBuf.tsBuffer.GetTagTab[index].index] = RegValue;
        }
    }
}

/**
  * @name       TagHandler_u8GetTagHandler
  * @brief      read tag by sharememory
  * @note       
  * @param      none
  * @retval     The result: BOOLE_TRUE or BOOLE_FALSE
  * @author     Xia Tengfei
  * @date       2022-08-08
  */
uint8_t TagHandler_u8GetTagHandler(void)
{
    static uint8_t index = 0;
    static uint8_t send_flag = 0;
    uint8_t data_cnt = 0;
    uint32_t SendValueID[TAGHANDLER_MAX_GET_TAG_NUM_BY_SHAREMEMORY]={0};//one times set MAX_GET_TAG_NUM tags max 
    uint8_t result = SEND_NULL;
	
    while((TagHandler_WorkBuf.tsBuffer.GetTagTab[index].index != TAGHANDLER_INVALID_INDEX)&&(send_flag == 0))
    {    
        if(TagHandler_WorkBuf.tsBuffer.GetRegDelayCnt[index] !=TagHandler_WorkBuf.tsBuffer. GetTagTab[index].delay_cnt)
        {      
            TagHandler_WorkBuf.tsBuffer.GetRegDelayCnt[index] ++;       
        }
        else
        {       	
            TagHandler_WorkBuf.tsBuffer.GetRegDelayCnt[index] = 0;
            if (TagHandler_WorkBuf.tsBuffer.RefreshGetRegFlag[index] == 1)   
            {                
                SendValueID[data_cnt] = TagHandler_WorkBuf.tsBuffer.GetTagTab[index].reg_id;            
                data_cnt ++;   
                TagHandler_WorkBuf.tsBuffer.RefreshGetRegFlag[index] = 0;
            }
            
            if(data_cnt == TAGHANDLER_MAX_GET_TAG_NUM_BY_SHAREMEMORY)
            {              
                send_flag = 1;
            }
        }

        index ++;
    }

    if((TagHandler_WorkBuf.tsBuffer.GetTagTab[index].index == TAGHANDLER_INVALID_INDEX) && (data_cnt != 0))
    {      
        send_flag = 1; 
        index = 0;  
    }
    
    if (data_cnt != 0)
    {
        send_flag = 1;
    }
    
    if(TagHandler_WorkBuf.tsBuffer.GetTagTab[index].index == TAGHANDLER_INVALID_INDEX)
    {
        index = 0;  
    }

    if(send_flag == 1)
    {
        result = ShMemReadRegsWithoutWait(data_cnt, SendValueID, 0, (ResponseCB)TagHandler_GetRegResponseCallback);
        send_flag = 0;    
    }   

    return result;
}  

/**
  * @brief  callback function of get ide string register
  * @note
  * @param  state: state of response
  * @param  pData: the data of response
  * @param  size:  size of response data
  * @retval None
  */
void TagHandler_GetStrRegResponseCallback(SHMemSendState state, uint32_t *pData, uint32_t size)
{
    uint32_t frameByteSize = 0;
    uint32_t id = 0;
    uint32_t sizeOfString = 0;
    uint8_t *pString = NULL;
    uint16_t i;
    uint32_t index = 0;
    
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
            
            while(TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].index != TAGHANDLER_INVALID_INDEX)
            {   
                if (TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].reg_id == id)
                {
                    if (sizeOfString > sizeof(TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr)-1)
                    {
                        sizeOfString = sizeof(TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr)-1;
                    }
                    
                    for (i = 0; i < sizeOfString; i++)
                    {
                        TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr[i] = pString[i];
                    }
                    
                    TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr[i+1] = 0;
                }

                index ++;
            }            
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
void TagHandler_GetWriteStrRegValue(uint32_t reg_id, uint8_t *pData, uint32_t size)
{
    uint32_t frameByteSize = 0;
    uint32_t id = 0;
    uint32_t sizeOfString = 0;
    uint8_t *pString = NULL;
    uint16_t i;
    uint32_t index = 0;
    uint8_t findIndexflag = 0;
    
    id = reg_id;
    sizeOfString = size;
    pString = (uint8_t *)pData;
    
    while(TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].index != TAGHANDLER_INVALID_INDEX)
    {   
        if (TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].reg_id == id)
        {
            findIndexflag = 1;

            if (sizeOfString > sizeof(TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr)-1)
            {
                sizeOfString = sizeof(TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr)-1;
            }
            
            for (i = 0; i < sizeOfString; i++)
            {
                TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr[i] = pString[i];
            }
            
            TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr[i+1] = 0;

            break;
        }

        index ++;
    }

    if (findIndexflag == 0)
    {
        if (index < TAGHANDLER_SET_STRING_TAG_INDEX_END-1)
        {
            TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].index = index;
            TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].reg_id = id;
            if (sizeOfString > sizeof(TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr)-1)
            {
                sizeOfString = sizeof(TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr)-1;
            }

            for (i = 0; i < sizeOfString; i++)
            {
                TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr[i] = pString[i];
            }

            TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr[i+1] = 0;
        }
    }


}


/**
  * @name       TagHandler_u8SetStringHandler
  * @brief      set string tag by sharememory
  * @note       
  * @param      none
  * @retval     The result: BOOLE_TRUE or BOOLE_FALSE
  * @author     Xia Tengfei
  * @date       2022-08-08
  */
uint8_t TagHandler_u8StringHandler(void)
{
	static uint16_t index=0;
	uint8_t result = SEND_NULL;
	
	while (index<TAGHANDLER_SET_STRING_TAG_INDEX_END)
	{
        if (TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].index!=TAGHANDLER_INVALID_INDEX && TagHandler_WorkBuf.tsBuffer.StringRefreshFlag[index]==WRITE_STR_REG_FLAG)//set string tag
        {
            result = ShMemSendStringWithoutWaitOrResponse(TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].reg_id, strlen((const char*)TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr), (uint8_t*)TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr);
            TagHandler_WorkBuf.tsBuffer.StringRefreshFlag[index] = 0;
        }
        else if (TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].index!=TAGHANDLER_INVALID_INDEX && TagHandler_WorkBuf.tsBuffer.StringRefreshFlag[index]==READ_STR_REG_FLAG)//read string tag
        {
            result = ShareMemory_ReadStringFrame(TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].reg_id, TagHandler_WorkBuf.tsBuffer.StrCtx[index].mRegLen, 0, NULL, TagHandler_GetStrRegResponseCallback);
            TagHandler_WorkBuf.tsBuffer.StringRefreshFlag[index] = 0;
        }
        else if ((index==TAGHANDLER_SET_STRING_TAG_INDEX_END-1) || TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].index==TAGHANDLER_INVALID_INDEX)
        {
            index = 0;
            break;
        }

        index++;
        break;
	}
	
	return result;
}


/**
  * @name       TagHandler_u32GetSetTagIndex
  * @brief      get index of set tag table
  * @note       
  * @param      none
  * @retval     
  * @author     Xia Tengfei
  * @date       2022-08-09
  */
uint16_t TagHandler_u16GetSetTagIndex(uint32_t regId)
{
    uint32_t index=0;    

    while(TagHandler_WorkBuf.tsBuffer.SetTagTab[index].index != TAGHANDLER_INVALID_INDEX)
    {   
        if (TagHandler_WorkBuf.tsBuffer.SetTagTab[index].reg_id == regId)
        {
            return index;
        }

        index ++;
    }

    return index;
}


/**
  * @name       TagHandler_u32GetSetStrIndex
  * @brief      get index of set string tag table
  * @note       
  * @param      none
  * @retval     
  * @author     Xia Tengfei
  * @date       2022-08-09
  */
uint16_t TagHandler_u16GetSetStrIndex(uint32_t regId)
{
    uint16_t index=0;   

    while(TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].index != TAGHANDLER_INVALID_INDEX)
    {   
        if (TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].reg_id == regId)
        {
            return index;
        }

        index ++;
    }

    return index;
}

/**
  * @name       TagHandler_u32GetGetTagIndex
  * @brief      get index of get tag table
  * @note       
  * @param      none
  * @retval     
  * @author     Xia Tengfei
  * @date       2022-08-09
  */
uint16_t TagHandler_u16GetGetTagIndex(uint32_t regId)
{
    uint16_t index=0;   

    while(TagHandler_WorkBuf.tsBuffer.GetTagTab[index].index != TAGHANDLER_INVALID_INDEX)
    {   
        if (TagHandler_WorkBuf.tsBuffer.GetTagTab[index].reg_id == regId)
        {
            return index;
        }

        index ++;
    }

    return index;
}

/**
  * @name       TagHandler_int32GetGetTagValue
  * @brief      get reg  value
  * @note       
  * @param      none
  * @retval     
  * @author     Xia Tengfei
  * @date       2022-08-09
  */
int32_t TagHandler_int32GetGetTagValue(uint32_t regId)
{
    uint16_t t_index=0;

    while(TagHandler_WorkBuf.tsBuffer.GetTagTab[t_index].index != TAGHANDLER_INVALID_INDEX)
    {   
        if (TagHandler_WorkBuf.tsBuffer.GetTagTab[t_index].reg_id == regId)
        {
            return TagHandler_WorkBuf.tsBuffer.GetRegDataArr[TagHandler_WorkBuf.tsBuffer.GetTagTab[t_index].index];
        }

        t_index ++;
    }

    return 0;
}



/**
  * @name       TagHandler_vAHMIUsrDef_SetReg
  * @brief      set reg by user
  * @note       
  * @param      regId   regNum
  * @retval     none
  * @author     Xia Tengfei
  * @date       2022-08-09
  */
void TagHandler_vAHMIUsrDef_SetReg(uint32_t regId, uint32_t regNum)
{
    uint32_t index;

    index = TagHandler_u16GetSetTagIndex(regId);
    
    if (index < TAGHANDLER_SET_TAG_INDEX_END)
    {
#ifdef TAGHANDLER_TAG_TRANSMIT_CHANGED
        if (regNum != TagHandler_WorkBuf.tsBuffer.SetRegPreDataArr[index])
#endif
        {        
            TagHandler_WorkBuf.tsBuffer.SetTagTab[index].index = index;
            TagHandler_WorkBuf.tsBuffer.SetTagTab[index].reg_id = regId;

            TagHandler_WorkBuf.tsBuffer.SetTagTab[index].delay_cnt = 0;//set immediately
            TagHandler_WorkBuf.tsBuffer.SetRegDelayCnt[index] = 0;
            TagHandler_WorkBuf.tsBuffer.SetRegDataArr[index] = regNum;
            TagHandler_WorkBuf.tsBuffer.RefreshRegFlag[index] = 1; 
            
            TagHandler_WorkBuf.tsBuffer.SetRegPreDataArr[index] = regNum;
        }
    }
}



/**
  * @name       TagHandler_vAHMIUsrDef_SetStringReg
  * @brief      set string by user
  * @note       
  * @param      regId   str  strlen  type:0 set string reg  1 read string reg
  * @retval     none
  * @author     Xia Tengfei
  * @date       2022-08-09
  */
void TagHandler_vAHMIUsrDef_SetStringReg(uint32_t id, uint8_t* str, uint32_t strlen )
{
    uint16_t index=0;
    uint16_t len;
    uint16_t i;
    
    len = strlen;//strlen((const char*)str);
    index = TagHandler_u16GetSetStrIndex(id);

    if (index < TAGHANDLER_SET_STRING_TAG_INDEX_END)
    {
        TagHandler_WorkBuf.tsBuffer.StrCtx[index].mRegId = id;    
             
        TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].index = index;
        TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].reg_id = id;		

#ifdef TAGHANDLER_TAG_TRANSMIT_CHANGED
        if (len == TagHandler_WorkBuf.tsBuffer.StrCtx[index].mRegLen)
        {
            for (i=0; i<len; i++)
            {
                if (str[i] != TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr[i])
                {
                    break;
                }
            }
            
            if (i == len)
            {
                TagHandler_WorkBuf.tsBuffer.StringRefreshFlag[index] = 0;
            }
            else
            {
                TagHandler_WorkBuf.tsBuffer.StringRefreshFlag[index] = 1; 
            }
        }
        else
#endif
        {
            TagHandler_WorkBuf.tsBuffer.StringRefreshFlag[index] = 1; 
        }
        
        if (TagHandler_WorkBuf.tsBuffer.StringRefreshFlag[index] == 1)
        {
            TagHandler_WorkBuf.tsBuffer.StrCtx[index].mRegLen = strlen;   
            memset(TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr, 0, TAGHANDLER_MAX_STRING_SET_LENTH);
            if (len <= TAGHANDLER_MAX_STRING_SET_LENTH)
            {            
                memcpy(TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr,  str, len);
            }
            else
            {
                memcpy(TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr,  str, TAGHANDLER_MAX_STRING_SET_LENTH);
            }
        }			

    }
}

void TagHandler_vAHMIUsrDef_GetStringReg(uint32_t id,  uint16_t strlen)
{
    uint16_t index=0;
    uint16_t len;
    uint16_t i;
    
    len = strlen;//strlen((const char*)str);
    index = TagHandler_u16GetSetStrIndex(id);

    if (index < TAGHANDLER_SET_STRING_TAG_INDEX_END)
    {
        TagHandler_WorkBuf.tsBuffer.StrCtx[index].mRegId = id;    
             
        TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].index = index;
        TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].reg_id = id;				

        TagHandler_WorkBuf.tsBuffer.StrCtx[index].mRegLen = strlen;   
        TagHandler_WorkBuf.tsBuffer.StringRefreshFlag[index] = 2; 
    }
}


/**
  * @name       TagHandler_vGetGetStrValue
  * @brief      get reg  value
  * @note       
  * @param      none
  * @retval     
  * @author     Xia Tengfei
  * @date       2022-08-09
  */

void TagHandler_vGetGetStrValue(uint32_t regId, uint8_t *pReadBuf)
{
	  uint16_t index=0;
	
		while(TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].index != TAGHANDLER_INVALID_INDEX)
		{   
            if (TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].reg_id == regId)
            {
                  memcpy(pReadBuf, TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr, strlen((const char*)TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr));
            }

            index ++;
		} 
}



void TagHandler_vAHMIUsrDef_SetStringRegToBlank(uint32_t id, uint32_t strlen)
{
    uint16_t index=0;
    uint16_t len;
    uint16_t i;
    uint8_t blank[TAGHANDLER_MAX_STRING_SET_LENTH] = {0};
    
    if (strlen > TAGHANDLER_MAX_STRING_SET_LENTH)
    {
        return;
    }
    
    for (i=0; i<strlen; i++)
    {
        blank[i]= ' ';
    }
    
    len = strlen;//strlen((const char*)str);
    index = TagHandler_u16GetSetStrIndex(id);

    if (index < TAGHANDLER_SET_STRING_TAG_INDEX_END)
    {
        TagHandler_WorkBuf.tsBuffer.StrCtx[index].mRegId = id;    
             
        TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].index = index;
        TagHandler_WorkBuf.tsBuffer.SetStringTagTab[index].reg_id = id;
        
        if (len == TagHandler_WorkBuf.tsBuffer.StrCtx[index].mRegLen)
        {
            for (i=0; i<len; i++)
            {
                if (blank[i] != TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr[i])
                {
                    break;
                }
            }
            
            if (i == len)
            {
                TagHandler_WorkBuf.tsBuffer.StringRefreshFlag[index] = 1;        
            }
            else
            {
                TagHandler_WorkBuf.tsBuffer.StringRefreshFlag[index] = 1; 
            }
        }
        else
        {
            TagHandler_WorkBuf.tsBuffer.StringRefreshFlag[index] = 1; 
        }
        
        if (TagHandler_WorkBuf.tsBuffer.StringRefreshFlag[index] == 1)
        {
            TagHandler_WorkBuf.tsBuffer.StrCtx[index].mRegLen = strlen;   
            memset(TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr, 0, TAGHANDLER_MAX_STRING_SET_LENTH);
            if (len <= TAGHANDLER_MAX_STRING_SET_LENTH)
            {            
                memcpy(TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr,  blank, len);
            }
            else
            {
                memcpy(TagHandler_WorkBuf.tsBuffer.StrCtx[index].mStr,  blank, TAGHANDLER_MAX_STRING_SET_LENTH);
            }
        }
    }
}

/**
  * @name       TagHandler_vAHMIUsrDef_GetTag
  * @brief      read reg by user
  * @note       
  * @param      regId   regNum
  * @retval     none
  * @author     Xia Tengfei
  * @date       2022-08-09
  */
void TagHandler_vAHMIUsrDef_GetTag(uint32_t regId)
{
    uint32_t index;

    index = TagHandler_u16GetGetTagIndex(regId);
    
    if (index < TAGHANDLER_SET_TAG_INDEX_END)
    {
        TagHandler_WorkBuf.tsBuffer.GetTagTab[index].index = index;
        TagHandler_WorkBuf.tsBuffer.GetTagTab[index].reg_id = regId;
        TagHandler_WorkBuf.tsBuffer.GetTagTab[index].delay_cnt = 0;//set immediately
        TagHandler_WorkBuf.tsBuffer.RefreshGetRegFlag[index] = 1;
    }
}

void TagHandler_vAHMIUsrDef_beep_control(uint8_t on_off, uint32_t on_duration_unit10ms)
{
    if (TagHandler_WorkBuf.startControlBuzzerFlag == 0)
    {
        TagHandler_WorkBuf.startControlBuzzerFlag = 1;
        TagHandler_WorkBuf.BuzzerOnDurationUnit10ms = on_duration_unit10ms;
    }
}

uint8_t TagHandler_u8BuzzerHandler(void)
{
    uint8_t result = SEND_NULL;

    if (TagHandler_WorkBuf.startControlBuzzerFlag == 1)
    {
        if (TagHandler_WorkBuf.BuzzerOnDurationUnit10ms)
        {
            result = ShMemBuzzerConfigWithoutWaitOrResponse(1, TagHandler_WorkBuf.BuzzerOnDurationUnit10ms);
        }
        else
        {
            result = ShMemBuzzerConfigWithoutWaitOrResponse(1, 0);
        }

        TagHandler_WorkBuf.startControlBuzzerFlag = 0;
    }

    return result;
}

void TagHandler_vErrProcess(uint32_t err_code)
{
    static uint32_t SEND_FAILED_count = 0;
    static uint32_t SEND_WAITING_count = 0;
    static uint32_t SEND_TIMEOUT_count = 0;
    static uint32_t SEND_LENILLEGAL_count = 0;
    static uint32_t SEND_NOBUFFER_count = 0;
    static uint32_t SEND_BLOCKED_count = 0;

    switch(err_code)
    {
        case SEND_FAILED://failed to send a freme
            SEND_FAILED_count++;
            break;
        case SEND_WAITING://waiting to send a frame.
            SEND_WAITING_count++;
            break;
        case SEND_TIMEOUT://time out for sending a frame.
            SEND_TIMEOUT_count++;
            break;
        case SEND_LENILLEGAL://frame's length is too big.
            SEND_LENILLEGAL_count++;
            break;
        case SEND_NOBUFFER://manage module has no buffer for frame.
            SEND_NOBUFFER_count++;
            break;
        case SEND_BLOCKED://send frame operation is blocked.
            SEND_BLOCKED_count++;
            break;
        default:
            break;
    }
}
/**
  * @name       TagHandler_vMain
  * @brief      main function of tag handler
  * @note
  * @param      none
  * @retval     noe
  * @author     Xia Tengfei
  * @date       2022-08-09
  */
uint8_t TagHandler_vMain(void)
{
    uint8_t result1,result2,result3,result4;
    uint8_t result = SEND_NULL;

    result1 = TagHandler_u8SetTagHandler();
    result2 = TagHandler_u8StringHandler();
    result3 = TagHandler_u8GetTagHandler();
    result4 = TagHandler_u8BuzzerHandler();

    if (result1 > SEND_SUCCESS)
    {
        result = result1;
    }
    else if (result2 > SEND_SUCCESS)
    {
        result = result2;
    }
    else if (result3 > SEND_SUCCESS)
    {
        result = result3;
    }
    else if (result4 > SEND_SUCCESS)
    {
        result = result4;
    }

    return result;
}



