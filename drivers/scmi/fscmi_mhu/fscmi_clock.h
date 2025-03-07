/*
 * Copyright : (C) 2025 Phytium Information Technology, Inc.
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
 * FilePath: fscmi_clock.h
 * Created Date: 2025-02-14 11:56:17
 * Last Modified: 2025-02-24 19:28:01
 * Description:  This file is for
 * 
 * Modify History:
 *   Ver      Who        Date               Changes
 * -----  ----------  --------  ---------------------------------
 */

#ifndef FSCMI_CLOCK_H
#define FSCMI_CLOCK_H

#include "ftypes.h"
#include "ferror_code.h"
#include "fparameters.h"
#include "fscmi.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define SCMI_MAX_NUM_RATES	16

enum FScmiClockProtocolCmd {
    CLOCK_VERSION_GET = 0x0, /* version of the protocol */
	CLOCK_ATTRIBUTES_GET = 0x1, /* attributes of the clock */
	CLOCK_MSG_ATTRIBUTES_GET = 0x2,
	CLOCK_ATTRIBUTES = 0x3,
	CLOCK_DESCRIBE_RATES = 0x4,
	CLOCK_RATE_SET = 0x5,
	CLOCK_RATE_GET = 0x6,
	CLOCK_CONFIG_SET = 0x7,
};

struct FScmiMsgRespClockProtocolAttributes {
	u16 num_clocks;
	u8 max_async_req;
	u8 reserved;
};

struct FScmiMsgRespClockAttributes {
	u32 attributes;
#define	CLOCK_ENABLE	BIT(0)
	u8 name[FSCMI_MAX_STR_SIZE];
};

struct FScmiClockSetConfig {
	u32 id;
	u32 attributes;
};

struct FScmiMsgClockDescribeRates {
	u32 id;
	u32 rate_index;
};

struct FScmiMsgRespClockDescribeRates {
	u32 num_rates_flags;
#define NUM_RETURNED(x)		((x) & 0xfff)
#define RATE_DISCRETE(x)	!((x) & BIT(12))
#define NUM_REMAINING(x)	((x) >> 16)
	struct {
		u32 value_low;
		u32 value_high;
	} rate[0];
#define RATE_TO_U64(X)		\
({				\
	typeof(X) x = (X);	\
	(x).value_low | (u64)(x).value_high << 32; \
})
};

struct FScmiClockSetRate {
	u32 flags;
#define CLOCK_SET_ASYNC		BIT(0)
#define CLOCK_SET_IGNORE_RESP	BIT(1)
#define CLOCK_SET_ROUND_UP	BIT(2)
#define CLOCK_SET_ROUND_AUTO	BIT(3)
	u32 id;
	u32 value_low;
	u32 value_high;
};

FError FScmiClockInit(FScmi *instance_p, boolean poll_completion);
struct FClockDomainInfo *FScmiClockInfoGet(FScmi *instance_p,u32 domain);
u32 FScmiClockCountGet(FScmi *instance_p);
FError FScmiClockDisable(FScmi *instance_p,u32 domain);
FError FScmiClockEnable(FScmi *instance_p,u32 domain);

#ifdef __cplusplus
}
#endif

#endif /* FSCMI_CLOCK_H */
