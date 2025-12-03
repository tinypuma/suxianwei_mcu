/*
 * Copyright (c) 2018-2024, Trorsionway Development Team
 *
 * SPDX-License-Identifier: MIT
 *
 * Change Logs:
 * Date           Author            Notes
 * 2024-01-05     ChengBingBing     the first version
 */
#include "ahmi_com.h"
#include "GeneralComExe.h"
#include "protocol_uart.h"
#include "rtthread.h"
#include "rtdevice.h"
#include "gc90x_shmemmanage.h"

#ifdef RT_USING_AHMI_COM_GC95XX

static AHCOM_tstConfig stConfig;
static rt_device_t serial;
static struct rt_semaphore rx_sem;
static char ahcom_thread_stack[1024];
static struct rt_thread ahcom_thread;

static rt_err_t AHCOM__stUartRx(rt_device_t dev, rt_size_t size);
static void AHCOM__vUartTx(uint8_t* buf, uint16_t len);
static int AHCOM__vUartInit( void );
static void AHCOM__vThreadEntry( void* parameter );

void AHCOM_vInit( void )
{
    AHMIProtInitPara_t para;
    
#if defined(AHMI_COM_FRAME_VER_REGION_FOLLOW_CFG)
    if (0 == stConfig.u8VerisonValid)
    {
        para.mProtVersion = PROT_VERSION_NOT_SUPPORT;
    }
    else if (1 == stConfig.u8VerisonValid)
    {
        para.mProtVersion = PROT_VERSION_SUPPORT;
    }
    else
    {
        para.mProtVersion = PROT_VERSION_NOT_SUPPORT;
    }
#elif defined(AHMI_COM_FRAME_VER_REGION_DIS)
    para.mProtVersion = PROT_VERSION_NOT_SUPPORT;
#elif defined(AHMI_COM_FRAME_VER_REGION_EN)
    para.mProtVersion = PROT_VERSION_SUPPORT;
#else
    para.mProtVersion = PROT_VERSION_NOT_SUPPORT;
#endif
    
#if defined(AHMI_COM_FRAME_VERIFY_REGION_FOLLOW_CFG)
    if (0 == stConfig.u8VerifyType)
    {
        para.DataVerify = DATA_VERIFY_TYPE_NONE;
    }
    else if (1 == stConfig.u8VerifyType)
    {
        para.DataVerify = DATA_VERIFY_TYPE_CRC16_MODBUS;
    }
    else if (2 == stConfig.u8VerifyType)
    {
        para.DataVerify = DATA_VERIFY_TYPE_CHECKSUM16;
    }
    else
    {
        para.DataVerify = DATA_VERIFY_TYPE_CRC16_MODBUS;
    }
#elif defined(AHMI_COM_FRAME_VERIFY_REGION_DIS)
    para.DataVerify = DATA_VERIFY_TYPE_NONE;
#elif defined(AHMI_COM_FRAME_VERIFY_REGION_CRC)
    para.DataVerify = DATA_VERIFY_TYPE_CRC16_MODBUS;
#elif defined(AHMI_COM_FRAME_VERIFY_REGION_CHECKSUM)
    para.DataVerify = DATA_VERIFY_TYPE_CHECKSUM16;
#else
    para.DataVerify = DATA_VERIFY_TYPE_CRC16_MODBUS;
#endif
    para.pResponseCallbackFunc = AHCOM__vUartTx;
    ProtUart_Init(&para);
    
    ShareMemory_RegisterWriteRegCallback((WriteReg_RespCallback)GeneralCom_WriteRegRespCbfunc);
    ShareMemory_RegisterWriteStrRegCallback(GeneralCom_WriteStrRegRespCbfunc);

    rt_thread_init(&ahcom_thread, "ahmi com", AHCOM__vThreadEntry,RT_NULL,ahcom_thread_stack,sizeof(ahcom_thread_stack),3,5);
    rt_thread_startup(&ahcom_thread);

    rt_kprintf("create ahcom thread\r\n");
}
INIT_APP_EXPORT(AHCOM_vInit);

static rt_err_t AHCOM__stUartRx(rt_device_t dev, rt_size_t size)
{
    rt_sem_release(&rx_sem);

    return RT_EOK;
}

static void AHCOM__vUartTx(uint8_t* buf, uint16_t len)
{
    rt_device_write(serial, 0, buf, len);
}

static int AHCOM__vUartInit( void )
{
    struct serial_configure cfg = RT_SERIAL_CONFIG_DEFAULT;
    
    /* 查找串口设备 */
    serial = rt_device_find(AHMI_COM_UART_DEVICE);
    if (!serial)
    {
        rt_kprintf("find %s failed!\n", AHMI_COM_UART_DEVICE);
        return RT_ERROR;
    }

    rt_sem_init(&rx_sem, "rx_sem", 0, RT_IPC_FLAG_PRIO);
    rt_device_set_rx_indicate(serial, AHCOM__stUartRx);

    cfg.baud_rate = AHMI_COM_UART_BAUDRATE;
    cfg.data_bits = DATA_BITS_8;
    cfg.stop_bits = STOP_BITS_1;
    cfg.bufsz = AHMI_COM_BUF_SIZE;
    cfg.parity = PARITY_NONE;
    rt_device_control(serial, RT_DEVICE_CTRL_CONFIG, &cfg);
    rt_device_open(serial, RT_DEVICE_FLAG_INT_RX);
}
INIT_BOARD_EXPORT(AHCOM__vUartInit);

static void AHCOM__vThreadEntry( void* parameter )
{
    uint8_t buf[32];
    uint8_t len;
    
    while (1)
    {
        while (len = rt_device_read(serial, -1, &buf[0], 32))
        {
            ProtUart_Decode((uint8_t*)&buf[0], len, NULL);
        }
        rt_sem_take(&rx_sem, RT_WAITING_FOREVER);
    }
}
#endif
