/**
  ******************************************************************************
  * @file    gc9005_hal_motor.h
  * @author  GraphichinaSX Team
  * @version V1.0.0
  * @date    2022-10-14
  * @brief   This file contains all the functions prototypes for the Step Motor
  *          firmware library.
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GC9005_HAL_MOTOR_H__
#define __GC9005_HAL_MOTOR_H__

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <gc90xx_hal_def.h>

#ifdef HAL_MOTOR_MODULE_ENABLED

typedef struct {
     __IO            uint32_t    MCCTRL0;        // offset: 0x00
             const   uint8_t     reserved0[12];
     __IO            uint32_t    MCCC0;          // offset: 0x10
     __IO            uint32_t    MCCC4;          // offset: 0x14
             const   uint8_t     reserved1[8];
     __IO            uint32_t    MCDC0L;         // offset: 0x20
     __IO            uint32_t    MCDC2L;         // offset: 0x24
     __IO            uint32_t    MCDC4L;         // offset: 0x28
     __IO            uint32_t    MCDC6L;         // offset: 0x2c
             const   uint8_t     reserved2[16];
} StepMotor_TypeDef;

typedef struct {
    StepMotor_TypeDef           *Instance;      /*!< step motor registers base address       */
} StepMotor_HandleTypeDef;

#define MOTOR_CTRL0_IT_FLAG_MASK                        (0x00000001)
#define MOTOR_CTRL0_SHAKE                               (0x00000001 << 2)
#define MOTOR_CTRL0_RESOLUTION_RATIO                    (0x00000001 << 3)
#define MOTOR_CTRL0_WAIT                                (0x00000001 << 4)
#define MOTOR_CTRL0_FREQUENCY                           (0x00000003 << 5)
#define MOTOR_CTRL0_COUNTER_IT                          (0x00000001 << 8)
#define MOTOR_CTRL0_RECIRCULATION                       (0x00000001 << 15)
#define MOTOR_CTRL0_PERIOD                              (0x0000FFFF << 16)

#define MOTOR_PRESCALE_0                                (0x00 << 5)
#define MOTOR_PRESCALE_2                                (0x01 << 5)
#define MOTOR_PRESCALE_4                                (0x02 << 5)
#define MOTOR_PRESCALE_8                                (0x03 << 5)

#define IS_MOTOR_PRESCALE(INSTANCE) (((INSTANCE) == MOTOR_PRESCALE_0) || \
                                     ((INSTANCE) == MOTOR_PRESCALE_2) || \
                                     ((INSTANCE) == MOTOR_PRESCALE_4) || \
                                     ((INSTANCE) == MOTOR_PRESCALE_8))

#define MOTOR_CHANNEL_DELAY_0PWM                        (0x00 << 0)
#define MOTOR_CHANNEL_DELAY_1PWM                        (0x01 << 0)
#define MOTOR_CHANNEL_DELAY_2PWM                        (0x02 << 0)
#define MOTOR_CHANNEL_DELAY_3PWM                        (0x03 << 0)
#define MOTOR_CHANNEL_ALIGN_NULL                        (0x00 << 4)
#define MOTOR_CHANNEL_ALIGN_LEFT                        (0x01 << 4)
#define MOTOR_CHANNEL_ALIGN_RIGHT                       (0x02 << 4)
#define MOTOR_CHANNEL_ALIGN_CENTRE                      (0x03 << 4)
#define MOTOR_CHANNEL_HALF_SIGNALM                      (0x00 << 6)
#define MOTOR_CHANNEL_HALF_SIGNALP                      (0x01 << 6)
#define MOTOR_CHANNEL_WHOLE                             (0x02 << 6)
#define MOTOR_CHANNEL_BOTH                              (0x03 << 6)

#define CHANNEL_1                                       (0x00000001 << 0)
#define CHANNEL_2                                       (0x00000001 << 1)
#define CHANNEL_3                                       (0x00000001 << 2)
#define CHANNEL_4                                       (0x00000001 << 3)
#define CHANNEL_5                                       (0x00000001 << 4)
#define CHANNEL_6                                       (0x00000001 << 5)
#define CHANNEL_7                                       (0x00000001 << 6)
#define CHANNEL_8                                       (0x00000001 << 7)
#define CHANNEL_ALL                                     (0xFF)

#define CHANNEL_DELAY_0_PWM                             (0x00)
#define CHANNEL_DELAY_1_PWM                             (0x01)
#define CHANNEL_DELAY_2_PWM                             (0x02)
#define CHANNEL_DELAY_3_PWM                             (0x03)
#define CHANNEL_ALIGNING_DISABLE                        (0x00)
#define CHANNEL_ALIGNING_LEFT                           (0x01)
#define CHANNEL_ALIGNING_RIGHT                          (0x02)
#define CHANNEL_ALIGNING_CENTRE                         (0x03)

//控制寄存器
#define __HAL_GET_MCCTRL0_COUNTER_SPILL(__HANDLE__)              ((__HANDLE__)->Instance->MCCTRL0 & (MOTOR_CTRL0_IT_FLAG_MASK))
#define __HAL_SET_MCCTRL0_SHAKE_ENABLE(__HANDLE__)               ((__HANDLE__)->Instance->MCCTRL0 |= (MOTOR_CTRL0_SHAKE))
#define __HAL_SET_MCCTRL0_SHAKE_DISABLE(__HANDLE__)              ((__HANDLE__)->Instance->MCCTRL0 &= (~MOTOR_CTRL0_SHAKE))
#define __HAL_SET_MCCTRL0_DEPTH_7BIT(__HANDLE__)                 ((__HANDLE__)->Instance->MCCTRL0 |= (MOTOR_CTRL0_RESOLUTION_RATIO))
#define __HAL_SET_MCCTRL0_DEPTH_11BIT(__HANDLE__)                ((__HANDLE__)->Instance->MCCTRL0 &= (~MOTOR_CTRL0_RESOLUTION_RATIO))
#define __HAL_SET_MCCTRL0_WAIT_NO_EFFECT(__HANDLE__)             ((__HANDLE__)->Instance->MCCTRL0 |= (MOTOR_CTRL0_WAIT))
#define __HAL_SET_MCCTRL0_WAIT_EFFECT(__HANDLE__)                ((__HANDLE__)->Instance->MCCTRL0 &= (~MOTOR_CTRL0_WAIT))
#define __HAL_SET_MCCTRL0_IT_ENABLE(__HANDLE__)                  ((__HANDLE__)->Instance->MCCTRL0 |= (MOTOR_CTRL0_COUNTER_IT))
#define __HAL_SET_MCCTRL0_IT_DISABLE(__HANDLE__)                 ((__HANDLE__)->Instance->MCCTRL0 &= (~MOTOR_CTRL0_COUNTER_IT))
#define __HAL_SET_MCCTRL0_RECIRC_H(__HANDLE__)                   ((__HANDLE__)->Instance->MCCTRL0 |= (MOTOR_CTRL0_RECIRCULATION))
#define __HAL_SET_MCCTRL0_RECIRC_L(__HANDLE__)                   ((__HANDLE__)->Instance->MCCTRL0 &= (~MOTOR_CTRL0_RECIRCULATION))

//// channel control register
//#define __HAL_SET_CHANNEL_DELAY(__HANDLE__,__INTERRUPT__)       (((__HANDLE__)->Instance->MCCHANNEL &= (~MOTOR_OPERATION_FLAG2BIT)) |= (__INTERRUPT__))
//#define __HAL_SET_CHANNEL_ALIGNING(__HANDLE__,__INTERRUPT__)    (((__HANDLE__)->Instance->MCCHANNEL &= (~(MOTOR_OPERATION_FLAG2BIT << 4))) |= ((__INTERRUPT__) << 4))
//#define __HAL_SET_CHANNEL_MODE(__HANDLE__,__INTERRUPT__)        (((__HANDLE__)->Instance->MCCHANNEL &= (~(MOTOR_OPERATION_FLAG2BIT << 6))) |= ((__INTERRUPT__) << 6))

void HAL_Motor_Init(StepMotor_HandleTypeDef *hmotor);
void HAL_SET_Prescale(StepMotor_HandleTypeDef *hmotor, uint32_t prescale);
void HAL_SET_Period(StepMotor_HandleTypeDef *hmotor, uint32_t period);
void HAL_SET_Channel(StepMotor_HandleTypeDef *hmotor, uint32_t channel, uint32_t config);
void HAL_SET_Dutyfactor(StepMotor_HandleTypeDef *hmotor, uint32_t channel, uint32_t dutyfactor);
void HAL_MOTOR_MspInit(StepMotor_HandleTypeDef *hmotor);

#define GC_StepMotor ((StepMotor_TypeDef*)(0x40103000))



#endif /* HAL_MOTOR_MODULE_ENABLED */
#ifdef __cplusplus
}
#endif
#endif /* __GC9005_HAL_MOTOR_H__ */
