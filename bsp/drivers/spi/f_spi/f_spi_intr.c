/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-07-14 09:10:12
 * @LastEditTime: 2021-07-14 09:50:14
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */
#include "f_spi.h"
#include "f_spi_hw.h"

#include "ft_debug.h"

#define FSPI_IRQ_DEBUG_TAG "FSPI_IRQ"

#define FSPI_IRQ_ERROR(format, ...) FT_DEBUG_PRINT_E(FSPI_IRQ_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPI_IRQ_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(FSPI_IRQ_DEBUG_TAG, format, ##__VA_ARGS__)
#define FSPI_IRQ_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(FSPI_IRQ_DEBUG_TAG, format, ##__VA_ARGS__)

void FSpiInterruptHandler(FSpi *instance_p)
{
    FT_ASSERTVOID(instance_p != NULL);
    FT_ASSERTVOID(instance_p->is_ready == FT_COMPONENT_IS_READLY);
    FSpiConfig *config_p;
    u16 irq_status;
    config_p = &instance_p->config;
    irq_status = F_SPI_READREG32(config_p->base_address, F_SPI_S_R_OFFSET) & 0x3f;

    if (!irq_status)
    {
        FSPI_IRQ_DEBUG_W("No isr trriger ");
        return;
    }

    if (instance_p->irq_callback)
    {
        instance_p->irq_callback(instance_p, irq_status);
    }
}