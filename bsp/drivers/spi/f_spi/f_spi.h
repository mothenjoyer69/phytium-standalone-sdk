/*
 * @[H]:  Copyright (c) 2021 Phytium Information Technology, Inc. 
 * 
 *  SPDX-License-Identifier: Apache-2.0. 
 * 
 * @Date: 2021-07-13 16:49:11
 * @LastEditTime: 2021-07-14 09:50:23
 * @Description:  Description of file
 * @Modify History: 
 * * * Ver   Who        Date         Changes
 * * ----- ------     --------    --------------------------------------
 */
#ifndef BSP_DRIVERS_F_SPI_H
#define BSP_DRIVERS_F_SPI_H

#ifdef __cplusplus
extern "C"
{
#endif
#include "ft_types.h"

#define FSPI_POLL_TRANSACTION 0
#define FSPI_INTR_TRANSACTION 1

    typedef FSpi FSpi_t;
    typedef void (*FSpiIrqCallbackFunc)(FSpi_t *instance_p, u16 irq_status);

    typedef struct
    {
        u32 instance_id; /* Id of device*/
        uintptr_t base_address;
        u32 irq_num;
        u32 tx_fifo_len; // Tx fifo max length
        u32 work_mode;   // Followed by FSPI_POLL_TRANSACTION,FSPI_INTR_TRANSACTION
    } FSpiConfig;

    typedef struct
    {
        u32 is_ready; /* Device is ininitialized and ready*/
        FSpiConfig config;

        u32 length;                       // Need Transfer length
        void *send_buffer_p;              // Buffer to send
        void *recv_buffer_p;              // Buffer to receive
        void *send_buffer_end_p;          // Buffer to send
        void *recv_buffer_end_p;          // Buffer to receive
        u8 buffer_number;                 // 1 is byte , 2 is half word , 4 is word
        FSpiIrqCallbackFunc irq_callback; //
    } FSpi;

#ifdef __cplusplus
}
#endif

#endif // !