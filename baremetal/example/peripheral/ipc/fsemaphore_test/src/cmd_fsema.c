/*
 * Copyright : (C) 2022 Phytium Information Technology, Inc.
 * All Rights Reserved.
 *
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,
 * either version 1.0 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details.
 *
 *
 * FilePath: cmd_fsema.c
 * Date: 2022-05-16 14:20:45
 * LastEditTime: 2022-05-16 14:20:45
 * Description:  This files is for semaphore cmd
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022/5/23    init commit
 */
/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "strto.h"
#include "fkernel.h"

#include "sdkconfig.h"
#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"
#include "fparameters.h"

#include "fsleep.h"

#include "../src/shell.h"
#include "fsemaphore.h"

/************************** Constant Definitions *****************************/
enum
{
    FSEMA_OPS_OK = 0,
    FSEMA_OPS_INVAILD_PARAMS,
    FSEMA_OPS_ALREADY_INITED,
    FSEMA_OPS_NOT_YET_INIT,
    FSEMA_OPS_INIT_FAILED,
    FSEMA_OPS_MALLOC_FAILED,
    FSEMA_OPS_CREATE_LOCKER_FAILED,
    FSEMA_OPS_DUPLICATE_LOCKER,
    FSEMA_OPS_LOCKER_NO_FOUND,
    FSEMA_OPS_TAKE_LOCKER_FAILED,
    FSEMA_OPS_GIVE_LOCKER_FAILED,
    FSEMA_OPS_DELETE_LOCKER_FAILED,
    FSEMA_OPS_RESET_ALL_LOCKER_FAILED,
};

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/
#define FSEMA_DEBUG_TAG "SEMA-CMD"
#define FSEMA_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSEMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSEMA_WARN(format, ...)    FT_DEBUG_PRINT_W(FSEMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSEMA_INFO(format, ...)    FT_DEBUG_PRINT_I(FSEMA_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSEMA_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSEMA_DEBUG_TAG, format, ##__VA_ARGS__)

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/
static FSemaConfig sema_cfg;
static FSema sema;
static boolean init_ok = FALSE;

/*****************************************************************************/
static void FSemaCmdUsage()
{
    printf("Usage:\r\n");
    printf("    sema init <id>\r\n");
    printf("        -- init semaphore 'id'\r\n");
    printf("    sema run <id>\r\n");
    printf("        -- run semaphore overall test\r\n");
    printf("    sema create-locker <locker-name>\r\n");
    printf("        -- create locker with no owner named as 'locker-name'\r\n");
    printf("    sema take-locker <locker-name> <owner-id>\r\n");
    printf("        -- owener try to take locker\r\n");
    printf("    sema give-locker <locker-name> <owner-id>\r\n");
    printf("        -- owener try to give locker\r\n");
    printf("    sema delete-locker <locker-name>\r\n");
    printf("        -- remove the locker whoever the owner is\r\n");
    printf("    sema dump\r\n");
    printf("        -- dump all locker info \r\n");
    printf("    sema reset\r\n");
    printf("        -- reset all locker \r\n");
    printf("    sema deinit\r\n");
    printf("        -- deinit semaphore\r\n");
}

/**
 * @name: FSemaOpsInit
 * @msg: 初始化Semaphore控制器
 * @return {*}
 * @param {u32} instance_id
 */
static int FSemaOpsInit(u32 instance_id)
{
    FError err = FSEMA_SUCCESS;

    if (TRUE == init_ok)
    {
        return FSEMA_OPS_ALREADY_INITED;
    }

    if (instance_id >= FSEMA_INSTANCE_NUM)
    {
        return FSEMA_OPS_INVAILD_PARAMS;
    }

    sema_cfg = *FSemaLoopkupConfig(instance_id);
    err = FSemaCfgInitialize(&sema, &sema_cfg);
    if (FSEMA_SUCCESS != err)
    {
        FSEMA_ERROR("Init failed !!! 0x%x", err);
        return FSEMA_OPS_INIT_FAILED;
    }

    init_ok = TRUE;
    return FSEMA_OPS_OK;
}

/**
 * @name: FSemaOpsFindLocker
 * @msg: 寻找名字为locker_name的锁
 * @return {static FSemaLocker *} 找到返回锁实例，没有找到返回NULL
 * @param {char} *locker_name
 */
static FSemaLocker *FSemaOpsFindLocker(const char *locker_name)
{
    u32 loop;
    FSemaLocker *locker = NULL;

    FSEMA_INFO("Serach for locker-%s", locker_name);
    for (loop = 0; loop < FSEMA_NUM_OF_LOCKER; loop++)
    {
        if ((NULL != sema.locker[loop]) && (NULL != sema.locker[loop]->name))
        {
            FSEMA_INFO("   locker-%d, name: %s", loop, sema.locker[loop]->name);
            if (!strcmp(sema.locker[loop]->name, locker_name))
            {
                locker = sema.locker[loop];
                break;
            }
        }
    }

    return locker;
}

/**
 * @name: FSemaOpsDumpAllLockers
 * @msg: 打印当前所有创建的锁信息
 * @return {*}
 */
static int FSemaOpsDumpAllLockers(void)
{
    u32 loop;
    u32 locker_in_use = 0;

    if (FALSE == init_ok)
    {
        return FSEMA_OPS_NOT_YET_INIT;
    }

    printf("List all lockers in use-------\r\n");
    for (loop = 0; loop < FSEMA_NUM_OF_LOCKER; loop++)
    {
        if (NULL == sema.locker[loop])
        {
            continue;
        }

        locker_in_use++;
        printf("    locker-%d[%s], is-locked:%s, owner-%d\r\n",
               sema.locker[loop]->index,
               (NULL != sema.locker[loop]->name) ? sema.locker[loop]->name : "unkown",
               FSemaIsLocked(sema.locker[loop]) ? "TRUE" : "FALSE",
               sema.locker[loop]->owner);
    }
    printf("totally %d lockers in use\r\n", locker_in_use);

    return FSEMA_OPS_OK;
}

/**
 * @name: FSemaOpsCreateLocker
 * @msg: 创建名为locker_name的锁
 * @return {*}
 * @param {char} *locker_name
 */
static int FSemaOpsCreateLocker(const char *locker_name)
{
    if (FALSE == init_ok)
    {
        return FSEMA_OPS_NOT_YET_INIT;
    }

    FError err = FSEMA_SUCCESS;
    FSemaLocker *locker = malloc(sizeof(FSemaLocker));
    if (NULL == locker)
    {
        return FSEMA_OPS_MALLOC_FAILED;
    }

    if (NULL != FSemaOpsFindLocker(locker_name))
    {
        free(locker);
        return FSEMA_OPS_DUPLICATE_LOCKER;
    }

    memset(locker, 0, sizeof(*locker));
    err = FSemaCreateLocker(&sema, locker);
    if (FSEMA_SUCCESS != err)
    {
        FSEMA_ERROR("Create locker failed !!! 0x%x", err);
        free(locker);
        return FSEMA_OPS_CREATE_LOCKER_FAILED;
    }

    /* assign name of locker */
    memset(locker->name, 0, FSEMA_LOCKER_NAME_LEN);
    fsize_t name_len = min(strlen(locker_name), (fsize_t)(FSEMA_LOCKER_NAME_LEN - 1));
    memcpy(locker->name, locker_name, name_len);
    locker->name[name_len] = '\0';
    printf("Create locker-%s success !!! \r\n", locker->name);

    return FSEMA_OPS_OK;
}

static void FSemaOpsRelax(FSema *const instance)
{
    fsleep_microsec(10);
}

/**
 * @name: FSemaOpsTakeLocker
 * @msg: owner获取名为locker_name的锁
 * @return {*}
 * @param {char} *locker_name
 * @param {u32} owner
 */
static int FSemaOpsTakeLocker(const char *locker_name, u32 owner)
{
    if (FALSE == init_ok)
    {
        return FSEMA_OPS_NOT_YET_INIT;
    }

    FError err = FSEMA_SUCCESS;
    FSemaLocker *locker = FSemaOpsFindLocker(locker_name);

    if (NULL == locker)
    {
        return FSEMA_OPS_LOCKER_NO_FOUND;
    }

    err = FSemaTryLock(locker, owner, 10, FSemaOpsRelax);
    if (FSEMA_SUCCESS != err)
    {
        printf("Take locker failed !!! 0x%x\r\n", err);
        return FSEMA_OPS_TAKE_LOCKER_FAILED;
    }
    else
    {
        printf("Take locker success !!!\r\n");
    }

    return FSEMA_OPS_OK;
}

/**
 * @name: FSemaOpsGiveLocker
 * @msg: owner释放名为locker_name的锁
 * @return {*}
 * @param {char} *locker_name
 * @param {u32} owner
 */
static int FSemaOpsGiveLocker(const char *locker_name, u32 owner)
{
    if (FALSE == init_ok)
    {
        return FSEMA_OPS_NOT_YET_INIT;
    }

    FError err = FSEMA_SUCCESS;
    FSemaLocker *locker = FSemaOpsFindLocker(locker_name);

    if (NULL == locker)
    {
        return FSEMA_OPS_LOCKER_NO_FOUND;
    }

    err = FSemaUnlock(locker, owner);
    if (FSEMA_SUCCESS != err)
    {
        FSEMA_ERROR("Give locker failed !!! 0x%x", err);
        return FSEMA_OPS_GIVE_LOCKER_FAILED;
    }

    return FSEMA_OPS_OK;
}

/**
 * @name: FSemaOpsDeleteLocker
 * @msg: 删除名为locker_name的锁
 * @return {*}
 * @param {char} *locker_name
 */
static int FSemaOpsDeleteLocker(const char *locker_name)
{
    if (FALSE == init_ok)
    {
        return FSEMA_OPS_NOT_YET_INIT;
    }

    FError err = FSEMA_SUCCESS;
    FSemaLocker *locker = FSemaOpsFindLocker(locker_name);

    if (NULL == locker)
    {
        return FSEMA_OPS_LOCKER_NO_FOUND;
    }

    err = FSemaDeleteLocker(locker);
    if (FSEMA_SUCCESS != err)
    {
        FSEMA_ERROR("Delete locker failed !!! 0x%x", err);
        return FSEMA_OPS_DELETE_LOCKER_FAILED;
    }

    free(locker);
    return FSEMA_OPS_OK;
}

/**
 * @name: FSemaOpsUnlockAll
 * @msg: 解除所有的锁，释放锁实例
 * @return {*}
 */
static int FSemaOpsUnlockAll(void)
{
    u32 loop;
    FError err = FSEMA_SUCCESS;
    if (FALSE == init_ok)
    {
        return FSEMA_OPS_NOT_YET_INIT;
    }

    err = FSemaUnlockAll(&sema);
    if (FSEMA_SUCCESS != err)
    {
        FSEMA_ERROR("Reset all locker failed !!! 0x%x", err);
        return FSEMA_OPS_RESET_ALL_LOCKER_FAILED;
    }

    for (loop = 0; loop < FSEMA_NUM_OF_LOCKER; loop++)
    {
        if (NULL != sema.locker[loop])
        {
            free(sema.locker[loop]);
            sema.locker[loop] = NULL;
        }
    }

    return FSEMA_OPS_OK;
}

/**
 * @name: FSemaOpsDeinit
 * @msg: 去初始化Semaphore控制器
 * @return {*}
 */
static int FSemaOpsDeinit(void)
{
    int ret = FSEMA_OPS_OK;
    if (FALSE == init_ok)
    {
        return FSEMA_OPS_NOT_YET_INIT;
    }

    ret = FSemaOpsUnlockAll();
    if (FSEMA_OPS_OK == ret)
    {
        FSemaDeInitialize(&sema);
        init_ok = FALSE;
    }

    return ret;
}

/**
 * @name: FSemaOpsRun
 * @msg: 运行Semaphore的测试用例
 * @return {*}
 * @param {u32} instance_id
 */
static int FSemaOpsRun(u32 instance_id)
{
    int ret = FSEMA_OPS_OK;
    const char *locker_apple = "apple";
    const char *locker_pine = "pine";
    u32 owener_x = 0x1234;
    u32 owener_y = 0xabcd;

    /* 初始化控制器 */
    ret = FSemaOpsInit(instance_id);
    if (FSEMA_OPS_OK != ret)
    {
        return ret;
    }

    ret = FSemaOpsCreateLocker(locker_apple);
    if (FSEMA_OPS_OK != ret)
    {
        return ret;
    }

    ret = FSemaOpsCreateLocker(locker_pine);
    if (FSEMA_OPS_OK != ret)
    {
        return ret;
    }

    /* owener_x 获取锁 apple */
    printf("Owner 0x%x take locker %s, should success.\r\n", owener_x, locker_apple);
    ret = FSemaOpsTakeLocker(locker_apple, owener_x);
    if (FSEMA_OPS_OK != ret)
    {
        return ret;
    }

    /* owener_y 获取锁 pine */
    printf("Owner 0x%x take locker %s, should success.\r\n", owener_y, locker_pine);
    ret = FSemaOpsTakeLocker(locker_pine, owener_y);
    if (FSEMA_OPS_OK != ret)
    {
        return ret;
    }

    /* owener_y 尝试获取锁 apple, must fail */
    printf("Owner 0x%x take locker %s, should fail.\r\n", owener_y, locker_apple);
    ret = FSemaOpsTakeLocker(locker_apple, owener_y);

    /* owener_x 释放锁 apple */
    printf("Owner 0x%x give locker %s\r\n", owener_x, locker_apple);
    ret = FSemaOpsGiveLocker(locker_apple, owener_x);
    if (FSEMA_OPS_OK != ret)
    {
        return ret;
    }

    /* owener_y 尝试获取锁 apple, should success */
    printf("Owner 0x%x take locker %s, should success.\r\n", owener_y, locker_apple);
    ret = FSemaOpsTakeLocker(locker_apple, owener_y);
    if (FSEMA_OPS_OK != ret)
    {
        return ret;
    }

    /* 去初始化控制器 */
    ret = FSemaOpsDeinit();
    if (FSEMA_OPS_OK != ret)
    {
        return ret;
    }

    return FSEMA_OPS_OK;
}

static int FSemaCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    if (argc < 2)
    {
        FSemaCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "init"))
    {
        u32 id = FSEMA0_ID;

        if (argc >= 3)
        {
            id = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        ret = FSemaOpsInit(id);
    }
    else if (!strcmp(argv[1], "run"))
    {
        u32 id = FSEMA0_ID;

        if (argc >= 3)
        {
            id = (u32)simple_strtoul(argv[2], NULL, 10);
        }

        ret = FSemaOpsRun(id);
    }
    else if (!strcmp(argv[1], "create-locker"))
    {
        const char *locker_name = "locker-x";

        if (argc >= 3)
        {
            locker_name = argv[2];
        }

        printf("Create locker %s\r\n", locker_name);
        ret = FSemaOpsCreateLocker(locker_name);
    }
    else if (!strcmp(argv[1], "take-locker"))
    {
        const char *locker_name = "locker-x";
        u32 owner = 1;

        if (argc >= 3)
        {
            locker_name = argv[2];
        }

        if (argc >= 4)
        {
            owner = (u32)simple_strtoul(argv[3], NULL, 10);
        }

        printf("Try to take locker %s as %d\r\n", locker_name, owner);
        ret = FSemaOpsTakeLocker(locker_name, owner);
    }
    else if (!strcmp(argv[1], "give-locker"))
    {
        const char *locker_name = "locker-x";
        u32 owner = 1;

        if (argc >= 3)
        {
            locker_name = argv[2];
        }

        if (argc >= 4)
        {
            owner = (u32)simple_strtoul(argv[3], NULL, 10);
        }

        printf("Give locker %s as %d\r\n", locker_name, owner);
        ret = FSemaOpsGiveLocker(locker_name, owner);
    }
    else if (!strcmp(argv[1], "delete-locker"))
    {
        const char *locker_name = "locker-x";

        if (argc >= 3)
        {
            locker_name = argv[2];
        }

        printf("Delete locker %s\r\n", locker_name);
        ret = FSemaOpsDeleteLocker(locker_name);
    }
    else if (!strcmp(argv[1], "dump"))
    {
        ret = FSemaOpsDumpAllLockers();
    }
    else if (!strcmp(argv[1], "reset"))
    {
        printf("Reset all lockers ...\r\n");
        ret = FSemaOpsUnlockAll();
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        printf("de-init semaphore ...\r\n");
        ret = FSemaOpsDeinit();
    }

    return ret;
}

SHELL_EXPORT_EXIT_MSG(sema) =
{
    {0, "Success."},
    {-1, "Input args is not enough."},
    {FSEMA_OPS_INVAILD_PARAMS, "Invalid params."},
    {FSEMA_OPS_ALREADY_INITED, "Already inited."},
    {FSEMA_OPS_NOT_YET_INIT, "Not yet init."},
    {FSEMA_OPS_INIT_FAILED, "Init failed."},
    {FSEMA_OPS_MALLOC_FAILED, "Malloc failed."},
    {FSEMA_OPS_CREATE_LOCKER_FAILED, "Create locker failed."},
    {FSEMA_OPS_DUPLICATE_LOCKER, "Duplicate locker exists."},
    {FSEMA_OPS_LOCKER_NO_FOUND, "Locker not found."},
    {FSEMA_OPS_TAKE_LOCKER_FAILED, "Take locker failed."},
    {FSEMA_OPS_GIVE_LOCKER_FAILED, "Give locker failed."},
    {FSEMA_OPS_DELETE_LOCKER_FAILED, "Delete locker failed."},
    {FSEMA_OPS_RESET_ALL_LOCKER_FAILED, "Reset all locker failed."}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), sema, FSemaCmdEntry, test semaphore driver);