# Compiling for specific instance
.PHONY: all clean boot core0 core1 menuconfig_core0 menuconfig_core1 

core0:
	$(MAKE) -C ./apu_running

core1:
	$(MAKE) -C ./rpu_running

clean_core0:
	$(MAKE) -C ./apu_running clean

clean_core1:
	$(MAKE) -C ./rpu_running clean

boot_core0:
	$(MAKE) -C ./apu_running boot	

boot_core1:
	$(MAKE) -C ./rpu_running boot

config_libmetal_d2000_aarch64_core0:
	$(MAKE) -C ./apu_running load_d2000_aarch64

config_libmetal_d2000_aarch64_core1:
	$(MAKE) -C ./rpu_running load_d2000_aarch64

config_libmetal_d2000_aarch32_core0:
	$(MAKE) -C ./apu_running load_d2000_aarch32

config_libmetal_d2000_aarch32_core1:
	$(MAKE) -C ./rpu_running load_d2000_aarch32

config_libmetal_ft2004_aarch64_core0:
	$(MAKE) -C ./apu_running load_ft2004_aarch64

config_libmetal_ft2004_aarch64_core1:
	$(MAKE) -C ./rpu_running load_ft2004_aarch64

config_libmetal_ft2004_aarch32_core0:
	$(MAKE) -C ./apu_running load_ft2004_aarch32

config_libmetal_ft2004_aarch32_core1:
	$(MAKE) -C ./rpu_running load_ft2004_aarch32

config_libmetal_e2000d_aarch64_core0:
	$(MAKE) -C ./apu_running load_e2000d_aarch64

config_libmetal_e2000d_aarch64_core1:
	$(MAKE) -C ./rpu_running load_e2000d_aarch64

config_libmetal_e2000d_aarch32_core0:
	$(MAKE) -C ./apu_running load_e2000d_aarch32

config_libmetal_e2000d_aarch32_core1:
	$(MAKE) -C ./rpu_running load_e2000d_aarch32

config_libmetal_e2000q_aarch64_core0:
	$(MAKE) -C ./apu_running load_e2000q_aarch64

config_libmetal_e2000q_aarch64_core1:
	$(MAKE) -C ./rpu_running load_e2000q_aarch64

config_libmetal_e2000q_aarch32_core0:
	$(MAKE) -C ./apu_running load_e2000q_aarch32

config_libmetal_e2000q_aarch32_core1:
	$(MAKE) -C ./rpu_running load_e2000q_aarch32

menuconfig_core0:
	$(MAKE) -C ./apu_running menuconfig

menuconfig_core1:
	$(MAKE) -C ./rpu_running menuconfig

all: core0 core1
clean: clean_core0 clean_core1
boot: boot_core0 boot_core1
config_libmetal_d2000_aarch64: config_libmetal_d2000_aarch64_core0 config_libmetal_d2000_aarch64_core1
config_libmetal_d2000_aarch32: config_libmetal_d2000_aarch32_core0 config_libmetal_d2000_aarch32_core1
config_libmetal_ft2004_aarch64: config_libmetal_ft2004_aarch64_core0 config_libmetal_ft2004_aarch64_core1
config_libmetal_ft2004_aarch32: config_libmetal_ft2004_aarch32_core0 config_libmetal_ft2004_aarch32_core1
config_libmetal_e2000d_aarch64: config_libmetal_e2000d_aarch64_core0 config_libmetal_e2000d_aarch64_core1
config_libmetal_e2000d_aarch32: config_libmetal_e2000d_aarch32_core0 config_libmetal_e2000d_aarch32_core1
config_libmetal_e2000q_aarch64: config_libmetal_e2000q_aarch64_core0 config_libmetal_e2000q_aarch64_core1
config_libmetal_e2000q_aarch32: config_libmetal_e2000q_aarch32_core0 config_libmetal_e2000q_aarch32_core1
