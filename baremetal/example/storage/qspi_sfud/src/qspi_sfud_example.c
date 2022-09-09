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
 * FilePath: qspi_sfud_example.c
 * Date: 2022-02-10 14:53:42
 * LastEditTime: 2022-02-17 17:46:18
 * Description:  This files is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sfud.h>
#include "kernel.h"
#include "ft_debug.h"
#include "ft_assert.h"
#include "parameters.h"
#include "fpinctrl.h"
#include "qspi_sfud_example.h"

#define FQSPI_DEBUG_TAG "QSPI-SFUD"
#define FQSPI_ERROR(format, ...)   FT_DEBUG_PRINT_E(FQSPI_DEBUG_TAG, format, ##__VA_ARGS__)
#define FQSPI_WARN(format, ...)    FT_DEBUG_PRINT_W(FQSPI_DEBUG_TAG, format, ##__VA_ARGS__)
#define FQSPI_INFO(format, ...)    FT_DEBUG_PRINT_I(FQSPI_DEBUG_TAG, format, ##__VA_ARGS__)
#define FQSPI_DEBUG(format, ...)   FT_DEBUG_PRINT_D(FQSPI_DEBUG_TAG, format, ##__VA_ARGS__)

static size_t device_idx = SFUD_FQSPI0_INDEX;
static boolean sfud_ready = FALSE;

int FQspiSfudInit(void)
{
    sfud_err sfud_ret;
    const sfud_flash *flash = NULL;
    u8 status = 0;

    FQspiSetupSystick();

    sfud_ret = sfud_init();
    if (SFUD_SUCCESS == sfud_ret)
    {
        FQSPI_INFO("sfud init success !!!");
    }
    else
    {
        FQSPI_ERROR("sfud init failed !!!");
        return -1;
    }

    flash = sfud_get_device(device_idx);
    if (NULL == flash)
    {
        FQSPI_ERROR("flash not found!!!");
        return -3;
    }

    if (flash->chip.capacity < SZ_1M)
    {
        FQSPI_INFO("%d KB %s is current selected device.", flash->chip.capacity / SZ_1K, flash->name);
    }
    else
    {
        FQSPI_INFO("%d MB %s is current selected device.", flash->chip.capacity / SZ_1M, flash->name);        
    }

    sfud_ready = TRUE;
    return 0;
}

int FQspiSfudReadStatus(u8 *status_p)
{
    FASSERT(status_p);
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL;

    if (FALSE == sfud_ready)
    {
        FQSPI_ERROR("please init sfud first");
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

int FQspiSfudWriteStatus(u8 status, boolean is_volatile)
{
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL;

    if (FALSE == sfud_ready)
    {
        FQSPI_ERROR("please init sfud first");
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

int FQspiSfudRead(u32 addr, u8 *read_buf, fsize_t read_sz)
{
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL;

    if (FALSE == sfud_ready)
    {
        FQSPI_ERROR("please init sfud first \r\n");
        return SFUD_ERR_NOT_FOUND;
    }

    flash = sfud_get_device(device_idx);
    
    if (flash && read_buf)
        result = sfud_read(flash, addr, read_sz, read_buf);
    else
        result = SFUD_ERR_NOT_FOUND;

    return result;
}

int FQspiSfudErase(u32 addr, fsize_t erase_sz)
{
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL; 

    if (FALSE == sfud_ready)
    {
        FQSPI_ERROR("please init sfud first \r\n");
        return SFUD_ERR_NOT_FOUND;
    }

    flash = sfud_get_device(device_idx);

    if (flash)
    {
        result = sfud_erase(flash, addr, erase_sz);
        if (SFUD_SUCCESS != result)
        {
            FQSPI_ERROR("failed when erase spi flash !!!");
            return result;
        }  
    }
    else
    {
        result = SFUD_ERR_NOT_FOUND;
    }

    return result;
}

int FQspiSfudWrite(u32 addr, const u8 *write_buf, fsize_t write_sz)
{
    sfud_err result = SFUD_SUCCESS;
    const sfud_flash *flash = NULL;

    if (FALSE == sfud_ready)
    {
        FQSPI_ERROR("please init sfud first");
        return SFUD_ERR_NOT_FOUND;
    }
    
    flash = sfud_get_device(device_idx);

    if (flash && write_buf)
    {
        /* 写入前需要先执行擦除操作 */
        result = FQspiSfudErase(addr, write_sz);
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

int FQspiSfudBench(void)
{
    u32 addr = 0;
    const sfud_flash *flash = NULL;
    u32 start_time, time_cast;

    if (FALSE == sfud_ready)
    {
        FQSPI_ERROR("please init sfud first");
        return SFUD_ERR_NOT_FOUND;
    }

    flash = sfud_get_device(device_idx);
    if (NULL == flash)
    {
        return SFUD_ERR_NOT_FOUND;
    }

    u32 size = flash->chip.capacity;
    fsize_t write_size = SFUD_WRITE_MAX_PAGE_SIZE, read_size = SFUD_WRITE_MAX_PAGE_SIZE, cur_op_size;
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
        FQSPI_INFO("Erasing the %s %ld MB data, waiting...", flash->name, size / SZ_1M);
        start_time = FQspiGetTick();
        result = sfud_erase(flash, addr, size);
        if (result == SFUD_SUCCESS) 
        {
            time_cast = FQspiGetTick() - start_time;
            FQSPI_INFO("Erase benchmark success, total time: %d.%03dS", 
                   FQspiTickCastSeconds(time_cast), 
                   FQspiTickCastMilliSec(time_cast));
        } 
        else 
        {
            FQSPI_ERROR("Erase benchmark has an error. Error code: %d.", result);
        }

        /* write test */
        FQSPI_INFO("Writing the %s %ld bytes data, waiting...", flash->name, size);
        start_time = FQspiGetTick();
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
                FQSPI_ERROR("Writing %s failed, already wr for %lu bytes, write %d each time", flash->name, i, write_size);
                break;
            }
        }

        if (result == SFUD_SUCCESS) 
        {
            time_cast = FQspiGetTick() - start_time;
            FQSPI_INFO("Write benchmark success, total time: %d.%03dS.",
                   FQspiTickCastSeconds(time_cast), 
                   FQspiTickCastMilliSec(time_cast));
        } 
        else 
        {
            FQSPI_ERROR("Write benchmark has an error. Error code: %d.", result);
        }        


        /* read test */
        FQSPI_INFO("Reading the %s %ld bytes data, waiting...", flash->name, size);
        start_time = FQspiGetTick();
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
                FQSPI_ERROR("Data check ERROR! Please check you flash by other command.");
                result = SFUD_ERR_READ;
            }

            if (result != SFUD_SUCCESS) 
            {
                FQSPI_ERROR("Read %s failed, already rd for %lu bytes, read %d each time", flash->name, i, read_size);
                break;
            }
        }

        if (result == SFUD_SUCCESS) 
        {
            time_cast = FQspiGetTick() - start_time;
            FQSPI_INFO("Read benchmark success, total time: %d.%03dS.",
                   FQspiTickCastSeconds(time_cast), 
                   FQspiTickCastMilliSec(time_cast));
        } 
        else 
        {
            FQSPI_ERROR("Read benchmark has an error. Error code: %d.", result);
        }        
    }
    else
    {
        FQSPI_ERROR("allocate buffer failed !!!");
    }

    free(write_data);
    free(read_data);

    return result;
}

int FQspiSfudAutoTest(void)
{
    #define WRITE_READ_ADDR 0x700000
    #define WRITE_READ_LEN 64
    sfud_err sfud_ret;
    const sfud_flash *flash = NULL;
    u8 status = 0;
    sfud_err result = SFUD_SUCCESS;
    u8 write_buf[WRITE_READ_LEN] = {0};
    u8 read_buf[WRITE_READ_LEN] = {0};

    FQspiSetupSystick();

#if defined(CONFIG_TARGET_E2000)
    FIOPadSetQspiMux(FQSPI_INSTANCE_0, FQSPI_CS_0);
    FIOPadSetQspiMux(FQSPI_INSTANCE_0, FQSPI_CS_1);
#endif

    sfud_ret = sfud_init();
    if (SFUD_SUCCESS == sfud_ret)
    {
        FQSPI_INFO("sfud init success !!!");
    }
    else
    {
        FQSPI_ERROR("sfud init failed !!!");
        return -1;
    }

    flash = sfud_get_device(device_idx);
    if (NULL == flash)
    {
        FQSPI_ERROR("flash not found!!!");
        return -3;
    }

    if (flash->chip.capacity < SZ_1M)
    {
        FQSPI_INFO("%d KB %s is current selected device.", flash->chip.capacity / SZ_1K, flash->name);
    }
    else
    {
        FQSPI_INFO("%d MB %s is current selected device.", flash->chip.capacity / SZ_1M, flash->name);        
    }

    sfud_ready = TRUE;

    /* sfud write data */
    memset(write_buf, 0, sizeof(write_buf));
    for (u8 i = 0; i < sizeof(write_buf); i++)
    {
        write_buf[i] = i;
    }

    /* 写入前需要先执行擦除操作 */
    result = FQspiSfudErase(WRITE_READ_ADDR, WRITE_READ_LEN);
    if (SFUD_SUCCESS != result)
        return result;

    result = sfud_write(flash, WRITE_READ_ADDR, WRITE_READ_LEN, write_buf);
    if (SFUD_SUCCESS != result)
    {
        FQSPI_ERROR("sfud write flash failed!!!");
        result = SFUD_ERR_NOT_FOUND;
        return result;
    }

    /* sfud read data */
    memset(read_buf, 0, sizeof(read_buf));
    result = sfud_read(flash, WRITE_READ_ADDR, WRITE_READ_LEN, read_buf);
    if (SFUD_SUCCESS != result)
    {
        FQSPI_ERROR("sfud read flash failed!!!");
        result = SFUD_ERR_NOT_FOUND;
        return result;
    }

    for(u8 i = 0; i < WRITE_READ_LEN; i++)
    {
        if(read_buf[i] != write_buf[i])
        {
            FQSPI_ERROR("The read and write data is inconsistent\r\n");
            return SFUD_ERR_NOT_FOUND;
        }
    }

    FQSPI_INFO("\r\n sfud qspi flash write and read success, auto test success\r\n");

    return 0;
}