# SD 测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程示范了example中SD功能的使用:

- 此例程已在 E2000 Demo 板上完成测试
- 此例程已在 FT2000/4 与 D2000 板上完成测试

- TF卡兼容性表格：

    | 厂商 | 图片 | 最大容量 | 容量等级 | 总线标准 | Class |初始化测试 | 块读写测试
    | :----:| :----: | :----: | :----:| :----: | :----: | :----: | :----: | :----:
    | SAMSUNG | <img src="./figs/tf_card_samsung_16g.jpg" width = "40" height = "40"/> | 16GB | SDHC | USH-1 | | 通过 | 通过
    | SAMSUNG | <img src="./figs/tf_card_samsung_128g.jpg" width = "40" height = "40"/> | 128GB | SDXC | | | 通过 | 通过
    | Netac | <img src="./figs/tf_card_netac_32g.jpg" width = "40" height = "40"/> | 32GB | SDHC | | | 通过 | 通过
    | Netac | <img src="./figs/tf_card_netac_64g.jpg" width = "40" height = "40"/> | 64GB | SDXC | USH-1 | | 不通过 | 不通过
    | Netac | <img src="./figs/tf_card_netac_128g.jpg" width = "40" height = "40"/> | 128GB | SDXC | USH-1 | 10 | 通过 | 通过
    | SONY | <img src="./figs/tf_card_sony_16g.jpg" width = "40" height = "40"/> | 16GB | SDHC | USH-1 | 10 | 通过 | 通过
    | aigo | <img src="./figs/tf_card_aigo_32g.jpg" width = "40" height = "40"/> | 32GB | SDHC | USH-1 | | 通过 | 通过
    | SanDisk | <img src="./figs/tf_card_sandisk_128g.jpg" width = "40" height = "40"/> | 128GB | SDXC | USH-1 | | 通过 | 通过
    | Kingston | <img src="./figs/tf_card_kingston_32g.jpg" width = "40" height = "40"/> | 32GB | SDHC | USH-1 | | 通过 | 通过
    | Kingston | <img src="./figs/tf_card_kingston_256g.jpg" width = "40" height = "40"/> | 256GB | SDXC | USH-1 | | 通过 | 通过
    | 1.0某品牌 | <img src="./figs/tf_card_1_0_128m.jpg" width = "40" height = "40"/> | 128MB | SDSC | | | 通过 | 不通过

### 1.1 SD-1控制器TF卡识别测试例程 (sdio_tf_detect_example.c)
- E2000 集成 1 个安全数字/多媒体卡（SD/eMMC/SDIO）控制器，用于连接外部 SD、eMMC 器件及安全数字 IO(SDIO)器件。控制器符合SD3.0协议规范，接口兼容 eMMC5.0、SDIO2.0，支持 UHS-I 模式
- Device 时钟与驱动采样相位的调整由 clkdiv(0x8)与 clksrc(0x108)配合完成。lksrc(0x108)分频参数决定了控制器内部接口模块时钟频率，clkdiv(0x8)分频参数决定了 CARD 工作时钟频率
- 支持DMA与PIO传输模式
- 支持IRQ中断模式与POLL轮询模式
- 本测试的主要目的是测试SD-1（位于E2000板）控制器上TF卡能否识别并初始化成功

### 1.2 SD-1控制器TF卡读写测试例程 (sdio_tf_read_write_example.c)
- 本测试的主要目的是测试SD-1（位于E2000板）控制器上TF卡能否进行块读写

### 1.3 eMMC识别测试例程 (emmc_detect_example.c)
- E2000 Demo板板载了一张eMMC
- 本测试的主要目的是测试SD-1（位于E2000板）控制器上eMMC能否识别并初始化成功

### 1.4 eMMC读写测试例程 (emmc_read_write_example.c)
- 本测试的主要目的是测试eMMC能否进行块读写
  
### 1.5 SD-0控制器TF卡识别测试例程 (sdmmc_tf_detect_example.c)
D2000与FT2000/4 内置 SD 控制器（SDC），该控制器具有如下技术特征：
- 兼容 SD-2.0 版本（支持 SDSC\SDHC 类型卡
- 支持 SD 通信模式，不支持 SPI 模式
- 支持时钟频率: 0-50MHZ
- 支持 4BIT 数据总线模式
- 集成的基于描述符的直接存储器访问（DMA）
- 内部集成可配置的接收和发送 FIFO 缓存
- 卡在位检测（插入/拔出）
- 支持单块读写操作，暂不支持多块读写
- 硬件支持 CRC 错误检测和中断产生
- 本测试的主要目的是测试SD-0（位于D2000与FT2000/4板）控制器上TF卡能否识别并初始化成功

### 1.6 SD-1控制器TF卡读写测试例程 (sdmmc_tf_read_write_example.c)
- 本测试的主要目的是测试SD-0（位于D2000与FT2000/4板）控制器上TF卡能否进行块读写

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要以下硬件，

- E2000D/Q Demo 板
- FT2000/4板或D2000板
- 串口线和串口上位机
- 在 E2000 平台，测试需要一张 SDHC/SDXC 存储卡，也可以用板载的 eMMC 颗粒完成，在 E2000 Q Demo 板上，SD-0 控制器连接 eMMC 颗粒，SD-1 控制器连接 MicroSD 卡槽
- 在 FT2000/4或D2000 平台，测试需要一张 SDHC/SDXC 存储卡，SD-0 控制器连接 MicroSD 卡槽

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />
TF卡相关例程需要插入一张 SDHC/SDXC 存储卡

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

本例程需要的配置包括，
- SDMMC控制器组件与第三方移植库，用于控制SDMMC控制器，E2000平台依赖 SDMMC_USE_FSDIO，FT2000/4或D2000 平台依赖SDMMC_USE_FSDMMC
- SHELL组件, 依赖 USE_LETTER_SHELL

- 本例子已经提供好如下的编译指令：
    1. make 将目录下的工程进行编译
    2. make clean  将目录下的工程进行清理
    3. make image   将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make list_kconfig 当前工程支持哪些配置文件
    5. make load_kconfig LOAD_CONFIG_NAME=<kconfig configuration files>  将预设配置加载至工程中
    6. make menuconfig   配置目录下的参数变量
    7. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 在host侧完成配置

>配置成E2000D，对于其它平台，使用对应的默认配置，如E2000d 32位:
```
$ make load_kconfig LOAD_CONFIG_NAME=e2000d_aarch32_demo_sd
```

- 在host侧完成构建

```
$ make image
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

#### 2.4.1 SD-1控制器TF卡识别测试例程 (sdio_tf_detect_example.c)
```
sd sdio_tf_detect_example
```
![sdio_tf_detect_example_result](./figs/sdio_tf_detect_example_result.png)
#### 2.4.2 SD-1控制器TF卡读写测试例程 (sdio_tf_read_write_example.c)
```
sd sdio_tf_read_write_example
```
![sdio_tf_read_write_example_result](./figs/sdio_tf_read_write_example_result.png)

#### 2.4.3 eMMC识别测试例程 (emmc_detect_example.c)
```
sd emmc_detect_example
```
![emmc_detect_example_result](./figs/emmc_detect_example_result.png)

#### 2.4.4 eMMC读写测试例程 (emmc_read_write_example.c)
```
sd emmc_read_write_example
```
![emmc_read_write_example_result](./figs/emmc_read_write_example_result.png)

#### 2.4.5 SD-0控制器TF卡识别测试例程 (sdmmc_tf_detect_example.c)
```
sd sdmmc_tf_detect_example
```
![sdmmc_tf_detect_example_result](./figs/sdmmc_tf_detect_example_result.png)

#### 2.4.1 SD-0控制器TF卡读写测试例程 (sdmmc_tf_read_write_example.c)
```
sd sdmmc_tf_read_write_example
```
![sdmmc_tf_read_write_example_result](./figs/sdmmc_tf_read_write_example_result.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />
- SD1.0 卡可能存在兼容性问题，不能识别成功
- SDXC 卡 > 64 GB 可能存在兼容性问题，不能识别成功
- E2000D/Q Demo上，固件为了支持 100MHz 以上高速卡访问，设置了引脚延时，可能会影响 50MHz 以下卡的访问，如果测试失败，可以通过 u-boot 读 0x32b31178（sd-1）和 0x32b31120 (sd-0)，看延时设置，如果是 0x7f，有可能会造成识别失败
- 打开配置 LOG_DEBUG，可以打印识别卡的详细过程，追踪卡识别在哪条命令发生失败，失败命令的 command 和 response 是什么，以及失败时的控制寄存器信息
  
- eMMC 初始化偶尔会出现失败的情况，已定位到sdmmc_mmc_send_ext_csd_data()函数中（最后一次发送CMD8过程中），寄存器返回信息显示CRC错误

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />



