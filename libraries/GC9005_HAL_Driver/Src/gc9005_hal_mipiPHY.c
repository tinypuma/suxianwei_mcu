/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-07-22     huyt         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_MIPI_MODULE_ENABLED

/* you shoud call RCC_DDRCLKConfig() & RCC_DISPCLKConfig() to give DISP_CLK before use this function to initialize DDR */
int MIPIPHY_InitConfig(MIPI_InitStruct* mipi_init)
{
    uint8_t postDiv = 0;
    if(mipi_init->f_pixelclk < 24)
    {
        postDiv = 8;
    }
    else if(mipi_init->f_pixelclk <= 44)
    {
        postDiv = 4;
    }
    else if(mipi_init->f_pixelclk <= 92)
    {
        postDiv = 2;
    }
    else if(mipi_init->f_pixelclk <= 132)
    {
        postDiv = 1;
    }
    else
    {
        return -1; //parameter error
    }

    mipi_init->t_txclkesc = (4 / mipi_init->num_lanes) * (20 / postDiv) * 8 * mipi_init->ui;

    uint16_t fbDiv = 32 * postDiv;
    uint8_t  lowFreqDiv = 1;

    if(mipi_init->num_lanes == 2)
    {
        //assert_param(postDiv != 1);
        if(postDiv == 1) return -1;
        postDiv >>= 1;
    }

    if(mipi_init->num_lanes == 1)
    {
        //assert_param((postDiv == 4) || (postDiv == 8));
        if((postDiv == 1) || (postDiv == 2)) return -1;
        postDiv >>= 2;  // = postDiv / 4
    }

    /*-----------------------------------------------------
    /----     MIPI DSI DPHY reg value calculate ----------/
    -----------------------------------------------------*/
    float       t_lanebyteclk       =   8 * mipi_init->ui;        // unit: ns/byte
    float       t_txclkesc          =   mipi_init->t_txclkesc;
    float       t_apbpclk           =   mipi_init->t_apbpclk;
    float       dr                  =   1000 / mipi_init->ui; // data rate, unit: Mbps

    uint32_t    dphy_pll_prediv     =   mipi_init->refClockSel ? 3 : 3;
    uint32_t    dphy_pll_fbdiv      =   mipi_init->refClockSel ? fbDiv : fbDiv;

    uint32_t    S_TLPX              =   0;
    uint32_t    S_HSTXPRPR          =   0;
    uint32_t    S_HSTXZERO_CLK      =   0;
    uint32_t    S_HSTXZERO_DATA     =   0;
    uint32_t    S_HSTXTRAIL         =   0;
    uint32_t    S_HSEXIT            =   (int)(100/t_lanebyteclk) + 1;   // 100ns
    uint32_t    S_HSTCLKPOST        =   0;
    uint32_t    S_TWAKUP            =   (int)(1000000/t_apbpclk) + 1;   // 1ms
    uint32_t    S_HSTCLKPRE         =   1;                              // 8*UI
    uint32_t    S_TTAGO             =   0;
    uint32_t    S_TTASURE           =   0;
    uint32_t    S_TTAWAIT           =   0x32;                          // 50 * t_txclkesc

    /* PHY mode control */
    GC_MIPIPHY->phy_mode_ctrl = mipi_init->refClockSel? 0x8 : 0x0;

    /* PHY PLL config */
    GC_MIPIPHY->analog.Reg03 = (dphy_pll_prediv & 0x1f) | ( ( dphy_pll_fbdiv & 0x100) >> 3);
    GC_MIPIPHY->analog.Reg1e = (1 << 5) | postDiv;
    GC_MIPIPHY->analog.Reg08 = (lowFreqDiv << 5) | 0x4d;
    GC_MIPIPHY->analog.Reg04 = dphy_pll_fbdiv & 0xff;
    GC_MIPIPHY->analog.Reg01 = 0xe4;

    uint32_t tmpRegValue;
    tmpRegValue = GC_MIPIPHY->analog.Reg03;
    tmpRegValue = GC_MIPIPHY->analog.Reg04;
    tmpRegValue = GC_MIPIPHY->analog.Reg01;

    if(mipi_init->num_lanes == 1)
        GC_MIPIPHY->analog.Reg00 = 0x45;
    else if(mipi_init->num_lanes == 2)
        GC_MIPIPHY->analog.Reg00 = 0x4d;
    else if(mipi_init->num_lanes == 3)
        GC_MIPIPHY->analog.Reg00 = 0x5d;
    else
        GC_MIPIPHY->analog.Reg00 = 0x7d;

    GC_MIPIPHY->analog.Reg01 = 0xe0;

    /* Digital reset */
    GC_MIPIPHY->digital.Reg00 = 0x1e;
    GC_MIPIPHY->digital.Reg00 = 0x1f;

    while(GC_MIPIHostCtrl->PHY_STATUS & 0x1 == 0);

    GC_MIPIPHY->clock.Reg05 |= (1 << 7);
    GC_MIPIPHY->lane0.Reg05 |= (1 << 7);
    GC_MIPIPHY->lane1.Reg05 |= (1 << 7);
    GC_MIPIPHY->lane2.Reg05 |= (1 << 7);
    GC_MIPIPHY->lane3.Reg05 |= (1 << 7);

    S_TLPX = (int)(t_txclkesc / t_lanebyteclk) + 1 - 2;
//    if(dr > 1400 && dr <= 1600)
//        S_TLPX = 0x0d;
//    else if(dr > 1200)
//        S_TLPX = 0x09;
//    else if(dr > 1000)
//        S_TLPX = 0x06;
//    else if(dr > 600)
//        S_TLPX = 0x05;
//    else if(dr > 300)
//        S_TLPX = 0x07;
//    else
//        S_TLPX = 0x02;

    GC_MIPIPHY->clock.Reg06 = S_TLPX;
    GC_MIPIPHY->lane0.Reg06 = S_TLPX;
    GC_MIPIPHY->lane1.Reg06 = S_TLPX;
    GC_MIPIPHY->lane2.Reg06 = S_TLPX;
    GC_MIPIPHY->lane3.Reg06 = S_TLPX;
    mipi_init->S_TLPX = S_TLPX;

    /** S_HSTXPRPR in [40ns+4*UI, 85ns+6*UI] */
    if(dr > 1400 && dr <= 1600)
        S_HSTXPRPR = 0x0c;
    else if(dr > 1000)
        S_HSTXPRPR = 0x08;
    else if(dr > 800)
        S_HSTXPRPR = 0x40;
    else if(dr > 700)
        S_HSTXPRPR = 0x70;
    else if(dr > 600)
        S_HSTXPRPR = 0x7c;
    else if(dr > 500)
        S_HSTXPRPR = 0x7e;
    else
        S_HSTXPRPR = 0x7f;

    GC_MIPIPHY->clock.Reg07 = S_HSTXPRPR;
    GC_MIPIPHY->lane0.Reg07 = S_HSTXPRPR;
    GC_MIPIPHY->lane1.Reg07 = S_HSTXPRPR;
    GC_MIPIPHY->lane2.Reg07 = S_HSTXPRPR;
    GC_MIPIPHY->lane3.Reg07 = S_HSTXPRPR;
    mipi_init-> S_HSTXPRPR = S_HSTXPRPR;

    /** S_HSTXPRPR + S_HSTXZERO >= 300ns */
    // for clock lane
    if(dr > 1400 && dr <= 1600)
        S_HSTXZERO_CLK = 0x36;
    else if(dr > 1000)
        S_HSTXZERO_CLK = 0x32;
    else if(dr > 800)
        S_HSTXZERO_CLK = 0x20;
    else if(dr > 700)
        S_HSTXZERO_CLK = 0x1f;
    else if(dr > 600)
        S_HSTXZERO_CLK = 0x1e;
    else if(dr > 500)
        S_HSTXZERO_CLK = 0x1d;
    else if(dr > 400)
        S_HSTXZERO_CLK = 0x1b;
    else if(dr > 300)
        S_HSTXZERO_CLK = 0x19;
    else if(dr > 250)
        S_HSTXZERO_CLK = 0x18;
    else if(dr > 150)
        S_HSTXZERO_CLK = 0x17;
    else
        S_HSTXZERO_CLK = 0x16;

    GC_MIPIPHY->clock.Reg08 = 0x80 | S_HSTXZERO_CLK;
    mipi_init-> S_HSTXZERO_CLK = S_HSTXZERO_CLK;

    // for data lane
    if(dr > 1400 && dr <= 1600)
        S_HSTXZERO_DATA = 0x0e;
    else if(dr > 1000)
        S_HSTXZERO_DATA = 0x14;
    else if(dr > 700)
        S_HSTXZERO_DATA = 0x09;
    else if(dr > 500)
        S_HSTXZERO_DATA = 0x08;
    else if(dr > 300)
        S_HSTXZERO_DATA = 0x07;
    else if(dr > 250)
        S_HSTXZERO_DATA = 0x06;
    else if(dr > 200)
        S_HSTXZERO_DATA = 0x05;
    else if(dr > 150)
        S_HSTXZERO_DATA = 0x04;
    else if(dr > 110)
        S_HSTXZERO_DATA = 0x03;
    else
        S_HSTXZERO_DATA = 0x02;

    GC_MIPIPHY->lane0.Reg08 = 0x80 | S_HSTXZERO_DATA;
    GC_MIPIPHY->lane1.Reg08 = 0x80 | S_HSTXZERO_DATA;
    GC_MIPIPHY->lane2.Reg08 = 0x80 | S_HSTXZERO_DATA;
    GC_MIPIPHY->lane3.Reg08 = 0x80 | S_HSTXZERO_DATA;
    mipi_init-> S_HSTXZERO_DATA = S_HSTXZERO_DATA;

    /** S_HSTXTRAIL >= 60ns */
    if(dr > 1000 && dr <= 1600)
        S_HSTXTRAIL = 0x0f;
    else if(dr > 600)
        S_HSTXTRAIL = 0x30;
    else if(dr > 500)
        S_HSTXTRAIL = 0x10;
    else if(dr > 400)
        S_HSTXTRAIL = 0x08;
    else if(dr > 200)
        S_HSTXTRAIL = 0x01;
    else
        S_HSTXTRAIL = 0x02;

    GC_MIPIPHY->clock.Reg09 = S_HSTXTRAIL;
    mipi_init->S_HSTXTRAIL_CLK = S_HSTXTRAIL;
    GC_MIPIPHY->lane0.Reg09 = S_HSTXTRAIL;
    GC_MIPIPHY->lane1.Reg09 = S_HSTXTRAIL;
    GC_MIPIPHY->lane2.Reg09 = S_HSTXTRAIL;
    GC_MIPIPHY->lane3.Reg09 = S_HSTXTRAIL;
    mipi_init->S_HSTXTRAIL_DATA = S_HSTXTRAIL;

    /** S_HSEXIT >= 100ns */
    //if(S_HSEXIT > 0x1f)
    //    printf("Error - Invalid S_HSEXIT: 0x%x, too large for INNO DPHY", S_HSEXIT);

    GC_MIPIPHY->clock.Reg0a = S_HSEXIT & 0x1f;
    GC_MIPIPHY->lane0.Reg0a = S_HSEXIT & 0x1f;
    GC_MIPIPHY->lane1.Reg0a = S_HSEXIT & 0x1f;
    GC_MIPIPHY->lane2.Reg0a = S_HSEXIT & 0x1f;
    GC_MIPIPHY->lane3.Reg0a = S_HSEXIT & 0x1f;
    mipi_init-> S_HSEXIT = S_HSEXIT;

    /** S_HSTCLKPOST >= 60ns+52*UI */
    if(dr > 1200 && dr <= 1600)
        S_HSTCLKPOST = 0x12;
    else if(dr > 700)
        S_HSTCLKPOST = 0x0a;
    else if(dr > 500)
        S_HSTCLKPOST = 0x09;
    else if(dr > 300)
        S_HSTCLKPOST = 0x08;
    else
        S_HSTCLKPOST = 0x0c;

    /** S_TWAKUP >= 1ms */
    //if(S_TWAKUP > 0x3ff)
    //    printf("Error - Invalid S_TWAKUP: 0x%x, too large for INNO DPHY",S_TWAKUP);
    mipi_init->S_TWAKUP = S_TWAKUP;

    GC_MIPIPHY->clock.Reg0b = ( (S_TWAKUP & 0x300) >> 2 ) | (S_HSTCLKPOST& 0x1f);
    GC_MIPIPHY->lane0.Reg0b = ( (S_TWAKUP & 0x300) >> 2 ) | (S_HSTCLKPOST& 0x1f);
    GC_MIPIPHY->lane1.Reg0b = ( (S_TWAKUP & 0x300) >> 2 ) | (S_HSTCLKPOST& 0x1f);
    GC_MIPIPHY->lane2.Reg0b = ( (S_TWAKUP & 0x300) >> 2 ) | (S_HSTCLKPOST& 0x1f);
    GC_MIPIPHY->lane3.Reg0b = ( (S_TWAKUP & 0x300) >> 2 ) | (S_HSTCLKPOST& 0x1f);

    GC_MIPIPHY->clock.Reg0c = S_TWAKUP & 0xff;
    GC_MIPIPHY->lane0.Reg0c = S_TWAKUP & 0xff;
    GC_MIPIPHY->lane1.Reg0c = S_TWAKUP & 0xff;
    GC_MIPIPHY->lane2.Reg0c = S_TWAKUP & 0xff;
    GC_MIPIPHY->lane3.Reg0c = S_TWAKUP & 0xff;

    /** S_TTAGO = 4 * TLPX */
    S_TTAGO = (int)( (S_TLPX + 2)* 4 * (t_lanebyteclk / t_txclkesc) );

    //if(S_TTAGO > 0x3f)
    //    printf("Error - Invalid S_TTAGO: 0x%x, too large for INNO DPHY",S_TTAGO);

    GC_MIPIPHY->clock.Reg10 = 0x40 | S_TTAGO;
    GC_MIPIPHY->lane0.Reg10 = 0x40 | S_TTAGO;
    GC_MIPIPHY->lane1.Reg10 = 0x40 | S_TTAGO;
    GC_MIPIPHY->lane2.Reg10 = 0x40 | S_TTAGO;
    GC_MIPIPHY->lane3.Reg10 = 0x40 | S_TTAGO;

    /** S_TTASURE in [TLPX, 2*TLPX] */
    S_TTASURE = (int) ( (S_TLPX + 2)* 1.5 * (t_lanebyteclk / t_txclkesc) );
    //if(S_TTASURE > 0x3f)
    //    printf("Error - Invalid S_TTASURE: 0x%x, too large for INNO DPHY",S_TTASURE);

    GC_MIPIPHY->clock.Reg11 = S_TTASURE;
    GC_MIPIPHY->lane0.Reg11 = S_TTASURE;
    GC_MIPIPHY->lane1.Reg11 = S_TTASURE;
    GC_MIPIPHY->lane2.Reg11 = S_TTASURE;
    GC_MIPIPHY->lane3.Reg11 = S_TTASURE;

    /** S_TTAWAIT */
    GC_MIPIPHY->clock.Reg12 = 0xc0 | S_TTAWAIT;
    GC_MIPIPHY->lane0.Reg12 = 0xc0 | S_TTAWAIT;
    GC_MIPIPHY->lane1.Reg12 = 0xc0 | S_TTAWAIT;
    GC_MIPIPHY->lane2.Reg12 = 0xc0 | S_TTAWAIT;
    GC_MIPIPHY->lane3.Reg12 = 0xc0 | S_TTAWAIT;

    /** S_HSTCLKPRE = 8*UI */
    GC_MIPIPHY->clock.Reg19 = S_HSTCLKPRE;
    GC_MIPIPHY->lane0.Reg19 = S_HSTCLKPRE;
    GC_MIPIPHY->lane1.Reg19 = S_HSTCLKPRE;
    GC_MIPIPHY->lane2.Reg19 = S_HSTCLKPRE;
    GC_MIPIPHY->lane3.Reg19 = S_HSTCLKPRE;
}

#endif
