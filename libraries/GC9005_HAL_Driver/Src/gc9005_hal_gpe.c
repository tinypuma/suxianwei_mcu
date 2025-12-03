/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2023-03-24     mazy         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_GPE_MODULE_ENABLED

extern unsigned int sourcebuffer[];
void HAL_Set_GPE(GPE_FUN_TYPE* gpe_fun)
{
    GPE_REG->CONTROL           = gpe_fun->RESET_AHMI + 0x10000000;
    GPE_REG->INTERRUPT_MASK    =(gpe_fun->INTERRUPT_ENABLE << 31) + (gpe_fun->DRAM_CACHE_READ_TIME_OVER << 3) + (gpe_fun->SB_ENDING_NOT_FOUND << 2) + (gpe_fun->SB_READ_TIME_OVER << 1) + gpe_fun->DRAWING_DONE;
    GPE_REG->OUTPUT_ROTATION   = gpe_fun->ROTATION;
    GPE_REG->DRAW_TILE_BOX     =(gpe_fun->Y_STOP_TILE << 24) + (gpe_fun->X_STOP_TILE << 16) + (gpe_fun->Y_START_TILE << 8) + gpe_fun->X_START_TILE;
    GPE_REG->MAX_ELE_SB        = gpe_fun->MAX_SIZE_OF_SB_BUFFR;
    GPE_REG->SB_BASE_ADDR      = gpe_fun->SB_BASE_ADDR;
    GPE_REG->FB_BASE_ADDR      = gpe_fun->FB_BASE_ADDR;
    GPE_REG->INTERRUPT         = gpe_fun->INTERRUPT;
    GPE_REG->FRAM_SIZE         =(gpe_fun->FRAME_HEIGHT << 16) + gpe_fun->FRAME_WIDTH;
    GPE_REG->OUTPUT_BIT        = 3;
    GPE_REG->START             = gpe_fun->GPE_START;
    GPE_REG->MAX_DRAW_CALL_CYCLE = gpe_fun->M_DRAW_CALL_CYCLE;
    GPE_REG->MAX_DRAM_CACHE_REQ_CYCLE = gpe_fun->M_CACHE_REQ_CYCLE;
};

void HAL_Initial_GPEReg(void)
{
    GPE_FUN_TYPE gpe_fun;

    gpe_fun.RESET_AHMI                = 0x0;
    gpe_fun.INTERRUPT_ENABLE          = 0x0;
    gpe_fun.DRAM_CACHE_READ_TIME_OVER = 0x0;
    gpe_fun.SB_ENDING_NOT_FOUND       = 0x0;
    gpe_fun.SB_READ_TIME_OVER         = 0x0;
    gpe_fun.DRAWING_DONE              = 0x0;
    gpe_fun.ROTATION                  = ANGLE0;
    gpe_fun.X_START_TILE              = 0x0;
    gpe_fun.X_STOP_TILE               = 49;
    gpe_fun.Y_START_TILE              = 0x0;
    gpe_fun.Y_STOP_TILE               = 29;
    gpe_fun.MAX_SIZE_OF_SB_BUFFR      = 280;
    gpe_fun.SB_BASE_ADDR              = 0x20AF0000;
    gpe_fun.FB_BASE_ADDR              = 0x20B00000;
    gpe_fun.INTERRUPT                 = 0x0;
    gpe_fun.FRAME_HEIGHT              = 480;
    gpe_fun.FRAME_WIDTH               = 800;
    gpe_fun.GPE_START                 = 0x1;

    gpe_fun.M_DRAW_CALL_CYCLE         = 0x00000100;
    gpe_fun.M_CACHE_REQ_CYCLE         = 0x00000200;

    HAL_Set_GPE(&gpe_fun);
}

#endif /* HAL_GPE_MODULE_ENABLED */
