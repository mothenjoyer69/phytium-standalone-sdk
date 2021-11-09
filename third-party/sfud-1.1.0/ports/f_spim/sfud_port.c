/*
 * This file is part of the Serial Flash Universal Driver Library.
 *
 * Copyright (c) 2016-2018, Armink, <armink.ztl@gmail.com>
 *
 * Permission is hereby granted, free of charge, to any person obtaining
 * a copy of this software and associated documentation files (the
 * 'Software'), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to
 * permit persons to whom the Software is furnished to do so, subject to
 * the following conditions:
 *
 * The above copyright notice and this permission notice shall be
 * included in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED 'AS IS', WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
 * IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
 * CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
 * TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
 * SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 *
 * Function: Portable interface for each platform.
 * Created on: 2016-04-23
 */

#include "sdkconfig.h"
#ifndef SDK_CONFIG_H__
    #warning "Please include sdkconfig.h"
#endif
#include <sfud.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "fsleep.h"
#include "ft_debug.h"
#include "fspim.h"
#include "f_iomux.h"
#include "f_gpio.h"
#ifdef CONFIG_SFUD_TRANS_MODE_INTRRUPT
#include "interrupt.h"
#include "fspim_hw.h"
#endif

typedef struct 
{
    FSpim spim;
    FGpio gpio;
} sfud_device;

static char log_buf[256];
static sfud_device device;

#define SFUD_SPI_CS_ON       TRUE
#define SFUD_SPI_CS_OFF      FALSE 
#define SFUD_TX_BUF_LEN      256

static u8 sfud_tx_buf[SFUD_TX_BUF_LEN] = {0};

static inline FSpim *sfud_spi_port_get_dev(void)
{
    return &device.spim;
}

static inline FGpio *sfud_spi_port_get_cs(void)
{
    return &device.gpio;
}

void sfud_log_debug(const char *file, const long line, const char *format, ...);

static void sfud_spi_port_cs_on_off(boolean on)
{
    FGpio *gpio_p = sfud_spi_port_get_cs();

    if (on)
        FGpioSetValue(gpio_p, F_GPIO_A_PIN5, F_GPIO_OUTPUT_LOW);
    else
        FGpioSetValue(gpio_p, F_GPIO_A_PIN5, F_GPIO_OUTPUT_HIGH);
}

#ifdef CONFIG_SFUD_TRANS_MODE_POLL_BYTE
static sfud_err sfud_spi_port_poll_byte_transfer(FSpim *spim_p, const uint8_t *write_buf, 
                                                size_t write_size, uint8_t *read_buf,
                                                size_t read_size)
{
    sfud_err result = SFUD_SUCCESS;

    result = FSpimTransferPollByte(spim_p, write_buf, write_size, read_buf, read_size);

    return result;      
}
#endif

#ifdef CONFIG_SFUD_TRANS_MODE_POLL_FIFO
static sfud_err sfud_spi_port_poll_fifo_transfer(FSpim *spim_p, const uint8_t *write_buf, 
                                                size_t write_size, uint8_t *read_buf,
                                                size_t read_size)
{
    sfud_err result = SFUD_SUCCESS;

    if (write_size && read_size)
    {
        result = FSpimTransferPollFifo(spim_p, write_buf, NULL, write_size);
        if (SFUD_SUCCESS != result)
            goto err_ret;

        result = FSpimTransferPollFifo(spim_p, NULL, read_buf, read_size);
    }
    else if (write_size)
    {
        result = FSpimTransferPollFifo(spim_p, write_buf, NULL, write_size);
    }
    else if (read_size)
    {
        result = FSpimTransferPollFifo(spim_p, NULL, read_buf, read_size);
    }

err_ret:
    return result;      
}

#endif

#ifdef CONFIG_SFUD_TRANS_MODE_INTRRUPT
boolean sfud_spi_rx_done = FALSE;
static void sfud_spi_rx_done_handler(void *instance_p, void *param)
{
    FT_ASSERTNONERETURN(instance_p && param);
    FSpim *spim_p = (FSpim *)instance_p;
    boolean *done_flag = (boolean *)param;

    *done_flag = TRUE;
    return;
}

static FError sfud_spi_setup_interrupt(FSpim *instance_p)
{
	FT_ASSERTZERONUM(instance_p);
    FSpimConfig *config_p = &instance_p->config;
    uintptr base_addr = config_p->base_addr;
    u32 evt;
    u32 mask;

	if (FT_COMPONENT_IS_READY != instance_p->is_ready)
	{
		SFUD_DEBUG("device is already initialized!!!");
		return FSPIM_ERR_NOT_READY;
	}

	if (TRUE == instance_p->is_busy)
	{
		SFUD_DEBUG("device is busy!!!");
        return FSPIM_ERR_BUS_BUSY;
    }

    InterruptSetPriority(config_p->irq_num, config_p->irq_prority);

    /* register intr callback */
    InterruptInstall(config_p->irq_num, 
                     FSpimInterruptHandler, 
                     instance_p, 
                     NULL);

    /* enable tx fifo overflow / rx overflow / rx full */
    FSpimMaskIrq(base_addr, FSPIM_IMR_ALL_BITS);

    /* enable irq */
    InterruptUmask(config_p->irq_num);

    return FSPIM_SUCCESS;    
}

static int sfud_spi_port_wait_rx_done(int timeout)
{
    while (TRUE != sfud_spi_rx_done)
    {
        fsleep_microsec(2);

        // if (0 >= --timeout)
        //     break;
    }

    if (0 >= timeout)
    {
        SFUD_DEBUG("wait rx timeout \r\n");
        return -1;
    }

    return 0;
}

static sfud_err sfud_spi_port_interrupt_rx(FSpim *spim_p, uint8_t *read_buf, size_t read_size)
{
    sfud_err result = SFUD_SUCCESS;

    sfud_spi_rx_done = FALSE;
    if (FSPIM_SUCCESS != FSpimTransferIntrrupt(spim_p, NULL, read_buf, read_size)){
        return SFUD_ERR_TIMEOUT;
    }

    if (0 != sfud_spi_port_wait_rx_done(100)){
        return SFUD_ERR_TIMEOUT;
    }

    return result;
}

static sfud_err sfud_spi_port_interrupt_tx(FSpim *spim_p, const uint8_t *write_buf, size_t write_size)
{
    sfud_err result = SFUD_SUCCESS;

    sfud_spi_rx_done = FALSE;
    if (FSPIM_SUCCESS != FSpimTransferIntrrupt(spim_p, write_buf, NULL, write_size)){
        return SFUD_ERR_TIMEOUT;
    }

    if (0 != sfud_spi_port_wait_rx_done(1000)){
        return SFUD_ERR_TIMEOUT;
    }

    return result;
}

static sfud_err sfud_spi_port_interrupt_transfer(FSpim *spim_p, const uint8_t *write_buf, 
                                                size_t write_size, uint8_t *read_buf,
                                                size_t read_size)
{
    sfud_err result = SFUD_SUCCESS;

    if (write_size && read_size)
    {
        result = sfud_spi_port_interrupt_tx(spim_p, write_buf, write_size);
        if (SFUD_SUCCESS != result)
            goto err_ret;

        result = sfud_spi_port_interrupt_rx(spim_p, read_buf, read_size);
    }
    else if (write_size)
    {
        result = sfud_spi_port_interrupt_tx(spim_p, write_buf, write_size);
    }
    else if (read_size)
    {
        result = sfud_spi_port_interrupt_rx(spim_p, read_buf, read_size);
    }

err_ret:
    return result;  
}
#endif

/**
 * SPI write data then read data
 */
static sfud_err spi_write_read(const sfud_spi *spi, const uint8_t *write_buf, size_t write_size, uint8_t *read_buf,
        size_t read_size) {
    sfud_err result = SFUD_SUCCESS;
    uint8_t send_data, read_data;
    FSpim *spim_p = sfud_spi_port_get_dev();

    if (write_size) {
        SFUD_ASSERT(write_buf);
    }
    if (read_size) {
        SFUD_ASSERT(read_buf);
    }

    /**
     * add your spi write and read code
     */
    sfud_spi_port_cs_on_off(SFUD_SPI_CS_ON);
#ifdef CONFIG_SFUD_TRANS_MODE_POLL_BYTE
    result = sfud_spi_port_poll_byte_transfer(spim_p, write_buf, write_size, read_buf, read_size);
#endif

#ifdef CONFIG_SFUD_TRANS_MODE_POLL_FIFO
    result = sfud_spi_port_poll_fifo_transfer(spim_p, write_buf, write_size, read_buf, read_size);
#endif

#ifdef CONFIG_SFUD_TRANS_MODE_INTRRUPT
    result = sfud_spi_port_interrupt_transfer(spim_p, write_buf, write_size, read_buf, read_size);
#endif
    sfud_spi_port_cs_on_off(SFUD_SPI_CS_OFF);

    return result;
}

#ifdef SFUD_USING_QSPI
/**
 * read flash data by QSPI
 */
static sfud_err qspi_read(const struct __sfud_spi *spi, uint32_t addr, sfud_qspi_read_cmd_format *qspi_read_cmd_format,
        uint8_t *read_buf, size_t read_size) {
    sfud_err result = SFUD_SUCCESS;

    /**
     * add your qspi read flash data code
     */

    return result;
}
#endif /* SFUD_USING_QSPI */

static int sfud_spi_port_setup_cs(){
    FGpioConfig input_cfg = *FGpioLookupConfig(1);
    FGpio *gpio_p = sfud_spi_port_get_cs();
    FError ret = FSPIM_SUCCESS;

    FIomuxSetFun(FSPI0_IOMUX_CSN0_OFFSET, FUN1);
    (void)FGpioCfgInitialize(gpio_p, &input_cfg);
    FGpioSetDirection(gpio_p, F_GPIO_A_PIN5, F_GPIO_DIRECTION_OUTPUT);

    return SFUD_SUCCESS;
}

static void spi_lock(const sfud_spi *spi) {

}

static void spi_unlock(const sfud_spi *spi) {

}

/* about 100 microsecond delay */
static void retry_delay_100us(void) {
    fsleep_microsec(100);
}

/**
 * @name: sfud_spi_port_init
 * @msg: 通过SFUD框架初始化SPI驱动
 * @return {*}
 * @param {sfud_flash} *flash
 */
sfud_err sfud_spi_port_init(sfud_flash *flash) {
    sfud_err result = SFUD_SUCCESS;
    FSpimConfig input_cfg = *FSpimLookupConfig(0);
    FSpim *spim_p = sfud_spi_port_get_dev();
    u32 slave_dev = FSPIM_SLAVE_DEV_0;

    /**
     * add your port spi bus and device object initialize code like this:
     * 1. rcc initialize
     * 2. gpio initialize
     * 3. spi device initialize
     * 4. flash->spi and flash->retry item initialize
     *    flash->spi.wr = spi_write_read; //Required
     *    flash->spi.qspi_read = qspi_read; //Required when QSPI mode enable
     *    flash->spi.lock = spi_lock;
     *    flash->spi.unlock = spi_unlock;
     *    flash->spi.user_data = &spix;
     *    flash->retry.delay = null;
     *    flash->retry.times = 10000; //Required
     */
    switch (flash->index) {
        case SFUD_GD25B_DEVICE_INDEX: {
            memset(&device, 0, sizeof(device));

            if (0 != sfud_spi_port_setup_cs())
            {
                SFUD_DEBUG("init gpio cs failed");
                result = SFUD_ERR_INIT_FAILED;
                break;
            }

            input_cfg.slave_dev_id = FSPIM_SLAVE_DEV_0;
            input_cfg.cpha = FSPIM_CPHA_2_EDGE;
            input_cfg.cpol = FSPIM_CPOL_LOW;
            input_cfg.n_bytes = FSPIM_1_BYTE; /* sfud only support 1 bytes read/write */
            input_cfg.max_freq_hz = 12000000;

            if (FSPIM_SUCCESS != FSpimCfgInitialize(spim_p, &input_cfg))
            {
                SFUD_DEBUG("init spi failed");
                result = SFUD_ERR_INIT_FAILED;
                break;
            }

#ifdef CONFIG_SFUD_TRANS_MODE_INTRRUPT
            if (FSPIM_SUCCESS != sfud_spi_setup_interrupt(spim_p))
            {
                SFUD_DEBUG("init spi intrrupt failed");
                result = SFUD_ERR_INIT_FAILED;
                break;                
            }

            FSpimRegisterIntrruptHandler(spim_p, FSPIM_INTR_EVT_RX_DONE, sfud_spi_rx_done_handler, 
                                         &sfud_spi_rx_done);
#endif

            if (FSPIM_SUCCESS != FSpimSetOptions(spim_p, FSPIM_SET_OPTION_SELECT_SLAVE, 
                                                (void *)(uintptr)slave_dev, sizeof(slave_dev)))
            {
                SFUD_DEBUG("select slave device failed");
                result = SFUD_ERR_INIT_FAILED;
                break;                
            }

            flash->spi.wr = spi_write_read;
            flash->spi.lock = spi_lock;
            flash->spi.unlock = spi_unlock;
            flash->spi.user_data = spim_p;
            /* about 100 microsecond delay */
            flash->retry.delay = retry_delay_100us;
            /* adout 60 seconds timeout */
            flash->retry.times = 60 * 10000;
            break;
        }
    }

    return result;
}

/**
 * This function is print debug info.
 *
 * @param file the file which has call this function
 * @param line the line number which has call this function
 * @param format output format
 * @param ... args
 */
void sfud_log_debug(const char *file, const long line, const char *format, ...) {
    va_list args;

    /* args point to the first variable parameter */
    va_start(args, format);
    printf("[SFUD](%s:%ld) ", file, line);
    /* must use vprintf to print */
    vsnprintf(log_buf, sizeof(log_buf), format, args);
    printf("%s\n", log_buf);
    va_end(args);
}

/**
 * This function is print routine info.
 *
 * @param format output format
 * @param ... args
 */
void sfud_log_info(const char *format, ...) {
    va_list args;

    /* args point to the first variable parameter */
    va_start(args, format);
    printf("[SFUD]");
    /* must use vprintf to print */
    vsnprintf(log_buf, sizeof(log_buf), format, args);
    printf("%s\n", log_buf);
    va_end(args);
}