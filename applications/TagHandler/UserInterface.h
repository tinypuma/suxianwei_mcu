/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-25     Administrator       the first version
 */
#ifndef APPLICATIONS_TAGHANDLER_USERINTERFACE_H_
#define APPLICATIONS_TAGHANDLER_USERINTERFACE_H_

#define     USERINTERFACE_READ_REG_MAX_COUNT  16

typedef void(*UserInterface_ResponseCB)(uint32_t state, uint32_t * pData, uint32_t size);

struct reg_type
{
    uint32_t mID;
    uint32_t mValue;
};

typedef struct reg_type* reg_type_t;

struct user_interface
{
    uint8_t (*reg_transmit_control_init)(void);	/*寄存器控制初始化，只执行一次*/
    void (*set_value_to_num_reg)(uint32_t reg_id, uint32_t reg_value);/*设置数字寄存器*/
    void (*set_values_to_num_regs)(reg_type_t reg_values, uint32_t reg_count);/*设置多个数字寄存器*/
	void (*send_get_num_reg_cmd)(uint32_t reg_id, UserInterface_ResponseCB callbackfun);/*读数字寄存器值ֵ*/
    void (*send_get_num_regs_cmd)(uint32_t* reg_id, uint32_t reg_count, UserInterface_ResponseCB callbackfun);/*读数字寄存器值ֵ*/
    int32_t (*get_num_reg_value)(uint32_t reg_id);/*获取读到的数字寄存器值，因为要先发读指令，获取实时数据有延时*/
	void (*set_chars_to_str_reg)(uint32_t reg_id,  uint8_t* str, uint32_t strlen);/*设置字符串寄存器*/
	void (*send_get_str_reg_chars_cmd)(uint32_t reg_id,  uint16_t strlen, UserInterface_ResponseCB callbackfun); /*读字符串寄存器值*/
	void (*get_str_reg_chars)(uint32_t reg_id,  uint8_t* str ); /*获取读到的字符串寄存器值，因为要先发读指令，获取实时数据有延时*/
	void (*write_num_reg_callback)(uint32_t reg_id, uint32_t reg_num);/*处理writeReg数值寄存器指令*/
	void (*write_num_reg_callback_extend)(uint32_t reg_id, uint32_t reg_num);/*扩展处理writeReg字符串寄存器指令*/
	void (*write_str_reg_callback)(uint32_t reg_id, uint8_t *buffer, uint32_t len);/*处理writeReg字符串寄存器指令*/
    void (*write_str_reg_callback_extend)(uint32_t reg_id, uint8_t *buffer, uint32_t len);/*扩展处理writeReg字符串寄存器指令*/
	uint8_t (*reg_transmit_control)(void);/*寄存器发送流控*/
	void (*reg_transmit_err_callback)(uint32_t err_code);/*发送错误回调函数*/
	void (*beep_control)(uint8_t on_off, uint32_t on_duration_unit10ms);/*控制蜂鸣器*/
	void (*display_logic_setup)(void);/*用户启动初始化代码，只执行一次*/
	void (*display_logic_loop)(void);/*用户显示逻辑代码，将在任务里循环执行*/
};

typedef struct user_interface* user_interface_t;


extern user_interface_t pUserInterface;
void UserInterface_register(void);

#endif /* APPLICATIONS_TAGHANDLER_USERINTERFACE_H_ */
