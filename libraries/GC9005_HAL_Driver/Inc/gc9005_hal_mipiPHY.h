/**
  ******************************************************************************
  * @file    gc9005_hal_mipiPHY.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-11-23
  * @brief   This file contains all the functions prototypes for the mipi
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_MIPIPHY_H__
#define __GC9005_HAL_MIPIPHY_H__

#ifdef __cplusplus
 extern "C" {
#endif
/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_MIPI_MODULE_ENABLED

 typedef enum
 {
     MIPI_CLK_FROM_DISPLAY_CLK = 0,
     MIPI_CLK_FROM_CLK_24M
 } MIPI_CLK_SOURCE;

typedef struct
{
    /* mode */
    uint8_t     isDPIMode;
    uint8_t     isColorbarTest;
    uint8_t     num_lanes;

    uint32_t    f_pixelclk;  //unit: MHZ

    /* clock */
    uint8_t     refClockSel;
    float       t_apbpclk;          // unit: ns
    float       t_dpiclk;          // unit: ns
    float       ui;                 // unit: ns
    float       t_txclkesc;         // unit: ns

    /* parameters for display timing */
    float       t_wholeLine;        // unit: us
    float       t_hsa;              // unit: us
    /* parameters for display timing (Only for DPI mode) */
    float       t_hbp;              // unit: us
    float       t_hact;             // unit: us
    uint32_t    displayWidth;       // unit: pixel
    uint32_t    displayHeight;      // unit: pixel
    uint32_t    numLinesHBP;        // unit: hline
    uint32_t    numLinesHFP;        // unit: hline
    uint32_t    numLinesHSA;        // unit: hline
    uint32_t    numLinesVBP;        // unit: hline
    uint32_t    numLinesVFP;        // unit: hline
    uint32_t    numLinesVSA;        // unit: hline

    /* parameters fo non-burst mode */
    uint32_t    vid_pkt_size;
    uint32_t    vid_num_chunks;

    /* parameters for controllers */
    uint32_t    vcid;
    uint32_t    color_coding;
    uint32_t    byte_per_pixel;
    uint8_t     vid_cmd_mode; // 0:video, 1:command
    uint8_t     vid_mode_type; // 00: non-burst sync pulses, 01: non-burst sync events, 10 or 11: burst

    /* BLLP */
    uint8_t     blanking_or_null; // 0:null, 1:blanking
    uint8_t     lp_cmd_en;
    uint8_t     frame_bta_ack_en;
    uint8_t     lp_hfp_en;
    uint8_t     lp_hbp_en;
    uint8_t     lp_vact_en;
    uint8_t     lp_vfp_en;
    uint8_t     lp_vbp_en;
    uint8_t     lp_vsa_en;
    uint8_t     lp_vpg_en;
    uint8_t     lp_vpg_orientation;

    /* frame format */
    uint8_t     etop_tx_lp_en;
    uint8_t     crc_rx_en;
    uint8_t     ecc_rx_en;
    uint8_t     bta_en;
    uint8_t     etop_rx_en;
    uint8_t     etop_tx_en;

    /* color bar test parameters */
    uint8_t     cb_orientation; // 0: vertical, 1:horizontal
    uint8_t     cb_mode; // 0: color bar, 1: BER

    /* save parameter for PHYi, don't change them */
    uint32_t    S_TLPX;
    uint32_t    S_HSTXPRPR;
    uint32_t    S_HSTXZERO_CLK;
    uint32_t    S_HSTXZERO_DATA;
    uint32_t    S_HSTXTRAIL_CLK;
    uint32_t    S_HSTXTRAIL_DATA;
    uint32_t    S_HSEXIT;
    uint32_t    S_TWAKUP;

}MIPI_InitStruct;
typedef struct
{
    __IO            uint32_t Reg00;             //offset 0x800
    __IO            uint32_t Reg01;             //offset 0x804
    __IO    const   uint32_t Reg02;             //offset 0x808
    __IO            uint32_t Reg03;             //offset 0x80c
    __IO            uint32_t Reg04;             //offset 0x810
    __IO            uint32_t Reg05;             //offset 0x814
    __IO            uint32_t Reg06;             //offset 0x818
    __IO            uint32_t Reg07;             //offset 0x81c
    __IO            uint32_t Reg08;             //offset 0x820
    __IO    const   uint32_t Reg09;             //offset 0x824
    __IO    const   uint32_t Reg0a;             //offset 0x828
    __IO            uint32_t Reg0b;             //offset 0x82c
    __IO    const   uint32_t Reg0c;             //offset 0x830
    __IO    const   uint32_t Reg0d;             //offset 0x834
    __IO    const   uint32_t Reg0e;             //offset 0x838
    __IO    const   uint32_t Reg0f;             //offset 0x83c
    __IO    const   uint32_t Reg10;             //offset 0x840
    __IO            uint32_t Reg11;             //offset 0x844
    __IO    const   uint32_t Reg12;             //offset 0x848
    __IO    const   uint32_t Reg13;             //offset 0x84c
    __IO    const   uint32_t Reg14;             //offset 0x850
    __IO    const   uint32_t Reg15;             //offset 0x854
    __IO    const   uint32_t Reg16;             //offset 0x858
    __IO    const   uint32_t Reg17;             //offset 0x85c
    __IO    const   uint32_t Reg18;             //offset 0x860
    __IO    const   uint32_t Reg19;             //offset 0x864
    __IO    const   uint32_t Reg1a;             //offset 0x868
    __IO    const   uint32_t Reg1b;             //offset 0x86c
    __IO    const   uint32_t Reg1c;             //offset 0x870
    __IO    const   uint32_t Reg1d;             //offset 0x874
    __IO            uint32_t Reg1e;             //offset 0x878
            const   uint32_t reserved0;         //reserved
}MIPIPHY_AnalogRegisters_TypeDef;

typedef struct
{
    __IO            uint32_t Reg00;             //offset 0x880
    __IO            uint32_t Reg01;             //offset 0x884
            const   uint32_t reserved0[30];    //reserved
}MIPIPHY_DigitalRegisters_TypeDef;

typedef struct
{
    __IO            uint32_t Reg00;             //offset 0x-00
    __IO    const   uint32_t Reg01;             //offset 0x-04
    __IO    const   uint32_t Reg02;             //offset 0x-08
    __IO    const   uint32_t Reg03;             //offset 0x-0c
    __IO    const   uint32_t Reg04;             //offset 0x-10
    __IO            uint32_t Reg05;             //offset 0x-14
    __IO            uint32_t Reg06;             //offset 0x-18
    __IO            uint32_t Reg07;             //offset 0x-1c
    __IO            uint32_t Reg08;             //offset 0x-20
    __IO            uint32_t Reg09;             //offset 0x-24
    __IO            uint32_t Reg0a;             //offset 0x-28
    __IO            uint32_t Reg0b;             //offset 0x-2c
    __IO            uint32_t Reg0c;             //offset 0x-30
    __IO    const   uint32_t Reg0d;             //offset 0x-34
    __IO    const   uint32_t Reg0e;             //offset 0x-38
    __IO    const   uint32_t Reg0f;             //offset 0x-3c
    __IO            uint32_t Reg10;             //offset 0x-40
    __IO            uint32_t Reg11;             //offset 0x-44
    __IO            uint32_t Reg12;             //offset 0x-48
    __IO    const   uint32_t Reg13;             //offset 0x-4c
    __IO    const   uint32_t Reg14;             //offset 0x-50
    __IO    const   uint32_t Reg15;             //offset 0x-54
    __IO    const   uint32_t Reg16;             //offset 0x-58
    __IO    const   uint32_t Reg17;             //offset 0x-5c
    __IO    const   uint32_t Reg18;             //offset 0x-60
    __IO            uint32_t Reg19;             //offset 0x-64
            const   uint32_t reserved0[6];     //reserved
}MIPIPHY_LaneRegisters_TypeDef;

typedef struct
{
    __IO            uint32_t Reg00;             //offset 0x-00
    __IO            uint32_t Reg01;             //offset 0x-04
    __IO            uint32_t Reg02;             //offset 0x-08
    __IO            uint32_t Reg03;             //offset 0x-0c
    __IO            uint32_t Reg04;             //offset 0x-10
    __IO    const   uint32_t Reg05;             //offset 0x-14
    __IO    const   uint32_t Reg06;             //offset 0x-18
    __IO    const   uint32_t Reg07;             //offset 0x-1c
    __IO    const   uint32_t Reg08;             //offset 0x-20
    __IO    const   uint32_t Reg09;             //offset 0x-24
    __IO    const   uint32_t Reg0a;             //offset 0x-28
    __IO            uint32_t Reg0b;             //offset 0x-2c
            const   uint32_t reserved0[20];     //reserved
}MIPIPHY_LVDSLaneRegisters_TypeDef;

typedef struct
{
    __IO            uint32_t phy_mode_ctrl;     //offset 0x400
            const   uint32_t reserved0[255];   //reserved

    MIPIPHY_AnalogRegisters_TypeDef         analog;  //offset 0x800, analog registers

    MIPIPHY_DigitalRegisters_TypeDef        digital; //offset 0x880, digital registers

    MIPIPHY_LaneRegisters_TypeDef           clock;   //offset 0x900
    MIPIPHY_LaneRegisters_TypeDef           lane0;   //offset 0x980
    MIPIPHY_LaneRegisters_TypeDef           lane1;   //offset 0xa00
    MIPIPHY_LaneRegisters_TypeDef           lane2;   //offset 0xa80
    MIPIPHY_LaneRegisters_TypeDef           lane3;   //offset 0xb00

    MIPIPHY_LVDSLaneRegisters_TypeDef       channel0;   //offset 0xb80
            const   uint32_t reserved1[224];            //reserved
    MIPIPHY_LVDSLaneRegisters_TypeDef       channel1;   //offset 0xf80
}MIPIPHY_TypeDef;

#define GC_MIPIPHY ((MIPIPHY_TypeDef*)(0x40108400))

int MIPIPHY_InitConfig(MIPI_InitStruct* mipi_init);

#endif /* HAL_MIPI_MODULE_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_MIPIPHY_H__ */
