
/*
 * Copyright (C) 2018 Spreadtrum Communications Inc.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

#ifndef _DISP_LIB_H_
#define _DISP_LIB_H_

#include "osal/osal_dsi.h"
#include <gc90xx_hal_def.h>


#ifdef pr_fmt
#undef pr_fmt
#define pr_fmt(__fmt) "[drm][%20s] "__fmt, __func__
#endif



struct ops_entry {
	const char *ver;
	void *ops;
};

struct ops_list {
    rt_list_t head;
    struct ops_entry *entry;
};

//int str_to_u32_array(const char *p, uint32_t base, uint32_t array[]);
//int str_to_u8_array(const char *p, uint32_t base, u8 array[]);
int dump_bmp32(const char *p, uint32_t width, uint32_t height, bool bgra, const char *filename);
int load_dtb_to_mem(const char *name, void **blob);

void *disp_ops_attach(const char *str, rt_list_t *head);
int disp_ops_register(struct ops_entry *entry, rt_list_t *head);

osal_device *sprd_disp_pipe_get_by_port(osal_device *dev, int port);
osal_device *sprd_disp_pipe_get_input(osal_device *dev);
osal_device *sprd_disp_pipe_get_output(osal_device *dev);


static inline unsigned long kstrtou32(char *str)
{
    unsigned long temp = 0;
    unsigned long fact = 1;
    unsigned char len = strlen(str);
    unsigned char i;
    for(i = len; i > 0; i--)
    {
        temp+=((str[i-1] - 0x30) * fact);
        fact *= 10;
    }
    return temp;
}

#endif /* _DISP_LIB_H_ */
