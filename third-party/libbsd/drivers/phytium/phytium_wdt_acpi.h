/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.
 *
 * SPDX-License-Identifier: BSD 3-Clause
 */
#ifndef _PHYTIUM_WDT_ACPI_H_
#define _PHYTIUM_WDT_ACPI_H_

#include "fwdt.h"

struct phytium_wdt_acpi_cfg {
    uintptr_t base_addr;
    FWdtConfig hc_cfg;
    FWdtCtrl hc;
    void *dev; /* device instance managed by FreeBSD */
};

#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
int phytium_wdt_acpi_init(struct phytium_wdt_acpi_cfg *cfgs, uint32_t cfg_num);
int phytium_wdt_acpi_deinit(void);
#else
#define phytium_wdt_acpi_init(...)     -1
#define phytium_wdt_acpi_deinit()      -1
#endif

#endif /* _PHYTIUM_WDT_ACPI_H_ */