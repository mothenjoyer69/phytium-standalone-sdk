# watchdog timer

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

- 本例程示范了baremetal环境中的看门狗功能使用。

- 本例程目前支持的demo包括使用中断喂狗和不使用中断喂狗两种。

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

- 本例程在FT2000-4/D2000/E2000D上测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程支持的硬件平台包括

- FT2000-4/D2000/E2000D

对应的配置项是，

- CONFIG_TARGET_F2000_4
- CONFIG_TARGET_D2000
- CONFIG_TARGET_E2000D

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

#### 2.2.1 选择目标平台

- 以FT2000/4为例

#### 2.2.2 选择特定配置

使能以下配置

- CONFIG_ENABLE_FWDT，使能FWDT驱动组件
- CONFIG_USE_LETTER_SHELL，选择串口shell测试

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
    5. make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
    6. make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
    7. make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
    8. make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    9. make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    10. make menuconfig   配置目录下的参数变量
    11. make build_all    编译目录下的项目工程
    12. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令


### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 在host侧完成配置
>配置成FT2004，对于其它平台，使用对于的默认配置，如D2000 `make load_d2000_aarch32`
```
$ make load_ft2004_aarch32 
```

- 在host侧完成配置，选择是否使用定时器喂狗。
```
$ make menuconfig
```
![喂狗配置](./fig/fresh_config.png "fresh_config.png")

- 在host侧完成构建
```
$ make boot
```

#### 2.3.2 下载过程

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

#### 2.5 Probe

- 初始化wdt控制器，ft2004上有两个WDT，分别为WDT0和WDT1，以WDT0为例
```
$ wdt probe 0
```
![初始化wdt0](./fig/wdt_probe.png "wdt_probe.png")

#### 2.6 read identifier

- 读wdt的版本和编码信息
```
$ wdt version
```
![获取信息](./fig/wdt_version.png "wdt_version.png")

### 2.7 set timeout and start

- 设置超时时间，然后启动看门狗
```
$ wdt timeout 5
$ wdt start
```
![读写](./fig/timeout_start.png "timeout_start.png")

可以看到两次超时中断的时间间隔是5s;

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

- Q: 看门狗复位时间

- A: FWdtSetTimeout设置的时间为看门狗定时器的超时时间，需两次超时后系统才会复位，用户可根据自身需要设置超时时间。

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- v0.1.1  初次合入watchdog timer
- v0.1.2  re-construct watchdog timer

