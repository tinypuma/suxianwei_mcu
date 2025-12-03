/**
  ******************************************************************************
  * @file    gc9005_hal_sharedRam.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-18
  * @brief   This file contains all the functions prototypes for the sharedRam
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_SHAREDRAM_H__
#define __GC9005_HAL_SHAREDRAM_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>
#include <rtthread.h>
#include <string.h>
#include "system_gc9005.h"
/**********************************************************************************************
*shared memory support 1 bytes read and write operation
*shared memory has 4K capacity, 0-1K for GC9003 communication design, 1-4K for new design
*shared memory last 16 bytes be used to trigger and clear interrupt, can't store user data
*shared memory new design will simplify two core communication, and adapt rt-thread perfect
**********************************************************************************************/



#define USE_SHAREDRAM_EVENT_GROUP
#define USE_SHAREDRAM_MESSAGE_QUEUE

#define SHAREDRAM_SIZE  4096
#define SHAREDRAM_BASE  0x41000000

#ifdef USE_SHAREDRAM_EVENT_GROUP
#define SHAREDRAM_EVENT_NUM  5
typedef struct
{
    __IO uint8_t id;        // must be less or equal SHAREDRAM_EVENT_NUM
    __IO uint8_t busyFlag;  // only one cpu core own the flag, the other cpu core must wait release
} SR_EvtHead_TypeDef;
#endif

#ifdef USE_SHAREDRAM_MESSAGE_QUEUE
#define SHAREDRAM_MQ_NUM      5
#define SHAREDRAM_MQ_MES_NUM  2  // the first is urgent message, the second is normal message, don't modify this code
#define SHAREDRAM_MQ_MES_LEN  128
typedef struct
{
    __IO uint8_t  normalId;  // must be less or equal SHAREDRAM_MQ_NUM
    __IO uint8_t  urgentId;  // must be less or equal SHAREDRAM_MQ_NUM
    __IO uint8_t  normalMQFlag;  // normal message flag
    __IO uint8_t  urgentMQFlag;  // urgent message flag
    __IO uint16_t normalMsgSize; // normal message size
    __IO uint16_t urgentMsgSize; // urgent message size
    __IO uint8_t  busyFlag;      // only one cpu core own the flag, the other cpu core must wait release
} SR_MQHead_TypeDef;
#endif

typedef enum
{
    PERI_CAN_FD0,
    PERI_CAN_FD1,
    PERI_TIMER0,
    PERI_TIMER1,
    PERI_TIMER2,
    PERI_TIMER3,
    PERI_TIMER4,
    PERI_TIMER5,
    PERI_TIMER6,
    PERI_CAN2,
    PERI_CAN3,
    PERI_I2C0,
    PERI_I2C1,
    PERI_I2C2,
    PERI_I2C3,
    PERI_UART0,
    PERI_UART1,
    PERI_UART2,
    PERI_UART3,
    PERI_UART4,
    PERI_UART5,
    PERI_SPI0,
    PERI_SPI1,
    PERI_SPI2,
    PERI_SPI3,
    PERI_SPI4,
    PERI_I2S,
    PERI_ADC0,
    PERI_ADC1,
    PERI_AUDIO,
    PERI_STEP_MOTOR,
    PERI_IDWG_CPU0,
    PERI_IDWG_CPU1,
    PERI_RTC,
    PERI_SDIO,
    PERI_USB,
    PERI_GMAC,
    PERI_TIMER10,
    PERI_DISPLAY,
    PERI_VIDEO,
    PERI_H264,
    PERI_H264PP,
    PERI_RESERVED_01,
    PERI_RESERVED_02,
    PERI_RESERVED_03,
    PERI_RESERVED_04,
    PERI_RESERVED_05,
    PERI_RESERVED_06,
    PERI_RESERVED_07,
    PERI_RESERVED_08,
    PERI_RESERVED_09,
    PERI_RESERVED_10,
    PERI_RESERVED_11,
    PERI_RESERVED_12,
    PERI_RESERVED_13,
    PERI_TOTAL_NUM
} SR_PeriIndex;

typedef enum
{
    PERI_LOCK_ONESELF,
    PERI_LOCK_BY_TIME_SLICE,
} SR_PeriLockMode;

typedef enum
{
    PERIPHERAL_IDLE,
    PERIPHERAL_INITED,
    PERIPHERAL_INITED_BY_CPU0,
    PERIPHERAL_INITED_BY_CPU1,
    PERIPHERAL_RUNNING,
    PERIPHERAL_RUNNING_ON_CPU0,
    PERIPHERAL_RUNNING_ON_CPU1,
} SR_PeripheralSta;

typedef struct
{
    __IO uint8_t mode;  //SR_PeriLockMode
    __IO uint8_t sta;   //SR_PeripheralSta
} SR_PeripheralLock;

typedef struct
{
    __IO uint8_t data[1024];  // reserved for GC9003 sharedram communication framework
    struct
    {
#ifdef USE_SHAREDRAM_EVENT_GROUP
    __IO SR_EvtHead_TypeDef evtHead;
    __IO uint32_t event[SHAREDRAM_EVENT_NUM];  // event group
#endif
#ifdef USE_SHAREDRAM_MESSAGE_QUEUE
    __IO SR_MQHead_TypeDef mqHead;
    __IO uint8_t  mqPool[SHAREDRAM_MQ_NUM*SHAREDRAM_MQ_MES_NUM*SHAREDRAM_MQ_MES_LEN];  // message pool
#endif
    } channel[2];  // cpu1 send information to cpu0 by channel_0, and cpu0 send to cpu1 by channel_1
    SR_PeripheralLock periLock[PERI_TOTAL_NUM];  //在 PERI_TOTAL_NUM 是 219 的情况下，4K共享内存已经耗尽
} SharedRAM_TypeDef;

typedef SharedRAM_TypeDef* SharedRAM_TypeDefPtr;

#define CHECK_SHARED_RAM_OUTBOUND()                         \
    do{                                                     \
        if(sizeof(SharedRAM_TypeDef) > (SHAREDRAM_SIZE))    \
        { return -1; }                                      \
    }while(0);


void HAL_SharedRAM_InterruptDISABLE(void);
void HAL_SharedRAM_InterruptENABLE(void);

#ifdef CPU_CORE_0
void HAL_SharedRAM_ClearInterrupt0();
void HAL_SharedRAM_SetInterrupt1();
#endif
#ifdef CPU_CORE_1
void HAL_SharedRAM_ClearInterrupt1();
void HAL_SharedRAM_SetInterrupt0();
#endif

void HAL_SharedRAM_ClearInterrupt();
void ShareMemory_ClearITFlagWithWriteAddress(uint32_t address);
void HAL_SharedRAM_SetInterrupt();
void ShareMemory_SendITFlagWithWriteAddress(uint32_t address);

int32_t HAL_SharedRAM_Send_Event(uint8_t index, uint32_t set);
rt_event_t HAL_SharedRAM_Get_EvtPtr(uint8_t index);
int32_t HAL_SharedRAM_Send_NormalMsg(uint8_t index, const uint8_t *buf, uint32_t size);
int32_t HAL_SharedRAM_Send_UrgentMsg(uint8_t index, const uint8_t *buf, uint32_t size);
rt_mq_t HAL_SharedRAM_Get_MQPtr(uint8_t index);

void HAL_SHARE_MEMORY_IRQHandler(void);
void HAL_SharedRAM_Init(void);

uint8_t Check_SRLockSta(uint32_t baseAddr);
void Set_SRLockSta(uint32_t baseAddr, SR_PeripheralSta sta);

#if (USE_PERIPHERAL_LOCK == 0U)
#define __HAL_CHECK_PERI_LOCK(__PERI_INDEX__)
#define __HAL_SET_PERI_LOCK(__PERI_INDEX__, __PERI_STA__)
#else
#ifdef HAL_SHAREDRAM_MODULE_ENABLED
#define __HAL_CHECK_PERI_LOCK(__PERI_INDEX__)                                           \
        do{                                                                             \
            if(0 == Check_SRLockSta(__PERI_INDEX__))                                    \
            {                                                                           \
                rt_kprintf("peripherial(%08X) has been core1 used.\n", __PERI_INDEX__); \
               return HAL_BUSY;                                                         \
            }                                                                           \
          }while (0U)

#ifdef CPU_CORE_0
#define __HAL_SET_PERI_LOCK(__PERI_INDEX__, __PERI_STA__)                             \
                                  do{                                                 \
                                      Set_SRLockSta(__PERI_INDEX__, __PERI_STA__+1);  \
                                    }while (0U)
#else
#define __HAL_SET_PERI_LOCK(__PERI_INDEX__, __PERI_STA__)                             \
                                  do{                                                 \
                                      Set_SRLockSta(__PERI_INDEX__, __PERI_STA__+2);  \
                                    }while (0U)
#endif /* CPU_CORE_0 */
#else
#define __HAL_CHECK_PERI_LOCK(__PERI_INDEX__)
#define __HAL_SET_PERI_LOCK(__PERI_INDEX__, __PERI_STA__)
#endif /* HAL_SHAREDRAM_MODULE_ENABLED */

#endif /* USE_PERIPHERAL_LOCK */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_SHAREDRAM_H__ */
