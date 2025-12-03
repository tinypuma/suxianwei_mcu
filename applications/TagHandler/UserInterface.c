/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-25     Administrator       the first version
 */

#include "TagHandler.h"
#include "rtthread.h"
#include "UserInterface.h"


struct user_interface UserInterface;

user_interface_t pUserInterface= &UserInterface;

uint8_t UserInterface_reg_transmit_control_init(void)
{
    uint8_t ret = 0;
#ifdef DUAL_CORE_COMM_FLOW_CTRL
    ret = TagHandler_u8Init();
#else
    ret = 1;
#endif
    return ret;
}
void UserInterface_set_value_to_num_reg(uint32_t reg_id, uint32_t reg_value)
{
#ifdef DUAL_CORE_COMM_FLOW_CTRL
    TagHandler_vAHMIUsrDef_SetReg(reg_id, reg_value);
#else
    SendValueType SendValue;

    SendValue.mID = reg_id;
    SendValue.mValue = reg_value;

    ShMemSendRegs(0, 1, &SendValue, 20, 0, 0);
#endif
}

void UserInterface_set_values_to_num_regs(reg_type_t reg_values, uint32_t reg_count)
{
#ifdef DUAL_CORE_COMM_FLOW_CTRL
    uint32_t i = 0;

    for (i=0; i<reg_count; i++)
    {
        TagHandler_vAHMIUsrDef_SetReg(reg_values[i].mID, reg_values[i].mValue);
    }
#else
    ShMemSendRegs(0, reg_count, (SendValueType*)reg_values, 20, 0, 0);
#endif
}

void UserInterface_send_get_num_reg_cmd(uint32_t reg_id, UserInterface_ResponseCB callbackfun)
{
#ifdef DUAL_CORE_COMM_FLOW_CTRL
    TagHandler_vAHMIUsrDef_GetTag(reg_id);
#else
    uint32_t SendValueID[USERINTERFACE_READ_REG_MAX_COUNT]={0};

    SendValueID[0] = reg_id;

    ShMemReadRegsWithoutWait(1, SendValueID, 0, (ResponseCB)callbackfun);
#endif
}

void UserInterface_send_get_num_regs_cmd(uint32_t* reg_id, uint32_t reg_count, UserInterface_ResponseCB callbackfun)
{
#ifdef DUAL_CORE_COMM_FLOW_CTRL
    uint32_t i=0;

    for (i=0; i<reg_count; i++)
    {
        TagHandler_vAHMIUsrDef_GetTag(reg_id[i]);
    }
#else
    uint32_t SendValueID[USERINTERFACE_READ_REG_MAX_COUNT]={0};
    uint32_t count = reg_count;

    if (count > USERINTERFACE_READ_REG_MAX_COUNT)
    {
        count = USERINTERFACE_READ_REG_MAX_COUNT;
    }

    ShMemReadRegsWithoutWait(count, SendValueID, 0, (ResponseCB)callbackfun);
#endif
}

int32_t UserInterface_get_num_reg_value(uint32_t reg_id)
{
    int32_t value = 0;
#ifdef DUAL_CORE_COMM_FLOW_CTRL
    value = TagHandler_int32GetGetTagValue(reg_id);
#else

#endif

    return value;
}
void UserInterface_set_chars_to_str_reg(uint32_t reg_id,  uint8_t* str, uint32_t strlen)
{
#ifdef DUAL_CORE_COMM_FLOW_CTRL
    TagHandler_vAHMIUsrDef_SetStringReg(reg_id,  str, strlen);
#else
    ShMemSendStringWithoutWaitOrResponse(reg_id, strlen, str);
#endif
}
void UserInterface_send_get_str_reg_chars_cmd(uint32_t reg_id,  uint16_t strlen, UserInterface_ResponseCB callbackfun)
{
#ifdef DUAL_CORE_COMM_FLOW_CTRL
    TagHandler_vAHMIUsrDef_GetStringReg(reg_id, strlen);
#else
    ShareMemory_ReadStringFrame(reg_id, strlen, 0, NULL, (ResponseCB)callbackfun);
#endif
}
void UserInterface_get_str_reg_chars(uint32_t reg_id,  uint8_t* str )
{
#ifdef DUAL_CORE_COMM_FLOW_CTRL
    TagHandler_vGetGetStrValue(reg_id, str);
#else

#endif

}
void UserInterface_write_num_reg_callback(uint32_t reg_id, uint32_t reg_num)
{
#ifdef DUAL_CORE_COMM_FLOW_CTRL
    TagHandler_GetWriteRegValue(reg_id, reg_num);
#else

#endif

}
void UserInterface_write_num_reg_callback_extend(uint32_t reg_id, uint32_t reg_num)
{

}
void UserInterface_write_str_reg_callback(uint32_t reg_id, uint8_t *buffer, uint32_t len)
{
#ifdef DUAL_CORE_COMM_FLOW_CTRL
    TagHandler_GetWriteStrRegValue(reg_id, buffer, len);
#else

#endif
}
void UserInterface_write_str_reg_callback_extend(uint32_t reg_id, uint8_t *buffer, uint32_t len)
{

}
uint8_t UserInterface_reg_transmit_control(void)
{
#ifdef DUAL_CORE_COMM_FLOW_CTRL
    TagHandler_vMain();;
#else

#endif

}

void UserInterface_reg_transmit_err_callback(uint32_t err_code)
{
#ifdef DUAL_CORE_COMM_FLOW_CTRL
    TagHandler_vErrProcess(err_code);
#else

#endif
}

void UserInterface_beep_control(uint8_t on_off, uint32_t on_duration_unit10ms)
{
#ifdef DUAL_CORE_COMM_FLOW_CTRL
    TagHandler_vAHMIUsrDef_beep_control(on_off, on_duration_unit10ms);
#else

#endif

}

void UserInterface_display_logic_setup(void)
{

}

void UserInterface_display_logic_loop(void)
{

}


void UserInterface_register(void)
{
    pUserInterface->reg_transmit_control_init       = UserInterface_reg_transmit_control_init;
    pUserInterface->set_value_to_num_reg            = UserInterface_set_value_to_num_reg;
    pUserInterface->set_values_to_num_regs          = UserInterface_set_values_to_num_regs;
    pUserInterface->send_get_num_reg_cmd            = UserInterface_send_get_num_reg_cmd;
    pUserInterface->send_get_num_regs_cmd           = UserInterface_send_get_num_regs_cmd;
    pUserInterface->get_num_reg_value               = UserInterface_get_num_reg_value;
    pUserInterface->set_chars_to_str_reg            = UserInterface_set_chars_to_str_reg;
    pUserInterface->send_get_str_reg_chars_cmd      = UserInterface_send_get_str_reg_chars_cmd;
    pUserInterface->get_str_reg_chars               = UserInterface_get_str_reg_chars;
    pUserInterface->write_num_reg_callback          = UserInterface_write_num_reg_callback;
    pUserInterface->write_num_reg_callback_extend   = UserInterface_write_num_reg_callback_extend;
    pUserInterface->write_str_reg_callback          = UserInterface_write_str_reg_callback;
    pUserInterface->write_str_reg_callback_extend   = UserInterface_write_str_reg_callback_extend;
    pUserInterface->reg_transmit_control            = UserInterface_reg_transmit_control;
    pUserInterface->reg_transmit_err_callback       = UserInterface_reg_transmit_err_callback;
    pUserInterface->beep_control                    = UserInterface_beep_control;
    pUserInterface->display_logic_setup             = UserInterface_display_logic_setup;
    pUserInterface->display_logic_loop              = UserInterface_display_logic_loop;
}











