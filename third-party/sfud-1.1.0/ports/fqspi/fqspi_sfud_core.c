/*
 * @[H]: Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-24 10:23:49
 * @LastEditTime: 2021-11-24 11:38:01
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */

#include "parameters.h"
#include "fqspi_sfud_core.h"
#include "fqspi_norflash.h"
#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif

/* ../port/sfup_port.c */
extern void sfud_log_debug(const char *file, const long line, const char *format, ...);
extern void sfud_log_info(const char *format, ...);

typedef struct 
{
    FQspiCtrl qspi;
} FqspiCore;

static u32 device_select_mask ; /* 每一位用于指示那个设备被选择，如0x3 ,则 fqspi0 ，fqspi1 被选择 */
FqspiCore fqspi[QSPI_NUM] = {0} ;


#ifdef SFUD_USING_QSPI
/**
 * read flash data by QSPI
 */
static sfud_err FQspiFastRead(const sfud_spi *spi, uint32_t addr, sfud_qspi_read_cmd_format *qspi_read_cmd_format,
        uint8_t *read_buf, size_t read_size) {

    sfud_err result = SFUD_SUCCESS;
    FQspiCtrl *qspi_p = (FQspiCtrl *)spi->user_data;

    /* set default read instruction */
    #ifdef CONFIG_SFUD_QSPI_READ_MODE_READ
    qspi_read_cmd_format->instruction = SFUD_CMD_READ_DATA;
    #endif

    #ifdef CONFIG_SFUD_QSPI_READ_MODE_DUAL_READ
    qspi_read_cmd_format->instruction = SFUD_CMD_DUAL_IO_READ_DATA;
    #endif

    #ifdef CONFIG_SFUD_QSPI_READ_MODE_QUAD_READ
    qspi_read_cmd_format->instruction = SFUD_CMD_QUAD_IO_READ_DATA;
    #endif
    /**
     * add your qspi read flash data code
     */

    result = FQspiNorFlashRead(qspi_p, qspi_read_cmd_format->instruction, addr, read_buf, read_size);
    return result;
}

#endif /* SFUD_USING_QSPI */


/**
 * SPI write data then read data
 */
static sfud_err FQspiWriteRead(const sfud_spi *spi, const uint8_t *write_buf, 
                                size_t write_size, uint8_t *read_buf,
                                size_t read_size) {
    sfud_err result = SFUD_SUCCESS;
    uint8_t send_data, read_data;
    FQspiCtrl *qspi_p = (FQspiCtrl *)spi->user_data ;
    
    if (write_size) 
    {
        SFUD_ASSERT(write_buf);
    }

    if (read_size) 
    {
        SFUD_ASSERT(read_buf);
    }

    FQspiTransfer(qspi_p, write_buf, write_size, read_buf, read_size);       

    return result;
}

sfud_err FQspiProbe(sfud_flash *flash)
{
    sfud_spi *spi_p = &flash->spi; 
    sfud_err result = SFUD_SUCCESS;
    if(!memcmp(FQSPI0_SFUD_NAME,spi_p->name,strlen(FQSPI0_SFUD_NAME)))
    {
        if(device_select_mask &0x1)
        {
            return SFUD_ERR_NOT_FOUND;
        }
        FQspiConfig config_p= *FQspiLookupConfig(0);
        
        if (FQSPI_SUCCESS != FQspiCfgInitialize(&fqspi[0].qspi, &config_p))
        {
            SFUD_DEBUG("init qspi failed");
            result = SFUD_ERR_INIT_FAILED;
            return result;
        }
        
        flash->spi.wr = FQspiWriteRead;
        flash->spi.user_data = &fqspi[0].qspi;
        /* adout 60 seconds timeout */
        flash->retry.times = 60 * 10000;

#ifdef SFUD_USING_QSPI
        flash->spi.qspi_read = FQspiFastRead;
#endif
        device_select_mask |= 0x1 ;
    }
    else
    {
        result = SFUD_ERR_NOT_FOUND;
    }

    return result;
}


