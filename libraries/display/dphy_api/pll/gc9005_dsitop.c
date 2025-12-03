//#include <dphy_api/gc90xx_dphy.h>
///*
// * Copyright (c) 2006-2021, RT-Thread Development Team
// *
// * SPDX-License-Identifier: Apache-2.0
// *
// * Change Logs:
// * Date           Author       Notes
// * 2023-07-05     huyt       the first version
// */
///*
// * Copyright (C) 2018 Spreadtrum Communications Inc.
// *
// * This software is licensed under the terms of the GNU General Public
// * License version 2, as published by the Free Software Foundation, and
// * may be copied, distributed, and modified under those terms.
// *
// * This program is distributed in the hope that it will be useful,
// * but WITHOUT ANY WARRANTY; without even the implied warranty of
// * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// * GNU General Public License for more details.
// */
//
//#define L                       0
//#define H                       1
//#define CLK                     0
//#define DATA                    1
//
//#define INFINITY                0xffffffff
//
//#define MIN_OUTPUT_FREQ         (100)
//
//#ifndef ROUND_UP
//#define ROUND_UP(a, b) (((a) + (b) - 1) / (b))
//#endif
//
//#ifndef MAX
//#define MAX(a, b) ((a) > (b) ? (a) : (b))
//#define MIN(a, b) ((a) > (b) ? (b) : (a))
//#endif
//
//#ifndef abs
///*
// * abs() should not be used for 64-bit types
// * (s64, u64, long long) - use abs64() for those.
// */
//#define abs(x) ({ \
//    long ret; \
//    if (sizeof((x)) == sizeof(long)) { \
//        long __x = (x); \
//        ret = (__x < 0) ? -__x : __x; \
//    } else { \
//        int __x = (x); \
//        ret = (__x < 0) ? -__x : __x; \
//    } \
//    ret; \
//})
//#endif
//
//#define AVERAGE(a, b) (MIN(a, b) + abs((b) - (a)) / 2)
//
//enum TIMING {
//    NONE,
//    REQUEST_TIME,
//    PREPARE_TIME,
//    SETTLE_TIME,
//    ZERO_TIME,
//    TRAIL_TIME,
//    EXIT_TIME,
//    CLKPOST_TIME,
//    TA_GET,
//    TA_GO,
//    TA_SURE,
//    TA_WAIT,
//};
//
//struct dphy_pll {
//    u8 refin; /* Pre-divider control signal */
//    u8 cp_s; /* 00: SDM_EN=1, 10: SDM_EN=0 */
//    u8 fdk_s; /* PLL mode control: integer or fraction */
//    u8 hop_en;
//    u8 mod_en; /* ssc enable */
//    u8 sdm_en;
//    u8 div;
//    u8 int_n; /* integer N PLL */
//    u32 ref_clk; /* dphy reference clock, unit: MHz */
//    u32 freq; /* panel config, unit: KHz */
//    int hop_delta;
//    u32 hop_period;
//    u32 fvco; /* MHz */
//    u32 potential_fvco; /* MHz */
//    u32 nint; /* sigma delta modulator NINT control */
//    u32 kint; /* sigma delta modulator KINT control */
//    u32 sign;
//    u32 kdelta;
//    u32 kstep;
//    u8 lpf_sel; /* low pass filter control */
//    u8 out_sel; /* post divider control */
//    u8 vco_band; /* vco range */
//    u8 det_delay;
//};
//
//
///* sharkl5 */
//#define VCO_BAND_LOW    1250
//#define VCO_BAND_MID    1800
//#define VCO_BAND_HIGH   2500
//#define PHY_REF_CLK 26000
//
//static int dphy_calc_pll_param(struct dphy_pll *pll)
//{
//    return -1;
//}
//
//static int dphy_set_pll_reg(struct regmap *regmap, struct dphy_pll *pll)
//{
//    return -1;
//}
//
//static void mipi_drive_capability_config(struct regmap *regmap,
//                    struct dphy_context *ctx)
//{
//    if (ctx->capability) {
//        regs._25.bits.ldoop4_sel =  ctx->capability;
////        regmap_write(regmap, 0x25, regs._25.val);
//        pr_info("Set the mipi drive capability to the highest\n");
//    } else
//        pr_info("Use the default mipi drive capability\n");
//}
//
//static int dphy_pll_config(struct dphy_context *ctx)
//{
//    int ret;
//
//    pll.freq = ctx->freq;
//
//    /* FREQ = 26M * (NINT + KINT / 2^20) / out_sel */
//    ret = dphy_calc_pll_param(&pll);
//    if (ret)
//        goto FAIL;
//    ret = dphy_set_pll_reg(regmap, &pll);
//    if (ret)
//        goto FAIL;
//
//    mipi_drive_capability_config(regmap, ctx);
//
//    return 0;
//
//FAIL:
//    pr_err("failed to config dphy pll\n");
//
//    return -1;
//}
//
//static int dphy_set_timing_regs(struct regmap *regmap, int type, u8 val[], int special_timing_mode)
//{
//    switch (type) {
//    case REQUEST_TIME:
//        break;
//    case PREPARE_TIME:
//        break;
//    case ZERO_TIME:
//        break;
//    case TRAIL_TIME:
//        break;
//    case EXIT_TIME:
//        break;
//    case CLKPOST_TIME:
//        break;
//
//    /* the following just use default value */
//    case SETTLE_TIME:
//    case TA_GET:
//    case TA_GO:
//    case TA_SURE:
//        break;
//    default:
//        break;
//    }
//    return 0;
//}
//
//static int dphy_timing_config(struct dphy_context *ctx)
//{
//    u8 val[2];
//    u32 tmp = 0;
//    u32 range[2], constant;
//    u32 t_ui, t_byteck, t_half_byteck;
//    const u32 factor = 2;
//    const u32 scale = 100;
//    struct regmap *regmap = ctx->regmap;
//
//    /* t_ui: 1 ui, byteck: 8 ui, half byteck: 4 ui */
//    t_ui = 1000 * scale / (ctx->freq / 1000);
//    t_byteck = t_ui << 3;
//    pr_info("drm t_ui=%dns,t_byteck=%dns\n", t_ui, t_byteck);
//    t_half_byteck = t_ui << 2;
//    constant = t_ui << 1;
//
//    /* REQUEST_TIME: HS T-LPX: LP-01
//    * For T-LPX, mipi spec defined min value is 50ns,
//    * but maybe it shouldn't be too small, because BTA,
//    * LP-10, LP-00, LP-01, all of this is related to T-LPX.
//    */
//    range[L] = 50 * scale;
//    range[H] = INFINITY;
//    val[CLK] = ROUND_UP(range[L] * (factor << 1), t_byteck) - 2;
//    val[DATA] = val[CLK];
//    dphy_set_timing_regs(regmap, REQUEST_TIME, val, ctx->special_timing_mode);
//
//    /* PREPARE_TIME: HS sequence: LP-00 */
//    range[L] = 38 * scale;
//    range[H] = 95 * scale;
//    tmp = AVERAGE(range[L], range[H]);
//    val[CLK] = ROUND_UP(AVERAGE(range[L], range[H]),
//            t_half_byteck) - 1;
//    range[L] = 40 * scale + 4 * t_ui;
//    range[H] = 85 * scale + 6 * t_ui;
//    tmp |= AVERAGE(range[L], range[H]) << 16;
//    val[DATA] = ROUND_UP(AVERAGE(range[L], range[H]),
//            t_half_byteck) - 1;
//    dphy_set_timing_regs(regmap, PREPARE_TIME, val, ctx->special_timing_mode);
//
//    /* ZERO_TIME: HS-ZERO */
//    range[L] = 300 * scale;
//    range[H] = INFINITY;
//    val[CLK] = ROUND_UP(range[L] * factor + (tmp & 0xffff)
//            - 525 * t_byteck / 100, t_byteck) - 2;
//    range[L] = 145 * scale + 10 * t_ui;
//    val[DATA] = ROUND_UP(range[L] * factor
//            + ((tmp >> 16) & 0xffff) - 525 * t_byteck / 100,
//            t_byteck) - 2;
//    dphy_set_timing_regs(regmap, ZERO_TIME, val, ctx->special_timing_mode);
//
//    /* TRAIL_TIME: HS-TRAIL */
//    range[L] = 60 * scale;
//    range[H] = INFINITY;
//    val[CLK] = ROUND_UP(range[L] * factor - constant, t_half_byteck);
//    range[L] = MAX(8 * t_ui, 60 * scale + 4 * t_ui);
//    val[DATA] = ROUND_UP(range[L] * 3 / 2 - constant, t_half_byteck) - 2;
//    dphy_set_timing_regs(regmap, TRAIL_TIME, val, ctx->special_timing_mode);
//
//    /* EXIT_TIME: */
//    range[L] = 100 * scale;
//    range[H] = INFINITY;
//    val[CLK] = ROUND_UP(range[L] * factor, t_byteck) - 2;
//    val[DATA] = val[CLK];
//    dphy_set_timing_regs(regmap, EXIT_TIME, val, ctx->special_timing_mode);
//
//    /* CLKPOST_TIME: */
//    range[L] = 60 * scale + 52 * t_ui;
//    range[H] = INFINITY;
//    val[CLK] = ROUND_UP(range[L] * factor, t_byteck) - 2;
//    val[DATA] = val[CLK];
//    dphy_set_timing_regs(regmap, CLKPOST_TIME, val, ctx->special_timing_mode);
//
//    /* SETTLE_TIME:
//    * This time is used for receiver. So for transmitter,
//    * it can be ignored.
//    */
//
//    /* TA_GO:
//    * transmitter drives bridge state(LP-00) before releasing control,
//    * reg 0x1f default value: 0x04, which is good.
//    */
//
//    /* TA_SURE:
//    * After LP-10 state and before bridge state(LP-00),
//    * reg 0x20 default value: 0x01, which is good.
//    */
//
//    /* TA_GET:
//    * receiver drives Bridge state(LP-00) before releasing control
//    * reg 0x21 default value: 0x03, which is good.
//    */
//
//    return 0;
//}
//
//static int dphy_hop_start(struct dphy_context *ctx)
//{
//    struct regmap *regmap = ctx->regmap;
//
//    /* start hopping */
//    regs._04.bits.hop_trig = !regs._04.bits.hop_trig;
//    regmap_write(regmap, 0x04, regs._04.val);
//
//    mdelay(1);
//
//    pr_info("start hopping\n");
//    return 0;
//}
//
//static int dphy_hop_stop(struct dphy_context *ctx)
//{
//    struct regmap *regmap = ctx->regmap;
//
//    regs._03.bits.freq_hopping = 0;
//    regmap_write(regmap, 0x03, regs._03.val);
//
//    pr_info("stop hopping\n");
//    return 0;
//}
//
//static int dphy_hop_config(struct dphy_context *ctx, int delta, int period)
//{
//    dphy_hop_stop(ctx);
//
//    if (delta == 0) {
//        pll.hop_en = false;
//        return 0;
//    }
//
//    pll.hop_en = true;
//    pll.mod_en = false;
//    pll.hop_delta = delta / 1000;   /* Mhz */
//    pll.hop_period = period;    /* us */
//
//    dphy_pll_config(ctx);
//    dphy_hop_start(ctx);
//
//    return 0;
//}
//
//static int dphy_ssc_start(struct dphy_context *ctx)
//{
//    pll.mod_en = true;
//    pll.hop_en = false;
//    pll.hop_period = 15;/* us */
//
//    dphy_pll_config(ctx);
//
//    mdelay(1);
//
//    return 0;
//}
//
//static int dphy_ssc_stop(struct dphy_context *ctx)
//{
//    struct regmap *regmap = ctx->regmap;
//
//    pll.mod_en = false;
//    regs._06.bits.mod_en = false;
//    regmap_write(regmap, 0x06, regs._06.val);
//
//    return 0;
//}
//
//static int dphy_ssc_en(struct dphy_context *ctx, bool en)
//{
//    if (en) {
//        pr_info("ssc enable\n");
//        dphy_ssc_start(ctx);
//    } else {
//        dphy_ssc_stop(ctx);
//        pr_info("ssc disable\n");
//    }
//
//    return 0;
//}
//
///**
// * Force D-PHY PLL to stay on while in ULPS
// * @param phy: pointer to structure
// *  which holds information about the d-phy module
// * @param force (1) disable (0)
// * @note To follow the programming model, use wakeup_pll function
// */
//static void dphy_force_pll(struct dphy_context *ctx, int force)
//{
//    u8 data;
//    struct regmap *regmap = ctx->regmap;
//
//    if (force)
//        data = 0x03;
//    else
//        data = 0x0;
//
//    /* for megocores, to force pll, dphy register should be set */
//    regmap_write(regmap, 0x0e, data);
//}
//
//static struct dphy_pll_ops gc90xx_pll_ops = {
//    .pll_config = dphy_pll_config,
//    .timing_config = dphy_timing_config,
//    .hop_config = dphy_hop_config,
//    .ssc_en = dphy_ssc_en,
//    .force_pll = dphy_force_pll,
//};
//
//static struct ops_entry entry = {
//    .ver = "gc90xx,gc9005",
//    .ops = &gc90xx_pll_ops,
//};
//
//int gc90xx_dphy_pll_register(void)
//{
//    return dphy_pll_ops_register(&entry);
//}
//
//
//
//
