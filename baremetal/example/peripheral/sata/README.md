# SATA读写测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

串口硬盘SATA(Serial ATA)与以往的并口硬盘PATA(Parallel ATA)相比，数据传输速度更加快捷，并支持热插拔；
SATA总线使用嵌入式时钟信号，具备了更强的纠错能力，能对传输指令进行检查，如果发现错误会自动矫正，提高了数据传输的可靠性；

高级主机控制器接口(AHCI)是一种接口规范，允许存储驱动程序启用高级串行ATA(SATA)功能，如 本机命令队列 和 热交换。
它允许软件与SATA存储设备沟通的硬件机制，可让SATA存储设备激活高级SATA功能，例如原生指令队列及热插拔。
AHCI详细定义一个存储器架构规范给予硬件制造商，规范如何在系统存储器与SATA存储设备间传输数据，

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程在FT2000_4/D2000/E2000D平台测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境，
- FT2000_4/D2000/E2000D开发板
- 由于FT2000_4/D2000平台无Sata接口，需要使用Marvell 88SE9215芯片通过PCIE接口转接Sata，外接Sata硬盘，接入sata硬盘至转接板的CN1
- E2000D平台有Sata接口，可直接使用
- 本例程以E2000d demo板通过PCIE接口转接Sata为例

![hardware](./fig/hardware.png)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

使能例程所需的配置
- Letter Shell组件，依赖 USE_LETTER_SHELL
- PCIE组件，作为转接接口，依赖USE_PCIE
- SATA组件，依赖 USE_SATA

本例子已经提供好具体的编译指令，以下进行介绍：
- make 将目录下的工程进行编译
- make clean  将目录下的工程进行清理
- make boot   将目录下的工程进行编译，并将生成的elf 复制到目标地址
- make load_d2000_aarch64  将预设64bit d2000 下的配置加载至工程中
- make load_d2000_aarch32  将预设32bit d2000 下的配置加载至工程中
- make load_ft2004_aarch64  将预设64bit ft2004 下的配置加载至工程中
- make load_ft2004_aarch32  将预设32bit ft2004 下的配置加载至工程中
- make load_e2000d_aarch64  将预设64bit e2000d 下的配置加载至工程中
- make load_e2000d_aarch32  将预设32bit e2000d 下的配置加载至工程中
- make load_e2000q_aarch64  将预设64bit e2000q 下的配置加载至工程中
- make load_e2000q_aarch32  将预设32bit e2000q 下的配置加载至工程中
- make menuconfig   配置目录下的参数变量
- make backup_kconfig 将目录下的sdkconfig 备份到./configs下

具体使用方法为：
- 在当前目录下
- 执行以上指令
    
### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 选择目标平台和例程需要的配置，以e2000d demo板为例
```
make load_e2000d_aarch32
```

- 进行编译
```
make
```

- 将编译出的镜像放置到tftp目录下
```
make boot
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

### 2.4.1 查看sata命令

- 输入以下命令
```
$ psata
```

![cmd](./fig/sata_cmd.png)


### 2.4.2 检测sata在位，完成port上的sata初始化

```
$ psata probe
```

![probe](./fig/sata_probe.png)

### 2.4.3 sata的PIO读写

- 向sata的第100个block写入任意字符串
```
$ psata write 0 0 100 1 "psata read and write"

```
- 读取sata的第100个block
```
$ psata read 0 0 100 1
```

![read_write](./fig/read_write.png)


### 2.4.4 sata的FPDMA读写

- 向sata的第100个block写入任意字符串
```
$ psata fpdmaw 0 0 100 1 "psata fpdma read and write"

```
- 读取sata的第100个block
```
$ psata fpdmar 0 0 100 1
```

![fpdma_read_write](./fig/fpdma_read_write.png)

### 2.4.5 sata的自动读写

- 初始化sata，自动读写测试sata，此命令需在上电后直接执行，不能在上述命令执行完后再执行
```
$ psata auto
```

![auto](./fig/auto.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

- 如果使用的是FT2000_4/D2000开发板，接线和指令与上述一致

- 如果使用的是E2000开发板，还可以使用sata控制器，则调用fsata命令即可，注意demo板的ahci_host为1，如fsata read 1 0 100 1

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

V0.0.1 首次合入
V0.0.2 重构并适配e2000
V0.0.3 适配e2000 demo板