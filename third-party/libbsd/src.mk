CSRCS_RELATIVE_FILES += core/bsd_core.c

CSRCS_RELATIVE_FILES += osal/bsd_osal_baremetal.c

CSRCS_RELATIVE_FILES += compat/freebsd/local/bus_if.c \
						compat/freebsd/local/device_if.c

CSRCS_RELATIVE_FILES += freebsd/sys/kern/subr_kobj.c \
						freebsd/sys/kern/kern_module.c \
						freebsd/sys/kern/subr_bus.c \
						freebsd/sys/kern/kern_linker.c \
						freebsd/sys/kern/subr_rman.c \
						freebsd/sys/kern/subr_sbuf.c

CSRCS_RELATIVE_FILES += freebsd/sys/arm64/arm64/autoconf.c \
						freebsd/sys/arm64/arm64/nexus.c 


ifdef CONFIG_USE_FREEBSD_FDT
CSRCS_RELATIVE_FILES += compat/freebsd/local/ofw_if.c \
						compat/freebsd/local/ofw_bus_if.c

# FDT
include $(SDK_DIR)/third-party/libbsd/src.libfdt.mk
CSRCS_RELATIVE_FILES += freebsd/sys/dev/ofw/ofw_bus_subr.c \
						freebsd/sys/dev/ofw/ofw_fdt.c \
						freebsd/sys/dev/ofw/ofw_pcib.c \
						freebsd/sys/dev/ofw/ofw_subr.c \
						freebsd/sys/dev/ofw/ofwbus.c \
						freebsd/sys/dev/ofw/openfirm.c \
						freebsd/sys/dev/fdt/fdt_common.c \
						freebsd/sys/dev/fdt/simplebus.c

CSRCS_RELATIVE_FILES += drivers/phytium/phytium_wdt_fdt.c

CSRCS_RELATIVE_FILES += freebsd/usr.sbin/ofwdump/ofwdump.c \
						freebsd/usr.sbin/ofwdump/ofw_util.c
endif

ifdef CONFIG_USE_FREEBSD_ACPI
CSRCS_RELATIVE_FILES += compat/freebsd/local/acpi_bus_if.c \
						compat/freebsd/local/acpi_if.c

# NetBSD
CSRCS_RELATIVE_FILES += freebsd/lib/libnetbsd/sys/kern/subr_autoconf.c \
						freebsd/lib/libnetbsd/sys/kern/subr_device.c \
						freebsd/lib/libnetbsd/sys/lib/libkern/pmatch.c \
						freebsd/lib/libnetbsd/sys/lib/libkern/strlist.c \
						freebsd/lib/libnetbsd/netbsd.c

# Acpica
include $(SDK_DIR)/third-party/libbsd/src.acpica.mk
CSRCS_RELATIVE_FILES += freebsd/sys/arm64/acpica/OsdEnvironment.c \
						freebsd/sys/dev/acpica/Osd/OsdDebug.c \
						freebsd/sys/dev/acpica/Osd/OsdHardware.c \
						freebsd/sys/dev/acpica/Osd/OsdInterrupt.c \
						freebsd/sys/dev/acpica/Osd/OsdMemory.c \
						freebsd/sys/dev/acpica/Osd/OsdSchedule.c \
						freebsd/sys/dev/acpica/Osd/OsdStream.c \
						freebsd/sys/dev/acpica/Osd/OsdSynch.c \
						freebsd/sys/dev/acpica/Osd/OsdTable.c

CSRCS_RELATIVE_FILES += freebsd/lib/libnetbsd/sys/arm/fdt/acpi_fdt.c \
						freebsd/lib/libnetbsd/sys/arm/acpi/cpu_acpi.c \
						freebsd/lib/libnetbsd/sys/dev/acpi/acpi.c \
						freebsd/lib/libnetbsd/sys/dev/acpi/acpi_util.c \
						freebsd/lib/libnetbsd/sys/dev/acpi/acpi_resource.c \
						freebsd/lib/libnetbsd/sys/dev/acpi/acpi_pcd.c \
						freebsd/lib/libnetbsd/sys/dev/acpi/acpi_pcc.c \
						freebsd/lib/libnetbsd/sys/dev/acpi/acpi_cppc.c \
						freebsd/lib/libnetbsd/sys/dev/acpi/acpi_tz.c \
						freebsd/lib/libnetbsd/sys/dev/acpi/acpi_power.c

CSRCS_RELATIVE_FILES += freebsd/sys/arm64/acpica/acpi_machdep.c \
						freebsd/sys/dev/acpica/acpi_package.c \
						freebsd/sys/dev/acpica/acpi_resource.c \
						freebsd/sys/dev/acpica/acpi.c

CSRCS_RELATIVE_FILES += freebsd/usr.sbin/acpi/acpidump/acpi.c \
						freebsd/usr.sbin/acpi/acpidump/acpidump.c

CSRCS_RELATIVE_FILES += drivers/phytium/phytium_wdt_acpi.c
endif