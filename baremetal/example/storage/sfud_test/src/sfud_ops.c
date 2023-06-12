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
 * FilePath: sfud_ops.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-18 08:24:47
 * Description:  This file is for the spi and qspi sfud ops test example functions.
 *
 * Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * 1.0 wangxiaodong 2022/3/29    first release, add qspi part
 * 1.1 zhugengyu    2022/4/15    add spim part
 * 1.2 liqiaozhong  2023/2/15    merge qspi and spim
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "fparameters.h"

#include "fkernel.h"
#include "fdebug.h"
#include "fassert.h"
#include "ftypes.h"
#include "fgeneric_timer.h"
#include "finterrupt.h"

#include "sfud.h"
#include "sfud_ops.h"
/************************** Constant Definitions *****************************/
#define SYS_TICKRATE_HZ 100
#define SYS_TICKINTR_PRIORITY  IRQ_PRIORITY_VALUE_11
/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static boolean sfud_ready = FALSE;

static inline void FSpimSetupSystick()
{
    GenericTimerStart(GENERIC_TIMER_ID0);
}

static inline u32 FSpimGetTick()
{
    return GenericTimerRead(GENERIC_TIMER_ID0);
}

static inline u32 FSpimTickCastSeconds(u32 tick)
{
    return (u32)(tick / (u32)GenericTimerFrequecy());
}

static inline u32 FSpimTickCastMilliSec(u32 tick)
{
    return (u32)(tick % (u32) GenericTimerFrequecy() / (((u32)GenericTimerFrequecy() * 1 + 999) / 1000));
}

void FQspiSetupSystick()
{    
    /* stop timer */
    GenericTimerStop(GENERIC_TIMER_ID0);
    
    /* setup and enable intrrupt */
    InterruptSetPriority(GENERIC_TIMER_NS_IRQ_NUM, SYS_TICKINTR_PRIORITY);
    InterruptInstall(GENERIC_TIMER_NS_IRQ_NUM, NULL, NULL, NULL);
    InterruptUmask(GENERIC_TIMER_NS_IRQ_NUM);

	GenericTimerSetTimerValue(GENERIC_TIMER_ID0, GenericTimerFrequecy() / SYS_TICKRATE_HZ);

	GenericTimerStart(GENERIC_TIMER_ID0);
}
/************************** Function Prototypes ******************************/




int FSfudInit()
{
    sfud_err sfud_ret;
    const sfud_flash *flash = NULL;
    u8 status = 0;
    size_t device_idx = 0;

    FSpimSetupSystick();

#ifdef CONFIG_SFUD_CTRL_FQSPI
    FQspiSetupSystick();
#endif

    sfud_ret = sfud_init();
    if (SFUD_SUCCESS == sfud_ret)
    {
        printf("Sfud init success!!!\r\n");
    }
    else
    {
        printf("Sfud init fail!!!\r\n");
        return -1;
    }
    for(device_idx = 0;device_idx < SFUD_DEVICE_INDEX; device_idx++)
    {
        flash = sfud_get_device(device_idx);
        if (NULL == flash)
        {
            if(device_idx < 4)
            {
                printf("Flash on spi-%d is not found!!!\r\n", device_idx);
            }   
            else
            {
                printf("Flash on qspi is not found!!!\r\n");
            }
            return -3;
        }
        if(device_idx < 4)
        {
            printf("Flash info on spi-%d:\r\n", device_idx);
        }
        else
        {
            printf("Flash info on qspi:\r\n");
        }
        printf("    manufacturer id: 0x%x \r\n", flash->chip.mf_id);
        printf("    memory-type id: 0x%x \r\n", flash->chip.type_id);
        printf("    capacity id: 0x%x \r\n", flash->chip.capacity_id);
        if (flash->chip.capacity < SZ_1M)
        {
            printf("    cacpity: %d KB \r\n", flash->chip.capacity / SZ_1K);
        }
        else
        {
            printf("    cacpity: %d MB\r\n", flash->chip.capacity / SZ_1M);
        }
        printf("    Erase granularity: %d Bytes\r\n", flash->chip.erase_gran);
    }
    sfud_ready = TRUE;

    return 0;
}

int FSfudReadStatus(u8 *status_p, size_t device_idx)
{
    FASSERT(status_p);
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL;

    if (FALSE == sfud_ready)
    {
        printf("Please init sfud first !!!\r\n");
        return SFUD_ERR_NOT_FOUND;
    }

    flash = sfud_get_device(device_idx);

    if (flash)
    {
        result = sfud_read_status(flash, status_p);
    }
    else
    {
        result = SFUD_ERR_NOT_FOUND;
    }

    return result;
}

int FSfudWriteStatus(u8 status, size_t device_idx, boolean is_volatile)
{
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL;

    if (FALSE == sfud_ready)
    {
        printf("Please init sfud first !!!\r\n");
        return SFUD_ERR_NOT_FOUND;
    }

    flash = sfud_get_device(device_idx);

    if (flash)
    {
        result = sfud_write_status(flash, is_volatile, status);
    }
    else
    {
        result = SFUD_ERR_NOT_FOUND;
    }

    return result;
}

int FSfudRead(u32 addr, size_t device_idx, u8 *read_buf, fsize_t read_sz)
{
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL;

    if (FALSE == sfud_ready)
    {
        printf("Please init sfud first !!!\r\n");
        return SFUD_ERR_NOT_FOUND;
    }

    flash = sfud_get_device(device_idx);

    if (flash && read_buf)
    {
        result = sfud_read(flash, addr, read_sz, read_buf);
    }
    else
    {
        result = SFUD_ERR_NOT_FOUND;
    }

    return result;
}

int FSfudErase(u32 addr, size_t device_idx, fsize_t erase_sz)
{
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL;

    if (FALSE == sfud_ready)
    {
        printf("Please init sfud first!!!\r\n");
        return SFUD_ERR_NOT_FOUND;
    }

    flash = sfud_get_device(device_idx);

    if (flash)
    {
        result = sfud_erase(flash, addr, erase_sz);
        if (SFUD_SUCCESS != result)
        {
            printf("Failed when erase spi flash!!!\r\n");
            return result;
        }
    }
    else
    {
        result = SFUD_ERR_NOT_FOUND;
    }

    return result;
}

int FSfudWrite(u32 addr, size_t device_idx, const u8 *write_buf, fsize_t write_sz)
{
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL;

    if (FALSE == sfud_ready)
    {
        printf("Please init sfud first!!!\r\n");
        return SFUD_ERR_NOT_FOUND;
    }

    flash = sfud_get_device(device_idx);

    if (flash && write_buf)
    {
        result = FSfudErase(addr, device_idx, write_sz);
        if (SFUD_SUCCESS != result)
        {
            return result;
        }

        result = sfud_write(flash, addr, write_sz, write_buf);
    }
    else
    {
        result = SFUD_ERR_NOT_FOUND;
    }

    return result;
}

int FSfudBench(size_t device_idx)
{
    u32 addr = 0;
    const sfud_flash *flash = NULL;
    u32 start_time, time_cast;

    if (FALSE == sfud_ready)
    {
        printf("Please init sfud first!!!\r\n");
        return SFUD_ERR_NOT_FOUND;
    }
    if (device_idx == SFUD_FQSPI0_INDEX)
    {
        printf("Cannot bench on qspi to avoid damaging firmware!!!\r\n");
        return -4;
    }

    flash = sfud_get_device(device_idx);
    if (NULL == flash)
    {
        return -2;
    }

    u32 size = flash->chip.capacity;
    fsize_t write_size = SFUD_WRITE_MAX_PAGE_SIZE,
            read_size = SFUD_WRITE_MAX_PAGE_SIZE,
            cur_op_size;
    fsize_t i;
    u8 *write_data = malloc(write_size);
    u8 *read_data = malloc(read_size);

    int result = 0;

    if (write_data && read_data)
    {
        for (i = 0; i < write_size; i ++)
        {
            write_data[i] = i & 0xFF;
        }
        /* benchmark testing */
        printf("Erasing the %s %ld MB data, waiting...\r\n", flash->name, size / SZ_1M);
        start_time = FSpimGetTick();
        result = sfud_erase(flash, addr, size);
        if (result == SFUD_SUCCESS)
        {
            time_cast = FSpimGetTick() - start_time;
            printf("Erase benchmark success, total time: %d.%03dS.\r\n",
                   FSpimTickCastSeconds(time_cast),
                   FSpimTickCastMilliSec(time_cast));
        }
        else
        {
            printf("Erase benchmark has an error. Error code: %d.\r\n", result);
        }
        /* write test */
        printf("Writing the %s %ld bytes data, waiting...\n", flash->name, size);
        start_time = FSpimGetTick();
        for (i = 0; i < size; i += write_size)
        {
            if (i + write_size <= size)
            {
                cur_op_size = write_size;
            }
            else
            {
                cur_op_size = size - i;
            }

            result = sfud_write(flash, addr + i, cur_op_size, write_data);
            if (result != SFUD_SUCCESS)
            {
                printf("Writing %s failed, already wr for %lu bytes, write %d each time.\n", flash->name, i, write_size);
                break;
            }
        }

        if (result == SFUD_SUCCESS)
        {
            time_cast = FSpimGetTick() - start_time;
            printf("Write benchmark success, total time: %d.%03dS.\r\n",
                   FSpimTickCastSeconds(time_cast),
                   FSpimTickCastMilliSec(time_cast));
        }
        else
        {
            printf("Write benchmark has an error. Error code: %d.\n", result);
        }
        /* read test */
        printf("Reading the %s %ld bytes data, waiting...\n", flash->name, size);
        start_time = FSpimGetTick();
        for (i = 0; i < size; i += read_size)
        {
            if (i + read_size <= size)
            {
                cur_op_size = read_size;
            }
            else
            {
                cur_op_size = size - i;
            }
            result = sfud_read(flash, addr + i, cur_op_size, read_data);
            /* data check */
            if (memcmp(write_data, read_data, cur_op_size))
            {
                printf("Data check ERROR! Please check you flash by other command.\n");
                result = SFUD_ERR_READ;
            }

            if (result != SFUD_SUCCESS)
            {
                printf("Read %s failed, already rd for %lu bytes, read %d each time.\n", flash->name, i, read_size);
                break;
            }
        }

        if (result == SFUD_SUCCESS)
        {
            time_cast = FSpimGetTick() - start_time;
            printf("Read benchmark success, total time: %d.%03dS.\r\n",
                   FSpimTickCastSeconds(time_cast),
                   FSpimTickCastMilliSec(time_cast));
        }
        else
        {
            printf("Read benchmark has an error. Error code: %d.\n", result);
        }
    }
    else
    {
        printf("Allocate buffer failed !!!\r\n");
    }

    free(write_data);
    free(read_data);

    return result;
}