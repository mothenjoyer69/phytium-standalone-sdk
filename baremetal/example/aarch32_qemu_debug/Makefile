export PROJECT_DIR ?= .

# prepare output dir and start make
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk

GDB ?= $(CONFIG_SDK_TOOL_PREFIX)gdb
QEMU_EMULATOR ?= qemu-system-arm
QEMU_MACHINE  ?= vexpress-a9
QEMU_MEMORY   ?= 1024M

.phony: rebuild run step quit attach
rebuild:
	make clean
	make

run:
	$(QEMU_EMULATOR) -machine $(QEMU_MACHINE) -m $(QEMU_MEMORY) \
		-serial stdio -kernel $(CONFIG_TARGET_NAME).elf

step:
	$(QEMU_EMULATOR) -machine $(QEMU_MACHINE) -m $(QEMU_MEMORY) \
		-serial stdio -kernel $(CONFIG_TARGET_NAME).elf -S -s

quit:
	$(STANDALONE_SDK_ROOT)/scripts/kill_qemu_instance.sh 

attach:
	$(GDB) $(CONFIG_TARGET_NAME).elf