include ./sdkconfig
# 指定工程项目根目录为当前（只能指定一个目录）
export PROJECT_DIR 	?= .
# 用户添加的源文件夹和头文件夹（可以指定多个）
export USR_SRC_DIR  ?= . \
					   ./src
export USR_INC_DIR  ?= . \
					   ./inc

ifdef CONFIG_TARGET_F2000_4
EXCL_SRC += $(PROJECT_DIR)/src/serial_mio_example.c
EXCL_SRC += $(PROJECT_DIR)/src/serial_ddma_example.c
EXCL_SRC += $(PROJECT_DIR)/src/serial_ddma_mio_example.c
EXCL_SRC += $(PROJECT_DIR)/src/serial_ddma_flow_example.c
EXCL_INC += $(PROJECT_DIR)/inc/serial_mio_example.h
EXCL_INC += $(PROJECT_DIR)/inc/serial_ddma_example.h
EXCL_INC += $(PROJECT_DIR)/inc/serial_ddma_mio_example.h
EXCL_INC += $(PROJECT_DIR)/inc/serial_ddma_flow_example.h
endif

ifdef CONFIG_TARGET_D2000
EXCL_SRC += $(PROJECT_DIR)/src/serial_mio_example.c
EXCL_SRC += $(PROJECT_DIR)/src/serial_ddma_example.c
EXCL_SRC += $(PROJECT_DIR)/src/serial_ddma_mio_example.c
EXCL_SRC += $(PROJECT_DIR)/src/serial_ddma_flow_example.c
EXCL_INC += $(PROJECT_DIR)/inc/serial_mio_example.h
EXCL_INC += $(PROJECT_DIR)/inc/serial_ddma_example.h
EXCL_INC += $(PROJECT_DIR)/inc/serial_ddma_mio_example.h
EXCL_INC += $(PROJECT_DIR)/inc/serial_ddma_flow_example.h
endif
# 设置启动镜像名
USER_BOOT_IMAGE      ?= baremetal

# 指定编译项目使用的makefile
include $(STANDALONE_SDK_ROOT)/make/build_baremetal.mk
