/*
 * Copyright (c) 2006-2018, GraphichinaSX Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-11-24     huyt         the first version
 */
#include "drv_rtc.h"

#ifdef RT_USING_RTC

#define DBG_TAG     "drv.rtc"
#define DBG_LVL     DRV_RTC_DEBUG_LVL
#include <rtdbg.h>

/* gc90xx rtc config class */
struct rthw_rtc_config
{
    const char *name;
    RTC_TypeDef *Instance;
    IRQn_Type irq_type;
};

/* gc90xx rtc driver */
struct rthw_rtc
{
    struct rt_rtc_device dev;
    RTC_HandleTypeDef handle;
    struct rthw_rtc_config *config;
    struct rt_rtc_wkalarm alarm;
    void (*callback)(rt_device_t dev);
};

#ifdef BSP_USING_RTC
enum
{
    RTC_INDEX,
};

static struct rthw_rtc_config rtc_config[] =
{
    RTC_CONFIG,
};
struct rthw_rtc rtc_obj[sizeof(rtc_config) / sizeof(struct rthw_rtc_config)] = {0};
#endif /* BSP_USING_RTC */

/* 2018-01-30 14:44:50 = RTC_TIME_INIT(2018, 1, 30, 14, 44, 50)  */
#define RTC_TIME_INIT(year, month, day, hour, minute, second)        \
    {.tm_year = year - 1900, .tm_mon = month - 1, .tm_mday = day, .tm_hour = hour, .tm_min = minute, .tm_sec = second}

#ifndef SOFT_RTC_TIME_DEFAULT
#define SOFT_RTC_TIME_DEFAULT                    RTC_TIME_INIT(2024, 1, 1, 12, 59 ,59)
#endif

static void TEST_HAL_RTC_AlarmEventCallback(RTC_HandleTypeDef *hrtc)
{
    struct rthw_rtc *rtc = NULL;
    rtc = rt_container_of(hrtc, struct rthw_rtc, handle);

    RTC_DateTypeDef date;
    RTC_TimeTypeDef time;
    if(rtc->alarm.enable == RT_FALSE)
    {
        return;
    }
    HAL_RTC_GetDate(hrtc, &date, RTC_FORMAT_BIN);
    HAL_RTC_GetTime(hrtc, &time, RTC_FORMAT_BIN);
    if(time.Second == rtc->alarm.tm_sec &&
       time.Minute == rtc->alarm.tm_min &&
       time.Hour   == rtc->alarm.tm_hour &&
       date.Day    == rtc->alarm.tm_mday &&
       date.Month  == (rtc->alarm.tm_mon+1) &&
       date.Year   == (rtc->alarm.tm_year+1900))
    {
#ifdef RT_USING_ALARM
        rt_alarm_update(&rtc->dev.parent, 1);
#endif
    }
}

static void DRV_RTC_IRQHandler(void)
{
    /* enter interrupt */
    rt_interrupt_enter();

    HAL_RTC_AlarmIRQHandler(&rtc_obj[RTC_INDEX].handle);

    /* leave interrupt */
    rt_interrupt_leave();
}
static void str_get_matches(const char * str, const char * format, ...)
{
    va_list args;
    va_start (args, format);
    vsscanf (str, format, args);
    va_end (args);
}
static void get_date(RTC_DateTypeDef *date)
{
    char date_str[16];
    char temp_str[8];
    char *pdata = NULL;
    uint32_t temp = 0;
    rt_uint32_t len = 0;
    rt_memset(date_str, 0, sizeof(date_str));
    rt_memset(temp_str, 0, sizeof(temp_str));
    rt_sprintf(date_str, "%s", __DATE__);
    len = rt_strlen(date_str);
    if(len >= sizeof(date_str))
    {
        len = sizeof(date_str)-1;
    }
    date_str[len] = ' ';
    temp_str[0] = date_str[0];
    temp_str[1] = date_str[1];
    temp_str[2] = date_str[2];
    if (rt_strcmp("Jan", temp_str) == 0) {
        date->Month = 1;
    } else if (rt_strcmp("Feb", temp_str) == 0) {
        date->Month = 2;
    } else if (rt_strcmp("Mar", temp_str) == 0) {
        date->Month = 3;
    } else if (rt_strcmp("Apr", temp_str) == 0) {
        date->Month = 4;
    } else if (rt_strcmp("May", temp_str) == 0) {
        date->Month = 5;
    } else if (rt_strcmp("Jun", temp_str) == 0) {
        date->Month = 6;
    } else if (rt_strcmp("Jul", temp_str) == 0) {
        date->Month = 7;
    } else if (rt_strcmp("Aug", temp_str) == 0) {
        date->Month = 8;
    } else if (rt_strcmp("Sep", temp_str) == 0) {
        date->Month = 9;
    } else if (rt_strcmp("Oct", temp_str) == 0) {
        date->Month = 10;
    } else if (rt_strcmp("Nov", temp_str) == 0) {
        date->Month = 11;
    } else if (rt_strcmp("Dec", temp_str) == 0) {
        date->Month = 12;
    } else {
        LOG_E("parse error");
        return;
    }

    pdata = date_str;
    pdata = rt_strstr(pdata ," ");
    if(pdata == NULL)
    {
        LOG_E("parse error");
        return;
    }
    pdata++;
    if(*pdata == ' ')
    {
        pdata++;
    }
    str_get_matches(pdata, "%d ", &temp);
    date->Day = temp;

    pdata = rt_strstr(pdata ," ");
    if(pdata == NULL)
    {
        LOG_E("parse error");
        return;
    }
    pdata++;
    str_get_matches(pdata, "%d ", &temp);
    date->Year = temp;
}
static void get_time(RTC_TimeTypeDef *time)
{
    char time_str[16];
    char temp_str[8];
    char *pdata = NULL;
    uint32_t temp = 0;
    rt_uint32_t len = 0;
    rt_memset(time_str, 0, sizeof(time_str));
    rt_memset(temp_str, 0, sizeof(temp_str));
    rt_sprintf(time_str, "%s", __TIME__);
    len = rt_strlen(time_str);
    if(len >= sizeof(time_str))
    {
        len = sizeof(time_str)-1;
    }
    time_str[len] = ':';

    pdata = time_str;
    str_get_matches(pdata, "%d:", &temp);
    time->Hour = temp;

    pdata = rt_strstr(pdata ,":");
    if(pdata == NULL)
    {
        LOG_E("parse error");
        return;
    }
    pdata++;
    str_get_matches(pdata, "%d:", &temp);
    time->Minute = temp;

    pdata = rt_strstr(pdata ,":");
    if(pdata == NULL)
    {
        LOG_E("parse error");
        return;
    }
    pdata++;
    str_get_matches(pdata, "%d:", &temp);
    time->Second = temp;
}
rt_err_t drv_rtc_init(void)
{
    struct tm time_def = SOFT_RTC_TIME_DEFAULT;
    RTC_HandleTypeDef *hrtc = &rtc_obj[RTC_INDEX].handle;
    HAL_RTC_Struct_Init(hrtc);
    LOG_D("RTC Init");
    hrtc->Init.date.Year = time_def.tm_year+1900;
    hrtc->Init.date.Month = time_def.tm_mon+1;
    hrtc->Init.date.Day = time_def.tm_mday;

    hrtc->Init.time.Hour = time_def.tm_hour;
    hrtc->Init.time.Minute = time_def.tm_min;
    hrtc->Init.time.Second = time_def.tm_sec;
    get_date(&hrtc->Init.date);
    get_time(&hrtc->Init.time);

    hrtc->Init.format = RTC_FORMAT_BIN;
    HAL_RTC_Init(hrtc);
    HAL_RTC_RegisterCallback(hrtc, HAL_RTC_ALARM_EVENT_CB_ID, TEST_HAL_RTC_AlarmEventCallback);
    ECLIC_Register_IRQ(rtc_obj[RTC_INDEX].config->irq_type, ECLIC_NON_VECTOR_INTERRUPT, ECLIC_LEVEL_TRIGGER, 2, 0, DRV_RTC_IRQHandler);
    return RT_EOK;
}
rt_err_t drv_rtc_get_secs(time_t *sec)
{
    RTC_HandleTypeDef *hrtc = &rtc_obj[RTC_INDEX].handle;
    RTC_DateTypeDef date;
    RTC_TimeTypeDef time;
    LOG_D("get secs");
    HAL_RTC_GetDate(hrtc, &date, RTC_FORMAT_BIN);
    HAL_RTC_GetTime(hrtc, &time, RTC_FORMAT_BIN);

    // RTC_TIME_INIT(2024, 1, 1, 12, 59 ,59);
    struct tm tm_time = RTC_TIME_INIT(date.Year, date.Month, date.Day, time.Hour, time.Minute ,time.Second);
    *sec = mktime(&tm_time);
    return RT_EOK;
}
rt_err_t drv_rtc_set_secs(time_t *sec)
{
    RTC_HandleTypeDef *hrtc = &rtc_obj[RTC_INDEX].handle;
    RTC_DateTypeDef date;
    RTC_TimeTypeDef time;
    struct tm* p;
    LOG_D("set secs");
    p = gmtime(sec); /*变量t的值转换为实际日期时间的表示格式*/

    date.Year = p->tm_year+1900;
    date.Month = p->tm_mon+1;
    date.Day = p->tm_mday;

    time.Hour = p->tm_hour;
    time.Minute = p->tm_min;
    time.Second = p->tm_sec;

    HAL_RTC_SetDate(hrtc, &date, RTC_FORMAT_BIN);
    HAL_RTC_SetTime(hrtc, &time, RTC_FORMAT_BIN);
    return RT_EOK;
}
rt_err_t drv_rtc_get_alarm(struct rt_rtc_wkalarm *alarm)
{
    RT_ASSERT(alarm);
    LOG_D("get alarm");
    RTC_HandleTypeDef *hrtc = &rtc_obj[RTC_INDEX].handle;
    rt_memcpy(alarm, &rtc_obj[RTC_INDEX].alarm, sizeof(struct rt_rtc_wkalarm));
    return RT_EOK;
}
rt_err_t drv_rtc_set_alarm(struct rt_rtc_wkalarm *alarm)
{
    RT_ASSERT(alarm);
    LOG_D("set alarm");
    struct rthw_rtc *rtc = &rtc_obj[RTC_INDEX];
    RTC_HandleTypeDef *hrtc = &rtc->handle;
    RTC_AlarmTypeDef halarm;
    rt_memcpy(&rtc->alarm, alarm, sizeof(struct rt_rtc_wkalarm));
    if(rtc->alarm.enable)
    {
        halarm.time.Second = rtc->alarm.tm_sec;
        halarm.time.Minute = rtc->alarm.tm_min;
        halarm.time.Hour = rtc->alarm.tm_hour;
        halarm.AlarmMask = RTC_ALARMMASK_SECONDS;
        HAL_RTC_SetAlarm(hrtc, &halarm, RTC_FORMAT_BIN);
    }
    return RT_EOK;
}
rt_err_t drv_rtc_get_timeval(struct timeval *tv)
{
    time_t curtime;
    drv_rtc_get_secs(&curtime);
    tv->tv_sec = curtime;
    tv->tv_usec = 0;
    return RT_EOK;
}
rt_err_t drv_rtc_set_timeval(struct timeval *tv)
{
    time_t curtime = tv->tv_sec;
    drv_rtc_set_secs(&curtime);
    return RT_EOK;
}
static const struct rt_rtc_ops ops =
{
    .init        = drv_rtc_init,
    .get_secs    = drv_rtc_get_secs,
    .set_secs    = drv_rtc_set_secs,
    .get_alarm   = drv_rtc_get_alarm,
    .set_alarm   = drv_rtc_set_alarm,
    .get_timeval = drv_rtc_get_timeval,
    .set_timeval = drv_rtc_set_timeval,
};

static int rt_hw_rtc_init(void)
{
#if defined(BSP_USING_RTC)
    struct rthw_rtc *rtc = NULL;
    rt_memset(rtc_obj, 0, sizeof(rtc_obj));
    rtc = &rtc_obj[RTC_INDEX];
    rtc->config = &rtc_config[RTC_INDEX];
    rtc->handle.Instance = rtc->config->Instance;
    rtc->dev.ops = &ops;
    rt_hw_rtc_register(&rtc->dev, rtc->config->name, RT_DEVICE_FLAG_DEACTIVATE, rtc);
    LOG_I("device [%s] registered", rtc->config->name);
    drv_rtc_init();
#endif /* BSP_USING_RTC */
    return RT_EOK;
}
INIT_DEVICE_EXPORT(rt_hw_rtc_init);

#endif /* RT_USING_RTC */
