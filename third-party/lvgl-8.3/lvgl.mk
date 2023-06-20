LVGL_PATH ?= ${shell pwd}/lvgl-8.3
LVGL_CUR_DIR := $(STANDALONE_DIR)/third-party

	INC_DIR += $(LVGL_CUR_DIR) \
				$(LVGL_CUR_DIR)/lvgl-8.3\
                  $(LVGL_CUR_DIR)/lvgl-8.3/src \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/core \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/draw \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/extra \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/font \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/hal \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/misc \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/draw/arm2d \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/draw/nxp \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/draw/sdl \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/draw/stm32_dma2d \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/draw/sw \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/draw/swm342_dma2d \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/layouts \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/libs \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/others \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/themes \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/layouts/flex \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/layouts/grid \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/libs/bmp \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/libs/ffmpeg \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/libs/freetype \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/libs/fsdrv \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/libs/gif \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/libs/png \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/libs/qrcode \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/libs/rlottie \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/libs/sjgp \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/others/fragment \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/others/gridnav \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/others/ime \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/others/imgfont \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/others/monkey \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/others/msg \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/others/snapshot \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/themes/basic \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/themes/default \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/themes/mono \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/animimg \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/calendar \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/chart \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/colorwheel \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/imgbtn \
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/btn \
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/dropdown \
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/slider \
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/btnmatrix \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/keyboard \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/led \
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/bar \
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/label \
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/roller \
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/checkbox \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/list \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/menu \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/meter \
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/lv_line\
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/textarea \
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/arc \
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/img \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/msgbox \
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/switch \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/span \
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/table \
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/line \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/spinbox \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/spinner \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/tabview \
                  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/tileview \
				  $(LVGL_CUR_DIR)/lvgl-8.3/demos/benchmark/assets \
				  $(LVGL_CUR_DIR)/lvgl-8.3/demos/benchmark\
				  $(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/win \
				  $(LVGL_CUR_DIR)/lvgl-8.3/demos/widgets/assets\
				  $(LVGL_CUR_DIR)/lvgl-8.3/demos/widgets\
				  $(LVGL_CUR_DIR)/lvgl-8.3/demos/stress

	
	SRC_DIR += $(LVGL_CUR_DIR)/lvgl-8.3 \
				$(LVGL_CUR_DIR)/lvgl-8.3/src \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/core \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/draw \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/extra \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/font \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/hal \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/misc \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/draw/arm2d \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/draw/nxp \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/draw/sdl \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/draw/stm32_dma2d \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/draw/sw \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/draw/swm342_dma2d \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/layouts \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/libs \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/others \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/themes \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/layouts/flex \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/layouts/grid \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/libs/bmp \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/libs/ffmpeg \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/libs/freetype \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/libs/fsdrv \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/libs/gif \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/libs/png \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/libs/qrcode \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/libs/rlottie \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/libs/sjgp \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/others/fragment \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/others/gridnav \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/others/ime \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/others/imgfont \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/others/monkey \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/others/msg \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/others/snapshot \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/themes/basic \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/themes/default \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/themes/mono \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/animimg \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/calendar \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/chart \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/colorwheel \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/imgbtn \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/btn \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/slider \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/btnmatrix \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/keyboard \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/led \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/table \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/bar \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/switch \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/dropdown \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/list \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/label \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/arc \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/line \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/roller \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/menu \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/meter \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/msgbox \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/span \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/img \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/spinbox \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/lv_line.\
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/spinner \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/tabview \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/textarea \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/checkbox \
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/tileview \
				$(LVGL_CUR_DIR)/lvgl-8.3/demos/benchmark/assets \
				$(LVGL_CUR_DIR)/lvgl-8.3/demos/benchmark\
				$(LVGL_CUR_DIR)/lvgl-8.3/src/widgets/win \
				$(LVGL_CUR_DIR)/lvgl-8.3/demos/widgets/assets\
				$(LVGL_CUR_DIR)/lvgl-8.3/demos/widgets\
				$(LVGL_CUR_DIR)/lvgl-8.3/demos/stress

				  

ifdef CONFIG_USE_BAREMETAL

INC_DIR += $(LVGL_CUR_DIR)/lvgl-8.3/port\
           $(LVGL_CUR_DIR)/lvgl-8.3/port/lv_port_demo

SRC_DIR += $(LVGL_CUR_DIR)/lvgl-8.3/port \
           $(LVGL_CUR_DIR)/lvgl-8.3/port/lv_port_demo

endif #CONFIG_USE_BAREMETAL

