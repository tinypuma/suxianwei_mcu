/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-08     huyt       the first version
 */
#ifndef __PORT_H264DEC_H__
#define __PORT_H264DEC_H__

struct pakge
{
    uint32_t value;
};

rt_err_t port_h264dec_open(void);
rt_err_t port_h264dec_close(void);
rt_err_t port_h264dec_input(rt_uint8_t data[], rt_uint32_t size);


#endif /* __PORT_H264DEC_H__ */
