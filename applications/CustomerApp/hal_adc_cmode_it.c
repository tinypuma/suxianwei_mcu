/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-11-22     Administrator       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include <drv_dma.h>
#include "gc90xx.h"

//示例为PB10，通过杜邦线上拉下拉
#define TEST_ADC                        ADC1            //ADC0 OR ADC1
#define TEST_ADC_CHANNEL                ADC_CHANNEL_5   /* ADC 通道 */
#define TEST_ADCx_IRQn                  ADC1_IRQn       /* ADC中断选择 */
#define TEST_ADC_fullThreshold          16

typedef struct mq_msg
{
    uint16_t buff_handler[TEST_ADC_fullThreshold];
    rt_size_t size;
}msg_adc_t;

static void HAL_ADC_MspInit_Cmode(ADC_HandleTypeDef* hadc);
static void TEST_HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc);

static ADC_HandleTypeDef handle_adc;
static msg_adc_t msg_adc;
static rt_mq_t adc_mq;

static void TSET_ADC_IRQHandler(void)
{
    HAL_ADC_IRQHandler(&handle_adc);
}

static void TSET_HAL_ADC_ErrorCallback(ADC_HandleTypeDef *hadc)
{
    rt_kprintf("Error = %d\n",hadc->ErrorCode);
}

static void TEST_HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    msg_adc_t msg;

    rt_memset(&msg, 0, sizeof(msg));

    msg.size = hadc->Init.FullSize;
    HAL_ADC_Stop_IT(hadc);
    HAL_ADC_GetValue(hadc, msg.buff_handler, msg.size);

    if(RT_ERROR == rt_mq_send_interruptible(adc_mq, &msg, sizeof(msg_adc_t)))
    {
        rt_kprintf(" rt_mq_send adc_mq err \r\n ");
    }
}

static void HAL_ADC_MspInit_Cmode(ADC_HandleTypeDef* hadc)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    HAL_GPIO_StructInit(&GPIO_InitStruct);

    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_InitStruct.Alternate = (uint32_t)GPIO_AF0;
    GPIO_InitStruct.Pin = GPIO_PIN_10;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

void hal_adc_cmode_it_thread(void *argv)
{
    rt_err_t result;
    msg_adc_t msg;

    adc_mq = rt_mq_create("adc_mq", sizeof(msg_adc_t), 1, RT_IPC_FLAG_FIFO);
    if (RT_NULL == adc_mq)
    {
        rt_kprintf("create adc_mq failed.\n");
        while(1);
    }

    HAL_RCC_SetADC1PreDiv(APBtoADC_PRE_DIV2);

    handle_adc.Instance = TEST_ADC;
    HAL_ADC_StructInit(&handle_adc);

    HAL_ADC_RegisterCallback(&handle_adc, HAL_ADC_MSPINIT_CB_ID, HAL_ADC_MspInit_Cmode);

    handle_adc.Init.Channel = TEST_ADC_CHANNEL;
    handle_adc.Init.ClockDiv = 0x0F;
    handle_adc.Init.Mode = ADC_CONVERT_CONTINUE_MODE;
    handle_adc.Init.FullSize = ADC_FIFO_DEPTH - 1;
    HAL_ADC_Init(&handle_adc);

    HAL_ADC_RegisterCallback(&handle_adc, HAL_ADC_CONVERSION_COMPLETE_CB_ID, TEST_HAL_ADC_ConvCpltCallback);
    HAL_ADC_RegisterCallback(&handle_adc, HAL_ADC_ERROR_CB_ID, TSET_HAL_ADC_ErrorCallback);
    ECLIC_Register_IRQ(TEST_ADCx_IRQn, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 0, TSET_ADC_IRQHandler);

    HAL_ADC_SetChannel(&handle_adc, TEST_ADC_CHANNEL);
    HAL_ADC_Start_IT(&handle_adc);
    __HAL_ADC_WAIT_DONE(&handle_adc);

    for(;;)
    {
        if (rt_mq_recv(adc_mq, &msg, sizeof(msg_adc_t), RT_WAITING_FOREVER))
        {
            HAL_ADC_Start_IT(&handle_adc);

            for(uint16_t i = 0; i < msg.size; i++)
            {
               rt_kprintf("val[%d]=%4d,= %d.%04d\n",i,msg.buff_handler[i], (msg.buff_handler[i] * 33000 / 1024)/10000,(msg.buff_handler[i] * 33000 / 1024)%10000);
            }
        }

        rt_thread_delay(50);
    }
}

#define THREAD_PRIORITY    20
#define THREAD_STACK_SIZE  2048
#define THREAD_TIMESLICE   5
static struct rt_thread tid_adc_cmode_it;
rt_align(64)
static rt_uint8_t thread_stack[THREAD_STACK_SIZE];

int create_hal_adc_cmode_it_thread(void)
{
    rt_thread_init(&tid_adc_cmode_it, "hal_adc", hal_adc_cmode_it_thread, NULL, thread_stack,
                   THREAD_STACK_SIZE, THREAD_PRIORITY, THREAD_TIMESLICE);
    rt_thread_startup(&tid_adc_cmode_it);

    return 0;
}

int hal_adc_cmode_it_impl(void)
{
    create_hal_adc_cmode_it_thread();
}
INIT_APP_EXPORT(hal_adc_cmode_it_impl);
