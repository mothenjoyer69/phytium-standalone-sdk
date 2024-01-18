
# The port

- port文件夹为sdk第三方库移植文件夹，包括以下几个部分：

genhdr:sdk例程中可使用的模块和函数，包含module和object相关，具体可查看qstrdefs.generated.h
_frozen_mpy.c:（由 mpy-tool.py 生成）,有自己的 QSTR 生成和池
mpconfigport.h:配置文件，相对应可使用的模块
mphalport.h:包括一些基本硬件相关函数的定义
mpy_main.c:micropython启动跳转入口
mpy_uart.c:与串口交互
mpy_uart.h:uart相关定义
