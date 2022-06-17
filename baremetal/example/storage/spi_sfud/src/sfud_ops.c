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
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

/***************************** Include Files *********************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "kernel.h"
#include "ft_debug.h"
#include "ft_assert.h"
#include "ft_types.h"

#include "generic_timer.h"

#include "sfud.h"
#include "sfud_ops.h"

/************************** Constant Definitions *****************************/
#define SYS_TICKRATE_HZ 100
#define SYS_TICKINTR_PRIORITY  IRQ_PRIORITY_VALUE_11

/**************************** Type Definitions *******************************/

/************************** Variable Definitions *****************************/
static size_t device_idx = SFUD_GD25B_DEVICE_INDEX;
static boolean sfud_ready = FALSE;

/***************** Macros (Inline Functions) Definitions *********************/
#define FSPIM_DEBUG_TAG "SPIM-SFUD"
#define FSPIM_ERROR(format, ...)   FT_DEBUG_PRINT_E(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_WARN(format, ...)   FT_DEBUG_PRINT_W(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_INFO(format, ...)    FT_DEBUG_PRINT_I(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPIM_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FSPIM_DEBUG_TAG, format, ##__VA_ARGS__)

static inline void FSpimSetupSystick()
{
    /* 初始化system tick */
    // GenericTimerSetupSystick(SYS_TICKRATE_HZ, NULL, SYS_TICKINTR_PRIORITY);
    GenericTimerStart();
}

static inline u32 FSpimGetTick()
{
    return GenericTimerRead(); // GenericGetTick();
}

static inline u32 FSpimTickCastSeconds(u32 tick)
{
    return (u32)(tick / (u32)GenericTimerFrequecy());//(u32)(tick / (u32)SYS_TICKRATE_HZ);
}

static inline u32 FSpimTickCastMilliSec(u32 tick)
{
    return (u32)(tick % (u32) GenericTimerFrequecy() / (((u32)GenericTimerFrequecy() * 1 + 999) / 1000));//(u32)(tick % (u32) SYS_TICKRATE_HZ / (((u32)SYS_TICKRATE_HZ * 1 + 999) / 1000));
}

/************************** Function Prototypes ******************************/

int FSpimSfudInit()
{
    sfud_err sfud_ret;
    const sfud_flash *flash = NULL;
    u8 status = 0;

    FSpimSetupSystick();

    sfud_ret = sfud_init();
    if (SFUD_SUCCESS == sfud_ret)
    {
        FSPIM_INFO("sfud init success !!!\r\n");
    }
    else
    {
        FSPIM_ERROR("sfud init failed !!!\r\n");
        return -1;
    }

    flash = sfud_get_device(device_idx);
    if (NULL == flash)
    {
        FSPIM_ERROR("flash not found!!!\r\n");
        return -3;
    }

    printf("flash %s is found !!!!\r\n", flash->name);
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

    printf("    erase granularity: %d Bytes\r\n", flash->chip.erase_gran);
    
    sfud_ready = TRUE;
    return 0;
}

int FSpimSfudReadStatus(u8 *status_p)
{
    FASSERT(status_p);
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL;

    if (FALSE == sfud_ready)
    {
        FSPIM_ERROR("please init sfud first \r\n");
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

int FSpimSfudWriteStatus(u8 status, boolean is_volatile)
{
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL;

    if (FALSE == sfud_ready)
    {
        FSPIM_ERROR("please init sfud first \r\n");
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

int FSpimSfudRead(u32 addr, u8 *read_buf, fsize_t read_sz)
{
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL;

    if (FALSE == sfud_ready)
    {
        FSPIM_ERROR("please init sfud first \r\n");
        return SFUD_ERR_NOT_FOUND;
    }

    flash = sfud_get_device(device_idx);

    if (flash && read_buf)
        result = sfud_read(flash, addr, read_sz, read_buf);
    else
        result = SFUD_ERR_NOT_FOUND;

    return result;
}

int FSpimSfudErase(u32 addr, fsize_t erase_sz)
{
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL; 

    if (FALSE == sfud_ready)
    {
        FSPIM_ERROR("please init sfud first \r\n");
        return SFUD_ERR_NOT_FOUND;
    }

    flash = sfud_get_device(device_idx);

    if (flash)
    {
        result = sfud_erase(flash, addr, erase_sz);
        if (SFUD_SUCCESS != result)
        {
            printf("failed when erase spi flash !!!\r\n");
            return result;
        }  
    }
    else
    {
        result = SFUD_ERR_NOT_FOUND;
    }

    return result;
}

int FSpimSfudWrite(u32 addr, const u8 *write_buf, fsize_t write_sz)
{
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL;

    if (FALSE == sfud_ready)
    {
        FSPIM_ERROR("please init sfud first \r\n");
        return SFUD_ERR_NOT_FOUND;
    }

    flash = sfud_get_device(device_idx);

    if (flash && write_buf)
    {
        /* 写入前需要先执行擦除操作 */
        result = FSpimSfudErase(addr, write_sz);
        if (SFUD_SUCCESS != result)
            return result;

        result = sfud_write(flash, addr, write_sz, write_buf);
    }
    else
    {
        result = SFUD_ERR_NOT_FOUND;
    }

    return result;
}

int FSpimSfudBench()
{
    u32 addr = 0;
    const sfud_flash *flash = NULL;
    u32 start_time, time_cast;

    if (FALSE == sfud_ready)
    {
        FSPIM_ERROR("please init sfud first \r\n");
        return SFUD_ERR_NOT_FOUND;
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
            printf("Erase benchmark success, total time: %d.%03dS\r\n", 
                   FSpimTickCastSeconds(time_cast), 
                   FSpimTickCastMilliSec(time_cast));
        } 
        else 
        {
            FSPIM_ERROR("Erase benchmark has an error. Error code: %d", result);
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
                printf("Writing %s failed, already wr for %lu bytes, write %d each time\n", flash->name, i, write_size);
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
            FSPIM_ERROR("Write benchmark has an error. Error code: %d.\n", result);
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
                FSPIM_ERROR("Data check ERROR! Please check you flash by other command.\n");
                result = SFUD_ERR_READ;
            }

            if (result != SFUD_SUCCESS) 
            {
                FSPIM_ERROR("Read %s failed, already rd for %lu bytes, read %d each time\n", flash->name, i, read_size);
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
            FSPIM_ERROR("Read benchmark has an error. Error code: %d.\n", result);
        }        
    }
    else
    {
        FSPIM_ERROR("allocate buffer failed !!!\r\n");
    }

    free(write_data);
    free(read_data);

    return result;
}