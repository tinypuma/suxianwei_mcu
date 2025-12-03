/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-09-20     mazy         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_SHAREDRAM_MODULE_ENABLED

static SharedRAM_TypeDefPtr s_sharedRamPtr = (SharedRAM_TypeDefPtr)SHAREDRAM_BASE;

#ifdef CPU_CORE_0
static uint8_t s_setIdx = 1;  // cpu0 set second area to notify cpu1 sync and communicate
static uint8_t s_proIdx = 0;  // cpu0 read first area that cpu1 modified, then process the message
#elif (defined CPU_CORE_1)
static uint8_t s_setIdx = 0;
static uint8_t s_proIdx = 1;
#else
#error please define CPU_CORE_0 or CPU_CORE_1
#endif

#ifdef USE_SHAREDRAM_EVENT_GROUP
static rt_event_t s_evtGroupPtr[SHAREDRAM_EVENT_NUM];
#endif
#ifdef USE_SHAREDRAM_MESSAGE_QUEUE
static rt_mq_t s_mqPtr[SHAREDRAM_MQ_NUM];
#endif


void HAL_SharedRAM_InterruptDISABLE(void)
{
    ECLIC_DisableIRQ(SHMEM_IRQn);
}

void HAL_SharedRAM_InterruptENABLE(void)
{
    ECLIC_Register_IRQ(SHMEM_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 3, 0, NULL);
    __enable_irq();
}

#ifdef CPU_CORE_0
/**
 * @brief. SharedRAM clear interrupt of CPU0.  This function should be called by CPU0.
 */
void HAL_SharedRAM_ClearInterrupt0()
{
    ((volatile uint32_t *)SHAREDRAM_BASE)[1020] = 0;
}

/**
 * @brief. SharedRAM set interrupt of CPU1.  This function should be called by CPU0.
 */
void HAL_SharedRAM_SetInterrupt1()
{
    ((volatile uint32_t *)SHAREDRAM_BASE)[1023] = 0;
}
#endif

#ifdef CPU_CORE_1
/**
 * @brief. SharedRAM clear interrupt of CPU1.  This function should be called by CPU1.
 */
void HAL_SharedRAM_ClearInterrupt1()
{
    ((volatile uint32_t *)SHAREDRAM_BASE)[1022] = 0;
}

/**
 * @brief. SharedRAM set interrupt of CPU0.  This function should be called by CPU1.
 */
void HAL_SharedRAM_SetInterrupt0()
{
    ((volatile uint32_t *)SHAREDRAM_BASE)[1021] = 0;
}

#endif

void HAL_SharedRAM_ClearInterrupt()
{
#ifdef CPU_CORE_0
    ((volatile uint32_t *)SHAREDRAM_BASE)[1020] = 1;  //clear cpu0 interrupt
#else
    ((volatile uint32_t *)SHAREDRAM_BASE)[1022] = 1;  //clear cpu1 interrupt
#endif
}

void ShareMemory_ClearITFlagWithWriteAddress(uint32_t address)
{
#ifdef CPU_CORE_0
    ((volatile uint32_t *)SHAREDRAM_BASE)[1020] = address;  //clear cpu0 interrupt
#else
    ((volatile uint32_t *)SHAREDRAM_BASE)[1022] = address;  //clear cpu1 interrupt
#endif
}

void HAL_SharedRAM_SetInterrupt()
{
#ifdef CPU_CORE_0
    ((volatile uint32_t *)SHAREDRAM_BASE)[1023] = 1;  //set cpu1 interrupt
#else
    ((volatile uint32_t *)SHAREDRAM_BASE)[1021] = 1;  //set cpu0 interrupt
#endif
}

void ShareMemory_SendITFlagWithWriteAddress(uint32_t address)
{
#ifdef CPU_CORE_0
    ((volatile uint32_t *)SHAREDRAM_BASE)[1023] = address;  //set cpu1 interrupt
#else
    ((volatile uint32_t *)SHAREDRAM_BASE)[1021] = address;  //set cpu0 interrupt
#endif
}

static void Trig_Interrupt(void)
{
#ifdef CPU_CORE_0
    HAL_SharedRAM_SetInterrupt1();
#elif (defined CPU_CORE_1)
    HAL_SharedRAM_SetInterrupt0();
#else
    #error please define CPU_CORE_0 or CPU_CORE_1
#endif
}

#ifdef USE_SHAREDRAM_EVENT_GROUP
static void _EventGroup_Init(void)
{
#ifdef CPU_CORE_0
    uint16_t id = 1;
#elif (defined CPU_CORE_1)
    uint16_t id = 0;
#else
    #error please define CPU_CORE_0 or CPU_CORE_1
#endif

    s_sharedRamPtr->channel[id].evtHead.busyFlag = 0;
    s_sharedRamPtr->channel[id].evtHead.id = 0xFF;
    for(uint8_t j=0; j<SHAREDRAM_EVENT_NUM; j++)
    {
        s_sharedRamPtr->channel[id].event[j] = 0;
    }

    for(uint8_t i=0; i<SHAREDRAM_EVENT_NUM; i++)
    {
        char name[10] = {'s', 'r', 'e', 'v', 't', '\0', '\0', '\0', '\0', '\0'};
        name[5] = i / 100 + '0';
        name[6] = (i % 100) / 10 + '0';
        name[7] = i % 10 + '0';
        if(s_evtGroupPtr[i] == NULL)
        {
            s_evtGroupPtr[i] = rt_event_create(name, RT_IPC_FLAG_PRIO);
        }
    }
}

int32_t HAL_SharedRAM_Send_Event(uint8_t index, uint32_t set)
{
    CHECK_SHARED_RAM_OUTBOUND();
    if(index >= SHAREDRAM_EVENT_NUM)
    {
        return -2;
    }
    if(s_sharedRamPtr->channel[s_setIdx].evtHead.busyFlag != 0)
    {
        return -3;
    }
    if((index != s_sharedRamPtr->channel[s_setIdx].evtHead.id) &&
       (s_sharedRamPtr->channel[s_setIdx].evtHead.id != 0xFF))
    {
        return -4;
    }
    s_sharedRamPtr->channel[s_setIdx].evtHead.busyFlag = 1;
    s_sharedRamPtr->channel[s_setIdx].evtHead.id = index;
    s_sharedRamPtr->channel[s_setIdx].event[index] |= set;
    s_sharedRamPtr->channel[s_setIdx].evtHead.busyFlag = 0;
    Trig_Interrupt();
    return 0;
}

static int32_t _Pro_SREvent(void)
{
    CHECK_SHARED_RAM_OUTBOUND();
    if(s_sharedRamPtr->channel[s_proIdx].evtHead.busyFlag != 0)
    {
        return -1;
    }
    s_sharedRamPtr->channel[s_proIdx].evtHead.busyFlag = 1;
    uint8_t idx = s_sharedRamPtr->channel[s_proIdx].evtHead.id;
    uint32_t eventFlag = s_sharedRamPtr->channel[s_proIdx].event[idx];
    if((eventFlag != 0) && (idx < SHAREDRAM_EVENT_NUM) && (s_evtGroupPtr[idx] != NULL))
    {
        rt_event_send(s_evtGroupPtr[idx], eventFlag);
        s_sharedRamPtr->channel[s_proIdx].event[idx] = 0;
    }
    s_sharedRamPtr->channel[s_proIdx].evtHead.id = 0xFF;
    s_sharedRamPtr->channel[s_proIdx].evtHead.busyFlag = 0;
    return 0;
}

rt_event_t HAL_SharedRAM_Get_EvtPtr(uint8_t index)
{
    if(index >= SHAREDRAM_EVENT_NUM)
    {
        return NULL;
    }
    return s_evtGroupPtr[index];
}
#endif

#ifdef USE_SHAREDRAM_MESSAGE_QUEUE
static void _MQ_Init(void)
{
#ifdef CPU_CORE_0
    uint16_t id = 1;
#elif (defined CPU_CORE_1)
    uint16_t id = 0;
#else
    #error please define CPU_CORE_0 or CPU_CORE_1
#endif

    s_sharedRamPtr->channel[id].mqHead.normalId = 0xFF;
    s_sharedRamPtr->channel[id].mqHead.urgentId = 0xFF;
    s_sharedRamPtr->channel[id].mqHead.normalMQFlag = 0;
    s_sharedRamPtr->channel[id].mqHead.urgentMQFlag = 0;
    s_sharedRamPtr->channel[id].mqHead.normalMsgSize = 0;
    s_sharedRamPtr->channel[id].mqHead.urgentMsgSize = 0;
    s_sharedRamPtr->channel[id].mqHead.busyFlag = 0;
    memset((void*)(s_sharedRamPtr->channel[id].mqPool), 0, SHAREDRAM_MQ_NUM*SHAREDRAM_MQ_MES_NUM*SHAREDRAM_MQ_MES_LEN);

    for(uint8_t i=0; i<SHAREDRAM_MQ_NUM; i++)
    {
        char name[10] = {'s', 'r', 'm', 'q', '\0', '\0', '\0', '\0', '\0', '\0'};
        name[4] = i / 100 + '0';
        name[5] = (i % 100) / 10 + '0';
        name[6] = i % 10 + '0';
        if(s_mqPtr[i] == NULL)
        {
            s_mqPtr[i] = rt_mq_create(name, SHAREDRAM_MQ_MES_LEN, SHAREDRAM_MQ_MES_NUM, RT_IPC_FLAG_PRIO);
        }
    }
}

int32_t HAL_SharedRAM_Send_NormalMsg(uint8_t index, const uint8_t *buf, uint32_t size)
{
    CHECK_SHARED_RAM_OUTBOUND();
    if(index >= SHAREDRAM_MQ_NUM)
    {
        return -2;
    }
    if((s_sharedRamPtr->channel[s_setIdx].mqHead.busyFlag != 0) ||
       (s_sharedRamPtr->channel[s_setIdx].mqHead.normalMQFlag != 0))  // normalMQFlag is not zero, can't store a new message
    {
        return -3;
    }
    if((index != s_sharedRamPtr->channel[s_setIdx].mqHead.normalId) &&
       (s_sharedRamPtr->channel[s_setIdx].mqHead.normalId != 0xFF))
    {
        return -4;
    }
    if(size > SHAREDRAM_MQ_MES_LEN)
    {
        return -5;
    }
    s_sharedRamPtr->channel[s_setIdx].mqHead.busyFlag = 1;
    uint8_t *destPtr = (uint8_t *)(s_sharedRamPtr->channel[s_setIdx].mqPool) + ((uint32_t)index)*SHAREDRAM_MQ_MES_NUM*SHAREDRAM_MQ_MES_LEN + SHAREDRAM_MQ_MES_LEN;
    memcpy(destPtr, buf, size);
    s_sharedRamPtr->channel[s_setIdx].mqHead.normalId = index;
    s_sharedRamPtr->channel[s_setIdx].mqHead.normalMQFlag = 1;
    s_sharedRamPtr->channel[s_setIdx].mqHead.normalMsgSize = size;
    s_sharedRamPtr->channel[s_setIdx].mqHead.busyFlag = 0;
    Trig_Interrupt();
    return 0;
}

int32_t HAL_SharedRAM_Send_UrgentMsg(uint8_t index, const uint8_t *buf, uint32_t size)
{
    CHECK_SHARED_RAM_OUTBOUND();
    if(index >= SHAREDRAM_MQ_NUM)
    {
        return -1;
    }
    if((s_sharedRamPtr->channel[s_setIdx].mqHead.busyFlag != 0) ||
       (s_sharedRamPtr->channel[s_setIdx].mqHead.urgentMQFlag != 0))  // urgentMQFlag is not zero, can't store a new message
    {
        return -2;
    }
    if((index != s_sharedRamPtr->channel[s_setIdx].mqHead.urgentId) &&
       (s_sharedRamPtr->channel[s_setIdx].mqHead.urgentId != 0xFF))
    {
        return -3;
    }
    if(size > SHAREDRAM_MQ_MES_LEN)
    {
        return -4;
    }
    s_sharedRamPtr->channel[s_setIdx].mqHead.busyFlag = 1;
    uint8_t *destPtr = (uint8_t *)(s_sharedRamPtr->channel[s_setIdx].mqPool) + ((uint32_t)index)*SHAREDRAM_MQ_MES_NUM*SHAREDRAM_MQ_MES_LEN;
    memcpy(destPtr, buf, size);
    s_sharedRamPtr->channel[s_setIdx].mqHead.urgentId = index;
    s_sharedRamPtr->channel[s_setIdx].mqHead.urgentMQFlag = 1;
    s_sharedRamPtr->channel[s_setIdx].mqHead.urgentMsgSize = size;
    s_sharedRamPtr->channel[s_setIdx].mqHead.busyFlag = 0;
    Trig_Interrupt();
    return 0;
}

static int32_t _Pro_SR_Mq(void)
{
    if(s_sharedRamPtr->channel[s_proIdx].mqHead.busyFlag != 0)
    {
        return -1;
    }
    s_sharedRamPtr->channel[s_proIdx].mqHead.busyFlag = 1;
    uint8_t idx = s_sharedRamPtr->channel[s_proIdx].mqHead.urgentId;
    if((s_sharedRamPtr->channel[s_proIdx].mqHead.urgentMQFlag != 0) && (idx < SHAREDRAM_MQ_NUM)  && (s_mqPtr[idx] != NULL))
    {
        uint8_t *ptr = (uint8_t *)(s_sharedRamPtr->channel[s_proIdx].mqPool) + ((uint32_t)idx)*SHAREDRAM_MQ_MES_NUM*SHAREDRAM_MQ_MES_LEN;
        rt_mq_send(s_mqPtr[idx], ptr, s_sharedRamPtr->channel[s_proIdx].mqHead.urgentMsgSize);
        s_sharedRamPtr->channel[s_proIdx].mqHead.urgentMQFlag = 0;
        s_sharedRamPtr->channel[s_proIdx].mqHead.urgentId = 0xFF;
    }
    idx = s_sharedRamPtr->channel[s_proIdx].mqHead.normalId;
    if((s_sharedRamPtr->channel[s_proIdx].mqHead.normalMQFlag != 0) && (idx < SHAREDRAM_MQ_NUM) && (s_mqPtr[idx] != NULL))
    {
        uint8_t *ptr = (uint8_t *)(s_sharedRamPtr->channel[s_proIdx].mqPool) + ((uint32_t)idx)*SHAREDRAM_MQ_MES_NUM*SHAREDRAM_MQ_MES_LEN + SHAREDRAM_MQ_MES_LEN;
        rt_mq_send(s_mqPtr[idx], ptr, s_sharedRamPtr->channel[s_proIdx].mqHead.normalMsgSize);
        s_sharedRamPtr->channel[s_proIdx].mqHead.normalMQFlag = 0;
        s_sharedRamPtr->channel[s_proIdx].mqHead.normalId = 0xFF;
    }
    s_sharedRamPtr->channel[s_proIdx].mqHead.busyFlag = 0;
    return 0;
}

rt_mq_t HAL_SharedRAM_Get_MQPtr(uint8_t index)
{
    if(index >= SHAREDRAM_MQ_NUM)
    {
        return NULL;
    }
    return s_mqPtr[index];
}
#endif

__WEAK int32_t HAL_SharedRAM_InterruptCallback(void)
{
    return 0;
}

void HAL_SHARE_MEMORY_IRQHandler(void)
{
#ifdef CPU_CORE_0
    if( (((volatile uint32_t *)SHAREDRAM_BASE)[1021] == 0) )
    {
        HAL_SharedRAM_ClearInterrupt0();
#elif (defined CPU_CORE_1)
    if( (((volatile uint32_t *)SHAREDRAM_BASE)[1023] == 0) )
    {
        HAL_SharedRAM_ClearInterrupt1();
#else
        #error please define CPU_CORE_0 or CPU_CORE_1
#endif

#ifdef USE_SHAREDRAM_EVENT_GROUP
        _Pro_SREvent();
#endif

#ifdef USE_SHAREDRAM_MESSAGE_QUEUE
        _Pro_SR_Mq();
#endif
    }
    else
    {
        HAL_SharedRAM_InterruptCallback();
    }
}

__WEAK int32_t HAL_SharedRAM_InitCallback(void)
{
    return 0;
}

void HAL_SharedRAM_Init(void)
{
#ifdef USE_SHAREDRAM_EVENT_GROUP
    _EventGroup_Init();
#endif
#ifdef USE_SHAREDRAM_MESSAGE_QUEUE
    _MQ_Init();
#endif

    //此部分代码在bootloader中执行
//    for(uint32_t i=0U; i<PERI_TOTAL_NUM; i++)
//    {
//        s_sharedRamPtr->periLock[i].mode = PERI_LOCK_ONESELF;
//        s_sharedRamPtr->periLock[i].sta = PERIPHERAL_IDLE;
//    }

    HAL_SharedRAM_InitCallback();
}

static uint32_t s_periBaseAddr[PERI_TOTAL_NUM] =
{
    (uint32_t)CANFD0,//PERI_CAN_FD0
    (uint32_t)CANFD1,//PERI_CAN_FD1
    (uint32_t)TIM0,//PERI_TIMER0
    (uint32_t)TIM1,//PERI_TIMER1
    (uint32_t)TIM2,//PERI_TIMER2
    (uint32_t)TIM3,//PERI_TIMER3
    (uint32_t)TIM4,//PERI_TIMER4
    (uint32_t)TIM5,//PERI_TIMER5
    (uint32_t)TIM6,//PERI_TIMER6
    (uint32_t)CAN0,//PERI_CAN0
    (uint32_t)CAN1,//PERI_CAN1
    (uint32_t)I2C0,//PERI_IIC0
    (uint32_t)I2C1,//PERI_IIC1
    (uint32_t)I2C2,//PERI_IIC2
    (uint32_t)I2C3,//PERI_IIC3
    (uint32_t)UART0,//PERI_UART0
    (uint32_t)UART1,//PERI_UART1
    (uint32_t)UART2,//PERI_UART2
    (uint32_t)UART3,//PERI_UART3
    (uint32_t)UART4,//PERI_UART4
    (uint32_t)UART5,//PERI_UART5
    (uint32_t)SPI0,//PERI_SPI0
    (uint32_t)SPI1,//PERI_SPI1
    (uint32_t)SPI2,//PERI_SPI2
    (uint32_t)SPI3,//PERI_SPI3
    (uint32_t)SPI4,//PERI_SPI4
    (uint32_t)I2S,//PERI_IIS
    0,//PERI_ADC0
    0,//PERI_ADC1
    0,//PERI_AUDIO
    0,//PERI_STEP_MOTOR
    (uint32_t)IWDG_CPU0,//PERI_IDWG_CPU0
    (uint32_t)IWDG_CPU1,//PERI_IDWG_CPU1
    (uint32_t)RTC,//PERI_RTC
    0,//PERI_SDIO
    0,//PERI_USB
    0,//PERI_GMAC
    (uint32_t)TIM10,//PERI_TIMER10
    0,//PERI_DISPLAY
    0,//PERI_VIDEO
    0,//PERI_H264
    0,//PERI_H264PP
    0,//PERI_RESERVED_01
    0,//PERI_RESERVED_02
    0,//PERI_RESERVED_03
    0,//PERI_RESERVED_04
    0,//PERI_RESERVED_05
    0,//PERI_RESERVED_06
    0,//PERI_RESERVED_07
    0,//PERI_RESERVED_08
    0,//PERI_RESERVED_09
    0,//PERI_RESERVED_10
    0,//PERI_RESERVED_11
    0,//PERI_RESERVED_12
    0,//PERI_RESERVED_13
};

static SR_PeriIndex Get_PeriIndex(uint32_t baseAddr)
{
    for(uint32_t i=0; i<PERI_TOTAL_NUM; i++)
    {
        if(baseAddr == s_periBaseAddr[i])
        {
            return i;
        }
    }
    return PERI_TOTAL_NUM;
}


uint8_t Check_SRLockSta(uint32_t baseAddr)
{
    uint8_t ret = 0;

    SR_PeriIndex index = Get_PeriIndex(baseAddr);
    if(PERI_TOTAL_NUM == index)
    {
        return ret;
    }

    SR_PeripheralLock *lock = s_sharedRamPtr->periLock;
    if(lock[index].mode == PERI_LOCK_ONESELF)  //own by only one core
    {
        switch(lock[index].sta)
        {
        case PERIPHERAL_IDLE:
            ret = 1;
            break;
        case PERIPHERAL_INITED_BY_CPU0:
        case PERIPHERAL_RUNNING_ON_CPU0:
#if (defined CPU_CORE_0)
            ret = 1;
#else
            ret = 0;
#endif
            break;
        case PERIPHERAL_INITED_BY_CPU1:
        case PERIPHERAL_RUNNING_ON_CPU1:
#if (defined CPU_CORE_1)
            ret = 1;
#else
            ret = 0;
#endif
            break;
        default:
            ret = 0;
            break;
        }
    }
    else  //Time Division Multiplexing
    {

    }

    return ret;
}

void Set_SRLockSta(uint32_t baseAddr, SR_PeripheralSta sta)
{
    SR_PeriIndex index = Get_PeriIndex(baseAddr);
    if(PERI_TOTAL_NUM == index)
    {
        return ;
    }

    SR_PeripheralLock *lock = s_sharedRamPtr->periLock;
    lock[index].sta = sta;
}

#endif /* HAL_SHAREDRAM_MODULE_ENABLED */
