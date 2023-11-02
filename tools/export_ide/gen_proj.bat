@rem Copyright : (C) 2023 Phytium Information Technology, Inc. 
@rem All Rights Reserved.
@rem  
@rem 批量转换SKD工程为PhyStudio工程

@echo off
setlocal enabledelayedexpansion
cd  %~dp0
set current=%CD%
set make_path=%current%\..\..\..\phytium-rtos-dev-tools\xpack-windows-build-tools-4.3.0-1\bin
set PYTHON=%current%\..\..\..\phytium-rtos-dev-tools\Python38\python
set PATH=%PATH%;%make_path%
set IDE_EXPORT=y
set "root_dir=../../example"

set "paths[0]=%root_dir%/network/lwip_iperf"
set "paths[1]=%root_dir%/network/lwip_startup"
set "paths[2]=%root_dir%/peripherals/adc"
set "paths[3]=%root_dir%/peripherals/i2c"
set "paths[4]=%root_dir%/peripherals/serial"
set "paths[5]=%root_dir%/peripherals/can/can"
set "paths[6]=%root_dir%/peripherals/can/canfd"
set "paths[7]=%root_dir%/peripherals/dma/gdma"
set "paths[8]=%root_dir%/peripherals/ipc/semaphore"
set "paths[9]=%root_dir%/peripherals/timer/timer"
set "paths[10]=%root_dir%/peripherals/sata/sata_controller"
set "paths[11]=%root_dir%/peripherals/sata/sata_pcie"
set "paths[12]=%root_dir%/storage/sfud"
set "paths[13]=%root_dir%/storage/memory_pool_test"
set "paths[14]=%root_dir%/system/atomic"
set "paths[15]=%root_dir%/system/letter_shell_test"
set "paths[16]=%root_dir%/system/scmi_mhu"
set "paths[17]=%root_dir%/system/cxx/get-start"
set "paths[18]=%root_dir%/template"


rem 迭代数组元素
for /l %%i in (0,1,19) do (
 
  set "makefile_path=!paths[%%i]!\makefile"
  set "sdkconfig_path=!paths[%%i]!\sdkconfig"

  if exist "!makefile_path!" (
   
	 if exist "!sdkconfig_path!" (
          echo Entering folder: !paths[%%i]!
          pushd "!paths[%%i]!"
		  make clean
          make eclipse_proj_link
          popd

		)
		
  ) 
)

goto :eof

