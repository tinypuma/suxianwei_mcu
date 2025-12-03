/*
 * Copyright (c) 2006-2021, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-11-24     huyt         the first version
 */
#include "drv_dsi.h"

#ifdef RT_USING_MIPI_DPHY

#define DBG_TAG     "drv.dsi"
#define DBG_LVL     DRV_DSI_DEBUG_LVL
#include <rtdbg.h>

#define WRITE_MIPI_REG(base, addr, val) (*(unsigned int *)(addr+(base)) = val)
#define READ_MIPI_REG(base, addr)       (*(unsigned int *)(addr+(base)))


#define LANE_NUMBER   2
static struct rt_mutex dsi_lock;


static rt_err_t dsi_init(rt_device_t dev)
{
    struct rt_dsi_device *mipi;
    struct mipi_dsi_host *host;

    LOG_D("(%s) enter \n", __FUNCTION__);

    RT_ASSERT(dev != RT_NULL);
    mipi = dev_to_dsi_dev(dev);
    host = &mipi->dsi.host;

    //__NOP();

    LOG_D("(%s) exit \n", __FUNCTION__);
    return RT_EOK;
}

static rt_err_t dsi_open(rt_device_t dev, rt_uint16_t oflag)
{
    struct rt_dsi_device *mipi;
    struct mipi_dsi_host *host;
    struct mipi_dsi_device slave;

    LOG_D("(%s) enter \n", __FUNCTION__);

    RT_ASSERT(dev != RT_NULL);
    mipi = dev_to_dsi_dev(dev);
    host = &mipi->dsi.host;

//    slave.host = host;
//    slave.name = 0;
//    slave.channel = 0;
    slave.lanes = 0;
    slave.format = 0;
    slave.mode_flags = oflag;

    if(host->ops->attach)
    {
        host->ops->attach(host, &slave);
    }
    LOG_D("(%s) exit \n", __FUNCTION__);
    return RT_EOK;
}

static rt_err_t dsi_close(rt_device_t dev)
{
    struct rt_dsi_device *mipi;
    struct mipi_dsi_host *host;

    LOG_D("(%s) enter \n", __FUNCTION__);

    RT_ASSERT(dev != RT_NULL);
    mipi = dev_to_dsi_dev(dev);
    host = &mipi->dsi.host;

    host->ops->detach(host, mipi->dsi.slave);

    LOG_D("(%s) exit \n", __FUNCTION__);
    return RT_EOK;
}

/**
  * @brief  dsi read a packet
  * @param  pos [15:8] channel   [7:0] type
  * @param  buffer [0]-lsb [1]-msb
  * @retval
  */
static rt_size_t dsi_read(rt_device_t dev, rt_off_t pos, void *buffer, rt_size_t size)
{
    struct rt_dsi_device *mipi;
    struct mipi_dsi_host *host;
    struct mipi_dsi_msg msg;
    rt_memset(&msg, 0, sizeof(struct mipi_dsi_msg));

    LOG_D("(%s) enter \n", __FUNCTION__);
    mipi = dev_to_dsi_dev(dev);
    host = &mipi->dsi.host;
    RT_ASSERT(mipi != RT_NULL);
    RT_ASSERT(host != RT_NULL);
    if(host->ops->transfer)
    {
        // pos ： [15:8] channel、 [7:0] type
        msg.channel = (pos >> 8) & 0xFF;
        msg.type = pos & 0xFF;
        // buffer contains lsb and msb
        msg.rx_buf = (void *)buffer;
        msg.rx_len = size - 2;
        msg.tx_buf = (void *)buffer;
        msg.tx_len = 2;
        return host->ops->transfer(host, &msg);
    }
    return 0;
}

/**
  * @brief  dsi write a packet
  * @param  pos [15:8] channel   [7:0] type
  * @retval
  */
static rt_size_t dsi_write(rt_device_t dev, rt_off_t pos, const void *buffer, rt_size_t size)
{
    struct rt_dsi_device *mipi;
    struct mipi_dsi_host *host;
    struct mipi_dsi_msg msg;
    rt_memset(&msg, 0, sizeof(struct mipi_dsi_msg));

    LOG_D("(%s) enter \n", __FUNCTION__);
    mipi = dev_to_dsi_dev(dev);
    host = &mipi->dsi.host;
    RT_ASSERT(mipi != RT_NULL);
    RT_ASSERT(host != RT_NULL);
    if(host->ops->transfer)
    {
        // pos ： [15:8] channel、 [7:0] type
        msg.channel = (pos >> 8) & 0xFF;
        msg.type = pos & 0xFF;
        msg.tx_buf = (void *)buffer;
        msg.tx_len = size;
        return host->ops->transfer(host, &msg);
    }
    return 0;
}

static rt_err_t dsi_control(rt_device_t dev, int cmd, void *args)
{
    struct rt_dsi_device *mipi;
    rt_err_t ret;
    uint32_t phy_index = *(uint32_t *)args;

    LOG_D("(%s) enter \n", __FUNCTION__);
    RT_ASSERT(dev != RT_NULL);
    mipi = dev_to_dsi_dev(dev);

    //__NOP();

    LOG_D("(%s) exit \n", __FUNCTION__);
    return ret;
}

const static struct rt_device_ops rt_dsi_dev_ops =
{
    dsi_init,
    dsi_open,
    dsi_close,
    dsi_read,
    dsi_write,
    dsi_control
};

static int gc90xx_dsi_context_init(struct rt_dsi_device *dev)
{
    struct gc90xx_dsi *dsi = &dev->dsi;
    struct dsi_context *ctx = &dsi->ctx;
    INNO_DPHY_InitTypedef *dphy_config = &dsi->dphy_config;
//    if (dsi->glb && dsi->glb->parse_dt)
//    {
//        dsi->glb->parse_dt(&dsi->ctx);
//    }
    ctx->base = (unsigned int)DSI_HOST_BASE;
    if (ctx->base == 0)
    {
        LOG_E("dsi ctrl reg base ioremap failed\n");
        return RT_ERROR;
    }
    ctx->id             = DSI_DEV_ID;
//    ctx->data_hs2lp     = DSI_DATA_HS2LP;
//    ctx->data_lp2hs     = DSI_DATA_LP2HS;
//    ctx->clk_hs2lp      = DSI_CLK_HS2LP;
//    ctx->clk_lp2hs      = DSI_CLK_LP2HS;

//    ctx->clk_lp2hs = dphy_config->S_TLPX + 2 + dphy_config->S_HSTXPRPR + dphy_config->S_HSTXZERO_CLK + 5;
//    ctx->clk_hs2lp = dphy_config->S_HSTXTRAIL + 2 + dphy_config->S_HSEXIT;
//    ctx->data_lp2hs = dphy_config->S_TLPX + 2 + dphy_config->S_HSTXPRPR + dphy_config->S_HSTXZERO_DATA + 5;
//    ctx->data_hs2lp = dphy_config->S_HSTXTRAIL + 2 + dphy_config->S_HSEXIT;

    ctx->max_rd_time    = DSI_MAX_RD_TIME;
    ctx->int0_mask      = DSI_INT0_MASK;
    ctx->int1_mask      = DSI_INT1_MASK;
    return RT_EOK;
}

static int gc90xx_dsi_glb_init(struct rt_dsi_device *dev)
{
//    struct gc90xx_dsi *dsi = &dev->dsi;
//    if (dsi->glb && dsi->glb->power)
//        dsi->glb->power(&dsi->ctx, true);
//    if (dsi->glb && dsi->glb->enable)
//        dsi->glb->enable(&dsi->ctx);

    return 0;
}

static int gc90xx_dsi_irq_request(struct gc90xx_dsi *dsi)
{
    int ret;
    struct dsi_context *ctx = &dsi->ctx;
    ctx->irq0 = DSI_IRQ0;
    ctx->irq1 = DSI_IRQ1;
    return 0;
}

static void gc90xx_dsi_isr(int irq, void *data)
{
    u32 status = 0;
    struct gc90xx_dsi *dsi = data;

    if (!dsi) {
        LOG_E("dsi pointer is NULL\n");
        return;
    }

    if (dsi->ctx.irq0 == irq)
    {
        status = gc90xx_dsi_int_status(dsi, 0);
    }
    else if (dsi->ctx.irq1 == irq)
    {
        status = gc90xx_dsi_int_status(dsi, 1);
    }
    if (status & DSI_INT_STS_NEED_SOFT_RESET)
    {
        gc90xx_dsi_state_reset(dsi);
    }
}

static int gc90xx_dsi_host_attach(struct mipi_dsi_host *host, struct mipi_dsi_device *slave)
{
    struct gc90xx_dsi *dsi = host_to_dsi(host);
    struct dsi_context *ctx = &dsi->ctx;
    u32 val;
    int ret;

    dsi->slave = slave;
    ctx->lanes = slave->lanes & 0xFF;
    ctx->format = slave->format;

    if (slave->mode_flags & MIPI_DSI_MODE_VIDEO)
        ctx->work_mode = DSI_MODE_VIDEO;
    else
        ctx->work_mode = DSI_MODE_CMD;

    if (slave->mode_flags & MIPI_DSI_MODE_VIDEO_BURST)
        ctx->burst_mode = VIDEO_BURST_WITH_SYNC_PULSES;
    else if (slave->mode_flags & MIPI_DSI_MODE_VIDEO_SYNC_PULSE)
        ctx->burst_mode = VIDEO_NON_BURST_WITH_SYNC_PULSES;
    else
        ctx->burst_mode = VIDEO_NON_BURST_WITH_SYNC_EVENTS;

    if (slave->mode_flags & MIPI_DSI_CLOCK_NON_CONTINUOUS)
        ctx->nc_clk_en = true;

    dsi->phy->ctx.freq = DSI_PHY_FREQ;
    ctx->byte_clk = DSI_PHY_FREQ / 8;
    ctx->esc_clk = DSI_ESC_CLK;

    dsi->phy->ctx.dpi_clk_div = DSI_PHY_DPI_CLK_DIV;
    LOG_I("dphy->ctx.dpi_clk_div =%d\n", dsi->phy->ctx.dpi_clk_div);

    dsi->phy->ctx.special_timing_mode = DSI_PHY_SPEC_TIM_MODE;
    LOG_I("dphy->ctx.special_timing_mode=%d\n", dsi->phy->ctx.special_timing_mode);

    ctx->video_lp_cmd_en = DSI_VIDEO_LP_CMD_EN;
    LOG_I("dphy->ctx.video_lp_cmd_en=%d\n", ctx->video_lp_cmd_en);

    ctx->hporch_lp_disable = DSI_HPORCH_LP_DISABLE;
    LOG_I("dphy->ctx.hporch_lp_disable=%d\n", ctx->hporch_lp_disable);
    return 0;
}

static int gc90xx_dsi_host_detach(struct mipi_dsi_host *host,
               struct mipi_dsi_device *slave)
{
    LOG_I("%s()\n", __func__);
    /* do nothing */
    return 0;
}

static int gc90xx_dsi_host_transfer(struct mipi_dsi_host *host, const struct mipi_dsi_msg *msg)
{
    struct gc90xx_dsi *dsi = host_to_dsi(host);
    const u8 *tx_buf = msg->tx_buf;

    if (msg->rx_buf && msg->rx_len)
    {
        u8 lsb = (msg->tx_len > 0) ? tx_buf[0] : 0;
        u8 msb = (msg->tx_len > 1) ? tx_buf[1] : 0;
        return gc90xx_dsi_rd_pkt(dsi, msg->channel, msg->type, msb, lsb, msg->rx_buf, msg->rx_len);
    }
    if (msg->tx_buf && msg->tx_len)
    {
        return gc90xx_dsi_wr_pkt(dsi, msg->channel, msg->type, msg->tx_buf, msg->tx_len);
    }
    return 0;
}

static const struct mipi_dsi_host_ops gc90xx_dsi_host_ops = {
    .attach = gc90xx_dsi_host_attach,
    .detach = gc90xx_dsi_host_detach,
    .transfer = gc90xx_dsi_host_transfer,
};

static void gc90xx_dsi_host_init(struct rt_dsi_device *dev)
{
    dev->dsi.host.dev = (void *)&(dev->dev);
    dev->dsi.host.ops = &gc90xx_dsi_host_ops;

    int div;
    struct dsi_context *ctx = &dev->dsi.ctx;
    struct gc90xx_dsi *dsi = &dev->dsi;
    u16 max_rd_time;
    u16 data_hs2lp, data_lp2hs, clk_hs2lp, clk_lp2hs;

    HAL_DSI_MspInit();

    dsi_hal_power_en(dsi, 0);
    dsi_hal_int0_mask(dsi, 0xffffffff);
    dsi_hal_int1_mask(dsi, 0xffffffff);
    dsi_hal_cmd_mode(dsi);
    dsi_hal_eotp_rx_en(dsi, 0);
    dsi_hal_eotp_tx_en(dsi, 0);
    dsi_hal_ecc_rx_en(dsi, 1);
    dsi_hal_crc_rx_en(dsi, 1);
    dsi_hal_bta_en(dsi, 1);
    dsi_hal_video_vcid(dsi, 0);
    dsi_hal_rx_vcid(dsi, 0);

    div = DIV_ROUND_UP(ctx->byte_clk, ctx->esc_clk);
    dsi_hal_tx_escape_division(dsi, div);
    pr_info("escape clock divider = %d\n", div);

    max_rd_time = ns_to_cycle(ctx->max_rd_time, ctx->byte_clk);
    dsi_hal_max_read_time(dsi, max_rd_time);

    data_hs2lp = ns_to_cycle(ctx->data_hs2lp, ctx->byte_clk);
    data_lp2hs = ns_to_cycle(ctx->data_lp2hs, ctx->byte_clk);
    clk_hs2lp = ns_to_cycle(ctx->clk_hs2lp, ctx->byte_clk);
    clk_lp2hs = ns_to_cycle(ctx->clk_lp2hs, ctx->byte_clk);
    dsi_hal_datalane_hs2lp_config(dsi, data_hs2lp);
    dsi_hal_datalane_lp2hs_config(dsi, data_lp2hs);
    dsi_hal_clklane_hs2lp_config(dsi, clk_hs2lp);
    dsi_hal_clklane_lp2hs_config(dsi, clk_lp2hs);

    dsi_hal_power_en(dsi, 1);
}

static int gc90xx_dsi_resume(struct gc90xx_dsi *dsi)
{
//    if (dsi->glb && dsi->glb->power)
//        dsi->glb->power(&dsi->ctx, true);
//    if (dsi->glb && dsi->glb->enable)
//        dsi->glb->enable(&dsi->ctx);
//    if (dsi->glb && dsi->glb->reset)
//        dsi->glb->reset(&dsi->ctx);

    gc90xx_dsi_init(dsi);

    if (dsi->ctx.work_mode == DSI_MODE_VIDEO)
        gc90xx_dsi_dpi_video(dsi);
    else
        gc90xx_dsi_edpi_video(dsi);

    LOG_I("dsi resume OK\n");
    return 0;
}

static int gc90xx_dsi_suspend(struct gc90xx_dsi *dsi)
{
    gc90xx_dsi_uninit(dsi);

//    if (dsi->glb && dsi->glb->disable)
//        dsi->glb->disable(&dsi->ctx);
//    if (dsi->glb && dsi->glb->power)
//        dsi->glb->power(&dsi->ctx, false);

    LOG_I("dsi suspend OK\n");
    return 0;
}

/* FIXME: This should be removed in the feature. */
static void gc9005_sharkl3_workaround(struct gc90xx_dsi *dsi)
{
    /* the sharkl3 AA Chip needs to reset D-PHY before HS transmition */
    if (dsi->phy->ctx.chip_id == 0) {
        gc90xx_dphy_reset(dsi->phy);
        mdelay(1);
    }
}


static void gc90xx_dsi_encoder_enable(struct gc90xx_dsi *dsi)
{
//    struct gc90xx_dsi *dsi = encoder_to_dsi(encoder);
//    struct gc9005_dpu *dpu = crtc_to_dpu(encoder->crtc);
    static bool is_enabled = true;

    rt_kprintf("%s()\n", __func__);
    rt_mutex_take(&dsi_lock, RT_WAITING_FOREVER);

    /* add if condition to avoid resume dsi for SR feature.
     * if esd recovery happened during display suspend, skip dsi resume.
     */
//    if (!encoder->crtc || !encoder->crtc->state->active ||
//        (encoder->crtc->state->mode_changed &&
//         !encoder->crtc->state->active_changed)) {
//        rt_kprintf("skip dsi resume\n");
//        rt_mutex_release(&dsi_lock);
//        return;
//    }

    if (dsi->ctx.is_inited) {
        rt_mutex_release(&dsi_lock);
        rt_kprintf("dsi is inited\n");
        return;
    }

    if (is_enabled) {
        is_enabled = false;
        dsi->ctx.is_inited = true;
        rt_mutex_release(&dsi_lock);
        return;
    }


    gc90xx_dsi_resume(dsi);
    gc90xx_dphy_resume(dsi->phy);

    gc90xx_dsi_lp_cmd_enable(dsi, true);

//    if (dsi->panel) {
//        drm_panel_prepare(dsi->panel);
//        drm_panel_enable(dsi->panel);
//    }

    gc90xx_dsi_set_work_mode(dsi, dsi->ctx.work_mode);
    gc90xx_dsi_state_reset(dsi);
    if ((dsi->ctx.work_mode == DSI_MODE_VIDEO)
            && dsi->ctx.video_lp_cmd_en)
        gc90xx_dsi_lp_cmd_enable(dsi, true);

    gc9005_sharkl3_workaround(dsi);

    if (dsi->ctx.nc_clk_en)
        gc90xx_dsi_nc_clk_en(dsi, true);
    else
        gc90xx_dphy_hs_clk_en(dsi->phy, true);

    dsi->ctx.is_inited = true;
    rt_mutex_release(&dsi_lock);
}

static void gc90xx_dsi_encoder_disable(struct gc90xx_dsi *dsi)
{
//    struct gc90xx_dsi *dsi = encoder_to_dsi(encoder);
//    struct gc9005_dpu *dpu = crtc_to_dpu(encoder->crtc);

    LOG_I("%s()\n", __func__);

    /* add if condition to avoid suspend dsi for SR feature */
//    if (encoder->crtc->state->mode_changed &&
//        !encoder->crtc->state->active_changed)
//        return;

    rt_mutex_take(&dsi_lock, RT_WAITING_FOREVER);

    if (!dsi->ctx.is_inited) {
        rt_mutex_release(&dsi_lock);
        LOG_E("dsi isn't inited\n");
        return;
    }

//    gc9005_dpu_stop(dpu);
    gc90xx_dsi_set_work_mode(dsi, DSI_MODE_CMD);
    gc90xx_dsi_lp_cmd_enable(dsi, true);

    if (dsi->phy->ctx.ulps_enable)
        gc90xx_dphy_ulps_enter(dsi->phy);

    gc90xx_dphy_suspend(dsi->phy);
    gc90xx_dsi_suspend(dsi);

//    if (dsi->panel) {
//        drm_panel_unprepare(dsi->panel);
//    }
//    pm_runtime_put(dsi->dev.parent);

    dsi->ctx.is_inited = false;
    rt_mutex_release(&dsi_lock);
}

static void gc90xx_dsi_dphy_init(struct rt_dsi_device *dev)
{
//    /*****************************************/
//    /*      Construct mipi init struct       */
//    /*****************************************/
//    struct gc90xx_dsi *dsi = &dev->dsi;
//    INNO_DPHY_InitTypedef *dphy_config = &dsi->dphy_config;
//
//    /** mode */
//    dphy_config->isDPIMode = 1;
//    dphy_config->isColorbarTest = 0;
//    dphy_config->num_lanes = 4;
//
//    /** clock */
//    dphy_config->refClockSel = 0;
//    dphy_config->t_apbpclk = 20.833;           // unit: ns
//    dphy_config->t_dpiclk = 25;                // unit: ns
//    dphy_config->ui = 0.64;                    // unit: ns
//    dphy_config->t_txclkesc = 102.4;           // unit: ns
//
//    /** parameters for display timing */
//    dphy_config->t_wholeLine = 26.4;           // unit: us
//    dphy_config->t_hsa = 3.2;                  // unit: us
//    /** parameters for display timing (Only for DPI mode) */
//    dphy_config->t_hbp = 2.2;                  // unit: us
//    dphy_config->t_hact = 20;                  // unit: us
//    dphy_config->displayWidth = 800;           // unit: pixel
//    dphy_config->displayHeight = 600;          // unit: pixel
//    dphy_config->numLinesVBP = 23;             // unit: hline
//    dphy_config->numLinesVFP = 1;              // unit: hline
//    dphy_config->numLinesVSA = 4;              // unit: hline
//
//    /** parameters fo non-burst mode */
//    dphy_config->vid_pkt_size = 400;
//    dphy_config->vid_num_chunks = 2;
//
//    /** parameters for controllers */
//    dphy_config->vcid = 0;
//    dphy_config->color_coding = 5;
//    dphy_config->byte_per_pixel = 3;
//    dphy_config->vid_cmd_mode = 0;             // 0:video, 1:command
//    dphy_config->vid_mode_type = 0;            // 00: non-burst sync pulses, 01: non-burst sync events, 10 or 11: burst
//
//    /** BLLP */
//    dphy_config->blanking_or_null = 0;         // 0:null, 1:blanking
//    dphy_config->lp_cmd_en = 1;
//    dphy_config->frame_bta_ack_en = 0;
//    dphy_config->lp_hfp_en = 1;
//    dphy_config->lp_hbp_en = 1;
//    dphy_config->lp_vact_en = 1;
//    dphy_config->lp_vfp_en = 1;
//    dphy_config->lp_vbp_en = 1;
//    dphy_config->lp_vsa_en = 1;
//
//    /** frame format */
//    dphy_config->etop_tx_lp_en = 1;
//    dphy_config->crc_rx_en = 1;
//    dphy_config->ecc_rx_en = 1;
//    dphy_config->bta_en = 1;
//    dphy_config->etop_rx_en = 1;
//    dphy_config->etop_tx_en = 1;
//
//    /** color bar test parameters */
//    dphy_config->cb_orientation = 0; // 0: vertical, 1:horizontal
//    dphy_config->cb_mode = 0; // 0: color bar, 1: BER

    /*****************************************/
    /*      Start init clock & Host & PHY    */
    /*****************************************/

    /** Init DDR clock & controller */
    //__HAL_RCC_DDR_CLK_ENABLE();
    //RCC_DDRCLKConfig();
    //DDR_InitConfig();

    /** Init Display clock */
    HAL_RCC_DISPCLKConfig();
    HAL_RCC_SetDISPCLK(4);

    /** Init MIPI PHY */
//    MIPI_DPHY_Init(dphy_config);
//    inno_dphy_init_mipi(dphy_config);
}

static void gc90xx_dsi_data_convert_init(struct rt_dsi_device *dev)
{
//    struct gc90xx_dsi *dsi = &dev->dsi;
//    INNO_DPHY_InitTypedef *dphy_config = &dsi->dphy_config;
//    /** MIPIDataConvert mode: rgb */
//    MIPIDataConvert_TypeDef *mipi_data_convert_reg = (MIPIDataConvert_TypeDef *)dphy_config->data_base_reg_addr;
//    mipi_data_convert_reg->Reg0 = 0x9;
}

static int rt_hw_dsi_register(void)
{
    int ret;
    rt_device_t device;
    struct rt_dsi_device *mipi = RT_NULL;

    mipi = rt_calloc(1, sizeof(*mipi));
    RT_ASSERT(mipi != RT_NULL);
    if (!mipi)
    {
        LOG_E("failed to allocate dsi data.\n");
        return RT_ERROR;
    }

    rt_mutex_init(&dsi_lock, "dsi_lock", RT_IPC_FLAG_PRIO);
    dsi_core_register(&mipi->dsi);
    // Host
    mipi->dsi.dphy_config.host_base_addr = DSI_HOST_BASE;
    // D-PHY
    mipi->dsi.dphy_config.dphy_base_addr = DSI_DPHY_BASE;
    // Data Convert
    mipi->dsi.dphy_config.data_base_addr = DSI_DATA_BASE;
    gc90xx_dsi_dphy_init(mipi);

    ret = gc90xx_dsi_context_init(mipi);
    if (ret)
    {
        return RT_ERROR;
    }
    ret = gc90xx_dsi_glb_init(mipi);
    if (ret)
    {
        return RT_ERROR;
    }
    gc90xx_dsi_host_init(mipi);
    gc90xx_dsi_data_convert_init(mipi);

    device = &(mipi->dev);
    device->type = RT_Device_Class_Miscellaneous;
    device->rx_indicate = RT_NULL;
    device->tx_complete = RT_NULL;
#ifdef RT_USING_DEVICE_OPS
    device->ops = &rt_dsi_dev_ops;
#else
    device->init    = dsi_init;
    device->open    = dsi_open;
    device->close   = dsi_close;
    device->read    = dsi_read;
    device->write   = dsi_write;
    device->control = dsi_control;
#endif
    ret = rt_device_register(device, "dsi", RT_DEVICE_FLAG_RDWR);
    LOG_D("(%s) exit \n", __FUNCTION__);
    return ret;
}

//INIT_DEVICE_EXPORT(rt_hw_dsi_register);

#endif /* RT_USING_MIPI_DPHY */
