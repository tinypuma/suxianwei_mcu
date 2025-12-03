/*
 * Copyright (c) 2022-2050, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2023-03-24     mazy         V1.0.1
 */
#include <gc90xx_hal.h>

#ifdef HAL_MOTOR_MODULE_ENABLED

void HAL_Motor_Init(StepMotor_HandleTypeDef *hmotor)
{
    // shake mode enable
    __HAL_SET_MCCTRL0_SHAKE_ENABLE(hmotor);
    // fast mode PWM run at 7bits ratio
    __HAL_SET_MCCTRL0_DEPTH_7BIT(hmotor);
    // wait mode stop MC clk
    __HAL_SET_MCCTRL0_WAIT_NO_EFFECT(hmotor);
    // prescale
    HAL_SET_Prescale(hmotor,MOTOR_PRESCALE_8);
    // counter overflow interrupt enable
    __HAL_SET_MCCTRL0_IT_ENABLE(hmotor);
    // set valid level to high, static channel output level to low
    __HAL_SET_MCCTRL0_RECIRC_H(hmotor);
    // set channel
    HAL_SET_Channel(hmotor,CHANNEL_ALL,MOTOR_CHANNEL_DELAY_0PWM|MOTOR_CHANNEL_ALIGN_LEFT|MOTOR_CHANNEL_WHOLE);
    // set period
    HAL_SET_Period(hmotor,0x001f);
    // set duty factor(must less period and period can't be zero)
    HAL_SET_Dutyfactor(hmotor, CHANNEL_1|CHANNEL_2, 0x000f);
    HAL_SET_Dutyfactor(hmotor, CHANNEL_3|CHANNEL_4, 0x001f);
    HAL_SET_Dutyfactor(hmotor, CHANNEL_5|CHANNEL_6, 0x003f);
    HAL_SET_Dutyfactor(hmotor, CHANNEL_7|CHANNEL_8, 0x007f);
    //TODO init GPIO

}

// set prescalse
void HAL_SET_Prescale(StepMotor_HandleTypeDef *hmotor, uint32_t prescale)
{
    assert_param(IS_MOTOR_PRESCALE(prescale));

    hmotor->Instance->MCCTRL0 &= (~MOTOR_CTRL0_FREQUENCY);
    hmotor->Instance->MCCTRL0 |= (prescale << 5);
}

// set period
void HAL_SET_Period(StepMotor_HandleTypeDef *hmotor, uint32_t period)
{
    hmotor->Instance->MCCTRL0 &= (~MOTOR_CTRL0_PERIOD);
    hmotor->Instance->MCCTRL0 |= (period << 16);
}

// set channel
void HAL_SET_Channel(StepMotor_HandleTypeDef *hmotor, uint32_t channel, uint32_t config)
{
    uint32_t ChannelConfig = 0;

    if(channel&CHANNEL_1)
    {
        ChannelConfig |= config;
    }
    if(channel&CHANNEL_2)
    {
        ChannelConfig |= (config << 7);
    }
    if(channel&CHANNEL_3)
    {
        ChannelConfig |= (config << 15);
    }
    if(channel&CHANNEL_4)
    {
        ChannelConfig |= (config << 23);
    }
    if(channel&(CHANNEL_1|CHANNEL_2|CHANNEL_3|CHANNEL_4))
    {
        hmotor->Instance->MCCC0 = ChannelConfig;
    }

    ChannelConfig = 0;

    if(channel&CHANNEL_5)
    {
        ChannelConfig |= config;
    }
    if(channel&CHANNEL_6)
    {
        ChannelConfig |= (config << 7);
    }
    if(channel&CHANNEL_7)
    {
        ChannelConfig |= (config << 15);
    }
    if(channel&CHANNEL_8)
    {
        ChannelConfig |= (config << 23);
    }
    if(channel&(CHANNEL_5|CHANNEL_6|CHANNEL_7|CHANNEL_8))
    {
        hmotor->Instance->MCCC4 = ChannelConfig;
    }
}

// set duty factor
void HAL_SET_Dutyfactor(StepMotor_HandleTypeDef *hmotor, uint32_t channel, uint32_t dutyfactor)
{
    uint32_t ChannelConfig = 0;

    if(channel&CHANNEL_1)
    {
        ChannelConfig |= dutyfactor;
    }
    if(channel&CHANNEL_2)
    {
        ChannelConfig |= (dutyfactor << 15);
    }
    if(channel&(CHANNEL_1|CHANNEL_2))
    {
        hmotor->Instance->MCDC0L = ChannelConfig;
    }

    ChannelConfig = 0;

    if(channel&CHANNEL_3)
    {
        ChannelConfig |= dutyfactor;
    }
    if(channel&CHANNEL_4)
    {
        ChannelConfig |= (dutyfactor << 15);
    }
    if(channel&(CHANNEL_3|CHANNEL_4))
    {
        hmotor->Instance->MCDC2L = ChannelConfig;
    }

    ChannelConfig = 0;

    if(channel&CHANNEL_5)
    {
        ChannelConfig |= dutyfactor;
    }
    if(channel&CHANNEL_6)
    {
        ChannelConfig |= (dutyfactor << 15);
    }
    if(channel&(CHANNEL_5|CHANNEL_6))
    {
        hmotor->Instance->MCDC4L = ChannelConfig;
    }

    ChannelConfig = 0;

    if(channel&CHANNEL_7)
    {
        ChannelConfig |= dutyfactor;
    }
    if(channel&CHANNEL_8)
    {
        ChannelConfig |= (dutyfactor << 15);
    }
    if(channel&(CHANNEL_7|CHANNEL_8))
    {
        hmotor->Instance->MCDC6L = ChannelConfig;
    }
}

#endif /* HAL_MOTOR_MODULE_ENABLED */
