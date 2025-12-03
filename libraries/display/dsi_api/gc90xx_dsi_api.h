#ifndef _MIPI_DSI_API_H_
#define _MIPI_DSI_API_H_
#ifdef cplusplus
extern C{
#endif

#include "gc90xx_dsi.h"


int gc90xx_dsi_init(struct gc90xx_dsi *dsi);
int gc90xx_dsi_uninit(struct gc90xx_dsi *dsi);
int gc90xx_dsi_dpi_video(struct gc90xx_dsi *dsi);
int gc90xx_dsi_edpi_video(struct gc90xx_dsi *dsi);
int gc90xx_dsi_wr_pkt(struct gc90xx_dsi *dsi, uint8_t vc, uint8_t type, const uint8_t *param, uint16_t len);
int gc90xx_dsi_rd_pkt(struct gc90xx_dsi *dsi, uint8_t vc, uint8_t type,
                      uint8_t msb_byte, uint8_t lsb_byte, uint8_t *buffer, uint8_t bytes_to_read);
void gc90xx_dsi_set_work_mode(struct gc90xx_dsi *dsi, uint8_t mode);
int  gc90xx_dsi_get_work_mode(struct gc90xx_dsi *dsi);
void gc90xx_dsi_lp_cmd_enable(struct gc90xx_dsi *dsi, bool enable);
void gc90xx_dsi_nc_clk_en(struct gc90xx_dsi *dsi, bool enable);
void gc90xx_dsi_state_reset(struct gc90xx_dsi *dsi);
uint32_t  gc90xx_dsi_int_status(struct gc90xx_dsi *dsi, int index);
void gc90xx_dsi_int_mask(struct gc90xx_dsi *dsi, int index);

void HAL_DSI_MspInit(void);

#ifdef cplusplus
}
#endif

#endif /* _MIPI_DSI_API_H_ */
