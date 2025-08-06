/*
 * Copyright (C) 2025, Phytium Technology Co., Ltd.
 *
 * SPDX-License-Identifier: BSD 3-Clause
 */
#include <drivers/phytium/phytium_wdt_fdt.h>
#define LIBBSD_FREEBSD
#define LIBBSD_FREEBSD_FDT
#include <bsd_compat.h>

struct wdt_softc
{
    device_t dev;
    struct resource *res[3];
#if defined(CONFIG_LIBBSD_AUTOCONF_DRIVER)
    struct phytium_wdt_fdt_cfg cfg; /* standalone device instance will be handled by libbsd */
#elif defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
    struct phytium_wdt_fdt_cfg *cfg; /* standalone device instance will be handled by app */
#endif
};

#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
static struct phytium_wdt_fdt_cfg *wdt_cfgs = NULL;
static uint32_t wdt_cfg_num = 0U;
#endif

static struct ofw_compat_data compat_data[] = {
    {"phytium,wdt", 1},
    {NULL, 0}};

static struct resource_spec wdt_spec[] = {
    {SYS_RES_MEMORY, 0, RF_ACTIVE},
    {SYS_RES_MEMORY, 1, RF_ACTIVE},
    {SYS_RES_IRQ, 0, RF_ACTIVE | RF_SHAREABLE},
    {-1, 0}};

static int
phytium_wdt_fdt_probe(device_t dev)
{
    if (!ofw_bus_status_okay(dev))
        return (ENXIO);

    if (!ofw_bus_search_compatible(dev, compat_data)->ocd_data)
        return (ENXIO);

    device_set_desc(dev, "Phytium Wdt controller");

    return (BUS_PROBE_GENERIC);
}

static int
phytium_wdt_fdt_attach(device_t dev)
{
    struct wdt_softc *sc = device_get_softc(dev);
    int unit = device_get_unit(dev);
#if defined(CONFIG_LIBBSD_AUTOCONF_DRIVER)
    struct phytium_wdt_fdt_cfg *cfg = &sc->cfg;
#elif defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
    struct phytium_wdt_fdt_cfg *cfg = NULL;
#endif

    if (bus_alloc_resources(dev, wdt_spec, sc->res))
    {
        device_printf(dev, "could not allocate resources\n");
        return (ENXIO);
    }

#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
    if (wdt_cfgs != NULL)
    {
        for (uint32_t i = 0; i < wdt_cfg_num; i++)
        {
            if (wdt_cfgs[i].base_addr == rman_get_bushandle(sc->res[0]))
            {
                cfg = &wdt_cfgs[i];
                device_printf(dev, "registered\n");
                break;
            }
        }
    }

    if (cfg == NULL)
    {
        device_printf(dev, "skip !!! application not registered\n");
        bus_release_resources(dev, wdt_spec, sc->res);
        return (ENXIO);
    }

    sc->cfg = cfg;
#endif

    sc->dev = dev;
    cfg->dev = dev;

#if defined(CONFIG_LIBBSD_AUTOCONF_DRIVER)
    FWdtCtrl *pctrl = &(sc->cfg.hc);
    FWdtConfig *pconfig = &(sc->cfg.hc_cfg);
#elif defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
    FWdtCtrl *pctrl = &(sc->cfg->hc);
    FWdtConfig *pconfig = &(sc->cfg->hc_cfg);
#endif

    memset(pctrl, 0, sizeof(*pctrl));
    memset(pconfig, 0, sizeof(*pconfig));

    pconfig->instance_id = device_get_unit(dev);
    pconfig->refresh_base_addr = rman_get_bushandle(sc->res[0]);
    pconfig->control_base_addr = rman_get_bushandle(sc->res[1]);
    pconfig->irq_num = rman_get_start(sc->res[2]);

    device_printf(dev, "0x%lx 0x%lx %d\n", pconfig->refresh_base_addr, pconfig->control_base_addr,
                  pconfig->irq_num);

    if (FWDT_SUCCESS != FWdtCfgInitialize(pctrl, pconfig))
    {
        device_printf(dev, "init failed \n");
        return (ENXIO);
    }

    return 0;
}

static int
phytium_wdt_fdt_detach(device_t dev)
{
    struct wdt_softc *sc = device_get_softc(dev);

    device_printf(dev, "detach\n");

#if defined(CONFIG_LIBBSD_AUTOCONF_DRIVER)
    FWdtCtrl *pctrl = &(sc->cfg.hc);
#elif defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
    if (sc->cfg == NULL)
    {
        return (ENXIO);
    }
    FWdtCtrl *pctrl = &(sc->cfg->hc);
#endif
    FWdtDeInitialize(pctrl);

    return 0;
}

static device_method_t phytium_wdt_fdt_methods[] = {
    DEVMETHOD(device_probe, phytium_wdt_fdt_probe),

    DEVMETHOD(device_attach, phytium_wdt_fdt_attach),
    DEVMETHOD(device_detach, phytium_wdt_fdt_detach),

    DEVMETHOD_END};

DEFINE_CLASS_0(fwdt, phytium_wdt_fdt_driver, phytium_wdt_fdt_methods,
               sizeof(struct wdt_softc));

#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
/* device driver would not be added in SYSINIT */
#undef SYSINIT
#define SYSINIT(...)
#endif
DRIVER_MODULE(fwdt, simplebus, phytium_wdt_fdt_driver, 0, 0);
DRIVER_MODULE(fwdt, ofwbus, phytium_wdt_fdt_driver, 0, 0);

#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
int phytium_wdt_fdt_init(struct phytium_wdt_fdt_cfg *cfgs, uint32_t cfg_num)
{
    module_t mod = module_lookupbyname(fwdt_simplebus_mod.name);

    wdt_cfgs = cfgs;
    wdt_cfg_num = cfg_num;

    return driver_module_handler(mod, MOD_LOAD, &fwdt_simplebus_driver_mod);
}

int phytium_wdt_fdt_deinit(void)
{
    module_t mod = module_lookupbyname(fwdt_simplebus_mod.name);
    return driver_module_handler(mod, MOD_UNLOAD, &fwdt_simplebus_driver_mod);
}

int phytium_wdt_fdt_deinit_id(uint32_t id)
{
    return DEVICE_DETACH(wdt_cfgs[id].dev);
}
#endif