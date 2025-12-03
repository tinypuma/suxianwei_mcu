/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-30     huyt       the first version
 */
#ifndef _MONGOOSE_CONFIG_H_
#define _MONGOOSE_CONFIG_H_

// See https://mongoose.ws/documentation/#build-options
#define MG_ARCH         MG_ARCH_RTTHREAD
#define MG_DEVICE       MG_DEVICE_CUSTOM


#define MG_ENABLE_LWIP              1 //lwIP network stack
//#define MG_ENABLE_FREERTOS_TCP      1//Amazon FreeRTOS-Plus-TCP network stack

//#define MG_ENABLE_TCPIP             1//Built-in Mongoose network stack
#define MG_ENABLE_SOCKET            1


#define MG_ENABLE_POSIX_FS          1
//#define MG_ENABLE_PACKED_FS         1
//#define MG_ENABLE_CUSTOM_MILLIS     1
//#define MG_ENABLE_CUSTOM_RANDOM     1
//#define MG_ENABLE_EPOLL             1
//#define MG_ENABLE_IPV6              1
#define MG_ENABLE_FATFS             1


#endif /* _MONGOOSE_CONFIG_H_ */
