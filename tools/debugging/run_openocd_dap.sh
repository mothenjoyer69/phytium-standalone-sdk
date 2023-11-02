#!/bin/sh

if [ "$(expr substr $(uname -s) 1 5)"=="Linux" ];then
        sudo $PHYTIUM_OPENOCD_PATH/bin/openocd \
                -f $PHYTIUM_OPENOCD_PATH/share/openocd/scripts/target/e2000d_cmsisdap_v1.cfg \
                -s $PHYTIUM_OPENOCD_PATH/share/openocd/scripts
fi
if [ "$(expr substr $(uname -s) 1 7)"=="MSYS_NT" ];then
        $PHYTIUM_OPENOCD_PATH/bin/openocd.exe \
                -f $PHYTIUM_OPENOCD_PATH/scripts/target/e2000d_cmsisdap_v1.cfg \
                -s $PHYTIUM_OPENOCD_PATH/scripts
fi