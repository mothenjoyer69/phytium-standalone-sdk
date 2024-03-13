# I3C Example

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

I3C DS1339 RTC测试例程 (i3c_ds1339_rtc_example.c)
- 初始化I3C相关配置，因DS1339仅支持I2C协议，需调用手动设备初始化函数进行配置，传输速度配置为400kHz
- 开启CMDD_EMP中断
- 向RTC写入初始时间，初始时间设置为 2023-7-13 week:4 10:38:0
- 每隔1s读取RTC时间，观测日期是否正确，以及秒数变化，观测中断是否正确触发
- 关闭中断，去初始化I3C控制器

I3C AT24C04 EEPROM测试例程 (i3c_at24c04_eeprom_example.c)
- 初始化I3C相关配置，因AT24C04仅支持I2C协议，需调用手动设备初始化函数进行配置，传输速度配置为400kHz
- 开启CMDD_EMP中断
- 向EEPROM,0x0偏移地址写入0x0-0xf
- 写入结束后，读取EEPROM 0x0偏移地址16字节数据
- 对比读写数据是否一致
- 关闭中断，去初始化I3C控制器

I3C ISM6DSO测试例程 (i3c_ism6dso_example.c)
- 初始化I3C相关配置，发送ENTDAA CCC指令，进行动态地址分配，传输速度配置为6MHz
- 动态地址分配结束后，获取分配好的动态地址，并打印
- 使用动态地址向ISM6DSO,0x02偏移地址写入
- 使用动态地址读取ISM6DSO,0x02偏移地址数据，判断是否被成功写入
- 以上两部循环操作50次，写入数据为0x0-0x31
- 去初始化I3C控制器


## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要以下硬件，

- PD2308 Demo板
- 串口线和串口上位机
- ISM6DSO 陀螺仪

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

- I3C1 在开发板对应引脚为J36
![i3c_pin](./fig/i3c_pin.png)

- 将ISM6DSO陀螺仪与其连接即可
![i3c_ism6dso](./fig/i3c_ism6dso.png)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

使能例程所需的配置
- Letter Shell组件，依赖 USE_LETTER_SHELL
- I3C组件，依赖CONFIG_USE_FI3C
- GIC组件，依赖CONFIG_ENABLE_GICV3

对应的配置项是，
- Use FI3C
- Use Generic Interrupt Controller v3

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make all 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make image   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make list_kconfig 当前工程支持哪些配置文件
    5. make load_kconfig LOAD_CONFIG_NAME=<kconfig configuration files>  将预设配置加载至工程中
    6. make menuconfig   配置目录下的参数变量
    7. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

[参考 SDK 使用说明](https://gitee.com/phytium_embedded/phytium-standalone-sdk/blob/release/doc/reference/usr/usage.md)

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

#### 2.4.1 I3C DS1339 RTC测试例程
```
$ i3c rtc
```
![rtc_test](./fig/rtc_test.png)


#### 2.4.2 I3C AT24C04 EEPROM测试例程
```
$ i3c eeprom
```
![eeprom_test](./fig/eeprom_test.png)


#### 2.4.3 I3C ISM6DSO测试例程
```
$ i3c ism6dso
```
![ism6dso_test](./fig/ism6dso_test.png)


## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />



