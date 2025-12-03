#ifndef __GENERALCOM_MODULEINFO_H__
#define __GENERALCOM_MODULEINFO_H__

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************
* Include Files
******************************************************************************/
#include "stdint.h"
#include "stdio.h"

/******************************************************************************
* Macros
******************************************************************************/
#define IDE_SYSTEM_REG_0                    0
#define IDE_SYSTEM_REG_VIDEO                1
#define IDE_SYSTEM_REG_PAGE                 2
#define IDE_SYSTEM_REG_KEYBOARD             3
#define IDE_SYSTEM_REG_RTC_DATE             4
#define IDE_SYSTEM_REG_RTC_TIME             5
#define IDE_SYSTEM_REG_ALARM                6
#define IDE_SYSTEM_REG_BACKLIGHT            7
#define IDE_SYSTEM_FRAME_RATE               8
#define IDE_SYSTEM_REG_TOUCHSCREEN_CLIB     9
#define IDE_SYSTEM_REG_SIM_GEM_ALL_VERSION  10
#define IDE_SYSTEM_REG_IDE_VERSION          11
#define IDE_SYSTEM_REG_CPU0_VERSION         12
#define IDE_SYSTEM_REG_CPU1_VERSION         13
#define IDE_SYSTEM_REG_CHIP_SN              14

#define IDE_REG_CPU0_BOOT_VERSION           10076
#define IDE_REG_CPU1_BOOT_VERSION           10077


#define IDE_VERSION_CHAR_NUM                32
#define SIM_GEM_ALL_VERSION_CHAR_NUM        32
#define CPU1_VERSION_CHAR_NUM               32
#define CPU0_VERSION_CHAR_NUM               32
#define CHIP_SN_CHAR_NUM                    32
#define CPU1_BOOT_VERSION_CHAR_NUM          32
#define CPU0_BOOT_VERSION_CHAR_NUM          32

#define INDICATOR_LIGHT_NUM_MAX             128         // must be div 4


/******************************************************************************
* Types
******************************************************************************/
typedef enum
{
    MODULE_INFO_REG_START                   = 10000,

    MODULE_INFO_REG_STATE                   = 10001,    /*< State regster. Readonly. */
    MODULE_INFO_REG_FPGA_BASE_VERSION       = 10002,    /*< FPGA base version. Readonly. */
    MODULE_INFO_REG_FPGA_PRODUCT_VERSION    = 10003,    /*< FPGA product version. Readonly. */
    MODULE_INFO_REG_IDE_VERSION             = 10004,    /*< IDE version. Readonly. */
    MODULE_INFO_REG_SIM_GEN_ALL_VERSION     = 10005,    /*< SIM_GEN_ALL version. Readonly. */
    MODULE_INFO_REG_EB_BASE_VERSION         = 10006,    /*< AHMI_EB base version. Readonly. */
    MODULE_INFO_REG_EB_PRODUCT_VERSION      = 10007,    /*< AHMI_EB product version. Readonly. */
    MODULE_INFO_REG_UART_PROTOCOL_VERSION   = 10008,    /*< Generial uart protocol version. Readonly. */
    MODULE_INFO_REG_BOOT_ANIMATE_STATE      = 10009,    /*< State of boot animation. Readonly. */
    MODULE_INFO_REG_BACKLIGHT_PWM_FREQ      = 10010,    /*< Backlight pwm output. Read and write. */
    MODULE_INFO_REG_BACKLIGHT_ADJUST        = 10011,    /*< Backlight adjust. Read and write. */
    MODULE_INFO_REG_FPGA_PLATFORM_END       = 10050,

    MODULE_INFO_REG_9003_IDE_VERSION        = 10051,
    MODULE_INFO_REG_9003_SIM_GEM_ALL_VERSION= 10052,
    MODULE_INFO_REG_9003_CPU1_VERSION       = 10053,
    MODULE_INFO_REG_9003_CPU0_VERSION       = 10054,
    MODULE_INFO_REG_9003_CHIP_SN            = 10055,
    MODULE_INFO_REG_SYSTEM_RESET            = 10056,
    MODULE_INFO_REG_START_TOUCH_CALIB       = 10057,
    MODULE_INFO_REG_RTC_DATE                = 10058,
    MODULE_INFO_REG_RTC_TIME                = 10059,
    MODULE_INFO_REG_RTC_WEEK                = 10060,
    MODULE_INFO_REG_TOUCH_BEEP              = 10061,
    MODULE_INFO_REG_ALARM_CTRL              = 10062,
    MODULE_INFO_REG_MUSIC_CTRL              = 10063,
    MODULE_INFO_REG_RTC_YEAR                = 10064,
    MODULE_INFO_REG_RTC_MONTH               = 10065,
    MODULE_INFO_REG_RTC_DAY                 = 10066,
    MODULE_INFO_REG_RTC_HOUR                = 10067,
    MODULE_INFO_REG_RTC_MIN                 = 10068,
    MODULE_INFO_REG_RTC_SEC                 = 10069,
    MODULE_INFO_REG_RTC_REFRESH             = 10070,

    //test for uart and protocol, range: 10071-10100
    MODULE_INFO_REG_TST_STRING              = 10071,
    MODULE_INFO_REG_TST_LONG_STRING         = 10072,

    MODULE_INFO_REG_LCD_CONTRAST            = 10073,
    MODULE_INFO_REG_LCD_SATURATION          = 10074,
    MODULE_INFO_REG_LCD_BRIGHTNESS          = 10075,
    MODULE_INFO_REG_CPU0_BOOT_VERSION       = 10076,
    MODULE_INFO_REG_CPU1_BOOT_VERSION       = 10077,

    //MODULE_INFO_REG_COPY_PASTE              = 10101,
    //MODULE_INFO_REG_SET_UPDATE_FLAG         = 10102,

    MODULE_INFO_REG_INDICATOR_LIGHT_START   = 10103,
    // 10103 - 10231 is used for indicator light flashing function.
    MODULE_INFO_REG_INDICATOR_LIGHT_END     = 10230,

    MODULE_INFO_REG_END,
} ModuleInfoReg_t;

typedef enum
{
    MODULE_INFO_REG_OP_ERR_TYPE_NOT_SUPPORT = 0x80,   /*< Register operating type not support */
    MODULE_INFO_REG_OP_ERR_TYPE_OVER_RANGE = 0x40,   /*< Out of range. */
    MODULE_INFO_REG_OP_ERR_TYPE_UNDEFINE   = 0x20,   /*< Register undefined */
    MODULE_INFO_REG_OP_ERR_TYPE_REG_TYPE   = 0x10,   /*< type of register is error */
    MODULE_INFO_REG_OP_ERR_TYPE_RESERVED   = 0x08,
} ModuleInfoRegOperaErrType_t;

typedef struct
{
    uint32_t config_para_flash_addr;
} indicator_light_init_para_t;

typedef struct
{
    uint8_t en;             // 0: disable function, 1: enable function
    uint8_t num;            // num of indicator light, max 128
    uint16_t start_reg_id;  // start reg id
} indicator_light_config_t;

typedef struct
{
    uint8_t cmd;            // cmd, 0: off, 0xFF: on, 1-0xFA: flashing, other: do nothing
    uint8_t state;          // state, 0: off, 0xFF: on, 1-0xFA: flashing, other: do nothing
    uint8_t cntdown;        // countdowm when the state is range of 1 to 0xFA
    uint8_t refresh_flag;   // refresh on off state
    uint8_t on_off_state;   // state, 0: off, 1: on
    uint8_t index;          // index of indicator light
    uint8_t pre_index;      // previous index of indicator light
} indicator_light_single_t;

typedef struct
{
    uint32_t trans_tick;    // tick of period transmit to cpu1
    uint32_t tick;          // tick of period refresh
    indicator_light_single_t light[INDICATOR_LIGHT_NUM_MAX];
} indicator_light_t;

/******************************************************************************
* External Functions
******************************************************************************/
/**
  * @brief  Set display module register
  * @note
  * @param  id:  register id
  * @param  value: register value
  * @retval Error code of setting register,ref: ModuleInfoRegOperaErrType_t, 0: no error
  */
uint8_t GeneralComMod_SetReg(ModuleInfoReg_t id, uint32_t value);
/**
  * @brief  Get display module register
  * @note
  * @param  id:  register id
  * @param  value: register value
  * @retval Error code of getting register,ref: ModuleInfoRegOperaErrType_t, 0: no error
  */
uint8_t GeneralComMod_GetReg(ModuleInfoReg_t id, uint32_t *value);
/**
  * @brief  Set display module register
  * @note
  * @param  id:  register id
  * @param  value: register value
  * @retval Error code of setting register,ref: ModuleInfoRegOperaErrType_t, 0: no error
  */
uint8_t ModuleInfo_SetReg(ModuleInfoReg_t id, uint32_t value);

/**
  * @brief  Get display module register
  * @note
  * @param  id:  register id
  * @param  value: register value
  * @retval Error code of getting register,ref: ModuleInfoRegOperaErrType_t, 0: no error
  */
uint8_t ModuleInfo_GetReg(ModuleInfoReg_t id, uint32_t *value);

/**
  * @brief  Set display module register
  * @note
  * @param  id:  register id
  * @param  value: register value
  * @retval Error code of setting register,ref: ModuleInfoRegOperaErrType_t, 0: no error
  */
uint8_t GeneralComMod_SetReg(ModuleInfoReg_t id, uint32_t value);

/**
  * @brief  Get display module register
  * @note
  * @param  id:  register id
  * @param  value: register value
  * @retval Error code of getting register,ref: ModuleInfoRegOperaErrType_t, 0: no error
  */
uint8_t GeneralComMod_GetReg(ModuleInfoReg_t id, uint32_t *value);

/**
  * @brief  Set display module string register
  * @note
  * @param  id:  register id
  * @param  str_len: length of string
  * @param  str: string
  * @retval Error code of getting register,ref: ModuleInfoRegOperaErrType_t, 0: no error
  */
uint8_t GeneralComMod_SetStrReg(ModuleInfoReg_t id, uint16_t str_len, uint8_t* str);

/**
  * @brief  Get display module string register
  * @note
  * @param  id:  register id
  * @param  value: register value
  * @retval Error code of getting register,ref: ModuleInfoRegOperaErrType_t, 0: no error
  */
uint8_t GeneralComMod_GetStrReg(ModuleInfoReg_t id, uint16_t str_len, uint8_t* str);

/**
  * @brief  Initial indicator light flashing function
  * @note
  * @param  para: parameter of indicator light initial
  * @param  None
  * @retval None
  */
void GeneralComMod_IndicatorLight_Init(indicator_light_init_para_t* para);

/**
  * @brief  poll of indicator light flashing function
  * @note
  * @param  None
  * @param  None
  * @retval None
  */
void GeneralComMod_IndicatorLight_Poll( void );

#ifdef __cplusplus
}
#endif
#endif
