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
#include <math.h>
#include "dwc_host/dwc_mipi_dsi_host.h"

#ifdef HAL_MIPI_MODULE_ENABLED

void MIPI_StructInit(MIPI_InitStruct* mipiInitSt)
{
    //mode
    mipiInitSt->isDPIMode = 1;
    mipiInitSt->isColorbarTest = 0;
    mipiInitSt->num_lanes = 4;

    //clock
    mipiInitSt->refClockSel = MIPI_CLK_FROM_DISPLAY_CLK;
    //APB clock
    mipiInitSt->t_apbpclk = 20.833f;           // unit: ns
    //mipi esc clock
    //mipiInitSt->t_txclkesc = 140.0f;           // unit: ns

    //Disp clock
    mipiInitSt->t_dpiclk = 1000.0f / mipiInitSt->f_pixelclk;  // unit: ns
    //dispclk = pixelclk * DISP_MIPI_RATE
    //mipi_datarate = dispclk/prediv*fbdiv/postdiv/2^low_freq (示波器测得mipi速度是mipi_datarate的一半)
    //ui = 1000/mipi_datarate
    mipiInitSt->ui = 1000.0f / (mipiInitSt->f_pixelclk * 8 * (4 / mipiInitSt->num_lanes));  // unit: ns
    //parameters for display timing
    mipiInitSt->t_wholeLine = mipiInitSt->t_dpiclk * (mipiInitSt->displayWidth + mipiInitSt->numLinesHFP + mipiInitSt->numLinesHBP + mipiInitSt->numLinesHSA);  // unit: ns
    mipiInitSt->t_hsa = mipiInitSt->t_dpiclk * mipiInitSt->numLinesHSA;  // unit: ns
    //parameters for display timing (Only for DPI mode)
    mipiInitSt->t_hbp = mipiInitSt->t_dpiclk * mipiInitSt->numLinesHBP;       // unit: ns
    mipiInitSt->t_hact = mipiInitSt->t_dpiclk * mipiInitSt->displayWidth;  // unit: ns
    mipiInitSt->vid_num_chunks = 1;
    //parameters fo non-burst mode
    mipiInitSt->vid_pkt_size = mipiInitSt->displayWidth / mipiInitSt->vid_num_chunks;

    //parameters for controllers
    mipiInitSt->vcid = 0;
    mipiInitSt->color_coding = 5;

    mipiInitSt->byte_per_pixel = 3;    //24bit(RGB) / 8bit(byte) = 3
    mipiInitSt->vid_cmd_mode = 0;      // 0:video, 1:command
    mipiInitSt->vid_mode_type = 0;     // 00: non-burst sync pulses, 01: non-burst sync events, 10 or 11: burst

    //BLLP
    mipiInitSt->blanking_or_null = 0;  // 0:null, 1:blanking
    mipiInitSt->lp_cmd_en = 1;
    mipiInitSt->frame_bta_ack_en = 0;
    mipiInitSt->lp_hfp_en = 1;
    mipiInitSt->lp_hbp_en = 1;
    mipiInitSt->lp_vact_en = 1;
    mipiInitSt->lp_vfp_en = 1;
    mipiInitSt->lp_vbp_en = 1;
    mipiInitSt->lp_vsa_en = 1;
    mipiInitSt->lp_vpg_en = 0;
    mipiInitSt->lp_vpg_orientation = 0;

    //frame format
    mipiInitSt->etop_tx_lp_en = 1;
    mipiInitSt->crc_rx_en = 1;
    mipiInitSt->ecc_rx_en = 1;
    mipiInitSt->bta_en = 1;
    mipiInitSt->etop_rx_en = 1;
    mipiInitSt->etop_tx_en = 1;

    //color bar test parameters
    mipiInitSt->cb_orientation = 0; // 0: vertical, 1:horizontal
    mipiInitSt->cb_mode = 0;        // 0: color bar, 1: BER
}

/* you shoud call RCC_DDRCLKConfig() & RCC_DISPCLKConfig() to give DISP_CLK before use this function to initialize DDR */
void MIPIHostCtrl_InitConfig(MIPI_InitStruct* mipiInitSt)
{
    GC_MIPIHostCtrl->PHY_RSTZ = 0x0;
    GC_MIPIHostCtrl->PWR_UP = 0x0;
    for(int i=0; i<1000; i++) __NOP();

    /*-----------------------------------------------------
    /----   Host Controller reg value calculate ----------/
    -----------------------------------------------------*/

    float       t_lanebyteclk       =   8 * mipiInitSt->ui;
    float       t_txclkesc          =   mipiInitSt->t_txclkesc;
    float       t_whole_line        =   mipiInitSt->t_wholeLine;
    float       t_hsa               =   mipiInitSt->t_hsa;
    float       t_hbp               =   mipiInitSt->t_hbp;
    float       t_hact              =   mipiInitSt->t_hact;

    float vid_null_size_f = (mipiInitSt->t_hact * mipiInitSt->num_lanes / t_lanebyteclk / mipiInitSt->vid_num_chunks)
                             - mipiInitSt->vid_pkt_size * mipiInitSt->byte_per_pixel - 12;
    // null size shall be smaller to avoid speed mismatch between dpi interface & mipi interface, so there is a "-1"
    uint32_t    vid_null_size       =   mipiInitSt->blanking_or_null? 0: (int)round( vid_null_size_f );

    uint32_t    vid_hline_time      =   (int)(round(t_whole_line / t_lanebyteclk));
    uint32_t    vid_hbp_time        =   (int)round(t_hbp / t_lanebyteclk);
    uint32_t    vid_hsa_time        =   (int)round(t_hsa / t_lanebyteclk);
    uint32_t    num_lines_vactive   =   mipiInitSt->displayHeight;

    uint32_t    tx_esc_clk_division =   (int)(t_txclkesc / t_lanebyteclk) & 0xff;

    uint32_t    vid_mode_cfg        =   (mipiInitSt->lp_cmd_en << 15) | (mipiInitSt->frame_bta_ack_en << 14) | (mipiInitSt->lp_hfp_en << 13) |
                                            (mipiInitSt->lp_hbp_en << 12) | (mipiInitSt->lp_vact_en << 11) | (mipiInitSt->lp_vfp_en << 10) |
                                            (mipiInitSt->lp_vbp_en << 9) | (mipiInitSt->lp_vsa_en << 8) | (mipiInitSt->vid_mode_type & 0x3) |
                                            (mipiInitSt->lp_vpg_en << 16) | (mipiInitSt->lp_vpg_orientation << 24);

    uint32_t    package_header_cfg  =   (mipiInitSt->etop_tx_lp_en << 5) | (mipiInitSt->crc_rx_en << 4) | (mipiInitSt->ecc_rx_en << 3) |
                                        (mipiInitSt->bta_en << 2) | (mipiInitSt->etop_rx_en << 1) | (mipiInitSt->etop_tx_en);

    uint32_t    S_LP2HS_CLK         =   0;
    uint32_t    S_LP2HS_DATA        =   0;
    uint32_t    S_HS2LP_CLK         =   0;
    uint32_t    S_HS2LP_DATA        =   0;
    float       OUT_VACT_LPCMD_TIME =   0;
    float       IN_VACT_LPCMD_TIME  =   0;
    uint32_t    OUT_VACT_LPCMD_TIME_I =   0;
    uint32_t    IN_VACT_LPCMD_TIME_I  =   0;


    S_LP2HS_CLK = mipiInitSt->S_TLPX + 2 + mipiInitSt->S_HSTXPRPR + mipiInitSt->S_HSTXZERO_CLK + 5;
    S_HS2LP_CLK = mipiInitSt->S_HSTXTRAIL_CLK + 2 + mipiInitSt->S_HSEXIT;
    S_LP2HS_DATA = mipiInitSt->S_TLPX + 2 + mipiInitSt->S_HSTXPRPR + mipiInitSt->S_HSTXZERO_DATA + 5;
    S_HS2LP_DATA = mipiInitSt->S_HSTXTRAIL_DATA + 2 + mipiInitSt->S_HSEXIT;

    //if(S_LP2HS_CLK > 0x3ff)
    //    printf("Error - Invalid S_LP2HS_CLK: 0x%x, too large for host ctrl",S_LP2HS_CLK);
    //if(S_LP2HS_DATA > 0x3ff)
    //    printf("Error - Invalid S_LP2HS_DATA: 0x%x, too large for host ctrl",S_LP2HS_DATA);
    //if(S_HS2LP_CLK > 0x3ff)
    //    printf("Error - Invalid S_HS2LP_CLK: 0x%x, too large for host ctrl",S_HS2LP_CLK);
    //if(S_HS2LP_DATA > 0x3ff)
    //    printf("Error - Invalid S_HS2LP_DATA: 0x%x, too large for host ctrl",S_HS2LP_DATA);

    if(mipiInitSt->isDPIMode) {
        if(mipiInitSt->vid_mode_type == 0) {
            if( (S_LP2HS_CLK + S_HS2LP_CLK) > (S_LP2HS_DATA + S_HS2LP_DATA) )
                OUT_VACT_LPCMD_TIME = ( (t_whole_line - t_hsa) - (S_LP2HS_CLK + S_HS2LP_CLK) * t_lanebyteclk ) / t_txclkesc - 24;
            else
                OUT_VACT_LPCMD_TIME = ( (t_whole_line - t_hsa) - (S_LP2HS_DATA + S_HS2LP_DATA) * t_lanebyteclk ) / t_txclkesc - 24;
        }
        else {
            if( (S_LP2HS_CLK + S_HS2LP_CLK) > (S_LP2HS_DATA + S_HS2LP_DATA) )
                OUT_VACT_LPCMD_TIME = ( t_whole_line - (24 + S_LP2HS_CLK + S_HS2LP_CLK) * t_lanebyteclk ) / t_txclkesc - 24;
            else
                OUT_VACT_LPCMD_TIME = ( t_whole_line - (24 + S_LP2HS_DATA + S_HS2LP_DATA) * t_lanebyteclk ) / t_txclkesc - 24;
        }

        if(mipiInitSt->vid_mode_type & 0x2 == 2) {
            if( (S_LP2HS_CLK + S_HS2LP_CLK) > (S_LP2HS_DATA + S_HS2LP_DATA) )
                IN_VACT_LPCMD_TIME = ( (t_whole_line - t_hsa - t_hbp - t_hact) - (S_LP2HS_CLK + S_HS2LP_CLK) * t_lanebyteclk ) / t_txclkesc - 24;
            else
            IN_VACT_LPCMD_TIME = ( (t_whole_line - t_hsa - t_hbp - t_hact) - (S_LP2HS_DATA + S_HS2LP_DATA) * t_lanebyteclk ) / t_txclkesc - 24;
        }
        else {
            if( (S_LP2HS_CLK + S_HS2LP_CLK) > (S_LP2HS_DATA + S_HS2LP_DATA) )
                IN_VACT_LPCMD_TIME = ( (t_whole_line - t_hsa - t_hbp - mipiInitSt->vid_pkt_size * mipiInitSt->byte_per_pixel / mipiInitSt->num_lanes / t_lanebyteclk)
                          - (S_LP2HS_CLK + S_HS2LP_CLK) * t_lanebyteclk ) / t_txclkesc - 24;
            else
                IN_VACT_LPCMD_TIME = ( (t_whole_line - t_hsa - t_hbp - mipiInitSt->vid_pkt_size * mipiInitSt->byte_per_pixel / mipiInitSt->num_lanes / t_lanebyteclk)
                          - (S_LP2HS_DATA + S_HS2LP_DATA) * t_lanebyteclk ) / t_txclkesc - 24;
        }

        if(OUT_VACT_LPCMD_TIME < 0)
            OUT_VACT_LPCMD_TIME = 0;

        if(IN_VACT_LPCMD_TIME < 0)
            IN_VACT_LPCMD_TIME = 0;

        OUT_VACT_LPCMD_TIME_I = (int)(OUT_VACT_LPCMD_TIME / 16 / t_txclkesc);
        IN_VACT_LPCMD_TIME_I = (int)(IN_VACT_LPCMD_TIME / 16 / t_txclkesc);

        //if(OUT_VACT_LPCMD_TIME_I > 0xff)
        //    printf("Error - Invalid OUT_VACT_LPCMD_TIME: 0x%x, too large for host ctrl",OUT_VACT_LPCMD_TIME_I);

        //if(IN_VACT_LPCMD_TIME_I > 0xff)
        //    printf("Error - Invalid IN_VACT_LPCMD_TIME: 0x%x, too large for host ctrl",IN_VACT_LPCMD_TIME_I);
    }

    /*-----------------------------------------------------
    /----   Configure MIPI DSI Host Controller  ----------/
    -----------------------------------------------------*/
    GC_MIPIHostCtrl->PHY_IF_CFG             = mipiInitSt->num_lanes-1;
    GC_MIPIHostCtrl->GEN_VCID               = ( (mipiInitSt->vcid & 0xffff) << 16 ) | (mipiInitSt->vcid & 0xffff);
    GC_MIPIHostCtrl->PCKHDL_CFG             = package_header_cfg;
    GC_MIPIHostCtrl->MODE_CFG               = mipiInitSt->vid_cmd_mode;
    GC_MIPIHostCtrl->VID_MODE_CFG           = vid_mode_cfg;

    if(mipiInitSt->isDPIMode) {
        GC_MIPIHostCtrl->DPI_VCID               = mipiInitSt->vcid & 0xffff ;
        GC_MIPIHostCtrl->DPI_COLOR_CODING       = mipiInitSt->color_coding;
        GC_MIPIHostCtrl->DPI_CFG_POL            = 0;
        GC_MIPIHostCtrl->DPI_LP_CMD_TIM         = ( (OUT_VACT_LPCMD_TIME_I & 0xff) << 16 ) | (IN_VACT_LPCMD_TIME_I & 0xff);
        GC_MIPIHostCtrl->VID_PKT_SIZE           = mipiInitSt->vid_pkt_size;
        GC_MIPIHostCtrl->VID_NUM_CHUNKS         = mipiInitSt->vid_num_chunks;
        GC_MIPIHostCtrl->VID_NULL_SIZE          = vid_null_size;
        GC_MIPIHostCtrl->VID_HLINE_TIME         = vid_hline_time;
        GC_MIPIHostCtrl->VID_HSA_TIME           = vid_hsa_time;
        GC_MIPIHostCtrl->VID_HBP_TIME           = vid_hbp_time;
        GC_MIPIHostCtrl->VID_VSA_LINES          = mipiInitSt->numLinesVSA;
        GC_MIPIHostCtrl->VID_VFP_LINES          = mipiInitSt->numLinesVFP;
        GC_MIPIHostCtrl->VID_VBP_LINES          = mipiInitSt->numLinesVBP;
        GC_MIPIHostCtrl->VID_VACTIVE_LINES      = num_lines_vactive;
    }

    GC_MIPIHostCtrl->PHY_RSTZ               = 0xf;
    GC_MIPIHostCtrl->CLKMGR_CFG             = 0x100 | (tx_esc_clk_division & 0xff);
    GC_MIPIHostCtrl->PHY_TMR_LPCLK_CFG      = ( (S_HS2LP_CLK & 0xffff) << 16 ) | (S_LP2HS_CLK & 0xffff);
    GC_MIPIHostCtrl->PHY_TMR_CFG            = ( (S_HS2LP_DATA & 0xffff) << 16 ) | (S_LP2HS_DATA & 0xffff);
    GC_MIPIHostCtrl->AUTO_ULPS_MODE         = 0x00010001;
    GC_MIPIHostCtrl->AUTO_ULPS_ENTRY_DELAY  = (int)(40000000 / t_lanebyteclk); // 40ms
    GC_MIPIHostCtrl->AUTO_ULPS_WAKEUP_TIME  = ( (mipiInitSt->S_TWAKUP & 0xffff) << 16 ) | (tx_esc_clk_division & 0xffff);

    // T_INIT
    for(int i=0; i<35000; i++) __NOP();
    GC_MIPIHostCtrl->PWR_UP = 0x1;
    // 2^15 * UI for initial deskew
//    GC_MIPIHostCtrl->PHY_CAL = 1;
//    for(int i=0; i< 10000; i++) __NOP();
//    GC_MIPIHostCtrl->PHY_CAL = 0;

    // clock lane to HS state
    for(int i=0; i<1000; i++) __NOP();
    GC_MIPIHostCtrl->LPCLK_CTRL = 0x1;
}

static bool MIPIHostCtrl_IsRxPayloadFIFOEmpty(void)
{
    union _0x74 cmd_pkt_status;
    cmd_pkt_status.val = GC_MIPIHostCtrl->CMD_PKT_STATUS;
    return cmd_pkt_status.bits.gen_cmd_rdata_fifo_empty;
}

static bool MIPIHostCtrl_IsBtaReturned(void)
{
    union _0x74 cmd_pkt_status;
    cmd_pkt_status.val = GC_MIPIHostCtrl->CMD_PKT_STATUS;
    return !cmd_pkt_status.bits.gen_cmd_rdcmd_ongoing;
}

static bool MIPIHostCtrl_IsTxPayloadFIFOEmpty(void)
{
    union _0x74 cmd_pkt_status;
    cmd_pkt_status.val = GC_MIPIHostCtrl->CMD_PKT_STATUS;
    return cmd_pkt_status.bits.gen_cmd_wdata_fifo_empty;
}

static bool MIPIHostCtrl_ISTxCmdFIFOEmpty(void)
{
    union _0x74 cmd_pkt_status;
    cmd_pkt_status.val = GC_MIPIHostCtrl->CMD_PKT_STATUS;
    return cmd_pkt_status.bits.gen_cmd_cmd_fifo_empty;
}

void MIPIHostCtrl_SetPacketHeader(u8 vc, u8 type, u8 wc_lsbyte, u8 wc_msbyte)
{
    union _0x6C gen_hdr;
    gen_hdr.bits.gen_dt = type;
    gen_hdr.bits.gen_vc = vc;
    gen_hdr.bits.gen_wc_lsbyte = wc_lsbyte;
    gen_hdr.bits.gen_wc_msbyte = wc_msbyte;
    GC_MIPIHostCtrl->GEN_HDR = gen_hdr.val;
}

int MIPIHostCtrl_WritePackage(uint8_t vc, uint8_t type, const uint8_t *param, uint16_t len)
{
    int i = 0;
    int j = 0;
    uint32_t payload;
    uint8_t wc_lsbyte, wc_msbyte;

    if (vc > 3)
        return -EINVAL;

    /* 1st: for long packet, must config payload first */
    while(!MIPIHostCtrl_IsTxPayloadFIFOEmpty());

    if (len > 2) {
        for (i = 0; i < len; i += j) {
            payload = 0;
            for (j = 0; (j < 4) && ((j + i) < (len)); j++)
                payload |= param[i + j] << (j * 8);

            GC_MIPIHostCtrl->GEN_PLD_DATA = payload;
        }
        wc_lsbyte = len & 0xff;
        wc_msbyte = len >> 8;
    } else {
        wc_lsbyte = (len > 0) ? param[0] : 0;
        wc_msbyte = (len > 1) ? param[1] : 0;
        if(type == GENERIC_LONG_WRITE)
        {
            type = (len > 1) ? GENERIC_SHORT_WRITE_2PARA : GENERIC_SHORT_WRITE_1PARA;
        }
    }

    /* 2nd: then set packet header */
    while(!MIPIHostCtrl_ISTxCmdFIFOEmpty());

    MIPIHostCtrl_SetPacketHeader(vc, type, wc_lsbyte, wc_msbyte);

    return 0;
}

int MIPIHostCtrl_ReadPackage(uint8_t vc, uint8_t type,
            uint8_t msb_byte, uint8_t lsb_byte,
            uint8_t *buffer, uint8_t bytes_to_read)
{
    int i;
    int count = 0;
    uint32_t temp;

    if (vc > 3)
        return -EINVAL;

    /* 1st: send read command to peripheral */
    while(!MIPIHostCtrl_ISTxCmdFIFOEmpty());

    MIPIHostCtrl_SetPacketHeader(vc, type, lsb_byte, msb_byte);

    /* 2nd: wait peripheral response completed */
    while(!MIPIHostCtrl_IsBtaReturned());

    /* 3rd: get data from rx payload fifo */
    while(MIPIHostCtrl_IsRxPayloadFIFOEmpty());

    for (i = 0; i < 100; i++) {
        temp = GC_MIPIHostCtrl->GEN_PLD_DATA;

        if (count < bytes_to_read)
            buffer[count++] = temp & 0xff;
        if (count < bytes_to_read)
            buffer[count++] = (temp >> 8) & 0xff;
        if (count < bytes_to_read)
            buffer[count++] = (temp >> 16) & 0xff;
        if (count < bytes_to_read)
            buffer[count++] = (temp >> 24) & 0xff;

        if (MIPIHostCtrl_IsRxPayloadFIFOEmpty())
            return count;
    }
}


#endif
