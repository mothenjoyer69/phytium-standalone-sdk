ifdef CONFIG_ENABLE_FDCDP_LIB
endif

ifdef CONFIG_ENABLE_FDC_DP
DRIVERS_CSRCS += fdcdp_intr.c \
				fdcdp.c \
				fdcdp_multi_display.c \
				fdcdp_audio.c 


DRIVERS_CSRCS += Dp/fdp.c \
				Dp/fdp_aux.c \
				Dp/fdp_g.c \
				Dp/fdp_hw.c \
				Dp/fdp_phy.c \
				Dp/fdp_sinit.c 


DRIVERS_CSRCS += Dc/fdc.c \
					Dc/fdc_common_hw.c \
					Dc/fdc_g.c \
					Dc/fdc_hw.c \
					Dc/fdc_sinit.c

endif

