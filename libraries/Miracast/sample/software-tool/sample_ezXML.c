/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-07-16     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>

#define DBG_TAG     "T.soft.ezXML"
#define DBG_LVL     DBG_LOG
#include <rtdbg.h>

#include "ezxml.h"
static int sample_ezXML(int argc, char *argv[])
{
    LOG_I("ezXML test.\n");
    ezxml_t f1 = ezxml_parse_file("test.xml"), team, driver;
    const char *teamname;

    for (team = ezxml_child(f1, "team"); team; team = team->next) {
        teamname = ezxml_attr(team, "name");
        for (driver = ezxml_child(team, "driver"); driver; driver = driver->next) {
            printf("%s, %s: %s\n", ezxml_child(driver, "name")->txt, teamname,
                   ezxml_child(driver, "points")->txt);
        }
    }
    ezxml_free(f1);
    return 0;
}

MSH_CMD_EXPORT(sample_ezXML, ezXML test.);
