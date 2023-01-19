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
 * FilePath: cmd_pinctrl.c
 * Date: 2022-03-21 16:51:44
 * LastEditTime: 2022-03-21 16:51:44
 * Description:  This files is for pin ctrl command
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   zhugengyu  2022/6/10   init commit
 */
/***************************** Include Files *********************************/
#include <string.h>
#include <stdio.h>
#include "strto.h"
#include "fkernel.h"

#include "sdkconfig.h"
#include "ftypes.h"
#include "fdebug.h"
#include "fassert.h"

#include "../src/shell.h"

#include "fpinctrl.h"

/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/
typedef struct
{
    const char *name;
    FPinIndex index;
#if defined(FPIN_IO_PAD)
    FPinIndex delay_index;
#endif
} FPinInfo;

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

/************************** Variable Definitions *****************************/
#if defined(FPIN_IO_CTRL)

static FPinInfo pin_array[] =
{
    {"cru_clk_obv_pad", FIOCTRL_CRU_CLK_OBV_PAD},
    {"spi0_csn0_pad", FIOCTRL_SPI0_CSN0_PAD},
    {"spi0_sck_pad", FIOCTRL_SPI0_SCK_PAD},
    {"spi0_so_pad", FIOCTRL_SPI0_SO_PAD}
};

#endif

#if defined(FPIN_IO_PAD)

#if defined(CONFIG_TARGET_E2000D) || defined(CONFIG_TARGET_E2000S)
static FPinInfo pin_array[] =
{
    {"pad_r47_ctrl", FIOPAD_R47, FPIN_NULL},
    {"pad_r45_ctrl", FIOPAD_R45, FPIN_NULL}
};
#elif defined(CONFIG_TARGET_E2000Q)
static FPinInfo pin_array[] =
{
    {"pad_r51_ctrl", FIOPAD_R51, FPIN_NULL},
    {"pad_r49_ctrl", FIOPAD_R49, FPIN_NULL},
    {"pad_an59_ctrl", FIOPAD_AN59, FPIN_NULL},
    {"pad_al53_ctrl", FIOPAD_AL53, FIOPAD_AL53_DELAY},
    {"pad_r57_ctrl", FIOPAD_R57, FPIN_NULL},
    {"pad_n53_ctrl", FIOPAD_N53, FIOPAD_N53_DELAY}
};
#endif

#endif

/*****************************************************************************/

static int PinInit(void)
{
    return 0;
}

static int PinDeInit(void)
{
    return 0;
}

static int PinListAll(void)
{
    const fsize_t pin_num = ARRAY_SIZE(pin_array);
    fsize_t loop;

    printf("total %d pins \r\n", pin_num);
    for (loop = 0; loop < pin_num; loop++)
    {
        printf("  %d---[%s]@0x%x \r\n", loop, pin_array[loop].name, pin_array[loop].index.reg_off);
    }

    return 0;
}

static int PinSetFunc(fsize_t id, FPinFunc func)
{
    const fsize_t pin_num = ARRAY_SIZE(pin_array);
    if (id >= pin_num)
    {
        return -2;
    }

    printf("set pin %s@0x%x as func %d\r\n",
           pin_array[id].name,
           pin_array[id].index.reg_off,
           func);

    FPinSetFunc(pin_array[id].index, func);
    return 0;
}

static int PinGetFunc(fsize_t id)
{
    const fsize_t pin_num = ARRAY_SIZE(pin_array);
    if (id >= pin_num)
    {
        return -2;
    }

    printf("get pin %s@0x%x func as %d\r\n",
           pin_array[id].name,
           pin_array[id].index.reg_off,
           FPinGetFunc(pin_array[id].index));
    return 0;
}

static int PinSetPull(fsize_t id, FPinPull pull)
{
    const fsize_t pin_num = ARRAY_SIZE(pin_array);
    static const char *pull_type[] = {"none", "down", "up"};
    if (id >= pin_num)
    {
        return -2;
    }

    printf("set pin %s@0x%x as pull %s\r\n",
           pin_array[id].name,
           pin_array[id].index.reg_off,
           pull_type[pull]);

    FPinSetPull(pin_array[id].index, pull);
    return 0;
}

static int PinGetPull(fsize_t id)
{
    const fsize_t pin_num = ARRAY_SIZE(pin_array);
    static const char *pull_type[] = {"none", "down", "up"};
    if (id >= pin_num)
    {
        return -2;
    }

    printf("get pin %s@0x%x as pull %s\r\n",
           pin_array[id].name,
           pin_array[id].index.reg_off,
           pull_type[FPinGetPull(pin_array[id].index)]);
    return 0;
}

#if defined(FPIN_IO_PAD)
static int PinSetDrive(fsize_t id, FPinDrive drive)
{

    const fsize_t pin_num = ARRAY_SIZE(pin_array);
    if (id >= pin_num)
    {
        return -2;
    }

    printf("set pin %s@0x%x ",
           pin_array[id].name,
           pin_array[id].index);

    printf("as drive %d\r\n", drive);

    FPinSetDrive(pin_array[id].index, drive);
    return 0;
}

static int PinGetDrive(fsize_t id)
{
    const fsize_t pin_num = ARRAY_SIZE(pin_array);
    if (id >= pin_num)
    {
        return -2;
    }

    printf("get pin %s@0x%x ",
           pin_array[id].name,
           pin_array[id].index
          );

    printf("as drive %d\r\n", FPinGetDrive(pin_array[id].index));
    return 0;
}
#endif


static void PinCmdUsage()
{
    printf("usage:\r\n");
    printf("    pinctrl init\r\n");
    printf("        -- init pinctrl system\r\n");
    printf("    pinctrl deinit\r\n");
    printf("        -- deinit pinctrl system\r\n");
    printf("    pinctrl ls\r\n");
    printf("        -- list all pin under control list 'pin-id'---'pin-name''pin-reg-offset'\r\n");
    printf("    pinctrl set-func [pin-id] [func]\r\n");
    printf("        -- set func type of pin\r\n");
    printf("    pinctrl get-func [pin-id]\r\n");
    printf("        -- get func type of pin\r\n");
    printf("    pinctrl set-pull [pin-id] [pull]\r\n");
    printf("        -- set pull type of pin\r\n");
    printf("        -- 0: none-pull, 1: pull-down, 2: pull-up\r\n");
    printf("    pinctrl get-pull [pin-id]\r\n");
    printf("        -- get pull type of pin\r\n");
#if defined(FPIN_IO_PAD)
    printf("    pinctrl set-drive [pin-id] [drive]\r\n");
    printf("        -- set drive strength of pin\r\n");
    printf("    pinctrl get-drive [pin-id]\r\n");
    printf("        -- get drive strength of pin\r\n");
#endif
}

static int PinCmdEntry(int argc, char *argv[])
{
    int ret = 0;
    if (argc < 2)
    {
        PinCmdUsage();
        return -1;
    }

    if (!strcmp(argv[1], "init"))
    {
        ret = PinInit();
    }
    else if (!strcmp(argv[1], "deinit"))
    {
        ret = PinDeInit();
    }
    else if (!strcmp(argv[1], "ls"))
    {
        ret = PinListAll();
    }
    else if (!strcmp(argv[1], "set-func"))
    {
        if (argc < 4)
        {
            PinCmdUsage();
            return -1;
        }

        fsize_t pin_id = (fsize_t)simple_strtoul(argv[2], NULL, 10);
        s32 func = (s32)simple_strtoul(argv[3], NULL, 10);
        if ((func < FPIN_FUNC0) || (func >= FPIN_NUM_OF_FUNC))
        {
            return -2;
        }

        ret = PinSetFunc(pin_id, (FPinFunc)func);
    }
    else if (!strcmp(argv[1], "get-func"))
    {
        if (argc < 3)
        {
            PinCmdUsage();
            return -1;
        }

        fsize_t pin_id = (fsize_t)simple_strtoul(argv[2], NULL, 10);
        ret = PinGetFunc(pin_id);
    }
    else if (!strcmp(argv[1], "set-pull"))
    {
        if (argc < 4)
        {
            PinCmdUsage();
            return -1;
        }

        fsize_t pin_id = (fsize_t)simple_strtoul(argv[2], NULL, 10);
        s32 pull = (s32)simple_strtoul(argv[3], NULL, 10);
        if ((pull < FPIN_PULL_NONE) || (pull >= FPIN_NUM_OF_PULL))
        {
            return -2;
        }

        ret = PinSetPull(pin_id, (FPinPull)pull);
    }
    else if (!strcmp(argv[1], "get-pull"))
    {
        if (argc < 3)
        {
            PinCmdUsage();
            return -1;
        }

        fsize_t pin_id = (fsize_t)simple_strtoul(argv[2], NULL, 10);
        ret = PinGetPull(pin_id);
    }
#if defined(FPIN_IO_PAD)
    else if (!strcmp(argv[1], "set-drive"))
    {
        if (argc < 4)
        {
            PinCmdUsage();
            return -1;
        }

        fsize_t pin_id = (fsize_t)simple_strtoul(argv[2], NULL, 10);
        s32 drive = (s32)simple_strtoul(argv[3], NULL, 10);
        if ((drive < FPIN_DRV0) || (drive >= FPIN_NUM_OF_DRIVE))
        {
            return -2;
        }

        ret = PinSetDrive(pin_id, (FPinDrive)drive);
    }
    else if (!strcmp(argv[1], "get-drive"))
    {
        if (argc < 3)
        {
            PinCmdUsage();
            return -1;
        }

        fsize_t pin_id = (fsize_t)simple_strtoul(argv[2], NULL, 10);
        ret = PinGetDrive(pin_id);
    }
    else if (!strcmp(argv[1], "dump-all"))
    {
        FIOPadDumpPadFunc();
    }
#endif

    return ret;
}

SHELL_EXPORT_EXIT_MSG(pinctrl) =
{
    {0, "success"},
    {-1, "input arg not enough"},
    {-2, "invalid input arg"}
};

SHELL_EXPORT_CMD_MSG(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), pinctrl, PinCmdEntry, test pin ctrl functions);