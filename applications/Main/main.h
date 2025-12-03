/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2023-08-14     huyt         the first version
 */
#ifndef _MAIN_H_
#define _MAIN_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifdef CONFIG_USER_CUSTOMER_APP_ENABLE
#include "CustomerAppMain.h"
#endif

#ifdef CONFIG_USER_RTC_CALIBRATE_ENABLE
#include "timer_10ms.h"
#endif

#ifdef CONFIG_USER_WDT_ENABLE
#include "wdg.h"
#endif


int main(int argc, char *argv[]);

#ifdef __cplusplus
}
#endif

#endif /* _MAIN_H_ */
