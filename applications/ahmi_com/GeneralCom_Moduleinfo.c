////////////////////////////////////////////////////////////////////////////////
// Company:
// Engineer:     AHMI Team
//
// Create Date:   2018/11/20
// File Name:     module_info.c
// Project Name:  ahmi_eb
//
// Revision: 1.00 - File Create 2018/11/01 by Chengbingbing
//
////////////////////////////////////////////////////////////////////////////////
/******************************************************************************
* Include Files
******************************************************************************/
#include "generalcom_moduleinfo.h"
#include "generalcom_sharememory.h"
#include "generalcomexe.h"

#if (__INDICATOR_LIGHT_AUTO_FLASHING_SUPPORT__ == 1)
indicator_light_config_t indicator_light_cfg_para;
indicator_light_t *indicator_light_para = NULL;
extern SendValueType *fill_reg;
#endif

extern GeneralComTest_t tst;
extern uint32_t TouchSoundCtrlByCom;

static void GeneralComMod_GetStrRegCallback(SHMemSendState state, uint32_t *pData, uint32_t size);
#if (__INDICATOR_LIGHT_AUTO_FLASHING_SUPPORT__ == 1)
static void GeneralComMod_IndicatorLight_ConfigLoad(uint32_t config_para_flash_addr, indicator_light_config_t *config);
#endif

/**
  * @brief  Set display module register
  * @note
  * @param  id:  register id
  * @param  value: register value
  * @retval Error code of setting register,ref: ModuleInfoRegOperaErrType_t, 0: no error
  */
uint8_t GeneralComMod_SetReg(ModuleInfoReg_t id, uint32_t value)
{
    uint8_t ret = 0;
    ShmRegInfo_t reg;

    if ((id < MODULE_INFO_REG_START)
        || (id >= MODULE_INFO_REG_END))
    {
        ret |= MODULE_INFO_REG_OP_ERR_TYPE_UNDEFINE;
        return ret;
    }

#if (__INDICATOR_LIGHT_AUTO_FLASHING_SUPPORT__ == 1)
    if ((id >= MODULE_INFO_REG_INDICATOR_LIGHT_START) && (id <= MODULE_INFO_REG_INDICATOR_LIGHT_END))
    {
        uint8_t i;

        // extract 2 indicator lights control command
        for (i = 0; i < 2; i++)
        {
            uint8_t cmd = (uint8_t)(value >> (24 - i * 16));
            uint8_t index = (uint8_t)(value >> (16 - i * 16));
            uint8_t offset = (id - MODULE_INFO_REG_INDICATOR_LIGHT_START) * 2 + i;

            if ((index > indicator_light_cfg_para.num) || ((cmd > 0xFA) && (cmd < 0xFF)))
            {
                return ret;
            }

            indicator_light_para->light[offset].cmd = cmd;
            indicator_light_para->light[offset].index = index;
        }
        return ret;
    }
#endif

    switch (id)
    {
        case MODULE_INFO_REG_STATE:
        case MODULE_INFO_REG_FPGA_BASE_VERSION:
        case MODULE_INFO_REG_FPGA_PRODUCT_VERSION:
        case MODULE_INFO_REG_IDE_VERSION:
        case MODULE_INFO_REG_SIM_GEN_ALL_VERSION:
        case MODULE_INFO_REG_EB_BASE_VERSION:
        case MODULE_INFO_REG_EB_PRODUCT_VERSION:
        case MODULE_INFO_REG_UART_PROTOCOL_VERSION:
        case MODULE_INFO_REG_BOOT_ANIMATE_STATE:
        case MODULE_INFO_REG_BACKLIGHT_PWM_FREQ:
        case MODULE_INFO_REG_BACKLIGHT_ADJUST:
            ret |= MODULE_INFO_REG_OP_ERR_TYPE_UNDEFINE;
            break;

        case MODULE_INFO_REG_9003_IDE_VERSION:
        case MODULE_INFO_REG_9003_SIM_GEM_ALL_VERSION:
        case MODULE_INFO_REG_9003_CPU1_VERSION:
        case MODULE_INFO_REG_9003_CPU0_VERSION:
        case MODULE_INFO_REG_9003_CHIP_SN:
        case MODULE_INFO_REG_TST_STRING:
        case MODULE_INFO_REG_TST_LONG_STRING:
        case MODULE_INFO_REG_CPU0_BOOT_VERSION:
        case MODULE_INFO_REG_CPU1_BOOT_VERSION:
            ret |= MODULE_INFO_REG_OP_ERR_TYPE_NOT_SUPPORT;
            break;

        case MODULE_INFO_REG_SYSTEM_RESET:
            if (value == 0xAA5555AA)
            {
                //*(uint32_t *)(0x40102030) = 0x01; //RTC reset cpu0 and cpu1

            }
            break;

        case MODULE_INFO_REG_START_TOUCH_CALIB:
            if (value == 0xAA5555AA)
            {
                reg.mID = 2;//IDE_SYSTEM_REG_TOUCHSCREEN_CLIB;
                reg.mValue = 0xFFFFFFFD;
                GeneralComShm_SetReg(0, 1, &reg, 0, NULL);
            }
            break;

        case MODULE_INFO_REG_RTC_DATE:
            break;

        case MODULE_INFO_REG_RTC_TIME:
            break;

        case MODULE_INFO_REG_RTC_WEEK:
            break;

        case MODULE_INFO_REG_TOUCH_BEEP:
            if (value <= 1)
            {
#if defined(CHIP_GC9002)
                if (value)
                {
                    TouchSoundCtrlByCom = 1;
                }
                else
                {
                    TouchSoundCtrlByCom = 0;
                }
#else
                ShareMemory_TouchSceenConfigFrame(NoResponse, SHMEMConfigBuzzerFrequence, value, 100, NULL, NULL);
#endif
            }
            break;

        case MODULE_INFO_REG_ALARM_CTRL:
#if defined(CHIP_GC9002)
                if (value)
                {
                    StartBuzzerWithDuration(value*10);
                }
                else
                {
                    StopBuzzerAndTimer();
                }
#else
            ShareMemory_BuzzerConfigFrame(NoResponse, SHMEMConfigBuzzerPlay, value, 100, NULL, NULL);
#endif
            break;

        case MODULE_INFO_REG_MUSIC_CTRL:
        {
            uint8_t type = value >> 24;
            uint32_t para = value & 0x00FFFFFF;
            if ((type >= 1) && (type <= 4))
            {
#if defined(CHIP_GC9002)

#else
                ShareMemory_PlaySoundControlFrame(NoResponse, type, para, 100, NULL, NULL);
#endif
            }
        }
        break;

        case MODULE_INFO_REG_RTC_YEAR:
            break;

        case MODULE_INFO_REG_RTC_MONTH:
            break;

        case MODULE_INFO_REG_RTC_DAY:
            break;

        case MODULE_INFO_REG_RTC_HOUR:
            break;

        case MODULE_INFO_REG_RTC_MIN:
            break;

        case MODULE_INFO_REG_RTC_SEC:
            break;

        case MODULE_INFO_REG_RTC_REFRESH:
            break;

        case MODULE_INFO_REG_LCD_CONTRAST:
        {
            SendValueType reg;

            if (value > 200)
            {
                break;
            }

            reg.mID = id;
            reg.mValue = value;
#if defined(CHIP_GC9002)

#else
            ShMemConfigDisplayWithoutWaitOrResponse(SHMEMConfigDisplayContrast, value);
            ShMemSendRegsWithoutWaitOrResponse(1, &reg);
#endif
        }
        break;

        case MODULE_INFO_REG_LCD_SATURATION:
        {
            SendValueType reg;

            if (value > 200)
            {
                break;
            }

            reg.mID = id;
            reg.mValue = value;
#if defined(CHIP_GC9002)

#else
            ShMemConfigDisplayWithoutWaitOrResponse(SHMEMConfigDisplaySaturability, value);
            ShMemSendRegsWithoutWaitOrResponse(1, &reg);
#endif
        }
        break;

        case MODULE_INFO_REG_LCD_BRIGHTNESS:
        {
            SendValueType reg;

            if (value > 200)
            {
                break;
            }

            reg.mID = id;
            reg.mValue = value;
#if defined(CHIP_GC9002)

#else
            ShMemConfigDisplayWithoutWaitOrResponse(SHMEMConfigDisplayBright, value);
            ShMemSendRegsWithoutWaitOrResponse(1, &reg);
#endif
        }
        break;

        default:
            ret |= MODULE_INFO_REG_OP_ERR_TYPE_UNDEFINE;
            break;

    }

    return ret;
}

/**
  * @brief  Get display module register
  * @note
  * @param  id:  register id
  * @param  value: register value
  * @retval Error code of getting register,ref: ModuleInfoRegOperaErrType_t, 0: no error
  */
uint8_t GeneralComMod_GetReg(ModuleInfoReg_t id, uint32_t *value)
{
    uint8_t ret = 0;

    if ((id < MODULE_INFO_REG_START)
        || (id >= MODULE_INFO_REG_END))
    {
        ret |= MODULE_INFO_REG_OP_ERR_TYPE_UNDEFINE;
        return ret;
    }

    switch (id)
    {
        case MODULE_INFO_REG_STATE:
        case MODULE_INFO_REG_FPGA_BASE_VERSION:
        case MODULE_INFO_REG_FPGA_PRODUCT_VERSION:
        case MODULE_INFO_REG_IDE_VERSION:
        case MODULE_INFO_REG_SIM_GEN_ALL_VERSION:
        case MODULE_INFO_REG_EB_BASE_VERSION:
        case MODULE_INFO_REG_EB_PRODUCT_VERSION:
        case MODULE_INFO_REG_UART_PROTOCOL_VERSION:
        case MODULE_INFO_REG_BOOT_ANIMATE_STATE:
        case MODULE_INFO_REG_BACKLIGHT_PWM_FREQ:
        case MODULE_INFO_REG_BACKLIGHT_ADJUST:
            ret |= MODULE_INFO_REG_OP_ERR_TYPE_UNDEFINE;
            break;

        case MODULE_INFO_REG_9003_IDE_VERSION:
        case MODULE_INFO_REG_9003_SIM_GEM_ALL_VERSION:
        case MODULE_INFO_REG_9003_CPU1_VERSION:
        case MODULE_INFO_REG_9003_CPU0_VERSION:
        case MODULE_INFO_REG_9003_CHIP_SN:
        case MODULE_INFO_REG_SYSTEM_RESET:
        case MODULE_INFO_REG_START_TOUCH_CALIB:
        case MODULE_INFO_REG_ALARM_CTRL:
        case MODULE_INFO_REG_RTC_REFRESH:
        case MODULE_INFO_REG_TST_STRING:
        case MODULE_INFO_REG_TST_LONG_STRING:
        case MODULE_INFO_REG_CPU0_BOOT_VERSION:
        case MODULE_INFO_REG_CPU1_BOOT_VERSION:
            ret |= MODULE_INFO_REG_OP_ERR_TYPE_NOT_SUPPORT;
            break;

        case MODULE_INFO_REG_RTC_DATE:
            break;

        case MODULE_INFO_REG_RTC_TIME:
            break;

        case MODULE_INFO_REG_RTC_WEEK:
            break;

        case MODULE_INFO_REG_TOUCH_BEEP:
#if defined(CHIP_GC9002)
            *value = TouchSoundCtrlByCom;
#endif
            break;

        case MODULE_INFO_REG_RTC_YEAR:
            break;

        case MODULE_INFO_REG_RTC_MONTH:
            break;

        case MODULE_INFO_REG_RTC_DAY:
            break;

        case MODULE_INFO_REG_RTC_HOUR:
            break;

        case MODULE_INFO_REG_RTC_MIN:
            break;

        case MODULE_INFO_REG_RTC_SEC:
            break;

        case MODULE_INFO_REG_LCD_CONTRAST:
            break;

        case MODULE_INFO_REG_LCD_SATURATION:
            break;

        case MODULE_INFO_REG_LCD_BRIGHTNESS:
            break;

        default:
            ret |= MODULE_INFO_REG_OP_ERR_TYPE_UNDEFINE;
            break;

    }

    return ret;
}

/**
  * @brief  Set display module string register
  * @note
  * @param  id:  register id
  * @param  str_len: length of string
  * @param  str: string
  * @retval Error code of getting register,ref: ModuleInfoRegOperaErrType_t, 0: no error
  */
uint8_t GeneralComMod_SetStrReg(ModuleInfoReg_t id, uint16_t str_len, uint8_t *str)
{
    uint8_t ret = 0;

    if ((id < MODULE_INFO_REG_START)
        || (id >= MODULE_INFO_REG_END))
    {
        ret |= MODULE_INFO_REG_OP_ERR_TYPE_UNDEFINE;
        return ret;
    }

    switch (id)
    {
        case MODULE_INFO_REG_STATE:
        case MODULE_INFO_REG_FPGA_BASE_VERSION:
        case MODULE_INFO_REG_FPGA_PRODUCT_VERSION:
        case MODULE_INFO_REG_IDE_VERSION:
        case MODULE_INFO_REG_SIM_GEN_ALL_VERSION:
        case MODULE_INFO_REG_EB_BASE_VERSION:
        case MODULE_INFO_REG_EB_PRODUCT_VERSION:
        case MODULE_INFO_REG_UART_PROTOCOL_VERSION:
        case MODULE_INFO_REG_BOOT_ANIMATE_STATE:
        case MODULE_INFO_REG_BACKLIGHT_PWM_FREQ:
        case MODULE_INFO_REG_BACKLIGHT_ADJUST:
            ret |= MODULE_INFO_REG_OP_ERR_TYPE_UNDEFINE;
            break;

        case MODULE_INFO_REG_9003_IDE_VERSION:
        case MODULE_INFO_REG_9003_SIM_GEM_ALL_VERSION:
        case MODULE_INFO_REG_9003_CPU1_VERSION:
        case MODULE_INFO_REG_9003_CPU0_VERSION:
        case MODULE_INFO_REG_9003_CHIP_SN:
        case MODULE_INFO_REG_SYSTEM_RESET:
        case MODULE_INFO_REG_START_TOUCH_CALIB:
        case MODULE_INFO_REG_ALARM_CTRL:
        case MODULE_INFO_REG_RTC_DATE:
        case MODULE_INFO_REG_RTC_TIME:
        case MODULE_INFO_REG_RTC_WEEK:
        case MODULE_INFO_REG_TOUCH_BEEP:
        case MODULE_INFO_REG_CPU0_BOOT_VERSION:
        case MODULE_INFO_REG_CPU1_BOOT_VERSION:
        case MODULE_INFO_REG_LCD_CONTRAST:
        case MODULE_INFO_REG_LCD_SATURATION:
        case MODULE_INFO_REG_LCD_BRIGHTNESS:
            ret |= MODULE_INFO_REG_OP_ERR_TYPE_NOT_SUPPORT;
            break;

        case MODULE_INFO_REG_TST_STRING:
            if (str_len > tst.str_num)
            {
                str_len = tst.str_num;
            }
            memcpy(tst.str, str, str_len);
            break;

        case MODULE_INFO_REG_TST_LONG_STRING:
            if (str_len > tst.long_str_num)
            {
                str_len = tst.long_str_num;
            }
            memcpy(tst.long_str, str, str_len);
            break;

        default:
            ret |= MODULE_INFO_REG_OP_ERR_TYPE_UNDEFINE;
            break;

    }

    return ret;
}


/**
  * @brief  Get display module string register
  * @note
  * @param  id:  register id
  * @param  value: register value
  * @retval Error code of getting register,ref: ModuleInfoRegOperaErrType_t, 0: no error
  */
uint8_t GeneralComMod_GetStrReg(ModuleInfoReg_t id, uint16_t str_len, uint8_t *str)
{
    uint8_t ret = 0;

    if ((id < MODULE_INFO_REG_START)
        || (id >= MODULE_INFO_REG_END))
    {
        ret |= MODULE_INFO_REG_OP_ERR_TYPE_UNDEFINE;
        return ret;
    }

    switch (id)
    {
        case MODULE_INFO_REG_STATE:
        case MODULE_INFO_REG_FPGA_BASE_VERSION:
        case MODULE_INFO_REG_FPGA_PRODUCT_VERSION:
        case MODULE_INFO_REG_IDE_VERSION:
        case MODULE_INFO_REG_SIM_GEN_ALL_VERSION:
        case MODULE_INFO_REG_EB_BASE_VERSION:
        case MODULE_INFO_REG_EB_PRODUCT_VERSION:
        case MODULE_INFO_REG_UART_PROTOCOL_VERSION:
        case MODULE_INFO_REG_BOOT_ANIMATE_STATE:
        case MODULE_INFO_REG_BACKLIGHT_PWM_FREQ:
        case MODULE_INFO_REG_BACKLIGHT_ADJUST:
            ret |= MODULE_INFO_REG_OP_ERR_TYPE_UNDEFINE;
            break;

        case MODULE_INFO_REG_SYSTEM_RESET:
        case MODULE_INFO_REG_START_TOUCH_CALIB:
        case MODULE_INFO_REG_ALARM_CTRL:
        case MODULE_INFO_REG_RTC_DATE:
        case MODULE_INFO_REG_RTC_TIME:
        case MODULE_INFO_REG_RTC_WEEK:
        case MODULE_INFO_REG_TOUCH_BEEP:
        case MODULE_INFO_REG_LCD_CONTRAST:
        case MODULE_INFO_REG_LCD_SATURATION:
        case MODULE_INFO_REG_LCD_BRIGHTNESS:
            ret |= MODULE_INFO_REG_OP_ERR_TYPE_NOT_SUPPORT;
            break;

        case MODULE_INFO_REG_9003_IDE_VERSION:
            break;

        case MODULE_INFO_REG_9003_CPU1_VERSION:
            break;

        case MODULE_INFO_REG_9003_CHIP_SN:
            break;

        case MODULE_INFO_REG_TST_LONG_STRING:
            break;

        case MODULE_INFO_REG_CPU0_BOOT_VERSION:
            break;

        default:
            ret |= MODULE_INFO_REG_OP_ERR_TYPE_UNDEFINE;
            break;

    }

    return ret;
}

static void GeneralComMod_GetStrRegCallback(SHMemSendState state, uint32_t *pData, uint32_t size)
{
    uint32_t reg_id;
    uint32_t str_len;
    uint8_t *str;

    uint32_t frameByteSize = 0;
    uint32_t id = 0;
    uint32_t sizeOfString = 0;
    uint8_t *pString = NULL;
    uint16_t i;

    //If get a response frame
    if (RESPONSE_SUCCESS == state)
    {
        reg_id = *(pData++);

        /* Get frame byte size. */
        frameByteSize = *(pData++);

        //Get a useful frame
        if (((frameByteSize + 3) / 4) == (size - 2))
        {
            str_len = frameByteSize;
            str = (uint8_t *)pData;

            if (str_len > NUM_OF_STRING_MAX)
            {
                str_len = NUM_OF_STRING_MAX;
            }

            switch (reg_id)
            {
                default:
                    break;
            }
        }
        else        //Get a wrong frame.
        {
        }
    }
    else if (RESPONSE_TIMEOUT == state)    //time out for waiting the reponse.
    {
    }
}

#if (__INDICATOR_LIGHT_AUTO_FLASHING_SUPPORT__ == 1)
/**
  * @brief  Initial indicator light flashing function
  * @note
  * @param  para: parameter of indicator light initial
  * @param  None
  * @retval None
  */
void GeneralComMod_IndicatorLight_Init(indicator_light_init_para_t *para)
{
    GeneralComMod_IndicatorLight_ConfigLoad(para->config_para_flash_addr, &indicator_light_cfg_para);
    indicator_light_para = (indicator_light_t *)malloc(sizeof(indicator_light_t));
    if (indicator_light_para == NULL)
    {
        return;
    }

    memset(indicator_light_para, 0, sizeof(indicator_light_t));
}

/**
  * @brief  Load the indicator light configure data from flash
  * @note
  * @param  config_para_flash_addr: address of config parameter restore in flash,
  *         0: has no valid config
  *         other: address of valid config
  * @param  config: the config data pointer which will be store
  * @retval None
  */
static void GeneralComMod_IndicatorLight_ConfigLoad(uint32_t config_para_flash_addr, indicator_light_config_t *config)
{
    if (config_para_flash_addr != 0)
    {
        uint32_t tmp;
        uint8_t en;
        uint8_t num;
        uint16_t start_reg_id;

        if (tmp % 4)
        {
            while (1);
        }

        tmp = *(uint32_t *)config_para_flash_addr;

        en = (uint8_t)tmp;
        num = (uint8_t)(tmp >> 8);
        start_reg_id = (uint16_t)(((tmp >> 8) & 0x0000FF00) | ((tmp >> 24) & 0x000000FF));

        if ((en > 1) || (num == 0) || (num > INDICATOR_LIGHT_NUM_MAX) || (start_reg_id == 0))
        {
            config->en = 0;
            config->num = 64;
            config->start_reg_id = 0x1F40;      // 8000
            return;
        }

        config->en = en;
        config->num = num;
        config->start_reg_id = start_reg_id;
    }
    else
    {
        config->en = 0;
        config->num = 64;
        config->start_reg_id = 0x1F40;      // 8000
    }
}

/**
  * @brief  poll of indicator light flashing function
  * @note
  * @param  None
  * @param  None
  * @retval None
  */
void GeneralComMod_IndicatorLight_Poll( void )
{
    if ((indicator_light_cfg_para.en == 1) && indicator_light_para)
    {
        uint8_t i;
        indicator_light_t *para = indicator_light_para;

        // calculate all of indicator light state
        if (GCCOM_Tick_Read() - para->tick >= 20)
        {
            para->tick = GCCOM_Tick_Read();

            for (i = 0; i < indicator_light_cfg_para.num; i++)
            {
                if ((para->light[i].cmd != para->light[i].state)
                    || (indicator_light_para->light[i].pre_index != indicator_light_para->light[i].index))
                {
                    indicator_light_para->light[i].pre_index = indicator_light_para->light[i].index;
                    if (para->light[i].cmd == 0)                // keep off
                    {
                        para->light[i].state = para->light[i].cmd;
                        para->light[i].cntdown = 0;
                        para->light[i].refresh_flag = 1;
                        para->light[i].on_off_state = 0;
                    }
                    else if (para->light[i].cmd == 0xFF)        // keep on
                    {
                        para->light[i].state = para->light[i].cmd;
                        para->light[i].cntdown = 0;
                        para->light[i].refresh_flag = 1;
                        para->light[i].on_off_state = 1;
                    }
                    else if (para->light[i].cmd <= 0xFA)        // flashing
                    {
                        para->light[i].state = para->light[i].cmd;
                        para->light[i].cntdown = para->light[i].cmd / 2;
                        para->light[i].refresh_flag = 1;
                        para->light[i].on_off_state = 1;
                        continue;
                    }
                    else
                    {
                        para->light[i].cmd = para->light[i].state;
                    }
                }

                if ((para->light[i].cmd > 0) && (para->light[i].cmd <= 0xFA))
                {
                    if (para->light[i].cntdown > 1)
                    {
                        para->light[i].cntdown--;
                    }
                    else
                    {
                        para->light[i].cntdown = para->light[i].state / 2; // reload countdown value

                        para->light[i].refresh_flag = 1;
                        if (para->light[i].on_off_state)
                        {
                            para->light[i].on_off_state = 0;

                        }
                        else
                        {
                            para->light[i].on_off_state = 1;
                        }
                    }
                }
            }
        }

        // refresh indicator light state and transmit to cpu1
        if (GCCOM_Tick_Read() - para->trans_tick >= 40)
        {
            uint8_t fill_cnt = 0;
            uint8_t i;

            para->trans_tick = GCCOM_Tick_Read() - 40;

            for (i = 0; i < indicator_light_cfg_para.num; i++)
            {
                if (indicator_light_para->light[i].refresh_flag)
                {
                    indicator_light_para->light[i].refresh_flag = 0;
                    fill_reg[fill_cnt].mID = indicator_light_cfg_para.start_reg_id + i;
                    if (indicator_light_para->light[i].on_off_state)
                    {
                        fill_reg[fill_cnt].mValue = indicator_light_para->light[i].index;
                    }
                    else
                    {
                        fill_reg[fill_cnt].mValue = 0;
                    }

                    fill_cnt++;
                    if (fill_cnt >= NUM_OF_SET_REG_PER_ONCE_MAX)
                    {
                        ShareMemory_SendDataFrame(0, fill_cnt, fill_reg, 100, NULL, NULL);
                        fill_cnt = 0;
                    }
                }
            }

            if (fill_cnt != 0)
            {
                ShareMemory_SendDataFrame(0, fill_cnt, fill_reg, 100, NULL, NULL);
            }
        }
    }
}
#endif  //  __INDICATOR_LIGHT_AUTO_FLASHING_SUPPORT__ == 1
