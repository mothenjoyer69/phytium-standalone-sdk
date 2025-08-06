/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.
 *
 * SPDX-License-Identifier: BSD 3-Clause
 */
#include <drivers/phytium/phytium_wdt_acpi.h>
#define LIBBSD_FREEBSD
#define LIBBSD_FREEBSD_ACPI
#include <bsd_compat.h>

struct wdt_softc
{
    device_t dev;
    struct resource *res[3];
#if defined(CONFIG_LIBBSD_AUTOCONF_DRIVER)
    struct phytium_wdt_acpi_cfg cfg; /* standalone device instance will be handled by libbsd */
#elif defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
    struct phytium_wdt_acpi_cfg *cfg; /* standalone device instance will be handled by app */
#endif
};

#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
static struct phytium_wdt_acpi_cfg *wdt_cfgs = NULL;
static uint32_t wdt_cfg_num = 0U;
#endif

static ACPI_GTDT_WATCHDOG *
phytium_wdt_acpi_find_gdgt_wdt_entry(
    ACPI_TABLE_HEADER *Table)
{
    ACPI_STATUS Status;
    ACPI_GTDT_HEADER *Subtable;
    ACPI_GTDT_WATCHDOG *GtdtWdt = NULL;
    UINT32 Length = Table->Length;
    UINT32 Offset = sizeof(ACPI_TABLE_GTDT);
    UINT32 SubtableLength;
    UINT32 GtCount;
    ACPI_GTDT_TIMER_ENTRY *GtxTable;

    /* Rev 3 fields */
    Subtable = ACPI_ADD_PTR(ACPI_GTDT_HEADER, Table, Offset);
    if (Table->Revision > 2)
    {
        SubtableLength = sizeof(ACPI_GTDT_EL2);
        Offset += SubtableLength;
    }

    Subtable = ACPI_ADD_PTR(ACPI_GTDT_HEADER, Table, Offset);

    /* Subtables */
    while (Offset < Table->Length)
    {
        /* Common subtable header */
        GtCount = 0;
        switch (Subtable->Type)
        {
        case ACPI_GTDT_TYPE_TIMER_BLOCK:

            SubtableLength = sizeof(ACPI_GTDT_TIMER_BLOCK);
            GtCount = (ACPI_CAST_PTR(ACPI_GTDT_TIMER_BLOCK,
                                     Subtable))
                          ->TimerCount;

            break;

        case ACPI_GTDT_TYPE_WATCHDOG:

            SubtableLength = sizeof(ACPI_GTDT_WATCHDOG);
            GtdtWdt = (ACPI_GTDT_WATCHDOG *)Subtable;
            break;

        default:
            /* Cannot continue on unknown type - no length */
            AcpiOsPrintf("\n**** Unknown GTDT subtable type 0x%X\n",
                         Subtable->Type);
            return NULL;
        }

        /* Point to end of current subtable (each subtable above is of fixed length) */
        Offset += SubtableLength;

        /* If there are any Gt Timer Blocks from above, dump them now */
        if (GtCount)
        {
            GtxTable = ACPI_ADD_PTR(
                ACPI_GTDT_TIMER_ENTRY, Subtable, SubtableLength);
            SubtableLength += GtCount * sizeof(ACPI_GTDT_TIMER_ENTRY);

            while (GtCount)
            {
                Offset += sizeof(ACPI_GTDT_TIMER_ENTRY);
                GtxTable++;
                GtCount--;
            }
        }

        /* Point to next subtable */
        Subtable = ACPI_ADD_PTR(ACPI_GTDT_HEADER, Subtable, SubtableLength);
    }

    return GtdtWdt;
}

static void
phytium_wdt_acpi_identify(driver_t *driver, device_t parent)
{
    ACPI_TABLE_GTDT *gtdt;
    ACPI_GTDT_WATCHDOG *gtdt_wdt = NULL;
    vm_paddr_t physaddr;
    uintptr_t baseaddr;
    device_t dev;
    struct phytium_wdt_acpi_cfg *cfg = NULL;

    printf("%s\n", __func__);

    physaddr = acpi_find_table(ACPI_SIG_GTDT);
    if (physaddr == 0)
        return;

    gtdt = acpi_map_table(physaddr, ACPI_SIG_GTDT);
    if (gtdt == NULL)
    {
        device_printf(parent, "unable to map the GTDT\n");
        return;
    }

    gtdt_wdt = phytium_wdt_acpi_find_gdgt_wdt_entry(&gtdt->Header);
    if (gtdt_wdt == NULL)
    {
        device_printf(parent, "unable to find the GTD (Generic Watchdog Timer)\n");
        goto out;
    }

    baseaddr = gtdt_wdt->RefreshFrameAddress;

#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
    if (wdt_cfgs != NULL)
    {
        for (uint32_t i = 0; i < wdt_cfg_num; i++)
        {
            if (wdt_cfgs[i].base_addr == baseaddr)
            {
                cfg = &wdt_cfgs[i];
                device_printf(parent, "registered wdt@0x%lx\n", baseaddr);
                break;
            }
        }
    }
#endif

#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
    if (cfg)
    {
#elif defined(CONFIG_LIBBSD_AUTOCONF_DRIVER)
    {
#endif
        dev = BUS_ADD_CHILD(parent, BUS_PASS_TIMER + BUS_PASS_ORDER_MIDDLE,
                            "phytium_watchdog", -1);
        if (dev == NULL)
        {
            device_printf(parent, "add gtdt child failed\n");
            goto out;
        }

        /* binding driver and allocate softc */
        device_set_driver(dev, driver);

        struct wdt_softc *sc = device_get_softc(dev);

#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
        sc->cfg = cfg;
#elif defined(CONFIG_LIBBSD_AUTOCONF_DRIVER)
        cfg = &(sc->cfg);
#endif
        /* assert ACPI table only describe one Generic watchdog timer */
        cfg->hc_cfg.instance_id = 0U;
        cfg->hc_cfg.refresh_base_addr = gtdt_wdt->RefreshFrameAddress;
        cfg->hc_cfg.control_base_addr = gtdt_wdt->ControlFrameAddress;
        cfg->hc_cfg.irq_num = gtdt_wdt->TimerInterrupt;

        BUS_SET_RESOURCE(parent, dev, SYS_RES_MEMORY, 0,
                         cfg->hc_cfg.refresh_base_addr, 0x1000);
        BUS_SET_RESOURCE(parent, dev, SYS_RES_MEMORY, 1,
                         cfg->hc_cfg.control_base_addr, 0x1000);
        BUS_SET_RESOURCE(parent, dev, SYS_RES_IRQ, 0,
                         cfg->hc_cfg.irq_num, 1);

        sc->dev = dev;

        device_set_desc(dev, "Phytium Generic Watchdog");

        if (FWDT_SUCCESS != FWdtCfgInitialize(&cfg->hc, &cfg->hc_cfg))
        {
            device_printf(dev, "init failed \n");
        }
    }

out:
    acpi_unmap_table(gtdt);
}

static int
phytium_wdt_acpi_probe(device_t dev)
{
    /* not able to probe and attach this device */
    return (BUS_PROBE_NOWILDCARD);
}

static int
phytium_wdt_acpi_attach(device_t dev)
{
    /* not able to probe and attach this device */
    return (ENXIO);
}

static device_method_t phytium_wdt_acpi_methods[] = {
    DEVMETHOD(device_identify, phytium_wdt_acpi_identify),
    DEVMETHOD(device_probe, phytium_wdt_acpi_probe),
    DEVMETHOD(device_attach, phytium_wdt_acpi_attach),
    {0, 0}};

DEFINE_CLASS_0(fwdt, phytium_wdt_acpi_driver, phytium_wdt_acpi_methods,
                      sizeof(struct wdt_softc));

#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
#undef SYSINIT
#define SYSINIT(...)
#endif
DRIVER_MODULE(fwdt, acpi, phytium_wdt_acpi_driver, 0, 0);

#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
int phytium_wdt_acpi_init(struct phytium_wdt_acpi_cfg *cfgs, uint32_t cfg_num)
{
    module_t mod = module_lookupbyname(fwdt_acpi_mod.name);

    wdt_cfgs = cfgs;
    wdt_cfg_num = cfg_num;

    return driver_module_handler(mod, MOD_LOAD, &fwdt_acpi_driver_mod);
}

int phytium_wdt_acpi_deinit(void)
{
    module_t mod = module_lookupbyname(fwdt_acpi_mod.name);
    return driver_module_handler(mod, MOD_UNLOAD, &fwdt_acpi_driver_mod);
}

int phytium_wdt_acpi_deinit_id(uint32_t id)
{
    return DEVICE_DETACH(wdt_cfgs[id].dev);
}
#endif