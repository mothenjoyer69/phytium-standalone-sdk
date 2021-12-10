/*
 * Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-20 08:14:03
 * @LastEditTime: 2021-11-12 16:42:18
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
 * * 1.1    wangxiaodong  2021.11.12  re-construct
 */
#include <string.h>
#include "ft_assert.h"
#include "parameters.h"
#include "generic_timer.h"
#include "fqspi_hw.h"
#include "fqspi_norflash.h"

/* read ld port data */
FError FQspiGetLdPortData(uintptr addr, u8 *buf, size_t len)
{
    FT_ASSERTZERONUM(buf);
    u32 loop = 0;
    u32 reg_val = 0;

    for (loop = 0; loop < len; loop++)
    {
        /* read 4 bytes one time */
        if (0 == loop % 4)
        {
            reg_val = FQSPI_LD_READ(addr);
        }

        /* assign buf byte by byte */
        buf[loop] = (u8)((reg_val >> (loop % 4) * 8) & 0xFF);
    }

    return FQSPI_SUCCESS;
}

/* set ld port register data*/
FError FQspiSetLdPortData(uintptr addr, const u8 *buf, size_t len)
{
    FT_ASSERTZERONUM(buf);
    FT_ASSERTZERONUM((len < 5)&&(len));
    u32 reg_val = 0;

	if (1 == len) 
    {
		reg_val = buf[0];
	} 
    else if (2 == len) 
    {
		reg_val = buf[1];
		reg_val = (reg_val << 8) + buf[0];
	} else if (3 == len) 
    {
		reg_val = buf[2];
		reg_val = (reg_val << 8) + buf[1];
		reg_val = (reg_val << 8) + buf[0];
	} else if (4 == len) 
    {
		reg_val = buf[3];
		reg_val = (reg_val << 8) + buf[2];
		reg_val = (reg_val << 8) + buf[1];
		reg_val = (reg_val << 8) + buf[0];
	}
    else
    {
        return FQSPI_INVAL_PARAM;
    }

    /*write value to low bit port register 0x1c, make command valid */
    FQSPI_LD_WRITE(addr, reg_val);

    return FQSPI_SUCCESS;
}