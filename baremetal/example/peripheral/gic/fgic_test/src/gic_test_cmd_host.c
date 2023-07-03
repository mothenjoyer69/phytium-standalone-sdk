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
 * FilePath: gic_test_cmd_host.c
 * Date: 2022-04-07 07:55:29
 * LastEditTime: 2022-04-10 07:55:29
 * Description: This file is for gic test command list.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0   huanghe  2022/4/10   init commit
 */

#include "stdio.h"
#include "fdebug.h"
#include "fpsci.h"
#include "finterrupt.h"
#include "fsleep.h"
#include "share_resource.h"
#include "felf.h"
#include <string.h>
#include "strto.h"
#include "../src/shell.h"
#include "sdkconfig.h"

#define FGIC_TEST_DEBUG_TAG "FGIC_TEST"
#define FGIC_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(FGIC_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGIC_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FGIC_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGIC_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FGIC_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define FGIC_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(FGIC_TEST_DEBUG_TAG, format, ##__VA_ARGS__)


#define FGIC_TEST_SUCCEE    0
#define FGIC_TEST_SPI_FAILED 1
#define FGIC_TEST_SGI_FAILED 2
#define FGIC_TEST_PPI_FAILED 2


/* interrupt */
#ifdef CONFIG_USER_INIT_INTERRUPT
    InterruptDrvType finterrupt;
#endif

/* spi */
extern int FGicSpiEarlyInit(void);
extern int FGicSpiStartUp(unsigned int priority);

/* gic value */

extern void FGicPriorityMaskRange(void);
extern void FGicPriorityGroupRange(void);
extern void FGicPriorityRange(void);

/* sgi */
int FGicSgiEarlyInit(void);
int FGicSgiStartUp(unsigned int priority);

/* ppi */
int FGicPpiStartUp(unsigned int tick_rate_hz, unsigned int priority);


static void FGicUsage(void)
{
    printf("Usage:\r\n");
    printf("    fgic init\r\n");
    printf("        -- Init gic driver\r\n");
    printf("    fgic pri_mask\r\n");
    printf("        -- Display priority mask value range \r\n");
    printf("    fgic pri_group\r\n");
    printf("        -- Display priority group value range \r\n");
    printf("    fgic pri\r\n");
    printf("        -- Display priority value range \r\n");
    printf("    fgic spi start <priority> \r\n");
    printf("        -- Verify the spi feature using the serial port driver \r\n");
    printf("        -- <priority> Hexadecimal number ,spi test priority \r\n");
    printf("    fgic sgi start <priority> \r\n");
    printf("        -- Verify the sgi feature using the sgi interrupt \r\n");
    printf("        -- <priority> Hexadecimal number ,sgi test priority \r\n");
    printf("    fgic ppi start <priority> <tick_hz> \r\n");
    printf("        -- Verify the sgi feature using the sgi interrupt \r\n");
    printf("        -- <priority> Hexadecimal number ,ppi test priority \r\n");
    printf("        -- <tick_hz> Hexadecimal number ,ppi test period \r\n");

}


static int FGicSpiTestEntry(int argc, char *argv[])
{
    u32 priority = IRQ_PRIORITY_VALUE_0;
    if (argc < 3)
    {
        FGIC_TEST_DEBUG_E("SpiTest argc is few");
        return -1;
    }

    if (!strcmp(argv[2], "start"))
    {
        switch (argc)
        {
            case 4:
                /* code */
                priority = simple_strtoul(argv[3], NULL, 16);
            case 3:
                FGicSpiStartUp(priority);
                break;
            default:
                break;
        }
    }
    else
    {
        FGIC_TEST_DEBUG_E("Spi test The keyword %s cmd does not exist", argv[2]);
        return -1;
    }

}

static int FGicSgiTestEntry(int argc, char *argv[])
{
    u32 priority = IRQ_PRIORITY_VALUE_0;
    int ret = 0;
    if (argc < 3)
    {
        FGIC_TEST_DEBUG_E("Sgi test argc is few");
        return -1;
    }

    if (!strcmp(argv[2], "start"))
    {
        switch (argc)
        {
            case 4:
                priority = simple_strtoul(argv[3], NULL, 16);
            case 3:
                ret = FGicSgiStartUp(priority);
                break;
            default:
                break;
        }
    }
    else
    {
        FGIC_TEST_DEBUG_E("Sgi test the keyword %s cmd does not exist", argv[2]);
        return -1;
    }
    return ret;
}


static int FGicPpiTestEntry(int argc, char *argv[])
{
    u32 priority = IRQ_PRIORITY_VALUE_0, tick_rate_hz = 1000;
    int ret = 0;
    if (argc < 3)
    {
        FGIC_TEST_DEBUG_E("Ppi test argc is few");
        return -1;
    }

    if (!strcmp(argv[2], "start"))
    {
        switch (argc)
        {
            case 5:
                tick_rate_hz = simple_strtoul(argv[4], NULL, 16);
            case 4:
                priority = simple_strtoul(argv[3], NULL, 16);
            case 3:
                ret = FGicPpiStartUp(tick_rate_hz, priority);
                break;
            default:
                break;
        }
    }
    else
    {
        FGIC_TEST_DEBUG_E("Ppi test The keyword %s cmd does not exist", argv[2]);
        return -1;
    }
    return ret;
}

static int FGicCmdEntry(int argc, char *argv[])
{

#ifdef CONFIG_USER_INIT_INTERRUPT
    static int init_flg = 0;
#endif

    if (argc < 2)
    {
        FGicUsage();
        return -1;
    }

    if (!strcmp(argv[1], "init"))
    {
#ifdef CONFIG_USER_INIT_INTERRUPT
        InterruptInit(&finterrupt, INTERRUPT_DRV_INTS_ID, INTERRUPT_ROLE_MASTER);
        init_flg = 1;
#endif
        FGIC_TEST_DEBUG_I("Gic is init \r\n");
    }
#ifdef CONFIG_USER_INIT_INTERRUPT
    else if (init_flg)
    {
        if (!strcmp(argv[1], "spi"))
#else
    else if (!strcmp(argv[1], "spi"))
#endif
        {
            if (FGicSpiTestEntry(argc, argv))
            {
                return FGIC_TEST_SPI_FAILED;
            }
        }
        else if (!strcmp(argv[1], "pri_mask"))
        {
            FGicPriorityMaskRange() ;
        }
        else if (!strcmp(argv[1], "pri_group"))
        {
            FGicPriorityGroupRange();
        }
        else if (!strcmp(argv[1], "pri"))
        {
            FGicPriorityRange();
        }
        else if (!strcmp(argv[1], "sgi"))
        {
            if (FGicSgiTestEntry(argc, argv))
            {
                return FGIC_TEST_SGI_FAILED;
            }
        }
        else if (!strcmp(argv[1], "ppi"))
        {
            if (FGicPpiTestEntry(argc, argv))
            {
                return FGIC_TEST_PPI_FAILED;
            }
        }
        else
        {
            FGicUsage();
            return -1;
        }
#ifdef CONFIG_USER_INIT_INTERRUPT
    }
    else
    {
        FGIC_TEST_DEBUG_E("Please insert fgic init first \r\n");
    }
#endif

    return FGIC_TEST_SUCCEE;
}

SHELL_EXPORT_EXIT_MSG(fgic) =
{
    {-1, "cmd is not exit"},
    {FGIC_TEST_SUCCEE, "success"},
    {FGIC_TEST_SPI_FAILED, "spi test is failed"},
    {FGIC_TEST_SGI_FAILED, "sgi test is failed"},
    {FGIC_TEST_PPI_FAILED, "ppi test is failed"},
};



SHELL_EXPORT_CMD(SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN), fgic, FGicCmdEntry, fgic driver test);






int FGicTestEarlyInit(void)
{
    intptr addr;
    FGicSpiEarlyInit();
    FGicSgiEarlyInit();
#ifdef SLAVE_CORE_ID
    if (!ElfIsImageValid(SLAVE_ELF_ADDRESS))
    {
        FGIC_TEST_DEBUG_E("SLAVE_ELF_ADDRESS is invalid");
        return -1;
    }
    /* set slave core boot program image starts from specific address */
    addr = (intptr)ElfLoadElfImagePhdr(SLAVE_ELF_ADDRESS);
    FPsciCpuMaskOn(1 << SLAVE_CORE_ID, (intptr)addr);
    fsleep_seconds(1);
#endif

    return 0;
}

