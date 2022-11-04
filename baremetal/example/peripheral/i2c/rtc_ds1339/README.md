
# RTC Tick 测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程示范了baremetal环境中的RTC功能使用。

本例程目前支持的demo包括使用时间设置函数设置RTC初始时间，读取RTC时间的操作。

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要用到
- Phytium开发板（E2000系列）
- [Phytium Standalone SDK](https://gitee.com/phytium_embedded/phytium-standalone-sdk)

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />


本例程支持的硬件平台包括

![hardware](./pic/hw.png "hw.png")

- E2000 demo板测试 MIO9 #define DS_1339_MIO MIO_INSTANCE_9 方可使用

E2000D对应的配置项是：

- CONFIG_TARGET_E2000D

E2000S对应的配置项是：

- CONFIG_TARGET_E2000S

E2000Q对应的配置项是：

- CONFIG_TARGET_E2000Q

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程需要，

- 使能FI2C
- 使能Letter Shell
- 使能FMIO

对应的配置项是，

- Use FRTC
- Use FI2C
- Use FMIO
- Use Letter Shell

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_e2000q_aarch32  将预设32bit e2000q 下的配置加载至工程中
    5. make load_e2000q_aarch64  将预设64bit e2000q 下的配置加载至工程中
    6. make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    7. make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    8. make load_e2000s_aarch32  将预设32bit e2000s 下的配置加载至工程中
    9. make load_e2000s_aarch64  将预设64bit e2000s 下的配置加载至工程中
    10. make menuconfig   配置目录下的参数变量
    11. make build_all    编译目录下的项目工程
    12. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 在host侧完成配置
>配置成E2000Q，对于其它平台，使用对应的默认配置，如E2000Q 32位 `make load_e2000q_aarch32`
```
$ make load_e2004q_aarch32 
```

- 在host侧完成构建
```
$ make boot
```

- host侧设置重启host侧tftp服务器
```
sudo service tftpd-hpa restart
```

- 开发板侧使用bootelf命令跳转
```
setenv ipaddr 192.168.4.20  
setenv serverip 192.168.4.50 
setenv gatewayip 192.168.4.1 
tftpboot 0x90100000 baremetal.elf
bootelf -p 0x90100000
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

- 启动进入rtc测试，分为设置初始时间和不设置初始时间。

- 例程单条命令运行

```
rtcdstick auto
```

![一键运行](./pic/rtc_auto.png "rtc_auto.png")

- 软件中执行rtcdstick init指令操作, 初始化驱动设备。

![设置时间](./pic/rtc_init.png "rtc_init.png")

- 软件中执行rtcdstick set指令操作，在不增加后续参数的情况下,写入默认值

![设置时间](./pic/rtc_set_default.png "rtc_set_default.png")

- 软件中执行rtcdstick set指令操作，在增加后续参数的情况下,写入 年 月 日 星期 时 分 秒

![设置时间](./pic/rtc_set_time.png "rtc_set_time.png")

- 在执行上述设置RTC时间后, 执行rtcdstick get指令操作, 读取5次RTC时间, 此时时间为上次设置时间的正常运行值。

![读取时间](./pic/rtc_get.png "rtc_get.png")

-在有RTC电池的情况下，可以下电后重新上电，直接读取时间，查看掉电期间时间是否正常运行。

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.10  初次合入rtc
v0.1.20  新增一键运行