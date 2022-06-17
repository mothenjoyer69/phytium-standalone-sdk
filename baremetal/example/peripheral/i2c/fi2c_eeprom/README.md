# I2C EEPROM 读写测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程实现了I2C主机读写板载EEPROM，主机侧是FT2000/4或D2000的I2C0，从机为一枚EEPROM(AT24C02/04)，其中地址高4位为0x5(default)，地址低4位则由引脚和芯片型号定义，主机负责检测EEPROM，建立连接，发起读写请求，完成数据交互。
![eeprom类型](./fig/at_eeprom.png)
## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

- 本example在FT2000/4上测试通过
- 本example在D2000上测试通过
您可以参考以下方法配置本例程所需要的硬件和软件环境，

### 2.1 硬件配置方法
```
make menuconfig
```
![eeprom_select](./fig/config_eeprom.png)
#### 2.1.2 硬件需求
本example需要一下硬件
- FT2000/4 开发板, I2C0板载连接EEPROM的位置,型号AT24C02
![硬件说明](./fig/board.png)
- D2000 开发板,I2C0板载连接EEPROM的位置,型号AT24C04
![D2000EEPROM](./fig/D2000eeprom.png)

- 不需要额外的管脚连线
- 调试时可以用逻辑分析仪连接I2C0 的 SCL和SDA引脚，检测I2C信号


><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

- 使能I2C `CONFIG_USE_I2C`， 然后选择FI2C驱动 `CONFIG_USE_FI2C`

![select_i2c](./fig/select_i2c.png)

- 使能IOMUX `CONFIG_USE_IOMUX`, 然后选择FIOMUX驱动 `CONFIG_ENABLE_FIOMUX`

- 使能Letter Shell `CONFIG_USE_LETTER_SHELL`

![select_ls](./fig/select_ls.png)

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
    5. make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
    6. make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
    7. make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
    8. make menuconfig   配置目录下的参数变量
    9. make build_all    编译目录下的项目工程
    10. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令


### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 切换到目标平台，`make load_ft2004_aarch32`

- 完成编译构建，将编译出来的镜像复制到Tftp目录下，`make`

- 在FT2000/4侧的u-boot命令行输入以下命令，下载镜像
```
setenv ipaddr 192.168.4.20
setenv serverip 192.168.4.50 
setenv gatewayip 192.168.4.1 
tftpboot 0x90100000 baremetal.elf
bootelf -p 0x90100000
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

- 开发板加载镜像启动后，可以通过Letter Shell进行下列实验，

### 检测eeprom

- 从0x57位置检测到eeprom，初始化为标准模式（默认）
```
fi2ceeprom probe
```
![probe](./fig/probe.png)

- 向eeprom写入一段数据,
```
fi2ceeprom write poll 0x10 "write whatever u want to offset 0x10"
```
![write](./fig/write_poll.png)

or
```
fi2ceeprom write intr 0x10 "write whatever u want to offset 0x10"
```
![write](./fig/write_intr.png)

- 读取eeprom中刚刚写入的数据, 
```
fi2ceeprom read poll 0x10 24
```
![read](./fig/read_poll.png)

or
```
fi2ceeprom read intr 0x10 24
```
![read](./fig/read_intr.png)

```
fi2ceeprom deinit
```
- 使用快速模式读写eeprom,
```
fi2ceeprom probe fast
fi2ceeprom write poll 0x10 "0123456789"
fi2ceeprom read poll 0x10 10
fi2ceeprom write poll 0x10 "9876543210"
fi2ceeprom read poll 0x10 10
fi2ceeprom deinit
```
![fast speed](./fig/fast_speed_poll.png)

or
```
fi2ceeprom probe fast
fi2ceeprom write intr 0x10 "0123456789"
fi2ceeprom read intr 0x10 10
fi2ceeprom write intr 0x10 "9876543210"
fi2ceeprom read intr 0x10 10
fi2ceeprom deinit
```
![fast speed](./fig/fast_speed_intr.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

Q: 读写eeprom时显示超时

A：确认开发板是否在0x57位置存在EEPROM，可以通过`i2cdetect`等第三方工具进行检测，确认I2C从设备是否存在，从设备地址是多少，具体方法参考fi2c_slave例程

Q：I2C引脚没有引出

A：部分开发板的I2C可能复用做其它功能，不支持以上测试

Q：读写AT24C02与AT24C04的区别

A：例程中，我们采用兼容的地址方式，地址都是设置的0X57，所以读取AT24C04时，实际操作的地址空间为256~511.

Q：eeprom操作方式：中断与poll的方式切换

A：eeprom example中，我们读写分别提供了FI2cEepromWriteIntr与FI2cEepromWritePoll，FI2cEepromReadIntr与FI2cEepromReadPoll，可以在具体需求时候进行调用。
## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- 2021-10-28 ：v0.1.8 添加example

- 2022-04-22 : v0.1.17 修改poll模式操作，新增中断模式操作
