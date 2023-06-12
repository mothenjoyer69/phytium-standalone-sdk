

SOC_TYPE_NAME := $(subst ",,$(CONFIG_TARGET_TYPE_NAME))

SOC_CSRCS += fparameters.c \
				$(SOC_TYPE_NAME)/fiopad_config.c \
				fiopad_comm.c
