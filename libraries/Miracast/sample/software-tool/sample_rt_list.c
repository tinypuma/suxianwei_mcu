/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2024-06-17     huyt       the first version
 */
#include <rtthread.h>
#include <rtdevice.h>

#define DBG_TAG     "T.soft.list"
#define DBG_LVL     DBG_LOG
#include <rtdbg.h>

typedef struct __test_node
{
    rt_uint16_t a; //可加入任何类型的用户自定义变量
    rt_uint16_t b;
    rt_uint16_t c;
    rt_list_t member;
}TestNode;

int rt_list_test(int argc, char *argv[])
{
    LOG_I("rt_list test.\n");
    TestNode test_head;
    rt_list_init(&test_head.member);
    for(int i = 0; i < 10; ++i) {
        TestNode *new_node = rt_malloc(sizeof(TestNode));
        new_node->a = i;
        rt_list_insert_before(&test_head.member, &new_node->member);
    }
    LOG_I("list_len:%d\n", rt_list_len(&test_head.member));
    TestNode *list_pos;
    rt_list_t member;
    rt_list_for_each_entry(list_pos, &test_head.member, member)
    {
        LOG_I("a:%d\n", list_pos->a);
    }


    rt_list_t *pmember_del;
    rt_list_t *pmember;
    rt_list_for_each_safe(pmember_del, pmember, &test_head.member)
    {
        rt_list_remove(pmember_del);
        TestNode *ops = rt_list_entry(pmember_del, typeof(TestNode), member);
        rt_free(ops);
    }
    LOG_I("list_len:%d\n", rt_list_len(&test_head.member));
    return 0;
}

MSH_CMD_EXPORT(rt_list_test, rt_list test.);
