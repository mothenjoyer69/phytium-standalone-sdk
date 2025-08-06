# Phytium LibBSD

- Phytium LibBSD 整合了部分 FreeBSD、NetBSD 以及 OpenBSD 的关键组件，其核心目标在于让这些成熟的 BSD 组件能够在裸跑环境或者实时操作系统（RTOS）上运行，并且可以与 BSD 社区的发展保持同步，持续更新和演进。

## 1. 背景介绍

- 以 FreeBSD、NetBSD 以及 OpenBSD 为代表的 BSD 系列操作系统经过 30 多年的沉淀，目前是除 Linux 外对桌面 PC Desktop/Server 支持最为完备的开源操作系统，同时，上述三项 BSD 操作系统各具特色，有许多优秀的操作系统设计实现和开源驱动组件可以参考，其中，FreeBSD 重视新特性的支持和高性能的达成，NetBSD 重视可移植性和不同硬件架构间的一致性，OpenBSD 重视安全性和代码持续审查。此外，由于 BSD 系列操作系统的基本系统拥有更宽松的开源许可，允许用户移植后闭源商用，因此，相关的移植开发工作一直非常活跃。

- 传统上，实时操作系统一般由一个精简高效的实时内核及少量的协议栈、文件系统构成，其驱动生态支持能力远不如 BSD、Linux 等桌面通用操作系统，同时，大部分实时操作系统出于提高效率或硬件限制的原因，不会提供内核态、用户态空间的划分，使得其在设计上和通用操作系统存在很大的差异。虽然存在一些困难，但以 RTEMS、QNX、eCOS 为代表的许多实时操作系统仍然会从 BSD 系列操作系统中移植大量的驱动组件，比如网络栈、 PCIe 栈、USB 栈或者显示栈。

- 本仓库的设计由此出发，通过移植 FreeBSD/NetBSD 的基本驱动模型，支持下面一系列功能

|   功能   |  支持平台 | 移植来源    |  源码目录                      |  例程     |
| ---------| -------- | ------------------| ----------------------------- |--------  |
|    FDT 基本支持   |  PD2308  |    FreeBSD (14.3) | sys/contrib/libfdt            |     fdt_display_table_example.c     |
|    ACPI 基本支持  |  PD2308  |    FreeBSD (14.3) | sys/contrib/dev/acpica            |     acpi_table_display_example.c     |
| FDT 设备驱动   |  PD2308  |    FreeBSD (14.3) | sys/dev/fdt            |     fdt_wdt_driver_example.c     |
| ACPI 设备驱动   |  PD2308  |    FreeBSD (14.3) | sys/dev/acpica            |     acpi_wdt_driver_example.c    |
| FDT 信息显示   |  PD2308  |    FreeBSD (14.3) | sys/usr.sbin/ofwdump            |     fdt_display_table_example.c     |
| ACPI 信息显示   |  PD2308  |    FreeBSD (14.3) | sys/usr.sbin/acpi/acpidump            |     acpi_table_display_example.c     |
| ACPI CPU CPPC 调频   |  PD2308  |    NetBSD (10.1) | sys/dev/acpi            |     acpi_cpu_freq_ctrl_example.c    |
| ACPI CPU 温度获取   |  PD2308  |    NetBSD (10.1) | sys/dev/acpi            |     acpi_cpu_temp_ctrl_example.c    |

## 2. 设计实现

- 本仓库的整体结构如图所示

![porting](./docs/porting.png)

- 本仓库的目录结构如图所示

```
./third-party/libbsd/
├── README.md
├── common          --> LibBSD/应用程序的公共头文件
│   ├── bsd_def.h
│   ├── bsd_errno.h
│   ├── bsd_osal.h  --> LibBSD 和 OS 耦合的接口定义
│   └── bsd_util.h
├── compat          --> LibBSD 内部用的头文件
│   ├── bsd_compat.h
│   ├── bsd_stub.h  --> FreeBSD/NetBSD 的符号桩定义（一般是暂时用不到的函数定义）
│   └── freebsd
├── core            --> LibBSD 初始化入口
│   ├── bsd_core.c
│   └── bsd_core.h
├── docs
│   ├── freebsd.md
│   └── netbsd.md
├── drivers         --> 基于 LibBSD 开发的驱动程序
│   └── phytium
├── freebsd         --> 移植的 FreeBSD 源码
    ├── COPYRIGHT
    ├── lib
        ├── libnetbsd   --> 移植的 NetBSD 源码
        │   ├── LICENSE
        │   ├── README.md
        │   ├── netbsd.c --> NetBSD 初始化入口
        │   └── sys
        │       ├── arm
        │       ├── dev  --> 移植的 NetBSD 内核驱动源码
        │       ├── kern
        │       ├── lib
        │       └── sys
        └── libopenbsd  --> 移植的 OpenBSD 源码
    ├── sys         --> 移植的 FreeBSD 内核源码
    │   ├── arm64
    │   ├── contrib
    │   ├── dev     --> 移植的 FreeBSD 内核驱动源码
    │   ├── kern
    │   └── sys
    └── usr.sbin    --> 移植的 FreeBSD 用户态源码
        ├── acpi
        └── ofwdump
├── include.mk
├── libbsd.kconfig  --> 配置定义
├── makefile
├── osal
│   ├── bsd_osal_baremetal.c   --> LibBSD 和裸跑耦合的接口实现
│   └── bsd_osal_freertos.c
├── src.acpica.mk
├── src.libfdt.mk
└── src.mk          --> 源码编译脚本
```

- 下面简要说明一下 LibBSD 中的一些设计要点，
- 首先是没有用户空间和内核空间的分别，BSD 系统中原本是有内核空间和用户空间两个运行空间的，一般源码目录 sys 下的运行在内核空间, usr.sbin，usr.bin 目录运行在用户空间，LibBSD 设计面向的 RTOS 一般没有严格划分两个空间，因此所有的移植都可以认为运行在内核空间。
- 其次是对 C 库的依赖，BSD 系统内核原本是没有依赖 C 库的，但是为了降低实现难度，LibBSD 默认是至少会依赖 C 库头文件，C 库方法的实现看具体运行环境的支持，好在 NewlibC 和 FreeBSD 内核空间的符号基本一致，可以比较顺畅的实现这种移植。
- 然后是对头文件的依赖，BSD 系统内核的编译原本是依赖一组位于 sys/sys 目录下的复杂头文件，其中很多组件是难以或者不需要在 LibBSD 中实现的，为了降低实现难度，我们将原本头文件中所有不需要的实现删除，在 LibBSD 中源文件只需要依赖 bsd_compat.h 就可以编译通过。
- 最后是如何兼容三个 BSD 操作系统的移植，LibBSD 的思路是以 FreeBSD 为主，完整移植 FreeBSD 的驱动底座和 SYSINIT 自动配置机制，而对于 NetBSD 和 OpenBSD，仅移植驱动/设备原型，而不移植自动配置机制（毕竟共存两套或更多的自动配置方法会相当令人疑惑），由此使用 NetBSD 和 OpenBSD 驱动可能需要更手动的方式，具体参考 netbsd.c 中的实现。

- 下面展开介绍一下 LibBSD 中的一些设计，

### 2.1 SYSINIT 机制

- 为了尽可能方便后续组件的移植，LibBSD 中移植了来自 FreeBSD 的 [SYSINIT(9)](http://www.freebsd.org/cgi/man.cgi?query=sysinit&sektion=9) 机制，驱动和组件的初始化函数可以注册到 SYSINIT 链表中，在应用中调用 bsd_system_init 后自动完成。

- 在 LibBSD 中，每个驱动对应一个 mode, 被注册到链接脚本指定的 .phytiumroset* 段，每个驱动模块初始化动作被注册到 .phytiumrwset* 段

```
/* aarch64_ram.ld */
    .libbsd : {
        _bsd__start_set_modmetadata_set = .;
		KEEP(*(.phytiumroset*))
        _bsd__stop_set_modmetadata_set = .;
        _bsd__start_set_sysinit_set = .;
        KEEP(*(.phytiumrwset*))
        _bsd__stop_set_sysinit_set = .;
    } > MEMORY_SPACE
```

```c
/* linker_set.h */
#define PHYTIUM_LIBBSD_DEFINE_SET(set, type)					\
	PHYTIUM_LIBBSD_SET_ALIGN( type ) type				\
	const __CONCAT(_bsd__start_set_,set)[0]				\
	__section(".phytiumroset.bsd." __STRING(set) ".begin") __used;	\
	PHYTIUM_LIBBSD_SET_ALIGN( type ) type				\
	const __CONCAT(_bsd__stop_set_,set)[0]				\
	__section(".phytiumroset.bsd." __STRING(set) ".end") __used

#define PHYTIUM_LIBBSD_DEFINE_SET_ITEM(set, sym, type)			\
	static PHYTIUM_LIBBSD_SET_ALIGN( type ) type				\
	const __set_##set##_sym_##sym					\
	__section(".phytiumroset.bsd." __STRING(set) ".content.1") __used

#define __MAKE_SET(set, sym)						\
	PHYTIUM_LIBBSD_DEFINE_SET_ITEM(set, sym, const void *) = &sym

#define TEXT_SET(set, sym)	__MAKE_SET(set, sym) // 实现到 ".phytiumroset.bsd." 段
#define DATA_SET(set, sym)	__MAKE_SET(set, sym) // 实现到 ".phytiumrwset.bsd." 段

#define	MODULE_METADATA(uniquifier, type, data, cval)			\
	static struct mod_metadata MODULE_METADATA_CONCAT(uniquifier) = {	\
		MDT_STRUCT_VERSION,					\
		type,							\
		data,							\
		cval							\
	};								\
	DATA_SET(modmetadata_set, MODULE_METADATA_CONCAT(uniquifier))

#define	DECLARE_MODULE_WITH_MAXVER(name, data, sub, order, maxver)	\
	MODULE_DEPEND(name, kernel, __FreeBSD_version,			\
	    __FreeBSD_version, maxver);					\
	MODULE_METADATA(_md_##name, MDT_MODULE, &data, __XSTRING(name));\
	SYSINIT(name##module, sub, order, module_register_init, &data);	\ // 注册一个 SYSINIT 条目，运行此 SYSINIT 时会执行 module_register_init(data)
	struct __hack

#define	DECLARE_MODULE(name, data, sub, order)				\
	DECLARE_MODULE_WITH_MAXVER(name, data, sub, order, __FreeBSD_version)

```

- 在具体的驱动中注册驱动模块，就会在 .phytiumroset* 段中保存驱动模块的数据结构，在 .phytiumrwset* 段中实现一个带顺序的 SYSINIT 条目

```c
/* xxx_driver.c */
DRIVER_MODULE(fwdt, simplebus, phytium_wdt_fdt_driver, 0, 0);
DRIVER_MODULE(fwdt, ofwbus, phytium_wdt_fdt_driver, 0, 0);
```

- 启动 LibBSD 系统时，

```c
/* bsd_core.c */

    // 根据注册 SYSINIT 的号码排序 SYSINIT 链表
	TSENTER2("mergesort");
	STAILQ_MERGESORT(list, NULL, sysinit_compar, sysinit, next);
	TSEXIT2("mergesort");

    // 依次执行完成 SYSINIT 链表中的回调函数
	/* Construct and sort sysinit list. */
	sysinit_mklist(&sysinit_list, SET_BEGIN(sysinit_set), SET_LIMIT(sysinit_set));

	while ((sip = STAILQ_FIRST(&sysinit_list)) != NULL)
	{
        ...

        /* Call function */ // 调用注册的 SYSINIT 回调，对于驱动来说就是 module_register_init(data)
		(*(sip->func))(sip->udata);
    }
```

- 所有的 SYSINIT 注册信息都可以在 map 文件里找到

![sysinit_map](./docs/sysinit_map.png)

- 理解了 SYSINIT 的原理，我们也可以不让驱动自动执行，如下所示，在具体驱动里让 SYSINIT 不注册即可

```c
#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
/* device driver would not be added in SYSINIT */
#undef SYSINIT
#define SYSINIT(...)
#endif
DRIVER_MODULE(fwdt, simplebus, phytium_wdt_fdt_driver, 0, 0);
DRIVER_MODULE(fwdt, ofwbus, phytium_wdt_fdt_driver, 0, 0);
```

### 2.2 驱动总线（nexus）

- 为了尽可能方便后续组件的移植和维护，LibBSD 移植了基础的 nexus 驱动总线，FreeBSD 和 NetBSD 的驱动由分开的驱动总线维护，后续新的组件移植也会保留 BSD 系统中原有的驱动总线结构（否则驱动难以维护）。
- 在 FreeBSD 子系统中，autconf.c 是驱动总线的配置入口，通过 SYSINIT 机制，调用 bsd_system_init 后会进入执行，建立 root_bus -> nexus 设备的关系

> 所谓的总线和设备，至少在 BSD 系统定义中，总线就是存在子节点的设备，比如 USB 控制器对于其上的设备树总线是设备，但对其下的 USB 设备是总线

```c
// arm64/autoconf.c

SYSINIT(configure1, SI_SUB_CONFIGURE, SI_ORDER_FIRST, configure_first, NULL);
/* SI_ORDER_SECOND is hookable */
SYSINIT(configure2, SI_SUB_CONFIGURE, SI_ORDER_THIRD, configure, NULL);
/* SI_ORDER_MIDDLE is hookable */
SYSINIT(configure3, SI_SUB_CONFIGURE, SI_ORDER_ANY, configure_final, NULL);

static void
configure_first(void *dummy)
{

	/* nexus0 is the top of the device tree */
	device_add_child(root_bus, "nexus", 0); // 创建 0 号设备，后续所有设备的父总线
}

static void
configure(void *dummy)
{

	/* initialize new bus architecture */
	root_bus_configure(); // 配置 root_bus，其实就是开始初始化 nexus 设备
}
```

- 具体到 nexus 设备，其驱动提供了两种实现，分别基于设备树和 ACPI，全局变量 arm64_bus_method 选择其中的一种实现运行，显然，nexus 设备也是挂在 SYSINIT 链表上初始化的

```c
enum arm64_bus
{
	ARM64_BUS_NONE,
	ARM64_BUS_FDT,
	ARM64_BUS_ACPI,
};
enum arm64_bus arm64_bus_method = ARM64_BUS_ACPI;

// arm64/nexus.c
#ifdef DEV_ACPI
static device_method_t nexus_acpi_methods[] = {
	/* Device interface */
	DEVMETHOD(device_probe,		nexus_acpi_probe),
	DEVMETHOD(device_attach,	nexus_acpi_attach),

	/* ACPI interface */
	DEVMETHOD(acpi_bus_map_intr,	nexus_acpi_map_intr),

	DEVMETHOD_END,
};

#define nexus_baseclasses nexus_acpi_baseclasses
DEFINE_CLASS_1(nexus, nexus_acpi_driver, nexus_acpi_methods, 1,
    nexus_driver);
#undef nexus_baseclasses

EARLY_DRIVER_MODULE(nexus_acpi, root, nexus_acpi_driver, 0, 0,
    BUS_PASS_BUS + BUS_PASS_ORDER_FIRST);

static int
nexus_acpi_attach(device_t dev)
{

	nexus_add_child(dev, 10, "acpi", 0); // nexus 总线上创建 acpi 设备
	return (nexus_attach(dev));
}
#endif

#ifdef FDT
static device_method_t nexus_fdt_methods[] = {
	/* Device interface */
	DEVMETHOD(device_probe,		nexus_fdt_probe),
	DEVMETHOD(device_attach,	nexus_fdt_attach),

	/* Bus interface */
	DEVMETHOD(bus_activate_resource,	nexus_fdt_activate_resource),

	/* OFW interface */
	DEVMETHOD(ofw_bus_map_intr,	nexus_ofw_map_intr),

	DEVMETHOD_END,
};

#define nexus_baseclasses nexus_fdt_baseclasses
DEFINE_CLASS_1(nexus, nexus_fdt_driver, nexus_fdt_methods, 1, nexus_driver);
#undef nexus_baseclasses

EARLY_DRIVER_MODULE(nexus_fdt, root, nexus_fdt_driver, 0, 0,
    BUS_PASS_BUS + BUS_PASS_ORDER_FIRST);

static int
nexus_fdt_attach(device_t dev)
{

	nexus_add_child(dev, 10, "ofwbus", 0); // nexus 总线上创建 ofwbus (设备树) 设备
	return (nexus_attach(dev));
}
#endif
```

- 在 nexus 设备上，设备树和 ACPI 两条路就分流了，一般初始化是只能二选一的。

### 2.3 LibFDT 和设备树总线

- 具体到 nexus 总线的 ofwbus 设备树总线，创建成功后通过 simplebus 相关的方法自动探测设备树上的设备描述

```c
// ofwbus.c
static int
ofwbus_attach(device_t dev)
{
    ...
	/*
	 * ofwbus bus starts on unamed node in FDT, so we cannot make
	 * ofw_bus_devinfo from it. Pass node to simplebus_init directly.
	 */
	simplebus_init(dev, node);

	/*
	 * Allow devices to identify.
	 */
	bus_generic_probe(dev);
}
...

	/*
	 * FDT data puts a "simple-bus" compatible string on many things that
	 * have children but aren't really buses in our world.  Without a
	 * ranges property we will fail to attach, so just fail to probe too.
	 */ // 找设备树总查找 simple-bus 字段
	if (!(ofw_bus_is_compatible(dev, "simple-bus") &&
	    ofw_bus_has_prop(dev, "ranges")) &&
	    (ofw_bus_get_type(dev) == NULL || strcmp(ofw_bus_get_type(dev),
	     "soc") != 0))
		return (ENXIO);
```

- 挂在 simplebus 总线上的驱动，如果能和设备树中描述的设备匹配上，就会被调用执行

```c
DEFINE_CLASS_0(fwdt, phytium_wdt_fdt_driver, phytium_wdt_fdt_methods,
               sizeof(struct wdt_softc));
DRIVER_MODULE(fwdt, simplebus, phytium_wdt_fdt_driver, 0, 0);
DRIVER_MODULE(fwdt, ofwbus, phytium_wdt_fdt_driver, 0, 0);
```

### 2.4 ACPICA 和 ACPI 总线

- 具体到 nexus 总线的 acpi 总线，创建后走 acpi_probe, apci_attach 初始化 ACPICA 库，然后探测 ACPI 表描述的设备

```c
static int
acpi_attach(device_t dev)
{
    ...
    /* Bring the hardware and basic handlers online. */ // 初始化 ACPICA 库
    if (ACPI_FAILURE(status = AcpiEnableSubsystem(flags))) {
        device_printf(dev, "Could not enable ACPI: %s\n",
                AcpiFormatException(status));
        goto out;
    }
}
```

- 挂在 acpi 总线上的驱动，如果能和 ACPI 表中描述的设备匹配上，就会被调用执行

```c
DEFINE_CLASS_0(fwdt, phytium_wdt_acpi_driver, phytium_wdt_acpi_methods,
                      sizeof(struct wdt_softc));
DRIVER_MODULE(fwdt, acpi, phytium_wdt_acpi_driver, 0, 0);
```

### 2.5 FreeBSD 驱动模块

- 在 LibBSD 中，FreeBSD 驱动模块可以被实现成两种模式，
- 1. Autoconf 模式，挂在某条驱动总线上，在 SYSINIT 阶段被自动探测和配置，驱动自己管理驱动实例
- 2. Standalone 模式，在 SYSINIT 阶段不会被调用，驱动自己不管理驱动实例，给应用程序管理

- 第一种模式和原本的 FreeBSD 驱动一致，这里不额外描述了，第二种模式设计的主要目的是只利用 LibBSD 探测设备树、ACPI 表的能力，驱动功能的使用继续和裸机保持一致，具体参考 phytium_wdt_fdt.c 和 phytium_wdt_acpi.c 

```c
/* xxx_driver.c */
DEFINE_CLASS_0(fwdt, phytium_wdt_acpi_driver, phytium_wdt_acpi_methods,
                      sizeof(struct wdt_softc));

#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
#undef SYSINIT
#define SYSINIT(...) // 不注册到 SYSINIT 阶段
#endif
DRIVER_MODULE(fwdt, acpi, phytium_wdt_acpi_driver, 0, 0);

#if defined(CONFIG_LIBBSD_STANDALONE_DRIVER)
// 驱动实例由裸机\RTOS应用程序管理，只需要注册到框架中
// 通过手动加载/卸载驱动模块的方式，实现 probe-attach, deattch 等框架流程的调用 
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
```

### 2.6 NetBSD/OpenBSD 驱动模块

- LibBSD 也支持移植 NetBSD/OpenBSD 驱动，不过不能和 SYSINIT 一样实现自动配置，

```c
// device.h
#define	CFATTACH_DECL3_NEW(name, ddsize, matfn, attfn, detfn, actfn, \
	rescanfn, chdetfn, __flags) \
struct cfattach __CONCAT(name,_ca) = {					\
	.ca_name		= ___STRING(name),			\
	.ca_devsize		= ddsize,				\
	.ca_flags		= (__flags) | DVF_PRIV_ALLOC,		\
	.ca_match 		= matfn,				\
	.ca_attach		= attfn,				\
	.ca_detach		= detfn,				\
	.ca_activate		= actfn,				\
	.ca_rescan		= rescanfn,				\
	.ca_childdetached	= chdetfn,				\
}

#define	CFATTACH_DECL2_NEW(name, ddsize, matfn, attfn, detfn, actfn,	\
	rescanfn, chdetfn)						\
	CFATTACH_DECL3_NEW(name, ddsize, matfn, attfn, detfn, actfn,	\
	    rescanfn, chdetfn, 0)

// xxx_driver.c
// 注册一个 struct cfattach 数据结构
CFATTACH_DECL_NEW(acpicppc, sizeof(struct cppc_softc),
    cppc_match, cppc_attach, NULL, NULL);
```

- 在 netbsd.c 中可以直接引用驱动注册的 struct cfattach 数据结构，不过需要手动实现驱动实例管理

```c
extern struct cfattach acpicppc_ca;
// 同样的模拟 NetBSD 上的总线设计 nexus -> acpi_fdt -> apci -> acpinodebus -> acpicppc
static device_t acpinodebus_config_found(device_t parent, struct acpi_attach_args *aa, int (*print)(void *aux, const char *))
{
    // acpinodebus 由若干可选的驱动
    struct cfattach *drivers[] = {&acpitz_ca, &acpipcd_ca, &acpicppc_ca};
    // 每个驱动可以有若干实例
    static int units[] = {0, 0, 0};
    BSD_ASSERT(__arraycount(drivers) == __arraycount(units));
    device_t new_dev = NULL;
    int is_match;

    for (int i = 0; i < __arraycount(drivers); i++) {
        // 尝试匹配驱动
        CA_MATCH_CALL(drivers[i], is_match, parent, NULL, (void *)aa);
        if (!is_match) {
            continue;
        }

        if (print) {
            (void)print((void *)aa, parent->dv_xname);
        }

        // 创建和驱动绑定的设备实例
        new_dev = netbsd_alloc_device(drivers[i], units[i]);
        BSD_ASSERT(new_dev);

        // 初始化设备
        CA_ATTACH_CALL(drivers[i], parent, new_dev, (void *)aa);
        TAILQ_INSERT_TAIL(&acpi_nodebus_dev_list, new_dev, dv_list);
        
        units[i]++;
        break; /* just need to find one device */
    }

    return new_dev;
}

// NetBSD 会调用 config_found 去探测总线
device_t
config_found(device_t parent, void *aux, cfprint_t print,
    const struct cfargs * const cfargs)
{
    ...
    else if (!strcmp(cfargs->iattr, "acpinodebus")) {
        return acpinodebus_config_found(parent, (struct acpi_attach_args *)aux, print);
    }
}
```

- 具体如何确定 NetBSD 设备总线的层次关系，可以参考它的内核配置和 NetBSD 编译生成的 ioconf.c 文件

```
// 定义了设备驱动树中这样一条路径
// armfdt0 -> acpifdt -> acpi -> acpifan

# Device tree support

armfdt0     at root
simplebus*    at fdt? pass 0

# ACPI support

acpifdt*    at fdt? pass 1
acpi*        at acpifdt?
acpifan*    at acpi?
```

```c
// 描述了这样的设备驱动层次
// acpi -> acpinodebus -> acpifan
// 这是 acpifan 的父节点
static const struct cfparent pspec2 = {
    "acpinodebus", "acpi", DVUNIT_ANY
};

// 描述 acpifan 驱动
CFDRIVER_DECL(acpifan, DV_DULL, NULL);

// 描述 acpifan 在设备中的位置
struct cfdata cfdata[] = {
...
/*340: acpifan* at acpi? */
    { "acpifan",    "acpifan",     0, STAR,    NULL,      0, &pspec2 },
};

static const struct cfiattrdata acpinodebuscf_iattrdata = {
    "acpinodebus", 0, {
        { NULL, NULL, 0 },
    }
};

// acpinodbus 是 acpi 子设备的一种接口形式
static const struct cfiattrdata * const acpi_attrs[] = { ... acpinodebuscf_iattrdata};
CFDRIVER_DECL(acpi, DV_DULL, acpi_attrs);
```

## 3. 使用方法

- LibBSD 的使用方法毕竟灵活，一般来说，设备/总线初始化完成后，可以直接调用相关的方法，这里从例程出发分析一下几种典型用法

### 3.1 ACPI

#### 3.1.1 使用移植的 FreeBSD acpidump 应用查看 ACPI 表的信息

```c
int FAcpiTableDisplayExample(void)
{
    bsd_display_acpi_table();

    return 0;
}

void bsd_display_acpi_table(void)
{
    // 执行移植的 FreeBSD acpidump 命令
	(void)acpidump_main(0, NULL);
}
```

#### 3.1.2 直接使用 ACPICA 底层接口查找 ACPI 设备

```c
#define __PHYTIUM_LIBBSD__
#include "aclibbsd.h"
#include "acpi.h"
#include "accommon.h"
#include "actables.h"

static void FAcpiDeviceSearch(char *signtrue)
{
    dev_enum_hid = signtrue;
    // 直接调用 ACPICA 接口，当然调用前需要 LibBSD ACPI 总线完成初始化
    AcpiGetDevices(signtrue, FAcpiMmioParse, NULL, NULL);
}
```

#### 3.1.3 裸机驱动使用 LibBSD 框架探测 ACPI 设备信息

- 有些情况下，用户可能希望自己管理设备实例，这时只需要使用 LibBSD 探测设备配置的能力，具体的驱动功能实现和调用留给用户完成

```c
/*wdt control handle*/
static struct phytium_wdt_acpi_cfg wdt_cfg = 
{
    .base_addr = FWDT0_REFRESH_BASE_ADDR,
};
static FWdtCtrl *wdt_ctrl = &wdt_cfg.hc;
int FWdtIntrExample()
{
    // 初始化一个 WDT 控制器，使用 ACPI 表中的配置
    if (phytium_wdt_acpi_init(&wdt_cfg, 1U))
    {
        ret = FWDT_ERR_INVAL_PARM;
        goto err_exit;
    }
}

int phytium_wdt_acpi_init(struct phytium_wdt_acpi_cfg *cfgs, uint32_t cfg_num)
{
    module_t mod = module_lookupbyname(fwdt_acpi_mod.name);

    wdt_cfgs = cfgs;
    wdt_cfg_num = cfg_num;

    // 加载驱动模块，触发驱动初始化
    return driver_module_handler(mod, MOD_LOAD, &fwdt_acpi_driver_mod);
}
```

#### 3.1.4 使用 LibBSD 接口调节 CPU 频率

```c
    ret = bsd_get_acpi_cppc_cpu_frequency(0U, &old_freq);
    if (ret)
    {
        printf("failed to get init cpu freq !!!\r\n");
        goto err_exit;
    }

    ret = bsd_set_acpi_cppc_cpu_frequency(0U, new_freq);
    if (ret)
    {
        printf("failed to set cpu freq !!!\r\n");
        goto err_exit;
    }

    ret = bsd_get_acpi_cppc_cpu_frequency(0U, &cur_freq);
    if (ret)
    {
        printf("failed to get new cpu freq !!!\r\n");
        goto err_exit;
    }
```

#### 3.1.4 使用 LibBSD 接口获取 CPU 温度

```c
    ret = bsd_get_acpi_cpu_temperature(&temp);
    if (ret)
    {
        goto err_exit;
    }
```

### 3.2 FDT

#### 3.2.1 使用移植的 FreeBSD ofwdump 应用查看设备树信息

```c
int FFdtTableDisplayExample(void)
{
    bsd_display_fdt_table();
    return 0U;
}

void bsd_display_fdt_table(void)
{
	(void)ofwdump_main(0, NULL);
}
```

#### 3.2.2 使用 LibFDT 底层接口寻找设备

```c

int FFdtFindWdtNodeExample(void)
{
    const void *fdt;
    int node;
    uint32_t max_wdt_index;

    fdt = bsd_osal_get_fdt();
    max_wdt_index = 0;
    node = -1;

    // 直接调用 LibFDT 接口，当然调用前需要 LibBSD FDT 总线完成初始化
    while ((node = fdt_node_offset_by_compatible(fdt, node, "phytium,wdt")) >= 0) 
    {
        ...

        val = fdt_getprop(fdt, node, "reg", &len);
        if (val == NULL || len != 8 * sizeof(uint32_t))
        {
            printf("failed to get node reg, len = %d\n", len);
            break;
        }

        uint32_t base_addr1 = fdt32_to_cpu(val[1]);
        uint32_t length1 = fdt32_to_cpu(val[3]);
        uint32_t base_addr2 = fdt32_to_cpu(val[5]);
        uint32_t length2 = fdt32_to_cpu(val[7]);

        printf("\treg <0x%x ~ 0x%x> <0x%x ~ 0x%x>\n", 
               base_addr1, base_addr1 + length1,
               base_addr2, base_addr2 + length2);
        ...
    }

    return 0U;
}
```

#### 3.2.3 裸机驱动使用 LibBSD 框架探测设备树信息

- 有些情况下，用户可能希望自己管理设备实例，这时只需要使用 LibBSD 探测设备配置的能力，具体的驱动功能实现和调用留给用户完成

```c
static struct phytium_wdt_fdt_cfg wdt_cfg = 
{
    .base_addr = FWDT0_REFRESH_BASE_ADDR,
};
static FWdtCtrl *wdt_ctrl = &wdt_cfg.hc;
int FWdtIntrExample()
{
    ...

    if (phytium_wdt_fdt_init(&wdt_cfg, 1U))
    {
        ret = FWDT_ERR_INVAL_PARM;
        goto err_exit;
    }
}
```

## 4. 移植更多 BSD 组件

- 移植更多 BSD 组件可以参考下面的方法，
- 1. 在 FreeBSD/NetBSD/OpenBSD 系统上验证组件的功能特性
- 2. 保留原有目录结构将代码拷贝到 LibBSD 对应目录下

```
freebsd -> libbsd/freebsd
netbsd  -> libbsd/freebsd/lib/libnetbsd
openbsd -> libbsd/freebsd/lib/libopenbsd
```

- 3. 屏蔽原有 BSD 代码中的头文件，根据实际需要用的头文件组引用 bsd_compat.h 中的头文件

```c
#if defined(__PHYTIUM_LIBBSD__)
#define LIBBSD_FREEBSD // 引用 FreeBSD 基础头文件
#define LIBBSD_FREEBSD_ACPI // 引用 FreeBSD ACPI 相关的头文件
#include <bsd_compat.h>
#else
#include <sys/cdefs.h>
#include "opt_acpi.h"
...
#endif
```

- 4. 将 LibBSD 中没有实现的方法在 bsd_stub.h 中打桩，或者用宏注释掉不合适编译使用的部分
> 这一部分的完成是需要建立在对原系统有一定的理解的基础上

```c
// 打桩，注意不要引入空指针或者让代码进入错误分支
#define kern_getenv(...) NULL

// 原来在 FreeBSD 系统中，如果定义了启动参数 hw.acpi.verbose 表示会打印额外的启动信息，
//  LibBSD 中显然还没有 kern_getenv 之类的实现
if ((env = kern_getenv("hw.acpi.verbose")) != NULL) {
}

// 原系统中会创建用于控制的 /dev/acpi 设备，LibBSD 中没有
#if !defined(__PHYTIUM_LIBBSD__)
    /* Create the control device */
    sc->acpi_dev_t = make_dev(&acpi_cdevsw, 0, UID_ROOT, GID_OPERATOR, 0664,
			      "acpi");
    sc->acpi_dev_t->si_drv1 = sc;
#else
	sc->acpi_dev_t = NULL;
#endif
```

- 5. 将源文件和头文件目录分别加入 src.mk， include.mk 中
- 6. 结合具体情况设计如何使用移植的 BSD 组件

## 5. 移植到其它 OS 上

- 适配 C 库接口
- 完成 bsd_osal_xxx.c 文件

## 6. 其它问题