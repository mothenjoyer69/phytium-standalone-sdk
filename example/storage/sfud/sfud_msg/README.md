# SFUD Example

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

spi msg探测flash芯片例程 (sfud_spi_msg_probe_example.c)
- 对Flash芯片进行检测和初始化
- 检测SPI0或SPI1连接的flash芯片，若检测到已适配的flash芯片型号，则打印相关信息
- 若未检测到则给予相关提示

spi msg读写flash芯片例程 (sfud_spi_msg_wr_example.c)
- 对SPI0或SPI1连接的Flash芯片进行初始化
- 擦除flash指定区域，读取该区域的内容，验证擦除成功
- 对flash指定区域写入，读取该区域内容，验证写入成功

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本例程需要以下硬件，

- pd2408 test A/B板
- 已适配的flash芯片
- 串口线和串口上位机

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

- 本例程在pd2408 test a开发板上完成测试，测试使用SPI0或SPI1。
- test A板J83对应SPI0控制器， J84对应SPI1控制器，如图连接spi和flash。

![alt text](./fig/pd2408_to_flash.png)

- 对于SPI1控制器，测试时，需要手动开启cs拨码开关。假如使用cs0，则需将cs0拨码开关拨至on。

![alt text](./fig/cs_on.png)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />
- Letter Shell组件，依赖 USE_LETTER_SHELL
- SFUD组件，CONFIG_SFUD_CTRL_FSPIM_V2
- SPI组件，CONFIG_USE_FSPIM_V2
- 基础MSG组件，CONFIG_USE_MSG
- IOMUX组件，CONFIG_ENABLE_IOPAD

- 本例子已经提供好具体的编译指令，以下进行介绍：
    1. make 将目录下的工程进行编译
    2. make clean 将目录下的工程进行清理
    3. make image 将目录下的工程进行编译，并将生成的elf 复制到目标地址
    4. make list_kconfig 当前工程支持哪些配置文件
    5. make load_kconfig LOAD_CONFIG_NAME=[kconfig configuration files] 将预设配置加载至工程中
    6. make menuconfig 配置目录下的参数变量
    7. make backup_kconfig 将目录下的sdkconfig 备份到./configs下

- 具体使用方法为：
    - 在当前目录下
    - 执行以上指令

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

[参考 SDK 使用说明](https://gitee.com/phytium_embedded/phytium-standalone-sdk/blob/release/doc/reference/usr/usage.md)

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

#### 2.4.1 sfud spi初始化测试例程
```
$ sfud spi_msg_probe_example
```
![spi_probe_example](./fig/spi_probe_example.png)

#### 2.4.2 sfud_flash spi读写测试例程
```
$ sfud spi_msg_wr_example
```
![spi_wr_example](./fig/spi_wr_example.png)


## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />