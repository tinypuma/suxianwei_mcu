#ifndef _GC90XX_DPHY_H_
#define _GC90XX_DPHY_H_
#ifdef cplusplus
extern C{
#endif

#include "osal/osal_dsi.h"
#include "disp_lib.h"


struct dphy_context {
	unsigned int ctrlbase;//struct dsi_reg* -- mipi host base address
//	unsigned int apbbase;
	osal_mutex lock;
	uint32_t freq;
	uint8_t lanes;
	uint8_t id;
	uint8_t capability;
    uint8_t special_timing_mode;
	uint32_t chip_id;
    int dpi_clk_div;
	bool ulps_enable;
	bool is_enabled;
};

struct dphy_pll_ops {
	int (*pll_config)(struct dphy_context *ctx);
	int (*timing_config)(struct dphy_context *ctx);
	int (*hop_config)(struct dphy_context *ctx, int delta, int period);
	int (*ssc_en)(struct dphy_context *ctx, bool en);
	void (*force_pll)(struct dphy_context *ctx, int force);
};

struct dphy_ppi_ops {
	void (*rstz)(struct dphy_context *ctx, int level);
	void (*shutdownz)(struct dphy_context *ctx, int level);
	void (*force_pll)(struct dphy_context *ctx, int force);
	void (*clklane_ulps_rqst)(struct dphy_context *ctx, int en);
	void (*clklane_ulps_exit)(struct dphy_context *ctx, int en);
	void (*datalane_ulps_rqst)(struct dphy_context *ctx, int en);
	void (*datalane_ulps_exit)(struct dphy_context *ctx, int en);
	void (*stop_wait_time)(struct dphy_context *ctx, uint8_t byte_clk);
	void (*datalane_en)(struct dphy_context *ctx);
	void (*clklane_en)(struct dphy_context *ctx, int en);
	void (*clk_hs_rqst)(struct dphy_context *ctx, int en);
	uint8_t (*is_rx_direction)(struct dphy_context *ctx);
	uint8_t (*is_pll_locked)(struct dphy_context *ctx);
	uint8_t (*is_rx_ulps_esc_lane0)(struct dphy_context *ctx);
	uint8_t (*is_stop_state_clklane)(struct dphy_context *ctx);
	uint8_t (*is_stop_state_datalane)(struct dphy_context *ctx);
	uint8_t (*is_ulps_active_datalane)(struct dphy_context *ctx);
	uint8_t (*is_ulps_active_clklane)(struct dphy_context *ctx);
	void (*tst_clk)(struct dphy_context *ctx, uint8_t level);
	void (*tst_clr)(struct dphy_context *ctx, uint8_t level);
	void (*tst_en)(struct dphy_context *ctx, uint8_t level);
	uint8_t (*tst_dout)(struct dphy_context *ctx);
	void (*tst_din)(struct dphy_context *ctx, uint8_t data);
	void (*bist_en)(struct dphy_context *ctx, int en);
	uint8_t (*is_bist_ok)(struct dphy_context *ctx);
};

//struct dphy_glb_ops {
//	int (*parse_dt)(struct dphy_context *ctx, struct device_node *np);
//	void (*enable)(struct dphy_context *ctx);
//	void (*disable)(struct dphy_context *ctx);
//	void (*power)(struct dphy_context *ctx, int enable);
//};

struct gc90xx_dphy {
	osal_device dev;
	struct dphy_context ctx;
	struct dphy_ppi_ops *ppi;// Integrated PHY Protocol Interface
	struct dphy_pll_ops *pll;// PLL Protocol Interface
//	struct dphy_glb_ops *glb;
};

extern rt_list_t dphy_pll_head;
extern rt_list_t dphy_ppi_head;
//extern rt_list_t dphy_glb_head;

#define dphy_pll_ops_register(entry) \
	disp_ops_register(entry, &dphy_pll_head)
#define dphy_ppi_ops_register(entry) \
	disp_ops_register(entry, &dphy_ppi_head)
//#define dphy_glb_ops_register(entry) \
//	disp_ops_register(entry, &dphy_glb_head)

#define dphy_pll_ops_attach(str) \
	disp_ops_attach(str, &dphy_pll_head)
#define dphy_ppi_ops_attach(str) \
	disp_ops_attach(str, &dphy_ppi_head)
//#define dphy_glb_ops_attach(str) \
//	disp_ops_attach(str, &dphy_glb_head)

void gc90xx_dphy_ulps_enter(struct gc90xx_dphy *dphy);
void gc90xx_dphy_ulps_exit(struct gc90xx_dphy *dphy);
int  gc90xx_dphy_resume(struct gc90xx_dphy *dphy);
int  gc90xx_dphy_suspend(struct gc90xx_dphy *dphy);

int  gc90xx_dphy_configure(struct gc90xx_dphy *dphy);
void gc90xx_dphy_reset(struct gc90xx_dphy *dphy);
void gc90xx_dphy_shutdown(struct gc90xx_dphy *dphy);
int  gc90xx_dphy_hop_config(struct gc90xx_dphy *dphy, int delta, int period);
int  gc90xx_dphy_ssc_en(struct gc90xx_dphy *dphy, bool en);
int  gc90xx_dphy_close(struct gc90xx_dphy *dphy);
int  gc90xx_dphy_data_ulps_enter(struct gc90xx_dphy *dphy);
int  gc90xx_dphy_data_ulps_exit(struct gc90xx_dphy *dphy);
int  gc90xx_dphy_clk_ulps_enter(struct gc90xx_dphy *dphy);
int  gc90xx_dphy_clk_ulps_exit(struct gc90xx_dphy *dphy);
void gc90xx_dphy_force_pll(struct gc90xx_dphy *dphy, bool enable);
void gc90xx_dphy_hs_clk_en(struct gc90xx_dphy *dphy, bool enable);
void gc90xx_dphy_test_write(struct gc90xx_dphy *dphy, uint8_t address, uint8_t data);
uint8_t gc90xx_dphy_test_read(struct gc90xx_dphy *dphy, uint8_t address);

int gc90xx_dphy_probe(void);

#ifdef cplusplus
}
#endif

#endif /* _GC90XX_DPHY_H_ */
