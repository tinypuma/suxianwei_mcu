/**
  ******************************************************************************
  * @file    gc9005_hal_stepMotor.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-18
  * @brief   This file contains all the functions prototypes for the RTC
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_STEPMOTOR_H__
#define __GC9005_HAL_STEPMOTOR_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_STEPMOTOR_MODULE_ENABLED

/* Register offsets */
typedef struct {
    __IO            uint32_t    MCCTL0;         // offset: 0x00
            const   uint8_t     reserved0[12];
    __IO            uint32_t    MCCC0;          // offset: 0x10
    __IO            uint32_t    MCCC4;          // offset: 0x14
            const   uint8_t     reserved1[8];
    __IO            uint32_t    MCDC0L;         // offset: 0x20
    __IO            uint32_t    MCDC2L;         // offset: 0x24
    __IO            uint32_t    MCDC4L;         // offset: 0x28
    __IO            uint32_t    MCDC6L;         // offset: 0x2c
            const   uint8_t     reserved2[16];
}StepMotor_TypeDef;

#define GC_StepMotor ((StepMotor_TypeDef*)(0x40103000))

#define     STEPMOTOR_MCTOIF    0x01
#define     STEPMOTOR_DITH      0x02
#define     STEPMOTOR_FAST      0x04
#define     STEPMOTOR_MCSWAI    0x08
#define     STEPMOTOR_MCPRE     0x30
#define     STEPMOTOR_MCTOIE    0x01
#define     STEPMOTOR_RECIRC    0x80

#endif /* HAL_STEPMOTOR_MODULE_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_STEPMOTOR_H__ */
