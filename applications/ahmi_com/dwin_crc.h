////////////////////////////////////////////////////////////////////////////////
// Company:
// Engineer:     AHMI Team
//
// Create Date:   2018/11/16
// File Name:     crc.c
// Project Name:  ahmi_eb
//
// Revision: 1.00 - File Create 2018/11/16 by Chengbingbing
//
////////////////////////////////////////////////////////////////////////////////
#ifndef __CRC_H__
#define __CRC_H__

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
* Include Files
******************************************************************************/
#include "stdint.h"

/**
  * @brief  CRC generation or verification
  * @note   Select the check or generate according to the data length. If len is the valid data length, choose to 
  *         generate the CRC check code function. If len is the valid data length + 2, select the check function.
  * @param  dat: Address of the data to be generated or to be verified
  * @param  1. When used as a CRC check, len contains the length of the valid data + 2 bytes CRC check code
  *         2. When generating the CRC check code, len is the valid data length, and the function return value is the generated 2-byte CRC check code.
  * @retval 1. When used as a CRC check, the return value is 0 means the CRC check is successful, otherwise the test fails.
  *         2. When generated as a CRC check code, the return value is a 2-byte CRC check code.
  */
uint16_t CRC_Crc16Modbus( uint8_t* dat, uint16_t len );

#ifdef __cplusplus
}
#endif

#endif
