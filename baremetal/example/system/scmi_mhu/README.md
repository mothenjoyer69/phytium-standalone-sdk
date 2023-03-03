# scmi_mhu

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

- 本例程示范了baremetal环境中的scmi_mhu功能使用。

- 本例程目前支持的scmi协议包base protocol和sensor protocol两种。

- 本例程使用的驱动说明路径：[scmi_mhu](../../../../doc/reference/driver/fscmi_mhu.md)

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

- 本例程在E2000上测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程支持的硬件平台包括

- E2000D 和 E2000Q

对应的配置项是，

- CONFIG_TARGET_E2000D
- CONFIG_TARGET_E2000Q

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

#### 2.2.1 选择目标平台

- 以 E2000D 板为例

#### 2.2.2 选择特定配置

使能以下配置

- CONFIG_USE_SCMI_MHU，使能SCMI_MHU驱动组件
- CONFIG_USE_LETTER_SHELL，选择串口shell测试

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
    5. make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
    4. make load_e2000q_aarch64  将预设64bit e2000q 下的配置加载至工程中
    5. make load_e2000q_aarch32  将预设32bit e2000q 下的配置加载至工程中
    6. make menuconfig   配置目录下的参数变量
    7. make build_all    编译目录下的项目工程
    8. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令,进行相关操作


### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 在host侧完成配置

>配置成e2000d，对于其它平台，使用对应的默认配置，如e2000q `make load_e2000q_aarch32`

```
$ make load_e2000d_aarch32 
```

- 在host侧完成配置，选择使用scmi_mhu模块。

```
$ make menuconfig
```

![scmi_mhu配置](./fig/scmi_mhu.png "scmi_mhu.png")

- 在host侧完成构建

```
$ make clean boot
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

#### 2.4.1 scmi功能

- 命令详细说明请输入 ` scmi `

- scmi 运行测试 打印出scmi支持信息，CPU温度，以及调频。

```
$ scmi auto
```

![scmi开启计时](./fig/scmi_auto.png "scmi_auto.png")

- 如果需要查看详细信息，可以打开调试模式到INFO

![scmi开启计时](./fig/scmi_menu.png "scmi_auto.png")

- 运行命令

```
$ scmi auto
```

![scmi开启计时](./fig/scmi_info.png "scmi_auto.png")

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br/>


## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- v0.1.0  初次合入scmi_mhu
