/**
* Copyright (c), 2015-2025
* @file fifo.c
* @brief fifo
* @author 
* @verbatim
* Change Logs:
* Date           Author       Notes
* @endverbatim
*/
 
 
#include "fifo.h"
 
/**
* @brief 初始化fifo
* @param fifo: 待操作的fifo
* @param item_sum：fifo中元素数.注意不是字节数
* @param fifo_ptr: 缓存指针
* @param item_size: 元素大小.单位: 字节
* @return -1: 输入参数错误
*          0: 内存申请失败
*          1: 初始化成功
*/
 
int8_t fifo_init(Fifo_t* fifo, void* fifo_ptr, int item_sum, int item_size)
{
	int8_t ret = -1;

	if ((fifo == NULL) || (item_sum == 0) || (item_size == 0) || (fifo_ptr == NULL))
	{
		return ret;
	}
	
    fifo->item_sum = item_sum;
    fifo->item_size = item_size;
    fifo->ptr_write = 0;
    fifo->ptr_read = 0;
    fifo->fifo_ptr = fifo_ptr;
	
    return ret;
}
 
/**
* @brief fifo检查是否可以写入
* @param fifo: 待操作的fifo
* @retval -1: 输入参数错误
*          0: 不可写入
*          1: 可写
*/
 
int8_t fifo_writeable(Fifo_t* fifo)
{
    int8_t ret = -1;

    if (fifo == NULL)
    {
    	return ret;
    }

    if ((fifo->ptr_write == fifo->ptr_read - 1)
     || (fifo->ptr_write == fifo->ptr_read + fifo->item_sum - 1))
    {
        ret = 0;
    }
    else
    {
        ret = 1;
    }

    return ret;
}
 
/**
* @brief fifo写入
* @param fifo: 待操作的fifo
* @param data: 待写入的数据地址
* @return -1: 输入参数错误
*          0: 写入失败
*          1: 写入成功
*/
 
int8_t fifo_write(Fifo_t *fifo, void *data)
{
	int8_t ret = -1;
	
	if (fifo == NULL)
	{
		return ret;
	}
	
    if ((fifo->ptr_write == fifo->ptr_read - 1)
        || (fifo->ptr_write == fifo->ptr_read + fifo->item_sum - 1))
    {
        return 0;
    }
    
    memcpy((char *)(fifo->fifo_ptr) + fifo->ptr_write * fifo->item_size, (char*)data, fifo->item_size);
    fifo->ptr_write ++;
    if (fifo->ptr_write >= fifo->item_sum)
    {
        fifo->ptr_write = 0;
    }
	ret = 1;
	
	return ret;
}
 
/**
* @brief fifo批量写入
* @param fifo: 待操作的fifo
* @param data: 写入元素指针
* @param item_num：写入的元素数目
* @return -1: 输入参数错误
*          0: 写入失败
*          1: 写入成功
*/
 
int8_t fifo_write_batch(Fifo_t *fifo, void *data, int item_num)
{
	int8_t ret = -1;
	int i;
	
	if (fifo == NULL)
	{
		return ret;
	}
	
    if (fifo_writeable_item_count(fifo) < item_num)
    {
		ret = 0;
        return ret;
    }

    for (i = 0; i < item_num; i++)
    {
        if ((fifo->ptr_write == fifo->ptr_read - 1)
            || (fifo->ptr_write == fifo->ptr_read + fifo->item_sum - 1))
        {
            break;
        }

        memcpy((char *)(fifo->fifo_ptr) + fifo->ptr_write * fifo->item_size, (char*)data + i*fifo->item_size, fifo->item_size);
        fifo->ptr_write ++;
        if (fifo->ptr_write >= fifo->item_sum)
        {
            fifo->ptr_write = 0;
        }
    }

	ret = 1;
 
    return ret;
}
 
/**
* @brief fifo检查是否可以读取
* @param fifo: 待操作的fifo
* @return -1: 输入参数错误
*          0: 不可读
*          1: 可读
*/
 
int8_t fifo_readable(Fifo_t *fifo)
{
    int8_t ret = -1;

    if (fifo == NULL) 
    {
        return ret;
    }

    if (fifo->ptr_write == fifo->ptr_read)
    {
        ret = 0;
    }
    else
    {
        ret = 1;
    }

    return ret;
}
 
/**
* @brief fifo读取
* @param fifo: 待操作的fifo
* @param data: 读取的数据存储地址
* @return -1: 输入参数错误
*          0: 读取失败
*          1: 读取成功
*/
 
int8_t fifo_read(Fifo_t *fifo, void *data)
{
    int8_t ret = -1;

    if (fifo == NULL)
    {
        return ret;
    }
    
    if (fifo->ptr_write == fifo->ptr_read)
    {
        ret = 0;
        return ret;
    }

    memcpy(data, (char *)(fifo->fifo_ptr) + fifo->ptr_read * fifo->item_size, fifo->item_size);
    fifo->ptr_read++;
    if (fifo->ptr_read >= fifo->item_sum)
    {
        fifo->ptr_read = 0;
    }

    ret = 1;
    return ret;
}
 
/**
* @brief fifo批量读取
* @param fifo: 待操作的fifo
* @param data: 读取的数据
* @param item_num：读取的元素数
* @return -1: 输入参数错误
*          0: 读取失败
*          1: 读取成功
*/
 
int8_t fifo_read_batch(Fifo_t *fifo, void *data, int item_num)
{
    int8_t ret = -1;
    int i;

    if ((fifo == NULL) || (item_num== 0))
    {
        return ret;
    }

    if (fifo_readable_item_count(fifo) < item_num)
    {
        ret = 0;
        return ret;
    }

    for (i = 0; i < item_num; i++)
    {   
        if (fifo->ptr_read == fifo->ptr_write)
        {
            break;
        }
        
        memcpy((char*)data + i*fifo->item_size, (char *)(fifo->fifo_ptr) + fifo->ptr_read * fifo->item_size, fifo->item_size);
        fifo->ptr_read ++;
        if (fifo->ptr_read >= fifo->item_sum)
        {
            fifo->ptr_read = 0;
        }
    }

    ret = 1;
    return ret;
}
 
/**
* @brief fifo可读的元素数
* @param fifo: 待操作的fifo
* @return 元素数
*/
 
uint32_t fifo_readable_item_count(Fifo_t *fifo)
{
    if (fifo == NULL)
    {
        return 0;
    }

    if (fifo->ptr_write >= fifo->ptr_read)
    {
        return fifo->ptr_write - fifo->ptr_read;
    }
    else
    {
        return fifo->item_sum + fifo->ptr_write - fifo->ptr_read;
    }
}
 
/**
* @brief fifo可写的元素数
* @param fifo: 待操作的fifo
* @return 元素数
*/
 
uint32_t fifo_writeable_item_count(Fifo_t *fifo)
{
    if (fifo == NULL)
    {
        return 0;
    }

    if (fifo->ptr_write >= fifo->ptr_read)
    {
        return fifo->item_sum - fifo->ptr_write + fifo->ptr_read;
    }
    else
    {
        return fifo->ptr_read - fifo->ptr_write;
    }

//	return 0;
}
