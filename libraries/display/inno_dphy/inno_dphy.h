/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2023-07-05     huyt       the first version
 */
#ifndef _INNO_DPHY_H_
#define _INNO_DPHY_H_

#include <gc90xx_hal_def.h>

#ifdef __cplusplus
 extern "C" {
#endif

#define DPHY_BASE_ADDR              0x40108400UL
#define LVDS_CTRL_BASE_ADDR         0x50001000UL
enum DPHY_PLL_Mode
{
    DPHY_PLL_LVDS,  //00-Configure PLL to LVDS mode
    DPHY_PLL_MIPI,  //01: Configure PLL to MIPI mode
};
enum DPHY_WORK_Mode
{
    DPHY_WORK_MIPI = 0x1,   //2’b001: DPHY work in MIPI mode
    DPHY_WORK_LVDS = 0x2,   //2’b010: DPHY work in LVDS mode
    DPHY_WORK_TTL = 0x4,    //2’b100: DPHY work in TTL mode
};
enum DPHY_OUTPUT_CLK
{
    DPHY_CLK_FORMAT0,           //b00: format 0
    DPHY_CLK_FORMAT1,           //b01: format 1
    DPHY_CLK_SERIAL_DDR,        //b10: serial ddr clock
    DPHY_CLK_SERIAL_DDR_INVERT, //b11: serial ddr clock after invert
};
enum DPHY_CLK_OUTPUT_FMT_SEL
{
    /* b00: Output clock is ‘1111000’
     * b01: Output clock is ‘0111100’
     * b10: Output clock is ‘0011110’
     * b11: Output clock is ‘0001111’
     * */
    DPHY_CLK_OUT_F0_1111000 = 0x0,
    DPHY_CLK_OUT_F0_0111100 = 0x1,
    DPHY_CLK_OUT_F0_0011110 = 0x2,
    DPHY_CLK_OUT_F0_0001111 = 0x3,
    /* b00: Output clock is ‘1000111’
     * b01: Output clock is ‘1100011’
     * b10: Output clock is ‘1110001’
     * b11: Output clock is ‘1111000’
     * */
    DPHY_CLK_OUT_F1_1000111 = 0x0,
    DPHY_CLK_OUT_F1_1100011 = 0x1,
    DPHY_CLK_OUT_F1_1110001 = 0x2,
    DPHY_CLK_OUT_F1_1111000 = 0x3,
};
struct LVDS_Channel_Config
{
    /* DPHY function mode select
     * 2’b100: DPHY work in TTL mode
     * 2’b010: DPHY work in LVDS mode
     * 2’b001: DPHY work in MIPI mode
     * @ref enum DPHY_WORK_Mode
     * */
    unsigned int dphy_func_mode_sel     : 3;
    unsigned int data_polarity_invert   : 1;
    unsigned int channel_swap           : 1;
    /* b00: format 0
     * b01: format 1
     * b10: serial ddr clock
     * b11: serial ddr clock after invert
     * @ref enum DPHY_OUTPUT_CLK
     * */
    unsigned int output_clock           : 2;//1
    /* enum DPHY_CLK_OUTPUT_FMT_SEL */
    unsigned int clk_output_format0     : 2;//b10
    /* enum DPHY_CLK_OUTPUT_FMT_SEL */
    unsigned int clk_output_format1     : 2;//b00
    unsigned int                        : 21;
};
enum DPHY_Channel
{
    DPHY_Channel0 = 0x1,
    DPHY_Channel1 = 0x2,
    DPHY_ChannelDual = 0x3,
};
enum DPHY_Lane
{
    DPHY_DATA_Lane0,
    DPHY_DATA_Lane1,
    DPHY_DATA_Lane2,
    DPHY_DATA_Lane3,
    DPHY_CLOCK_Lane,
};

typedef struct _INNO_DPHY_Init
{
    unsigned int dphy_base_addr;
    unsigned int host_base_addr;
    unsigned int lvds_ctrl_base_addr;
    unsigned int data_base_addr;
    void(*msp_init_callback)(struct _INNO_DPHY_Init* config);
    struct LVDS_Channel_Config ch0;
    struct LVDS_Channel_Config ch1;
    struct
    {
        unsigned int pll_mode_sel           : 2;/* This parameter can be a value of @ref enum DPHY_PLL_Mode  */
        unsigned int clk_in_sel             : 1;// 0-display clk out  1-HSE-24MHz
        unsigned int dual_lvds              : 1;// 0-display clk out  1-HSE-24MHz
        /* PLL Mode LVDS：
         *    lowfre_en = 1:
         *       clock_out = clock_in / prediv * fbdiv / (postdiv*2) / 7
         *    lowfre_en = 0:
         *       clock_out = clock_in / prediv * fbdiv / 7
         * PLL Mode MIPI：
         *    lowfre_en = 1:
         *       clock_out = clock_in / prediv * fbdiv / (postdiv*2)
         *    lowfre_en = 0:
         *       clock_out = clock_in / prediv * fbdiv
         * */
        unsigned int prediv                 : 5;//1
        unsigned int fbdiv                  : 9;//0x00e
        unsigned int postdiv                : 5;//1
        unsigned int lowfre_en              : 1;//1
        unsigned int                        : 8;
    };
    /** clock */
    unsigned int apb_clk; //Hz
    unsigned int disp_clk;//Hz
    unsigned int dphy_clk;//1/ui/1000

    /* UI is equal to 1/(2*fh) */
    float ui;           // unit: ns
    float t_txclkesc;   // unit: ns
    enum DPHY_Channel ch;
    void *priv;// for user
}INNO_DPHY_InitTypedef;

typedef struct
{
    volatile       uint32_t Reg00;          //offset 0x800
    volatile       uint32_t Reg01;          //offset 0x804
    volatile const uint32_t Reg02;          //offset 0x808
    union _DOHY_Analog_03
    {
        volatile uint32_t value;        //offset 0x80c
        struct{
            uint32_t reg_prediv     : 5;
            uint32_t reg_fbdiv_bit8 : 1;
            uint32_t                : 2;
            uint32_t                : 24;
        }bits;
    }Reg03;
    union _DOHY_Analog_04
    {
        volatile uint32_t value;        //offset 0x810
        struct{
            uint32_t reg_fbdiv_bit7_0 : 8;
            uint32_t                  : 24;
        }bits;
    }Reg04;
    volatile uint32_t Reg05;          //offset 0x814
    volatile uint32_t Reg06;          //offset 0x818
    volatile uint32_t Reg07;          //offset 0x81c
    union _DOHY_Analog_08
    {
        volatile uint32_t value;        //offset 0x820
        struct{
            uint32_t Data_lanes_Vod_range : 4;
            uint32_t                      : 1;
            uint32_t lowfre_en            : 1;
            uint32_t                      : 1;
            uint32_t Pre_emphasis_en      : 1;
            uint32_t                      : 24;
        }bits;
    }Reg08;
    volatile const uint32_t Reg09;          //offset 0x824
    volatile const uint32_t Reg0a;          //offset 0x828
    volatile       uint32_t Reg0b;          //offset 0x82c
    volatile const uint32_t Reg0c;          //offset 0x830
    volatile const uint32_t Reg0d;          //offset 0x834
    volatile const uint32_t Reg0e;          //offset 0x838
    volatile const uint32_t Reg0f;          //offset 0x83c
    volatile const uint32_t Reg10;          //offset 0x840
    volatile       uint32_t Reg11;          //offset 0x844
    volatile const uint32_t Reg12;          //offset 0x848
    volatile const uint32_t Reg13;          //offset 0x84c
    volatile const uint32_t Reg14;          //offset 0x850
    volatile const uint32_t Reg15;          //offset 0x854
    volatile const uint32_t Reg16;          //offset 0x858
    volatile const uint32_t Reg17;          //offset 0x85c
    volatile const uint32_t Reg18;          //offset 0x860
    volatile const uint32_t Reg19;          //offset 0x864
    volatile const uint32_t Reg1a;          //offset 0x868
    volatile const uint32_t Reg1b;          //offset 0x86c
    volatile const uint32_t Reg1c;          //offset 0x870
    volatile const uint32_t Reg1d;          //offset 0x874
    union _DOHY_Analog_1E
    {
        volatile uint32_t value;        //offset 0x878
        struct{
            /* Integer value programmed into post divider(default=00001) */
            uint32_t reg_postdiv    : 5;
            /* 00: Configure PLL to LVDS mode
             * 01: Configure PLL to MIPI mode
             * */
            uint32_t pll_mode_sel   : 2;
            uint32_t                : 25;
        }bits;
    }Reg1e;
    const uint32_t reserved0;      //reserved
}INNO_DPHY_Analog_TypeDef;

typedef struct
{
    volatile uint32_t Reg00;          //offset 0x880
    volatile uint32_t Reg01;          //offset 0x884
    const    uint32_t reserved0[30];  //reserved
}INNO_DPHY_Digital_TypeDef;

typedef struct
{
    volatile       uint32_t Reg00;          //offset 0x-00
    volatile const uint32_t Reg01;          //offset 0x-04
    volatile const uint32_t Reg02;          //offset 0x-08
    volatile       uint32_t Reg03;          //offset 0x-0c
    volatile const uint32_t Reg04;          //offset 0x-10
    volatile       uint32_t Reg05;          //offset 0x-14
    volatile       uint32_t Reg06;          //offset 0x-18
    volatile       uint32_t Reg07;          //offset 0x-1c
    volatile       uint32_t Reg08;          //offset 0x-20
    volatile       uint32_t Reg09;          //offset 0x-24
    volatile       uint32_t Reg0a;          //offset 0x-28
    volatile       uint32_t Reg0b;          //offset 0x-2c
    volatile       uint32_t Reg0c;          //offset 0x-30
    volatile const uint32_t Reg0d;          //offset 0x-34
    volatile const uint32_t Reg0e;          //offset 0x-38
    volatile const uint32_t Reg0f;          //offset 0x-3c
    volatile       uint32_t Reg10;          //offset 0x-40
    volatile       uint32_t Reg11;          //offset 0x-44
    volatile       uint32_t Reg12;          //offset 0x-48
    volatile const uint32_t Reg13;          //offset 0x-4c
    volatile const uint32_t Reg14;          //offset 0x-50
    volatile const uint32_t Reg15;          //offset 0x-54
    volatile const uint32_t Reg16;          //offset 0x-58
    volatile const uint32_t Reg17;          //offset 0x-5c
    volatile const uint32_t Reg18;          //offset 0x-60
    volatile       uint32_t Reg19;          //offset 0x-64
             const uint32_t reserved0[6];   //reserved
}INNO_DPHY_CLOCKLane_TypeDef;
typedef INNO_DPHY_CLOCKLane_TypeDef INNO_DPHY_DATALane_TypeDef;

typedef struct
{
    volatile uint32_t Reg00;          //offset 0x-00
    volatile uint32_t Reg01;          //offset 0x-04
    union _DOHY_Channel_02
    {
        volatile uint32_t value;        //offset 0x-08
        struct{
            /* Select LVDS output clock
             * 2’b00: format 0
             * 2’b01: format 1
             * 2’b10: serial ddr clock
             * 2’b11: serial ddr clock after invert
             *  */
            volatile uint32_t output_clk_sel     : 2;
            /* Shift the LVDS output clock in relation to the data, Clock Lane1, format 1
             * 2’b00: Output clock is ‘1000111’
             * 2’b01: Output clock is ‘1100011’
             * 2’b10: Output clock is ‘1110001’
             * 2’b11: Output clock is ‘1111000’
             *  */
            volatile uint32_t clk_output_format1 : 2;
            /* Shift the LVDS output clock in relation to the data, Clock Lane1, format 0
             * 2’b00: Output clock is ‘1111000’
             * 2’b01: Output clock is ‘0111100’
             * 2’b10: Output clock is ‘0011110’
             * 2’b11: Output clock is ‘0001111’
             *  */
            volatile uint32_t clk_output_format0 : 2;
                     uint32_t                    : 26;
        }bits;
    }Reg02;
    union _DOHY_Channel_03
    {
        volatile uint32_t value;        //offset 0x-0c
        struct{
            /* 2’b100: DPHY work in TTL mode
             * 2’b010: DPHY work in LVDS mode
             * 2’b001: DPHY work in MIPI mode
             *  */
            volatile uint32_t dphy_func_mode_sel : 3;
                     uint32_t                    : 1;
            /* LVDS Channel swap
             * 1’d0: Normal mode
             * 1’d1: lvds_ch0 and lvds_ch1 swap
             * */
            volatile uint32_t channel_swap       : 1;
                     uint32_t                    : 1;
            /* LVDS data polarity invert
             * 1’d0: Not invert
             * 1’d1: P/N swap in lvds_mode
             * */
            volatile uint32_t data_polarity_invert : 1;
                     uint32_t                      : 25;
        }bits;
    }Reg03;
    volatile       uint32_t Reg04;          //offset 0x-10
    volatile const uint32_t Reg05;          //offset 0x-14
    volatile const uint32_t Reg06;          //offset 0x-18
    volatile const uint32_t Reg07;          //offset 0x-1c
    volatile const uint32_t Reg08;          //offset 0x-20
    volatile const uint32_t Reg09;          //offset 0x-24
    volatile const uint32_t Reg0a;          //offset 0x-28
    union _DOHY_Channel_0b
    {
        volatile uint32_t value;        //offset 0x-2c
        struct{
                     uint32_t               : 2;
            volatile uint32_t PLL_power_off : 1;
            volatile uint32_t Clock_lane_en : 1;
            volatile uint32_t Data_lane3_en : 1;
            volatile uint32_t Data_lane2_en : 1;
            volatile uint32_t Data_lane1_en : 1;
            volatile uint32_t Data_lane0_en : 1;
                     uint32_t               : 24;
        }bits;
    }Reg0b;
    //volatile       uint32_t Reg0b;          //offset 0x-2c
             const uint32_t reserved0[20];  //reserved
}INNO_DPHY_LVDSLane_TypeDef;

typedef struct
{
    union __DPHY_MODE
    {
        volatile uint32_t value;  //offset 0x400
        struct
        {
            volatile uint32_t G0_TTL    : 1;
            volatile uint32_t G1_TTL    : 1;
            volatile uint32_t LVDS      : 1;
            volatile uint32_t CLK_SEL   : 1;
            volatile uint32_t TURENDIS  : 1;
            volatile uint32_t TXSTOP    : 1;
            volatile uint32_t FORCERX   : 1;
            uint32_t                    : 25;
        }bits;
    }mode;
    const uint32_t              reserved0[255]; //reserved

    INNO_DPHY_Analog_TypeDef    analog;  //offset 0x800, analog registers
    INNO_DPHY_Digital_TypeDef   digital; //offset 0x880, digital registers

    INNO_DPHY_CLOCKLane_TypeDef clock;   //offset 0x900
    INNO_DPHY_DATALane_TypeDef  lane0;   //offset 0x980
    INNO_DPHY_DATALane_TypeDef  lane1;   //offset 0xa00
    INNO_DPHY_DATALane_TypeDef  lane2;   //offset 0xa80
    INNO_DPHY_DATALane_TypeDef  lane3;   //offset 0xb00

    INNO_DPHY_LVDSLane_TypeDef  channel0;   //offset 0xb80
    const uint32_t              reserved1[224];//reserved
    INNO_DPHY_LVDSLane_TypeDef  channel1;   //offset 0xf80
}INNO_DPHY_TypeDef;

typedef struct
{
    union __LVDS_CTRL
    {
        volatile uint32_t value;
        struct
        {
            volatile uint32_t lvds_mode     : 1;
            volatile uint32_t hs_vs_en      : 1;
            volatile uint32_t transfer_inv  : 1;
            volatile uint32_t dual_lvds     : 1;
            uint32_t                        : 28;
        }bits;
    }CR;
}LVDS_Ctrl_TypeDef;
void HAL_DPHY_MspInit(INNO_DPHY_InitTypedef* config);

int inno_dphy_struct_init(INNO_DPHY_InitTypedef* config, enum DPHY_PLL_Mode pll_mode);
void inno_dphy_init(INNO_DPHY_InitTypedef* config);
void inno_dphy_init_ttl(uint32_t dphy_base_addr, enum DPHY_Channel ch);
void inno_dphy_line_ctrl(uint32_t dphy_base_addr, enum DPHY_Channel ch, enum DPHY_Lane lane, bool en);
uint32_t inno_dphy_get_mode(uint32_t dphy_base_addr, enum DPHY_Channel ch);

#ifdef __cplusplus
}
#endif
#endif /* _INNO_DPHY_H_ */
