/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-21     mazy         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_EFUSE_MODULE_ENABLED

/**
 * @brief. write 32bit to eFuse
 * @param. data: 32bit data to be write
 * @param. addr: address in eFuse. Every 32bit own one address.
 *                  valid value is [0,31]
 * @retval. none.
 */
void HAL_EFuse_Write(EFuse_TypeDef *eFuse, uint32_t data,uint8_t addr)
{
    if((addr < 32) && (data != 0U))
    {
        eFuse->data[addr] = data;
    }
}


/**
 * @brief. read 32bit from eFuse
 * @param. addr:address in eFuse. Every 32bit own one address.
 *              valid value is [0,31]
 * @retval. 32bit data read from eFuse.
 */
uint32_t HAL_EFuse_Read(EFuse_TypeDef *eFuse, uint8_t addr)
{
    if(addr < 32 )
    {
        return eFuse->data[addr];
    }
    return 0;
}
#endif
