LVGL_PATH ?= ${shell pwd}/lvgl
THIRDP_CUR_DIR := $(STANDALONE_DIR)/third-party

CSRCS += $(shell find $(LVGL_PATH)/src -type f -name '*.c')
CSRCS += $(shell find $(LVGL_PATH)/demos -type f -name '*.c')
CSRCS += $(shell find $(LVGL_PATH)/examples -type f -name '*.c')
CFLAGS += "-I$(LVGL_PATH)"
ifdef CONFIG_USE_LVGL
	INC_DIR += $(THIRDP_CUR_DIR) \
				$(THIRDP_CUR_DIR)/lvgl\
				$(THIRDP_CUR_DIR)/lvgl/port \
                  $(THIRDP_CUR_DIR)/lvgl/src \
                  $(THIRDP_CUR_DIR)/lvgl/src/core \
                  $(THIRDP_CUR_DIR)/lvgl/src/draw \
                  $(THIRDP_CUR_DIR)/lvgl/src/extra \
                  $(THIRDP_CUR_DIR)/lvgl/src/font \
                  $(THIRDP_CUR_DIR)/lvgl/src/hal \
                  $(THIRDP_CUR_DIR)/lvgl/src/misc \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets \
                  $(THIRDP_CUR_DIR)/lvgl/src/draw/arm2d \
                  $(THIRDP_CUR_DIR)/lvgl/src/draw/nxp \
                  $(THIRDP_CUR_DIR)/lvgl/src/draw/sdl \
                  $(THIRDP_CUR_DIR)/lvgl/src/draw/stm32_dma2d \
                  $(THIRDP_CUR_DIR)/lvgl/src/draw/sw \
                  $(THIRDP_CUR_DIR)/lvgl/src/draw/swm342_dma2d \
                  $(THIRDP_CUR_DIR)/lvgl/src/layouts \
                  $(THIRDP_CUR_DIR)/lvgl/src/libs \
                  $(THIRDP_CUR_DIR)/lvgl/src/others \
                  $(THIRDP_CUR_DIR)/lvgl/src/themes \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets \
                  $(THIRDP_CUR_DIR)/lvgl/src/layouts/flex \
                  $(THIRDP_CUR_DIR)/lvgl/src/layouts/grid \
                  $(THIRDP_CUR_DIR)/lvgl/src/libs/bmp \
                  $(THIRDP_CUR_DIR)/lvgl/src/libs/ffmpeg \
                  $(THIRDP_CUR_DIR)/lvgl/src/libs/freetype \
                  $(THIRDP_CUR_DIR)/lvgl/src/libs/fsdrv \
                  $(THIRDP_CUR_DIR)/lvgl/src/libs/gif \
                  $(THIRDP_CUR_DIR)/lvgl/src/libs/png \
                  $(THIRDP_CUR_DIR)/lvgl/src/libs/qrcode \
                  $(THIRDP_CUR_DIR)/lvgl/src/libs/rlottie \
                  $(THIRDP_CUR_DIR)/lvgl/src/libs/sjgp \
                  $(THIRDP_CUR_DIR)/lvgl/src/others/fragment \
                  $(THIRDP_CUR_DIR)/lvgl/src/others/gridnav \
                  $(THIRDP_CUR_DIR)/lvgl/src/others/ime \
                  $(THIRDP_CUR_DIR)/lvgl/src/others/imgfont \
                  $(THIRDP_CUR_DIR)/lvgl/src/others/monkey \
                  $(THIRDP_CUR_DIR)/lvgl/src/others/msg \
                  $(THIRDP_CUR_DIR)/lvgl/src/others/snapshot \
                  $(THIRDP_CUR_DIR)/lvgl/src/themes/basic \
                  $(THIRDP_CUR_DIR)/lvgl/src/themes/default \
                  $(THIRDP_CUR_DIR)/lvgl/src/themes/mono \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/animimg \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/calendar \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/chart \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/colorwheel \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/imgbtn \
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/btn \
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/dropdown \
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/slider \
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/btnmatrix \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/keyboard \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/led \
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/bar \
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/label \
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/roller \
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/checkbox \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/list \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/menu \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/meter \
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/lv_line\
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/textarea \
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/arc \
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/img \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/msgbox \
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/switch \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/span \
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/table \
				  $(THIRDP_CUR_DIR)/lvgl/src/widgets/line \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/spinbox \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/spinner \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/tabview \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/tileview \
                  $(THIRDP_CUR_DIR)/lvgl/src/widgets/win \
				  $(THIRDP_CUR_DIR)/lvgl/demos/benchmark/assets\
                  $(THIRDP_CUR_DIR)/lvgl/demos/widgets/assets
	
	SRC_DIR += $(THIRDP_CUR_DIR)/lvgl \
				$(THIRDP_CUR_DIR)/lvgl/port \
				$(THIRDP_CUR_DIR)/lvgl/src \
				$(THIRDP_CUR_DIR)/lvgl/src/core \
				$(THIRDP_CUR_DIR)/lvgl/src/draw \
				$(THIRDP_CUR_DIR)/lvgl/src/extra \
				$(THIRDP_CUR_DIR)/lvgl/src/font \
				$(THIRDP_CUR_DIR)/lvgl/src/hal \
				$(THIRDP_CUR_DIR)/lvgl/src/misc \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets \
				$(THIRDP_CUR_DIR)/lvgl/src/draw/arm2d \
				$(THIRDP_CUR_DIR)/lvgl/src/draw/nxp \
				$(THIRDP_CUR_DIR)/lvgl/src/draw/sdl \
				$(THIRDP_CUR_DIR)/lvgl/src/draw/stm32_dma2d \
				$(THIRDP_CUR_DIR)/lvgl/src/draw/sw \
				$(THIRDP_CUR_DIR)/lvgl/src/draw/swm342_dma2d \
				$(THIRDP_CUR_DIR)/lvgl/src/layouts \
				$(THIRDP_CUR_DIR)/lvgl/src/libs \
				$(THIRDP_CUR_DIR)/lvgl/src/others \
				$(THIRDP_CUR_DIR)/lvgl/src/themes \
				$(THIRDP_CUR_DIR)/lvgl/src/layouts/flex \
				$(THIRDP_CUR_DIR)/lvgl/src/layouts/grid \
				$(THIRDP_CUR_DIR)/lvgl/src/libs/bmp \
				$(THIRDP_CUR_DIR)/lvgl/src/libs/ffmpeg \
				$(THIRDP_CUR_DIR)/lvgl/src/libs/freetype \
				$(THIRDP_CUR_DIR)/lvgl/src/libs/fsdrv \
				$(THIRDP_CUR_DIR)/lvgl/src/libs/gif \
				$(THIRDP_CUR_DIR)/lvgl/src/libs/png \
				$(THIRDP_CUR_DIR)/lvgl/src/libs/qrcode \
				$(THIRDP_CUR_DIR)/lvgl/src/libs/rlottie \
				$(THIRDP_CUR_DIR)/lvgl/src/libs/sjgp \
				$(THIRDP_CUR_DIR)/lvgl/src/others/fragment \
				$(THIRDP_CUR_DIR)/lvgl/src/others/gridnav \
				$(THIRDP_CUR_DIR)/lvgl/src/others/ime \
				$(THIRDP_CUR_DIR)/lvgl/src/others/imgfont \
				$(THIRDP_CUR_DIR)/lvgl/src/others/monkey \
				$(THIRDP_CUR_DIR)/lvgl/src/others/msg \
				$(THIRDP_CUR_DIR)/lvgl/src/others/snapshot \
				$(THIRDP_CUR_DIR)/lvgl/src/themes/basic \
				$(THIRDP_CUR_DIR)/lvgl/src/themes/default \
				$(THIRDP_CUR_DIR)/lvgl/src/themes/mono \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/animimg \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/calendar \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/chart \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/colorwheel \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/imgbtn \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/btn \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/slider \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/btnmatrix \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/keyboard \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/led \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/table \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/bar \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/switch \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/dropdown \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/list \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/label \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/arc \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/line \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/roller \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/menu \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/meter \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/msgbox \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/span \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/img \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/spinbox \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/lv_line.\
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/spinner \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/tabview \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/textarea \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/checkbox \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/tileview \
				 $(THIRDP_CUR_DIR)/lvgl/demos/benchmark/assets \
				$(THIRDP_CUR_DIR)/lvgl/src/widgets/win \
				  $(THIRDP_CUR_DIR)/lvgl/demos/widgets/assets
endif
