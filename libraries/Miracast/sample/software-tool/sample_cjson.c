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

#define DBG_TAG     "T.soft.cjson"
#define DBG_LVL     DBG_LOG
#include <rtdbg.h>

#include "cJSON.h"
static int sample_cjson(int argc, char *argv[])
{
    LOG_I("cjson test.\n");
    cJSON *root = NULL, *person = NULL;
    char *str_print = NULL;

    /* 创建cJSON对象 */
    root = cJSON_CreateObject();    /* 创建一个cJSON对象，要用 cJSON_Delete 释放内存 */
    person = cJSON_CreateObject();  /* 创建子对象 */

    /* 添加json节点 */
    cJSON_AddItemToObject(root, "person", person);
    cJSON_AddStringToObject(person, "firstName", "Lebron");
    cJSON_AddStringToObject(person, "lastName", "James");
    cJSON_AddNumberToObject(person, "age", 36);
    cJSON_AddNumberToObject(person, "height", 206);
    cJSON_AddStringToObject(root, "team", "Lakers");

    /* 打印 */
    str_print = cJSON_Print(root);
    if(str_print != NULL)
    {
        LOG_I("%s\n", str_print);
        cJSON_free(str_print);
        str_print = NULL;
    }

    /* 修改cJSON对象中的内容 */
    cJSON_ReplaceItemInObject(person, "firstName", cJSON_CreateString("Chris"));
    cJSON_ReplaceItemInObject(person, "lastName", cJSON_CreateString("Paul"));
    cJSON_ReplaceItemInObject(person, "age", cJSON_CreateNumber(36));
    cJSON_ReplaceItemInObject(person, "height", cJSON_CreateNumber(183));
    cJSON_ReplaceItemInObject(root, "team", cJSON_CreateString("sun"));

    /* 打印修改后的cJSON对象 */
    str_print = cJSON_Print(root);
    if(str_print != NULL)
    {
        LOG_I("\n%s\n", str_print);
        cJSON_free(str_print);
        str_print = NULL;
    }

    /* 释放内存 */
    if(root != NULL)
        cJSON_Delete(root); // 防止内存泄露，会把下面所有的子节点都释放
    return 0;
}

MSH_CMD_EXPORT(sample_cjson, cjson test.);
