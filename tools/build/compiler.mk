
# To implement the above content, the higher-level makefile script needs to include the following variables:

# Kconfig define
# CONFIG_ARCH_NAME: The target architecture name, e.g. arm
# CONFIG_ARCH_EXECUTION_STATE: The target architecture's exception handler name, e.g. armv8
# makefile define
# SDK_DIR: The root directory path of the SDK
# BUILD_OUT_PATH: The build output directory path
# LIBS_NAME: The name of the generated static library file
# CSRCS_FILES: The list of C language source code files
# ASRCS_FLIES: The list of assembly language source code files
# arch/cpu architecture
# CC: The C compiler
# AR: The static library archiver program
# BUILD_INC_PATH_DIR: SDK include path


# Include necessary makefiles for building bare-metal projects
include $(SDK_DIR)/tools/build/baremetal_include.mk
include $(SDK_DIR)/arch/$(subst ",,$(CONFIG_ARCH_NAME)/$(CONFIG_ARCH_EXECUTION_STATE))/arch_compiler.mk


# Set the current directory to the current working directory, or the directory containing the Makefile
CURRENT_DIR ?=  $(shell pwd)/
# Set the build subdirectory path to the current directory
BUILD_SUBDIRECTORY_PATH ?= 
# Define the build path as the build output path with the build subdirectory path appended to it
BUILD_PATH := $(BUILD_OUT_PATH)/$(BUILD_SUBDIRECTORY_PATH)

# Define the library name as the output path and library name
LIBS = $(BUILD_OUT_PATH)/$(LIBS_NAME) 

ifdef CONFIG_CHECK_DEPS

all: $(LIBS) depend

$(OBJS): depend

else
all: $(LIBS)
endif

RELATIVE_PATH := $(abspath $(SDK_DIR))

CSRCS_FILES := $(addprefix $(CURRENT_DIR),$(CSRCS_FILES))
ASRCS_FLIES := $(addprefix $(CURRENT_DIR),$(ASRCS_FLIES))
ifeq ($(CONFIG_ENABLE_CXX),y)
CXXSRCS_FILES := $(addprefix $(CURRENT_DIR),$(CXXSRCS_FILES))
endif

INCLUDE_PATH  += $(patsubst %, -I %, $(BUILD_INC_PATH_DIR))

CFILES := $(filter %.c, $(CSRCS_FILES))
AFILES := $(filter %.S, $(ASRCS_FLIES))
ifeq ($(CONFIG_ENABLE_CXX),y)
CXXFILES := $(filter %.cpp, $(CXXSRCS_FILES))
CXXFILES += $(filter %.cc, $(CXXSRCS_FLIES))
endif

OBJS := $(addprefix $(BUILD_PATH)/, $(filter %.o, $(subst $(RELATIVE_PATH),,$(CSRCS_FILES:.c=.o) $(ASRCS_FLIES:.S=.o))))
ifeq ($(CONFIG_ENABLE_CXX),y)
OBJS += $(addprefix $(BUILD_PATH)/, $(filter %.o, $(subst $(RELATIVE_PATH),,$(CXXSRCS_FILES:.cpp=.o) $(CXXSRCS_FILES:.cc=.o))))
endif
DEPENDS_OBJS := $(addprefix $(BUILD_PATH)/, $(filter %.d, $(subst $(RELATIVE_PATH),,$(CSRCS_FILES:.c=.d) $(ASRCS_FLIES:.S=.d))))


CTARGET = ${2}/$(subst $(RELATIVE_PATH),,$(patsubst %.c,%.o,$(abspath ${1})))
ATARGET = ${2}/$(subst $(RELATIVE_PATH),,$(patsubst %.S,%.o,$(abspath ${1})))
ifeq ($(CONFIG_ENABLE_CXX),y)
CXXTARGET = ${2}/$(subst $(RELATIVE_PATH),,$(patsubst %.cpp,%.o,$(abspath ${1})))
endif

define COMPILE_C
$(call CTARGET, ${1}, $(BUILD_PATH)) : ${1}
	$(Q) mkdir -p $(BUILD_PATH)/$(subst $(RELATIVE_PATH),,$(dir ${1}))
	$(Q) $(CC) $(CFLAGS) $(INCLUDE_PATH) -c -o $(call CTARGET, ${1}, $(BUILD_PATH)) ${1}
endef

define COMPILE_AS
$(call ATARGET, ${1}, $(BUILD_PATH)) : ${1}
	$(Q) mkdir -p $(BUILD_PATH)/$(subst $(RELATIVE_PATH),,$(dir ${1}))
	$(Q) $(CC) $(AFLAGS) $(INCLUDE_PATH) -c -o $(call ATARGET, ${1}, $(BUILD_PATH)) ${1}
endef

define COMPILE_CXX
$(call CXXTARGET, ${1}, $(BUILD_PATH)) : ${1} 
	@mkdir -p $(BUILD_PATH)/$(subst $(RELATIVE_PATH),,$(dir ${1}))
	@echo "  CXX  ${1}"
	@$(CXX) $(CXXFLAGS) $(INCLUDE_PATH) -c -o $(call CXXTARGET, ${1}, $(BUILD_PATH)) ${1}
endef

$(foreach cfile, $(CFILES), $(eval $(call COMPILE_C, $(cfile))))
$(foreach afile, $(AFILES), $(eval $(call COMPILE_AS, $(afile))))
ifeq ($(CONFIG_ENABLE_CXX),y)
$(foreach cxxfile, $(CXXFILES), $(eval $(call COMPILE_CXX, $(cxxfile))))
endif

$(LIBS): $(OBJS)
	$(Q) echo "  AR    $@"
	$(Q) rm -f $@
	$(Q) $(AR)  $@ $^


# precompiler

define CATFILE
	@ if [ -z "$(strip $(2))" ]; then echo '' > $(1); else cat $(2) > $1; fi
endef


CDEPS = ${2}/$(subst $(RELATIVE_PATH),,$(patsubst %.c,%.d,$(abspath ${1})))
ADEPS = ${2}/$(subst $(RELATIVE_PATH),,$(patsubst %.S,%.d,$(abspath ${1})))
ifeq ($(CONFIG_ENABLE_CXX),y)
CXXDEPS = ${2}/$(subst $(RELATIVE_PATH),,$(patsubst %.cpp,%.d,$(abspath ${1})))
endif

define DEP_C
$(call CDEPS, ${1}, $(BUILD_PATH)) : ${1} 
	$(Q) mkdir -p $(BUILD_PATH)/$(subst $(RELATIVE_PATH),,$(dir ${1}))
	$(Q) $(CC) $(CFLAGS) $(INCLUDE_PATH) -M -MG -MT $(call CTARGET, ${1}, $(BUILD_PATH)) -MF $(call CDEPS, ${1}, $(BUILD_PATH)) ${1}
endef


define DEP_A
$(call ADEPS, ${1}, $(BUILD_PATH)) : ${1} 
	$(Q) mkdir -p $(BUILD_PATH)/$(subst $(RELATIVE_PATH),,$(dir ${1}))
	$(Q) $(CC) $(CFLAGS) $(INCLUDE_PATH) -M -MG -MT $(call ATARGET, ${1}, $(BUILD_PATH)) -MF $(call ADEPS, ${1}, $(BUILD_PATH)) ${1}
endef

define DEP_CXX
$(call CXXDEPS, ${1}, $(BUILD_PATH)) : ${1} 
	@mkdir -p $(BUILD_PATH)/$(subst $(RELATIVE_PATH),,$(dir ${1}))
	@$(CXX) $(CXXFLAGS) $(INCLUDE_PATH) -M -MG -MT $(call CXXTARGET, ${1}, $(BUILD_PATH)) -MF $(call CXXDEPS, ${1}, $(BUILD_PATH)) ${1}
endef

$(foreach cfile, $(CFILES), $(eval $(call DEP_C, $(cfile))))
$(foreach afile, $(AFILES), $(eval $(call DEP_A, $(afile))))
ifeq ($(CONFIG_ENABLE_CXX),y)
$(foreach cxxfile, $(CXXFILES), $(eval $(call DEP_CXX, $(cxxfile))))
endif

depend: $(DEPENDS_OBJS)
	$(call CATFILE, $(BUILD_PATH)/Make.dep, $^)


# debug

DEBUG_OBJS := $(addprefix $(BUILD_PATH)/, $(filter %.dis, $(subst $(RELATIVE_PATH),,$(abspath $(CSRCS_FILES:.c=.dis) $(ASRCS_FLIES:.S=.dis)))))
ifeq ($(CONFIG_ENABLE_CXX),y)
DEBUG_OBJS += $(addprefix $(BUILD_PATH)/, $(filter %.dis, $(abspath $(CXXSRCS_FILES:.cpp=.dis) $(CXXSRCS_FILES:.cc=.dis))))
endif

CDIS = ${2}/$(subst $(RELATIVE_PATH),,$(patsubst %.c,%.dis,$(abspath ${1})))
ADIS = ${2}/$(subst $(RELATIVE_PATH),,$(patsubst %.S,%.dis,$(abspath ${1})))
ifeq ($(CONFIG_ENABLE_CXX),y)
CXXDIS = ${2}/$(subst $(RELATIVE_PATH),,$(patsubst %.cpp,%.dis,$(abspath ${1})))
CXXDIS += ${2}/$(subst $(RELATIVE_PATH),,$(patsubst %.cc,%.dis,$(abspath ${1})))
endif

define DEBUG_C
$(call CDIS, ${1}, $(BUILD_PATH)) : ${1} 
	$(Q) mkdir -p $(BUILD_PATH)/$(subst $(RELATIVE_PATH),,$(dir ${1}))
	$(Q) $(CC) $(CFLAGS) $(INCLUDE_PATH) -E -P -o $(call CDIS, ${1}, $(BUILD_PATH)) ${1}
endef

define DEBUG_A
$(call ADIS, ${1}, $(BUILD_PATH)) : ${1} 
	$(Q) mkdir -p $(BUILD_PATH)/$(subst $(RELATIVE_PATH),,$(dir ${1}))
	$(Q) $(CC) $(AFLAGS) $(INCLUDE_PATH) -E -P -o $(call ADIS, ${1}, $(BUILD_PATH)) ${1}
endef

define DEBUG_CXX
$(call CXXDIS, ${1}, $(BUILD_PATH)) : ${1} 
	@mkdir -p $(BUILD_PATH)/$(dir ${1})
	@$(CXX) $(CXXFLAGS) $(INCLUDE_PATH) -E -P -o $(call CXXDIS, ${1}, $(BUILD_PATH)) ${1}
endef

$(foreach cfile, $(CFILES), $(eval $(call DEBUG_C, $(cfile))))
$(foreach afile, $(AFILES), $(eval $(call DEBUG_A, $(afile))))
ifeq ($(CONFIG_ENABLE_CXX),y)
$(foreach cxxfile, $(CXXFILES), $(eval $(call DEBUG_CXX, $(cxxfile))))
endif

debug:  $(DEBUG_OBJS)


compiler_info:
	-@echo The dependent path during compilation :
	-$(foreach include, $(INCLUDE_PATH), @echo $(include) "\r\n")
	-@echo The C files path during compilation :
	-$(foreach cfiles, $(CSRCS_FILES), @echo $(cfiles) "\r\n")
	-@echo The CXX files path during compilation :
	-$(foreach cxx_files, $(CXXFILES), @echo $(cxx_files) "\r\n")
	-@echo CXXSRCS_FLIES: $(CXXSRCS_FLIES) 
	-@echo CFILES : $(CFLAGS)
	-@echo AFLAGS : $(AFLAGS)
	-@echo CXXFLAGS : $(CXXFLAGS)
	-@echo LDFLAGS : $(LDFLAGS)
	-@echo BUILD_PATH : $(BUILD_PATH)


	
-include: $($(BUILD_PATH)/Make.dep)


.PHONY: all depend debug
