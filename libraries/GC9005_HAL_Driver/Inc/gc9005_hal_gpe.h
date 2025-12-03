/**
  ******************************************************************************
  * @file    gc9005_hal_gpe.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-08
  * @brief   This file contains all the functions prototypes for the GPE
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_GPE_H__
#define __GC9005_HAL_GPE_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_GPE_MODULE_ENABLED


#define    ANGLE0               0x0
#define    ANGLE90              0x1
#define    ANGLE180             0x2
#define    ANGLE270             0x3
#define    OUT_32BIT            0x0
#define    OUT_16BIT            0x1

typedef struct
{
    __IO uint32_t REG[65536];
}SOURCE_BUFF_Type;

#define    SOURCE_BUFF_BASE     (0x20100000)
#define    TEXTURE_BASE         (0xA0000000)
#define    SOURCE_BUFF          ((SOURCE_BUFF_Type*)SOURCE_BUFF_BASE)


typedef struct
{
    __IO  uint32_t  SYSTEM_INF;               //reg00;
    __IO  uint32_t  DEVICE_VERSION;           //reg04;
    __IO  uint32_t  CONTROL;                  //reg08;
    __IO  uint32_t  START;                    //reg0c;
    __IO  uint32_t  STATUS;                   //reg10;
    __IO  uint32_t  INTERRUPT_MASK;           //reg14;
    __IO  uint32_t  OUTPUT_ROTATION;          //reg18;
    __IO  uint32_t  DRAW_TILE_BOX;            //reg1c;
    __IO  uint32_t  MAX_ELE_SB;               //reg20;
    __IO  uint32_t  SB_BASE_ADDR;             //reg24;
    __IO  uint32_t  FB_BASE_ADDR;             //reg28;
    __IO  uint32_t  INTERRUPT;                //reg2c;
    __IO  uint32_t  FRAM_SIZE;                //reg30;
    __IO  uint32_t  OUTPUT_BIT;               //reg34;
    __IO  uint32_t  RESERVED38;               //reg38;
    __IO  uint32_t  RESERVED3c;               //reg3c;
    __IO  uint32_t  RESERVED40;               //reg40;
    __IO  uint32_t  RESERVED44;               //reg44;
    __IO  uint32_t  RESERVED48;               //reg48;
    __IO  uint32_t  RESERVED4c;               //reg4c;
    __IO  uint32_t  RESERVED50;               //reg50;
    __IO  uint32_t  RESERVED54;               //reg54;
    __IO  uint32_t  RESERVED58;               //reg58;
    __IO  uint32_t  RESERVED5c;               //reg5c;
    __IO  uint32_t  CORE0_RASTER_COUNT;       //reg60;
    __IO  uint32_t  CORE1_RASTER_COUNT;       //reg64;
    __IO  uint32_t  RESERVED68;               //reg68;
    __IO  uint32_t  RESERVED6c;               //reg6c;
    __IO  uint32_t  CORE0_DRAW_INF;           //reg70;
    __IO  uint32_t  CORE1_DRAW_INF;           //reg74;
    __IO  uint32_t  RESERVED78;               //reg78;
    __IO  uint32_t  RESERVED7C;               //reg7c;
    __IO  uint32_t  CORE0_CACHE_BUSY_COUNT_L; //reg80;
    __IO  uint32_t  CORE0_CACHE_BUSY_COUNT_H; //reg84;
    __IO  uint32_t  CORE1_CACHE_BUSY_COUNT_L; //reg88;
    __IO  uint32_t  CORE1_CACHE_BUSY_COUNT_H; //reg8c;
    __IO  uint32_t  RESERVED90;               //reg90;
    __IO  uint32_t  RESERVED94;               //reg94;
    __IO  uint32_t  RESERVED98;               //reg98;
    __IO  uint32_t  RESERVED9c;               //reg9c;
    __IO  uint32_t  CORE0_DRAW_PIXEL_COUNT_L; //rega0;
    __IO  uint32_t  CORE0_DRAW_PIXEL_COUNT_H; //rega4;
    __IO  uint32_t  CORE1_DRAW_PIXEL_COUNT_L; //rega8;
    __IO  uint32_t  CORE1_DRAW_PIXEL_COUNT_H; //regac;
    __IO  uint32_t  RESERVEDb0;               //regb0;
    __IO  uint32_t  RESERVEDb4;               //regb4;
    __IO  uint32_t  MAX_DRAW_CALL_CYCLE;      //regb8;
    __IO  uint32_t  MAX_DRAM_CACHE_REQ_CYCLE; //regbc;
}GPE_REG_TYPE;

typedef struct
{
    uint32_t  RESET_AHMI;
    uint32_t  GPE_START;
    uint32_t  INTERRUPT_ENABLE;
    uint32_t  DRAM_CACHE_READ_TIME_OVER;
    uint32_t  SB_ENDING_NOT_FOUND;
    uint32_t  SB_READ_TIME_OVER;
    uint32_t  DRAWING_DONE;
    uint32_t  ROTATION;
    uint32_t  X_START_TILE;
    uint32_t  X_STOP_TILE;
    uint32_t  Y_START_TILE;
    uint32_t  Y_STOP_TILE;
    uint32_t  MAX_SIZE_OF_SB_BUFFR;
    uint32_t  SB_BASE_ADDR;
    uint32_t  FB_BASE_ADDR;
    uint32_t  INTERRUPT;
    uint32_t  FRAME_HEIGHT;
    uint32_t  FRAME_WIDTH;
    uint32_t  M_DRAW_CALL_CYCLE;
    uint32_t  M_CACHE_REQ_CYCLE;
}GPE_FUN_TYPE;


#define    GPE_REG_BASE_ADDR    ((uint32_t)0x50005000)
#define    GPE_REG              ((GPE_REG_TYPE*)GPE_REG_BASE_ADDR)

void HAL_Set_GPE(GPE_FUN_TYPE* gpe_fun);
void HAL_Initial_GPEReg(void);


#endif /* HAL_GPE_MODULE_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_UART_H__ */
