#include $(STANDALONE_DIR)/make/preconfig.mk

APP ?= $(CONFIG_TARGET_NAME)

QUIET ?=@
OPT_LEVEL ?=  $(CONFIG_GCC_OPTIMIZE_LEVEL)

# Other switches the user should not normally need to change:
ifdef CONFIG_TARGET_ARMV8_AARCH32 
	ARCH = armv8-a
endif

ifdef CONFIG_TARGET_ARMV8_AARCH64
	ARCH = armv8-a
endif

ifdef CONFIG_TARGET_ARMV7
	ARCH = armv7-a
endif


DEBUG_FLAGS = -g 

CPPFLAGS_EXTRA :=

ifndef STANDALONE_DIR
$(error error, please set STANDALONE_DIR first!!)
endif

ifeq ($(QUIET),@)
PROGRESS = @echo Compiling $<...
endif

ifdef CONFIG_TARGET_ARMV8_AARCH64
	ifdef CONFIG_USE_EXT_COMPILER
		CROSS_PATH  := $(CONFIG_EXT_COMPILER_PREFIX)
	else
		CROSS_PATH  := $(AARCH64_CROSS_PATH)
	endif
CROSS_COMPILE := $(CROSS_PATH)/bin/aarch64-none-elf-
endif

ifdef CONFIG_TARGET_ARMV8_AARCH32
	ifdef CONFIG_USE_EXT_COMPILER
		CROSS_PATH  := $(CONFIG_EXT_COMPILER_PREFIX)
	else
		CROSS_PATH  := $(AARCH32_CROSS_PATH)
	endif
CROSS_COMPILE := $(CROSS_PATH)/bin/arm-none-eabi-
endif

CC = $(CROSS_COMPILE)gcc
OC = $(CROSS_COMPILE)objcopy
OD = $(CROSS_COMPILE)objdump
LD = $(CROSS_COMPILE)ld

#OUTPUT_DIR ?= build # 输出目录
$(shell if [ ! -e $(OUTPUT_DIR) ];then mkdir -p $(OUTPUT_DIR); fi)

# 使用ld.o作为后缀，区分临时用的linkscript
PROJ_LD		:= $(OUTPUT_DIR)/linkscript.ld.o
TEMP_LD		:= $(OUTPUT_DIR)/linkscript.ld.c
			
define EOL =

endef

ifdef CONFIG_DUMMY_COMPILE
	DO_ECHO = @echo
else
	DO_ECHO = 
endif

RM_FILES = $(foreach file,$(1),	rm -f $(file)$(EOL))
RM_DIRS = $(foreach dir,$(1), rm -rf $(dir)$(EOL))

CFLAGS = $(DEFINES) $(INCLUDES) -DGUEST  -ffreestanding  -Wextra -Wno-implicit-fallthrough -std=gnu99 -g -O$(OPT_LEVEL) -lnosys #-Wall


CPPFLAGS = $(DEFINES) $(INCLUDES) $(CPPFLAGS_EXTRA) -DGUEST -fno-threadsafe-statics -ffreestanding  -Wextra -g -O$(OPT_LEVEL) -lnosys #-Wall
ASFLAGS = $(DEFINES) $(INCLUDES) $(DEBUG_FLAGS) -DGUEST  -ffreestanding  -Wextra -g -O$(OPT_LEVEL) -lnosys #-Wall

TARGET_ARCH = -march=$(ARCH)

# all include header files dir
INC_DIR		:= $(INC_DIR) $(USR_INC_DIR)
# all source files dir
SRC_DIR   	:= $(SRC_DIR) $(USR_SRC_DIR)

INCLUDES	:= $(patsubst %, -I %, $(INC_DIR))

# all output dirs under ./build
X_OUTPUT_DIRS := $(patsubst %, $(OUTPUT_DIR)/%, $(SRC_DIR))

# all source files *.c / *.S
APP_C_SRC	:=	$(foreach dir, $(SRC_DIR), $(wildcard $(dir)/*.c))
APP_S_SRC	:=	$(foreach dir, $(SRC_DIR), $(wildcard $(dir)/*.S))
APP_C_INC	:=  $(foreach dir, $(INC_DIR), $(wildcard $(dir)/*.h))

# source files exclude from building
APP_C_SRC	:=  $(filter-out $(EXCL_SRC), $(APP_C_SRC))
APP_S_SRC	:=  $(filter-out $(EXCL_SRC), $(APP_S_SRC))
APP_C_INC   :=  $(filter-out $(EXCL_INC), $(APP_C_INC))

# all object files *.o
APP_C_OBJ	:=  $(patsubst %, $(OUTPUT_DIR)/%, $(APP_C_SRC:.c=.o))
APP_S_OBJ	:=  $(patsubst %, $(OUTPUT_DIR)/%, $(APP_S_SRC:.S=.o))

# all depends files *.d
APP_C_DEP	:= $(APP_C_OBJ:.o=.d)
APP_S_DEP	:= $(APP_S_OBJ:.o=.d)

OBJ_FILES	:= $(APP_S_OBJ) $(APP_C_OBJ)
DEP_FILES   := $(APP_S_DEP) $(APP_C_DEP)

LIBPATH ?= 

CC_VERSION ?= 10.3.1


ifdef CONFIG_TARGET_ARMV8_AARCH32
	# support float and div, turn on by default for aarch64 -mfpu=crypto-neon-fp-armv8。
	ASFLAGS     := $(ASFLAGS) -mfpu=crypto-neon-fp-armv8  -ftree-vectorize -mfloat-abi=softfp -ffast-math -fsingle-precision-constant -march=$(ARCH)
	CFLAGS      := $(CFLAGS) -mfpu=crypto-neon-fp-armv8 -mfloat-abi=softfp -march=$(ARCH)
endif

# 使用外链的NewLibc
ifdef CONFIG_USE_NEW_LIBC
	ifdef CONFIG_TARGET_ARMV8_AARCH32
		LIBPATH := $(CROSS_PATH)/newlib/arm-none-eabi/newlib
		INC_DIR	:= $(INC_DIR)  $(CROSS_PATH)/newlib/newlib/libc/include
		LIB_OBJ_FILES += $(CROSS_PATH)/newlib/arm-none-eabi/newlib/libc.a  \
					 $(CROSS_PATH)/newlib/arm-none-eabi/newlib/libm.a  \
					 $(CROSS_PATH)/lib/gcc/arm-none-eabi/$(CC_VERSION)/libgcc.a	
	endif

	ifdef CONFIG_TARGET_ARMV8_AARCH64
		LIBPATH := $(CROSS_PATH)/newlib/aarch64-none-elf/newlib
		INC_DIR	:= $(INC_DIR)  $(CROSS_PATH)/newlib/newlib/libc/include
		LIB_OBJ_FILES += $(CROSS_PATH)/newlib/aarch64-none-elf/newlib/libc.a  \
				     $(CROSS_PATH)/newlib/aarch64-none-elf/newlib/libm.a  \
					 $(CROSS_PATH)/lib/gcc/aarch64-none-elf/$(CC_VERSION)/libgcc.a			
	endif

	LDFLAGS += -nostdlib -nostartfiles
	LDFLAGS += -lgcc  -L $(LIBPATH)	
endif

OBJ_FILES += $(LIB_OBJ_FILES)

# 不使用Libc库
ifdef CONFIG_USE_NOSTD_LIBC
	LDFLAGS += -nostdlib -nostartfiles
endif

.phony: all .linkscript clean
all: $(APP)

.linkscript:
# 如果用户指定了linkscript，跳过使用用户指定的linkscript
ifndef CONFIG_USER_DEFINED_LD
	@cp -f $(LDSNAME) $(TEMP_LD)
	@$(CC) -P -E $(TEMP_LD) -o $(PROJ_LD) -I $(PROJECT_DIR) $(INCLUDES)
	@rm -f $(TEMP_LD)
else
	PROJ_LD := $(EXT_LDSNAME) 
endif

$(APP): .path_info $(OBJ_FILES) .linkscript
	@echo "  LINK    $@.elf"
	@echo "  DUMP    $@.map"
	@$(CC) $(TARGET_ARCH) $(LDFLAGS) -T $(PROJ_LD) --output $@.elf -Wl,-Map=$@.map $(OBJ_FILES) -lm

ifdef CONFIG_OUTPUT_BINARY
	@echo "  COPY    $@.bin"
	@$(OC) -O binary $@.elf $@.bin 
endif	
	@$(OD) -D $@.elf > $@.asm
	@$(OD) -S $@.elf > $@.dis

ifdef CONFIG_TARGET_F2000_4
	@echo "  FT2000_4_BOARD COMPLIE"
endif

ifdef CONFIG_TARGET_D2000
	@echo "  D2000_BOARD COMPLIE"
endif

ifdef CONFIG_TARGET_E2000S
	@echo "  E2000S_BOARD COMPLIE"
endif

ifdef CONFIG_TARGET_E2000D
	@echo "  E2000D_BOARD COMPLIE"
endif

ifdef CONFIG_TARGET_E2000Q
	@echo "  E2000Q_BOARD COMPLIE"
endif

ifdef CONFIG_TARGET_ARMV8_AARCH32
	@echo "  AARCH32 CODE"
endif

ifdef CONFIG_TARGET_ARMV8_AARCH64
	@echo "  AARCH64 CODE"
endif

	@echo "  SUCCESS !!!"

$(X_OUTPUT_DIRS):
	@mkdir -p $@
	
# '-MM' tell gcc to generate makedepends
# '-MF' specifies a file to store the dependencies in
$(OUTPUT_DIR)/%.o : %.S | $(X_OUTPUT_DIRS)
ifdef CONFIG_AUTO_GENERATE_MK_DEP
	@$(CC) $(TARGET_ARCH) $(ASFLAGS) -MM -MF $(patsubst %.o,%.d,$@) -o $@ $<
endif
	@echo "  AS      $(subst $(STANDALONE_DIR),{SDK},$<)"
	@$(CC) -c $(TARGET_ARCH) $(ASFLAGS) -o $@ $<


$(OUTPUT_DIR)/%.o : %.c | $(X_OUTPUT_DIRS)
ifdef CONFIG_AUTO_GENERATE_MK_DEP
	@$(CC) $(TARGET_ARCH) $(CFLAGS) -MM -MF $(patsubst %.o,%.d,$@) -o $@ $<
endif
	@echo "  CC      $(subst $(STANDALONE_DIR),{SDK},$<)"
	@$(CC) -c $(TARGET_ARCH) $(CFLAGS) -c -o $@ $<

clean:
	@echo "  RM      $(OUTPUT_DIR)"
	@$(call RM_DIRS,$(OUTPUT_DIR))
	@echo "  RM      *.elf *.bin *.dis *.map *.asm"
	@$(call RM_FILES,*.elf)
	@$(call RM_FILES,*.bin)
	@$(call RM_FILES,*.dis)
	@$(call RM_FILES,*.map)
	@$(call RM_FILES,*.asm)

.path_info:
	@echo "  SDK     $(STANDALONE_DIR)"
	@echo "  TOOL    $(CROSS_PATH)"

help:
	@echo ' clean		-- Remove most generated files but keep the config'
	@echo ' all		-- Build all necessary images depending on configuration'
	@echo ' image		-- Build baremetal image and copy to upload folder'
	@echo ' menuconfig	-- Load sdkconfig and enter KConfig UI'
	@echo ' info		-- Dump neccessary information of build configuration'

# Make sure everything is rebuilt if this makefile is changed
$(OBJ_FILES) $(APP): makefile

ifdef CONFIG_AUTO_GENERATE_MK_DEP
# specify depends to .d
# -include means continue execute if include files not found
-include $(DEP_FILES)
endif