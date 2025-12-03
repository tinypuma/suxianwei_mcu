/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 * Innosilicon D-PHY
 * Change Logs:
 * Date           Author       Notes
 * 2023-07-05     huyt       the first version
 */
#include <inno_dphy/inno_dphy.h>
#include <dwc_host/dwc_mipi_dsi_host.h>

__WEAK void HAL_DPHY_MspInit(INNO_DPHY_InitTypedef* config)
{

}
int inno_dphy_struct_init(INNO_DPHY_InitTypedef* config, enum DPHY_PLL_Mode pll_mode)
{
    if(config == NULL)
    {
        return -1;
    }
    config->dphy_base_addr = DPHY_BASE_ADDR;
    config->host_base_addr = MIPI_HOST_BASE;
    config->lvds_ctrl_base_addr = LVDS_CTRL_BASE_ADDR;
    config->msp_init_callback = HAL_DPHY_MspInit;
    config->pll_mode_sel = pll_mode;
    if(config->pll_mode_sel == DPHY_PLL_LVDS)
    {
        /*
         * lowfre_en = 1:
         *      clock_out = clock_in / prediv * fbdiv / (postdiv*2) / 7
         * lowfre_en = 0:
         *      clock_out = clock_in / prediv * fbdiv / 7
         * if clock_in = 40MHz, clock_out = 40/1*14/(1*2)/7 = 40MHz
         * */
        config->dual_lvds = 1;
        config->clk_in_sel = 0;
        config->prediv = 1;
        config->fbdiv = 14;//0x00E
        config->postdiv = 1;//0x01
        config->lowfre_en = 1;//0x01
        config->ch0.dphy_func_mode_sel = DPHY_WORK_LVDS;
        config->ch1.dphy_func_mode_sel = DPHY_WORK_LVDS;
        config->ch0.data_polarity_invert = 0;
        config->ch1.data_polarity_invert = 0;
        config->ch0.channel_swap = 0;
        config->ch1.channel_swap = 0;
        // Output clock is ‘1100011’
        config->ch0.clk_output_format1 = DPHY_CLK_OUT_F1_1100011;
        config->ch1.clk_output_format1 = DPHY_CLK_OUT_F1_1100011;
        // Output clock is ‘0011110’
        config->ch0.clk_output_format0 = DPHY_CLK_OUT_F0_0011110;
        config->ch1.clk_output_format0 = DPHY_CLK_OUT_F0_0011110;
        // default select format 0
        config->ch0.output_clock = DPHY_CLK_FORMAT0;
        config->ch1.output_clock = DPHY_CLK_FORMAT0;
        config->ch = DPHY_ChannelDual;
    }
    else if(config->pll_mode_sel == DPHY_PLL_MIPI){
        /*
         * lowfre_en = 1:
         *      clock_out = clock_in / prediv * fbdiv / (postdiv*2)
         * lowfre_en = 0:
         *      clock_out = clock_in / prediv * fbdiv
         * if clock_in = 24MHz, clock_out = 24/1*80/(2*2) = 480MHz
         * if clock_in = 40MHz, clock_out = 40/1*80/(2*2) = 480MHz
         * */
        config->dual_lvds = 0;
        config->clk_in_sel = 0;
        config->prediv = 1;
        config->fbdiv = 80;//0x00E
        config->postdiv = 3;//0x01
        config->lowfre_en = 1;//0x01
        config->ch0.dphy_func_mode_sel = DPHY_WORK_MIPI;
        config->ch0.data_polarity_invert = 1;
        config->ch1.data_polarity_invert = 1;
        config->ch0.channel_swap = 0;
        config->ch1.channel_swap = 0;
        // Output clock is ‘1100011’
        config->ch0.clk_output_format1 = DPHY_CLK_OUT_F1_1100011;
        config->ch1.clk_output_format1 = DPHY_CLK_OUT_F1_1100011;
        // Output clock is ‘0011110’
        config->ch0.clk_output_format0 = DPHY_CLK_OUT_F0_0011110;
        config->ch1.clk_output_format0 = DPHY_CLK_OUT_F0_0011110;
        // default select format 0
        config->ch0.output_clock = DPHY_CLK_FORMAT0;
        config->ch1.output_clock = DPHY_CLK_FORMAT0;
        config->ch = DPHY_Channel0;
    }
    config->apb_clk = 48000000;
    config->disp_clk = 40000000;
    config->dphy_clk = 20000000;
    return 0;
}
static void inno_config_reg06_HS_Tlpx(INNO_DPHY_TypeDef *inno_dphy, float ui)
{
    uint32_t tempreg = 0;
    float data_rate = 1000 / ui;    // data rate, unit: Mbps
    /* value_HS_Tlpx = int'(t_txclkesc/t_lanebyteclk)+1-2; */
    if(data_rate > 1400 && data_rate <= 1600)
        tempreg = 0x0d;
    else if(data_rate > 1200)
        tempreg = 0x09;
    else if(data_rate > 1000)
        tempreg = 0x06;
    else if(data_rate > 600)
        tempreg = 0x05;
    else if(data_rate > 300)
        tempreg = 0x03;
    else
        tempreg = 0x02;
    inno_dphy->clock.Reg06 = tempreg;
    inno_dphy->lane0.Reg06 = tempreg;
    inno_dphy->lane1.Reg06 = tempreg;
    inno_dphy->lane2.Reg06 = tempreg;
    inno_dphy->lane3.Reg06 = tempreg;
}
static void inno_config_reg07_HS_Ths_prepare(INNO_DPHY_TypeDef *inno_dphy, float ui)
{
    uint32_t tempreg = 0;
    float data_rate = 1000 / ui;    // data rate, unit: Mbps
    /* tempreg in [40ns+4*UI, 85ns+6*UI] */
    if(data_rate > 1400 && data_rate <= 1600)
        tempreg = 0x0c;
    else if(data_rate > 1000)
        tempreg = 0x08;
    else if(data_rate > 800)
        tempreg = 0x40;
    else if(data_rate > 700)
        tempreg = 0x70;
    else if(data_rate > 600)
        tempreg = 0x7c;
    else if(data_rate > 500)
        tempreg = 0x7e;
    else
        tempreg = 0x7f;
    inno_dphy->clock.Reg07 = tempreg;
    inno_dphy->lane0.Reg07 = tempreg;
    inno_dphy->lane1.Reg07 = tempreg;
    inno_dphy->lane2.Reg07 = tempreg;
    inno_dphy->lane3.Reg07 = tempreg;
}
static void inno_config_reg08_HS_Ths_zero(INNO_DPHY_TypeDef *inno_dphy, float ui)
{
    uint32_t tempreg = 0;
    float data_rate = 1000 / ui;    // data rate, unit: Mbps
    /** S_HSTXPRPR + S_HSTXZERO >= 300ns */
    // for clock lane
    if(data_rate > 1400 && data_rate <= 1600)
        tempreg = 0x36;
    else if(data_rate > 1000)
        tempreg = 0x32;
    else if(data_rate > 800)
        tempreg = 0x20;
    else if(data_rate > 700)
        tempreg = 0x1f;
    else if(data_rate > 600)
        tempreg = 0x1e;
    else if(data_rate > 500)
        tempreg = 0x1d;
    else if(data_rate > 400)
        tempreg = 0x1b;
    else if(data_rate > 300)
        tempreg = 0x19;
    else if(data_rate > 250)
        tempreg = 0x18;
    else if(data_rate > 150)
        tempreg = 0x17;
    else
        tempreg = 0x16;
    inno_dphy->clock.Reg08 = 0x80 | tempreg;

    // for data lane
    if(data_rate > 1400 && data_rate <= 1600)
        tempreg = 0x0e;
    else if(data_rate > 1000)
        tempreg = 0x14;
    else if(data_rate > 700)
        tempreg = 0x09;
    else if(data_rate > 500)
        tempreg = 0x08;
    else if(data_rate > 300)
        tempreg = 0x07;
    else if(data_rate > 250)
        tempreg = 0x06;
    else if(data_rate > 200)
        tempreg = 0x05;
    else if(data_rate > 150)
        tempreg = 0x04;
    else if(data_rate > 110)
        tempreg = 0x03;
    else
        tempreg = 0x02;

    inno_dphy->lane0.Reg08 = 0x80 | tempreg;
    inno_dphy->lane1.Reg08 = 0x80 | tempreg;
    inno_dphy->lane2.Reg08 = 0x80 | tempreg;
    inno_dphy->lane3.Reg08 = 0x80 | tempreg;
}
static void inno_config_reg09_HS_Ths_trail(INNO_DPHY_TypeDef *inno_dphy, float ui)
{
    uint32_t tempreg = 0;
    float data_rate = 1000 / ui;    // data rate, unit: Mbps
    /** tempreg >= 60ns */
    if(data_rate > 1000 && data_rate <= 1600)
        tempreg = 0x0f;
    else if(data_rate > 600)
        tempreg = 0x30;
    else if(data_rate > 500)
        tempreg = 0x10;
    else if(data_rate > 400)
        tempreg = 0x08;
    else if(data_rate > 200)
        tempreg = 0x04;
    else
        tempreg = 0x02;

    inno_dphy->clock.Reg09 = tempreg;
    inno_dphy->lane0.Reg09 = tempreg;
    inno_dphy->lane1.Reg09 = tempreg;
    inno_dphy->lane2.Reg09 = tempreg;
    inno_dphy->lane3.Reg09 = tempreg;
}
static void inno_config_reg0a_HS_Ths_trail(INNO_DPHY_TypeDef *inno_dphy, float ui)
{
    uint32_t tempreg = 0;
    float data_rate = 1000 / ui;    // data rate, unit: Mbps
    float t_lanebyteclk = 8 * ui;   // unit: ns/byte
    tempreg = (uint32_t)((100 / t_lanebyteclk) + 1);    // 100ns
    inno_dphy->clock.Reg0a = tempreg & 0x1f;
    inno_dphy->lane0.Reg0a = tempreg & 0x1f;
    inno_dphy->lane1.Reg0a = tempreg & 0x1f;
    inno_dphy->lane2.Reg0a = tempreg & 0x1f;
    inno_dphy->lane3.Reg0a = tempreg & 0x1f;
}
static void inno_config_reg0b_HS_Tclk_post(INNO_DPHY_TypeDef *inno_dphy, float ui, float t_apbclk)
{
    uint32_t tempreg = 0;
    uint32_t value_HS_Twakup = (uint32_t)((1000000/t_apbclk) + 1);   // 1ms
    float data_rate = 1000 / ui;    // data rate, unit: Mbps
    /** tempreg >= 60ns+52*UI */
    if(data_rate > 1200 && data_rate <= 1600)
        tempreg = 0x12;
    else if(data_rate > 700)
        tempreg = 0x0a;
    else if(data_rate > 500)
        tempreg = 0x09;
    else if(data_rate > 300)
        tempreg = 0x08;
    else
        tempreg = 0x0c;

    /** value_HS_Twakup >= 1ms */
    inno_dphy->clock.Reg0b = ((value_HS_Twakup & 0x300) >> 2 ) | (tempreg & 0x1f);
    inno_dphy->lane0.Reg0b = ((value_HS_Twakup & 0x300) >> 2 ) | (tempreg & 0x1f);
    inno_dphy->lane1.Reg0b = ((value_HS_Twakup & 0x300) >> 2 ) | (tempreg & 0x1f);
    inno_dphy->lane2.Reg0b = ((value_HS_Twakup & 0x300) >> 2 ) | (tempreg & 0x1f);
    inno_dphy->lane3.Reg0b = ((value_HS_Twakup & 0x300) >> 2 ) | (tempreg & 0x1f);

    inno_dphy->clock.Reg0c = value_HS_Twakup & 0xff;
    inno_dphy->lane0.Reg0c = value_HS_Twakup & 0xff;
    inno_dphy->lane1.Reg0c = value_HS_Twakup & 0xff;
    inno_dphy->lane2.Reg0c = value_HS_Twakup & 0xff;
    inno_dphy->lane3.Reg0c = value_HS_Twakup & 0xff;
}
void inno_dphy_init(INNO_DPHY_InitTypedef* config)
{
    uint32_t tempreg = 0;
    INNO_DPHY_TypeDef *inno_dphy = (INNO_DPHY_TypeDef *)config->dphy_base_addr;
    struct dsi_reg *reg = (struct dsi_reg *)config->host_base_addr;
    LVDS_Ctrl_TypeDef *lvds_ctrl = (LVDS_Ctrl_TypeDef *)config->lvds_ctrl_base_addr;

    config->ui = 1/config->dphy_clk*1000;   // unit: ns
    float t_lanebyteclk = 8.0 / config->ui; // unit: ns/byte
    float t_txclkesc = config->t_txclkesc;  // unit: ns
    float t_apbclk = 1/config->apb_clk*1000;// unit: ns
    float data_rate = 1000 / config->ui;    // data rate, unit: Mbps

    uint32_t S_HSEXIT = (uint32_t)(100/t_lanebyteclk) + 1;  // 100ns
    uint32_t S_TWAKUP = (uint32_t)(1000000/t_apbclk) + 1;   // 1ms

    //lvds projection vesa mode,hs vs en
    tempreg = lvds_ctrl->CR.value;
    ((union __LVDS_CTRL *)&tempreg)->bits.hs_vs_en = 1;
    ((union __LVDS_CTRL *)&tempreg)->bits.dual_lvds = config->dual_lvds;
    lvds_ctrl->CR.value = tempreg;
	
    if(config->msp_init_callback == 0)
    {
        config->msp_init_callback = HAL_DPHY_MspInit;
    }
    // Display Clock
    config->msp_init_callback(config);

    //mode
    tempreg = inno_dphy->mode.value;
    ((union __DPHY_MODE *)&tempreg)->bits.LVDS = 1;
    ((union __DPHY_MODE *)&tempreg)->bits.CLK_SEL = config->clk_in_sel;
    ((union __DPHY_MODE *)&tempreg)->bits.G0_TTL = (config->ch0.dphy_func_mode_sel == DPHY_WORK_TTL);
    ((union __DPHY_MODE *)&tempreg)->bits.G1_TTL = (config->ch1.dphy_func_mode_sel == DPHY_WORK_TTL);
    inno_dphy->mode.value = tempreg;

    // Enable PLL and LDO
    inno_dphy->analog.Reg01 = 0xe4;
    // Enable all lanes on analog part, enable power work, bandgap power on
    inno_dphy->analog.Reg00 = 0x7d;
    // Configure PREDIV/FBDIV config->fbdiv = 0x10e;
    tempreg = inno_dphy->analog.Reg03.value;
    ((union _DOHY_Analog_03 *)&tempreg)->bits.reg_prediv = config->prediv;
    ((union _DOHY_Analog_03 *)&tempreg)->bits.reg_fbdiv_bit8 = ((config->fbdiv & 0x100) >> 8);
    inno_dphy->analog.Reg03.value = tempreg;

    tempreg = inno_dphy->analog.Reg04.value;
    ((union _DOHY_Analog_04 *)&tempreg)->bits.reg_fbdiv_bit7_0 = (config->fbdiv & 0xFF);
    inno_dphy->analog.Reg04.value = tempreg;

    // Set lowfre_en reg
    tempreg = inno_dphy->analog.Reg08.value;
    ((union _DOHY_Analog_08 *)&tempreg)->bits.lowfre_en = config->lowfre_en;
    inno_dphy->analog.Reg08.value = tempreg;
    // Set pll_mode_sel reg and reg_postdiv
    tempreg = inno_dphy->analog.Reg1e.value;
    ((union _DOHY_Analog_1E *)&tempreg)->bits.pll_mode_sel = config->pll_mode_sel;
    ((union _DOHY_Analog_1E *)&tempreg)->bits.reg_postdiv = config->postdiv;
    inno_dphy->analog.Reg1e.value = tempreg;
    // Reset analog
    inno_dphy->analog.Reg01 = 0xe0;

    for(int i = 0; i < 20000; i++)
    {
        __NOP();
    }

    // Reset digital
    inno_dphy->digital.Reg00 = 0x1e;
    inno_dphy->digital.Reg00 = 0x1f;

    for(int i = 0; i < 20000; i++)
    {
        __NOP();
    }

    if(config->pll_mode_sel == DPHY_PLL_LVDS)
    {
        // (optional) Select lsb mode, default msb mode
        // Enable LVDS digital logic.
        // Enable LVDS analog driver
        if((config->ch & DPHY_Channel0) == DPHY_Channel0)
        {
            inno_dphy->channel0.Reg00 = 0x44;
            inno_dphy->channel0.Reg01 = 0x92;
            inno_dphy->channel0.Reg0b.value = 0xf8;
            // P/N swap in lvds_mode DPHY, and work in LVDS mode
            tempreg = inno_dphy->channel0.Reg03.value;
            ((union _DOHY_Channel_03 *)&tempreg)->bits.dphy_func_mode_sel = config->ch0.dphy_func_mode_sel;
            ((union _DOHY_Channel_03 *)&tempreg)->bits.data_polarity_invert = config->ch0.data_polarity_invert;
            ((union _DOHY_Channel_03 *)&tempreg)->bits.channel_swap = config->ch0.channel_swap;
            inno_dphy->channel0.Reg03.value = tempreg;
            // P/N swap in lvds_mode DPHY, and work in LVDS mode
            tempreg = inno_dphy->channel0.Reg02.value;
            ((union _DOHY_Channel_02 *)&tempreg)->bits.output_clk_sel = config->ch0.output_clock;
            ((union _DOHY_Channel_02 *)&tempreg)->bits.clk_output_format1 = config->ch0.clk_output_format1;
            ((union _DOHY_Channel_02 *)&tempreg)->bits.clk_output_format0 = config->ch0.clk_output_format0;
            inno_dphy->channel0.Reg02.value = tempreg;
        }
        if((config->ch & DPHY_Channel1) == DPHY_Channel1)
        {
            inno_dphy->channel1.Reg00 = 0x44;
            inno_dphy->channel1.Reg01 = 0x92;
            inno_dphy->channel1.Reg0b.value = 0xf8;
            // P/N swap in lvds_mode DPHY, and work in LVDS mode
            tempreg = inno_dphy->channel1.Reg03.value;
            ((union _DOHY_Channel_03 *)&tempreg)->bits.dphy_func_mode_sel = config->ch1.dphy_func_mode_sel;
            ((union _DOHY_Channel_03 *)&tempreg)->bits.data_polarity_invert = config->ch1.data_polarity_invert;
            ((union _DOHY_Channel_03 *)&tempreg)->bits.channel_swap = config->ch1.channel_swap;
            inno_dphy->channel1.Reg03.value = tempreg;
            // P/N swap in lvds_mode DPHY, and work in LVDS mode
            tempreg = inno_dphy->channel1.Reg02.value;
            ((union _DOHY_Channel_02 *)&tempreg)->bits.output_clk_sel = config->ch1.output_clock;
            ((union _DOHY_Channel_02 *)&tempreg)->bits.clk_output_format1 = config->ch1.clk_output_format1;
            ((union _DOHY_Channel_02 *)&tempreg)->bits.clk_output_format0 = config->ch1.clk_output_format0;
            inno_dphy->channel1.Reg02.value = tempreg;
        }
    }
    else if(config->pll_mode_sel == DPHY_PLL_MIPI)
    {
        tempreg = inno_dphy->channel0.Reg03.value;
        ((union _DOHY_Channel_03 *)&tempreg)->bits.dphy_func_mode_sel = DPHY_WORK_MIPI;
        inno_dphy->channel0.Reg03.value = tempreg;
    }
    // Wait some interval until PLL locked
    union _0xB0 phy_status;
    do
    {
        phy_status.val = read32(&reg->PHY_STATUS);
    }while(phy_status.bits.phy_lock == 0);
}
void inno_dphy_init_ttl(uint32_t dphy_base_addr, enum DPHY_Channel ch)
{
    uint32_t tempreg = 0;
    INNO_DPHY_TypeDef *inno_dphy = (INNO_DPHY_TypeDef *)dphy_base_addr;
    union _DOHY_Channel_0b reg0b;

    if((ch & DPHY_Channel0) == DPHY_Channel0)
    {
        // Select TTL mode
        inno_dphy->channel0.Reg03.value = 0x04;
        // Enable analog driver
        reg0b.value = inno_dphy->channel0.Reg0b.value;
        reg0b.bits.PLL_power_off = 1;
        inno_dphy->channel0.Reg0b.value = reg0b.value;
    }
    if((ch & DPHY_Channel1) == DPHY_Channel1)
    {
        // Select TTL mode
        inno_dphy->channel1.Reg03.value = 0x04;
        // Enable analog driver
        reg0b.value = inno_dphy->channel1.Reg0b.value;
        reg0b.bits.PLL_power_off = 1;
        inno_dphy->channel1.Reg0b.value = reg0b.value;
    }
    // Run in TTL mode
    tempreg = inno_dphy->mode.value;
    if((ch & DPHY_Channel0) == DPHY_Channel0)
    {
        ((union __DPHY_MODE *)&tempreg)->bits.G0_TTL = 1;
    }
    if((ch & DPHY_Channel1) == DPHY_Channel1)
    {
        ((union __DPHY_MODE *)&tempreg)->bits.G1_TTL = 1;
    }
    if(inno_dphy->channel0.Reg03.bits.dphy_func_mode_sel == 0x2 &&
       inno_dphy->channel1.Reg03.bits.dphy_func_mode_sel == 0x2)
    {
        ((union __DPHY_MODE *)&tempreg)->bits.LVDS = 1;
        ((union __DPHY_MODE *)&tempreg)->bits.FORCERX = 0;
    } else if(inno_dphy->channel0.Reg03.bits.dphy_func_mode_sel != 0x2 &&
            inno_dphy->channel1.Reg03.bits.dphy_func_mode_sel != 0x2){
        ((union __DPHY_MODE *)&tempreg)->bits.LVDS = 0;
        ((union __DPHY_MODE *)&tempreg)->bits.FORCERX = 0;
    } else {
        ((union __DPHY_MODE *)&tempreg)->bits.LVDS = 0;
        ((union __DPHY_MODE *)&tempreg)->bits.FORCERX = 1;
    }
    inno_dphy->mode.value = tempreg;
}

void inno_dphy_line_ctrl(uint32_t dphy_base_addr, enum DPHY_Channel ch, enum DPHY_Lane lane, bool en)
{
    INNO_DPHY_TypeDef *inno_dphy = (INNO_DPHY_TypeDef *)dphy_base_addr;
    union _DOHY_Channel_0b reg0b;
    if((ch & DPHY_Channel0) == DPHY_Channel0)
    {
        reg0b.value = inno_dphy->channel0.Reg0b.value;
        switch (lane) {
        case DPHY_DATA_Lane0:
            reg0b.bits.Data_lane0_en = (en ? 1 : 0);
            break;
        case DPHY_DATA_Lane1:
            reg0b.bits.Data_lane1_en = (en ? 1 : 0);
            break;
        case DPHY_DATA_Lane2:
            reg0b.bits.Data_lane2_en = (en ? 1 : 0);
            break;
        case DPHY_DATA_Lane3:
            reg0b.bits.Data_lane3_en = (en ? 1 : 0);
            break;
        case DPHY_CLOCK_Lane:
            reg0b.bits.Clock_lane_en = (en ? 1 : 0);
            break;
        default:
            break;
        }
        inno_dphy->channel0.Reg0b.value = reg0b.value;
    }
    if((ch & DPHY_Channel1) == DPHY_Channel1)
    {
        reg0b.value = inno_dphy->channel1.Reg0b.value;
        switch (lane) {
        case DPHY_DATA_Lane0:
            reg0b.bits.Data_lane0_en = (en ? 1 : 0);
            break;
        case DPHY_DATA_Lane1:
            reg0b.bits.Data_lane1_en = (en ? 1 : 0);
            break;
        case DPHY_DATA_Lane2:
            reg0b.bits.Data_lane2_en = (en ? 1 : 0);
            break;
        case DPHY_DATA_Lane3:
            reg0b.bits.Data_lane3_en = (en ? 1 : 0);
            break;
        case DPHY_CLOCK_Lane:
            reg0b.bits.Clock_lane_en = (en ? 1 : 0);
            break;
        default:
            break;
        }
        inno_dphy->channel1.Reg0b.value = reg0b.value;
    }
}

/**
* @brief  Get MIPI config status. MIPI has 2 groups.
* @param  dphy_base_addr: base addr of D-PHY.
* @param  group: 0-Get Group 0 config mode.
*                1-Get Group 1 config mode
* @retval
*         Group 0 can be configured as:
*            0: GPIO mode
*            1: LVDS mode
*            2: MIPI mode
*         Group 1 can be configured as:
*            0: GPIO mode
*            1: LVDS mode
*/
uint32_t inno_dphy_get_mode(uint32_t dphy_base_addr, enum DPHY_Channel ch)
{
    uint32_t mode;
    uint32_t mode_group0;
    uint32_t mode_group1;
    uint32_t lvds;

    INNO_DPHY_TypeDef *inno_dphy = (INNO_DPHY_TypeDef *)dphy_base_addr;

    mode = inno_dphy->mode.value;
    if(((union __DPHY_MODE *)&mode)->bits.G0_TTL != 0)
        mode_group0 = 1;
    else
        mode_group0 = 0;

    if(((union __DPHY_MODE *)&mode)->bits.G1_TTL != 0)
        mode_group1 = 1;
    else
        mode_group1 =0;

    if(((union __DPHY_MODE *)&mode)->bits.LVDS != 0)
        lvds = 1;
    else
        lvds = 0;

    if(ch == DPHY_Channel0)
    {
        if(mode_group0)
            return 0;//TTL
        else if(lvds)
            return 1;//LVDS
        else
            return 2;//MIPI
    }
    else if(ch == DPHY_Channel1)
    {
        if(mode_group1)
            return 0;//TTL
        else
            return 1;//LVDS
    }
    return 0;
}








