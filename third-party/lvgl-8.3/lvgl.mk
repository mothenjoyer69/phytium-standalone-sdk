LVGL_PATH ?= ${shell pwd}/lvgl-8.3
THIRDP_CUR_DIR := $(STANDALONE_DIR)/third-party

	INC_DIR += $(THIRDP_CUR_DIR) \
				$(THIRDP_CUR_DIR)/lvgl-8.3\
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/core \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/draw \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/extra \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/font \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/hal \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/misc \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/draw/arm2d \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/draw/nxp \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/draw/sdl \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/draw/stm32_dma2d \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/draw/sw \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/draw/swm342_dma2d \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/layouts \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/libs \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/others \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/themes \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/layouts/flex \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/layouts/grid \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/bmp \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/ffmpeg \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/freetype \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/fsdrv \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/gif \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/png \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/qrcode \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/rlottie \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/sjgp \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/others/fragment \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/others/gridnav \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/others/ime \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/others/imgfont \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/others/monkey \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/others/msg \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/others/snapshot \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/themes/basic \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/themes/default \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/themes/mono \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/animimg \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/calendar \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/chart \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/colorwheel \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/imgbtn \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/btn \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/dropdown \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/slider \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/btnmatrix \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/keyboard \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/led \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/bar \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/label \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/roller \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/checkbox \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/list \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/menu \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/meter \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/lv_line\
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/textarea \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/arc \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/img \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/msgbox \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/switch \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/span \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/table \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/line \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/spinbox \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/spinner \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/tabview \
                  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/tileview \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/demos/benchmark/assets \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/demos/benchmark\
				  $(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/win \
				  $(THIRDP_CUR_DIR)/lvgl-8.3/demos/widgets/assets\
				  $(THIRDP_CUR_DIR)/lvgl-8.3/demos/widgets\
				  $(THIRDP_CUR_DIR)/lvgl-8.3/demos/stress

	
	SRC_DIR += $(THIRDP_CUR_DIR)/lvgl-8.3 \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/core \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/draw \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/extra \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/font \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/hal \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/misc \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/draw/arm2d \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/draw/nxp \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/draw/sdl \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/draw/stm32_dma2d \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/draw/sw \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/draw/swm342_dma2d \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/layouts \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/libs \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/others \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/themes \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/layouts/flex \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/layouts/grid \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/bmp \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/ffmpeg \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/freetype \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/fsdrv \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/gif \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/png \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/qrcode \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/rlottie \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/libs/sjgp \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/others/fragment \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/others/gridnav \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/others/ime \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/others/imgfont \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/others/monkey \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/others/msg \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/others/snapshot \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/themes/basic \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/themes/default \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/themes/mono \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/animimg \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/calendar \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/chart \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/colorwheel \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/imgbtn \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/btn \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/slider \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/btnmatrix \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/keyboard \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/led \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/table \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/bar \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/switch \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/dropdown \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/list \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/label \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/arc \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/line \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/roller \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/menu \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/meter \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/msgbox \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/span \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/img \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/spinbox \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/lv_line.\
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/spinner \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/tabview \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/textarea \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/checkbox \
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/tileview \
				$(THIRDP_CUR_DIR)/lvgl-8.3/demos/benchmark/assets \
				$(THIRDP_CUR_DIR)/lvgl-8.3/demos/benchmark\
				$(THIRDP_CUR_DIR)/lvgl-8.3/src/widgets/win \
				$(THIRDP_CUR_DIR)/lvgl-8.3/demos/widgets/assets\
				$(THIRDP_CUR_DIR)/lvgl-8.3/demos/widgets\
				$(THIRDP_CUR_DIR)/lvgl-8.3/demos/stress

				  

ifdef CONFIG_USE_BAREMETAL

INC_DIR += $(THIRDP_CUR_DIR)/lvgl-8.3/port\
           $(THIRDP_CUR_DIR)/lvgl-8.3/port/lv_port_demo

SRC_DIR += $(THIRDP_CUR_DIR)/lvgl-8.3/port \
           $(THIRDP_CUR_DIR)/lvgl-8.3/port/lv_port_demo

endif #CONFIG_USE_BAREMETAL

