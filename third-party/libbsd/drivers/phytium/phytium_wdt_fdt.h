/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.
 *
 * SPDX-License-Identifier: BSD 3-Clause
 */
#ifndef _PHYTIUM_WDT_FDT_H_
#define _PHYTIUM_WDT_FDT_H_

#include "fwdt.h"

struct phytium_wdt_fdt_cfg {
    uintptr_t base_addr;
    FWdtConfig hc_cfg;
    FWdtCtrl hc;
    void *dev; /* device instance managed by LiBSD */
};

#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
int phytium_wdt_fdt_init(struct phytium_wdt_fdt_cfg *cfgs, uint32_t cfg_num);
int phytium_wdt_fdt_deinit(void);
#else
#define phytium_wdt_fdt_init(...)       -1
#define phytium_wdt_fdt_deinit()        -1
#endif

#endif /* _PHYTIUM_WDT_FDT_H_ */