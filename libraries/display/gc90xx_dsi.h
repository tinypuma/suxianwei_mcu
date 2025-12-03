/*
 *Copyright (C) 2018 Spreadtrum Communications Inc.
 *
 *This software is licensed under the terms of the GNU General Public
 *License version 2, as published by the Free Software Foundation, and
 *may be copied, distributed, and modified under those terms.
 *
 *This program is distributed in the hope that it will be useful,
 *but WITHOUT ANY WARRANTY; without even the implied warranty of
 *MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *GNU General Public License for more details.
 */

#ifndef __SPRD_DSI_H__
#define __SPRD_DSI_H__
#ifdef cplusplus
extern C{
#endif

#include "disp_lib.h"
#include "osal/osal_dsi.h"
#include "video.h"
#include <inno_dphy/inno_dphy.h>


#define pr_info     osal_printf
#define pr_err      osal_printf

#define DSI_INT_STS_NEED_SOFT_RESET	BIT(0)
#define DSI_INT_STS_NEED_HARD_RESET	BIT(1)



enum dsi_work_mode {
	DSI_MODE_CMD = 0,
	DSI_MODE_VIDEO
};

enum video_burst_mode {
	VIDEO_NON_BURST_WITH_SYNC_PULSES = 0,
	VIDEO_NON_BURST_WITH_SYNC_EVENTS,
	VIDEO_BURST_WITH_SYNC_PULSES
};

enum dsi_color_coding {
	COLOR_CODE_16BIT_CONFIG1	=  0,
	COLOR_CODE_16BIT_CONFIG2	=  1,
	COLOR_CODE_16BIT_CONFIG3	=  2,
	COLOR_CODE_18BIT_CONFIG1	=  3,
	COLOR_CODE_18BIT_CONFIG2	=  4,
	COLOR_CODE_24BIT		    =  5,
	COLOR_CODE_20BIT_YCC422_LOOSELY	=  6,
	COLOR_CODE_24BIT_YCC422		=  7,
	COLOR_CODE_16BIT_YCC422		=  8,
	COLOR_CODE_30BIT		    =  9,
	COLOR_CODE_36BIT		    = 10,
	COLOR_CODE_12BIT_YCC420		= 11,
	COLOR_CODE_COMPRESSTION		= 12,
	COLOR_CODE_MAX
};

struct dsi_context {
	unsigned int base;//struct dsi_reg* -- mipi host base address
	uint8_t id;
	uint8_t channel;
    uint8_t lanes;
	uint8_t work_mode;
	uint8_t burst_mode;
    uint8_t reserved0[3];
	uint32_t format;
	struct videomode vm;

	int irq0;
	int irq1;
	uint32_t int0_mask;
	uint32_t int1_mask;

	/* byte clock [KHz] */
	uint32_t byte_clk;
	/* escape clock [KHz] */
	uint32_t esc_clk;

	/* maximum time (ns) for data lanes from HS to LP */
	uint16_t data_hs2lp;
	/* maximum time (ns) for data lanes from LP to HS */
	uint16_t data_lp2hs;
	/* maximum time (ns) for clk lanes from HS to LP */
	uint16_t clk_hs2lp;
	/* maximum time (ns) for clk lanes from LP to HS */
	uint16_t clk_lp2hs;
	/* maximum time (ns) for BTA operation - REQUIRED */
    uint16_t max_rd_time;
    uint16_t reserved1;

    bool is_inited;
	/* is 18-bit loosely packets (valid only when BPP == 18) */
	bool is_18_loosely;
	/* enable receiving frame ack packets - for video mode */
	bool frame_ack_en;
	/* enable receiving tear effect ack packets - for cmd mode */
	bool te_ack_en;
	/* enable non coninuous clock for energy saving */
	bool nc_clk_en;

	bool video_lp_cmd_en;
	bool hporch_lp_disable;
};

struct dsi_core_ops {
	bool (*check_version)(struct dsi_context *ctx);
	void (*power_en)(struct dsi_context *ctx, int enable);
	void (*video_mode)(struct dsi_context *ctx);
	void (*cmd_mode)(struct dsi_context *ctx);
	bool (*is_cmd_mode)(struct dsi_context *ctx);
	void (*rx_vcid)(struct dsi_context *ctx, uint8_t vc);
	void (*video_vcid)(struct dsi_context *ctx, uint8_t vc);
	void (*dpi_video_burst_mode)(struct dsi_context *ctx, int mode);
	void (*dpi_color_coding)(struct dsi_context *ctx, int coding);
	void (*dpi_18_loosely_packet_en)(struct dsi_context *ctx, int enable);
	void (*dpi_color_mode_pol)(struct dsi_context *ctx, int active_low);
	void (*dpi_shut_down_pol)(struct dsi_context *ctx, int active_low);
	void (*dpi_hsync_pol)(struct dsi_context *ctx, int active_low);
	void (*dpi_vsync_pol)(struct dsi_context *ctx, int active_low);
	void (*dpi_data_en_pol)(struct dsi_context *ctx, int active_low);
	void (*dpi_sig_delay)(struct dsi_context *ctx, uint16_t byte_cycle);
	void (*dpi_hline_time)(struct dsi_context *ctx, uint16_t byte_cycle);
	void (*dpi_hsync_time)(struct dsi_context *ctx, uint16_t byte_cycle);
	void (*dpi_hbp_time)(struct dsi_context *ctx, uint16_t byte_cycle);
	void (*dpi_vact)(struct dsi_context *ctx, uint16_t lines);
	void (*dpi_vfp)(struct dsi_context *ctx, uint16_t lines);
	void (*dpi_vbp)(struct dsi_context *ctx, uint16_t lines);
	void (*dpi_vsync)(struct dsi_context *ctx, uint16_t lines);
	void (*dpi_hporch_lp_en)(struct dsi_context *ctx, int enable);
	void (*dpi_vporch_lp_en)(struct dsi_context *ctx, int enable);
	void (*dpi_frame_ack_en)(struct dsi_context *ctx, int enable);
	void (*dpi_null_packet_en)(struct dsi_context *ctx, int enable);
	void (*dpi_multi_packet_en)(struct dsi_context *ctx, int enable);
	void (*dpi_chunk_num)(struct dsi_context *ctx, uint16_t no);
	void (*dpi_null_packet_size)(struct dsi_context *ctx, uint16_t size);
	void (*dpi_video_packet_size)(struct dsi_context *ctx, uint16_t size);
	void (*edpi_max_pkt_size)(struct dsi_context *ctx, uint16_t size);
	void (*edpi_video_hs_en)(struct dsi_context *ctx, int enable);
	void (*tear_effect_ack_en)(struct dsi_context *ctx, int enable);
	void (*cmd_ack_request_en)(struct dsi_context *ctx, int enable);
	void (*cmd_mode_lp_cmd_en)(struct dsi_context *ctx, int enable);
	void (*video_mode_lp_cmd_en)(struct dsi_context *ctx, int enable);
	void (*set_packet_header)(struct dsi_context *ctx, uint8_t vc, uint8_t type,
							uint8_t wc_lsb, uint8_t wc_msb);
	void (*set_packet_payload)(struct dsi_context *ctx, uint32_t payload);
	uint32_t (*get_rx_payload)(struct dsi_context *ctx);
	void (*bta_en)(struct dsi_context *ctx, int enable);
	void (*eotp_rx_en)(struct dsi_context *ctx, int enable);
	void (*eotp_tx_en)(struct dsi_context *ctx, int enable);
	void (*ecc_rx_en)(struct dsi_context *ctx, int enable);
	void (*crc_rx_en)(struct dsi_context *ctx, int enable);
	bool (*is_bta_returned)(struct dsi_context *ctx);
	bool (*is_rx_payload_fifo_full)(struct dsi_context *ctx);
	bool (*is_rx_payload_fifo_empty)(struct dsi_context *ctx);
	bool (*is_tx_payload_fifo_full)(struct dsi_context *ctx);
	bool (*is_tx_payload_fifo_empty)(struct dsi_context *ctx);
	bool (*is_tx_cmd_fifo_full)(struct dsi_context *ctx);
	bool (*is_tx_cmd_fifo_empty)(struct dsi_context *ctx);
	void (*datalane_hs2lp_config)(struct dsi_context *ctx, uint16_t byte_cycle);
	void (*datalane_lp2hs_config)(struct dsi_context *ctx, uint16_t byte_cycle);
	void (*clklane_hs2lp_config)(struct dsi_context *ctx, uint16_t byte_cycle);
	void (*clklane_lp2hs_config)(struct dsi_context *ctx, uint16_t byte_cycle);
	void (*max_read_time)(struct dsi_context *ctx, uint16_t byte_cycle);
	void (*vblk_cmd_trans_limit)(struct dsi_context *ctx, uint16_t size);
	void (*nc_clk_en)(struct dsi_context *ctx, int enable);
	void (*tx_escape_division)(struct dsi_context *ctx, uint8_t div);
	void (*timeout_clock_division)(struct dsi_context *ctx,	uint8_t div);
	void (*lp_rx_timeout)(struct dsi_context *ctx, uint16_t count);
	void (*hs_tx_timeout)(struct dsi_context *ctx, uint16_t count);
	void (*bta_presp_timeout)(struct dsi_context *ctx, uint16_t byteclk);
	void (*lp_write_presp_timeout)(struct dsi_context *ctx, uint16_t byteclk);
	void (*lp_read_presp_timeout)(struct dsi_context *ctx, uint16_t byteclk);
	void (*hs_write_presp_timeout)(struct dsi_context *ctx, uint16_t byteclk);
	void (*hs_read_presp_timeout)(struct dsi_context *ctx, uint16_t byteclk);
	uint32_t (*int0_status)(struct dsi_context *ctx);
	uint32_t (*int1_status)(struct dsi_context *ctx);
	uint32_t (*int2_status)(struct dsi_context *ctx);
	void (*int0_mask)(struct dsi_context *ctx, uint32_t mask);
	void (*int1_mask)(struct dsi_context *ctx, uint32_t mask);
	void (*int2_mask)(struct dsi_context *ctx, uint32_t mask);
};

//struct dsi_glb_ops {
//	int (*parse_dt)(struct dsi_context *ctx);//huyt
//	void (*enable)(struct dsi_context *ctx);
//	void (*disable)(struct dsi_context *ctx);
//	void (*reset)(struct dsi_context *ctx);
//	void (*power)(struct dsi_context *ctx, int enable);
//};


#define DSI_DEV_NAME_SIZE       32
enum mipi_dsi_pixel_format
{
    mipi_dsi_pixel
};
struct mipi_dsi_host
{
    void *dev;
    const struct mipi_dsi_host_ops *ops;
    //struct list_head list;//huyt
};
struct mipi_dsi_device
{
    struct mipi_dsi_host *host;
    char name[DSI_DEV_NAME_SIZE];
    unsigned int channel;
    unsigned int lanes;
    enum mipi_dsi_pixel_format format;
    unsigned long mode_flags;
};
struct mipi_dsi_msg
{
    void *tx_buf;
    rt_size_t tx_len;
    void *rx_buf;
    rt_size_t rx_len;
    uint8_t channel;//This field configures the Virtual Channel ID of the header packet.
    uint8_t type;//This field configures the packet Data Type of the header packet.
};
struct mipi_dsi_host_ops
{
    int (*attach)(struct mipi_dsi_host *host, struct mipi_dsi_device *dsi);
    int (*detach)(struct mipi_dsi_host *host, struct mipi_dsi_device *dsi);
    int (*transfer)(struct mipi_dsi_host *host, const struct mipi_dsi_msg *msg);
};
struct gc90xx_dsi {
    struct mipi_dsi_host host;
    struct mipi_dsi_device *slave;
    struct gc90xx_dphy *phy;
    INNO_DPHY_InitTypedef dphy_config;
    struct dsi_core_ops *core;
    struct dsi_context ctx;
};

extern rt_list_t dsi_core_head;
extern rt_list_t dsi_glb_head;

#define dsi_core_ops_register(entry) \
	disp_ops_register(entry, &dsi_core_head)
//#define dsi_glb_ops_register(entry) \
//	disp_ops_register(entry, &dsi_glb_head)

#define dsi_core_ops_attach(str) \
	disp_ops_attach(str, &dsi_core_head)
//#define dsi_glb_ops_attach(str) \
//	disp_ops_attach(str, &dsi_glb_head)


#ifdef cplusplus
}
#endif

#endif /* __SPRD_DSI_H__ */
