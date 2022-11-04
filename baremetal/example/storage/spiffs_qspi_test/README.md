
# SPIFFS SPI Nor-flash 文件系统测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

[SPIFFS](https://github.com/pellepl/spiffs) 是一个面向SPI FLASH的文件系统, 它需要的系统资源极少，可以完全运行在RAM中不需要堆的支持, 有以下几个特点,

- 1. 面向小型嵌入式系统，不要求系统支持堆和动态内存
- 2. 尽可能少地进行擦除，只进行大块擦除，清除小块数据时采用标记的方法
- 3. 支持负载均衡，尽可能延长 Flash 的使用寿命
- 4. 内置文件系统的一致性检查，对文件系统损坏有一定的保护能力
- 5. 使用方便，高度可配置

但是，SPIFFS 也存在以下几个缺陷，

- 1. 不支持目录，SPIFFS 提供的是一个平面结构文件系统，路径 `tmp/myfile.txt` 会直接被创建成一个名字为 `tmp/myfile.txt` 的文件
- 2. 不是实时的，一个写操作的持续时间可能比另一个长得多
- 3. 支持的 Flash 容量不能超过 128 MB
- 4. 不支持坏块检测和坏块处理

本例程通过 SPIFFS 测试了 SPI Nor-flash文件系统的基本功能，如文件系统格式化，文件的创建、读写、删除和枚举等，例程在FT2000/4,D2000,E2000上测试通过，使用的Nor Flash介质型号是GD或者BY系列

需要特别注意norflash型号的选择，其容量应该不小于4MB

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

- FT2000_4/D2000/E2000开发板，以下测试以E2000Q demo板为例
- GD或BY Nor-Flash芯片，以下测试以BY25Q32为例

![board](./figs/board.png)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

使能以下配置

- CONFIG_USE_SPI，使能SPI驱动组件
- CONFIG_USE_FSPIM，选择FSPIM驱动
- CONFIG_USE_IOMUX，使能IO复用驱动组件
- CONFIG_ENABLE_FIOMUX，选择FIOMUX驱动
- CONFIG_USE_GPIO，使能GPIO驱动组件
- CONFIG_ENABLE_F_GPIO，选择FGPIO驱动
- CONFIG_USE_SFUD，选择SFUD协议框架
- CONFIG_SFUD_CTRL_F_SPIM，关联SFUD框架和FSPIM驱动
- CONFIG_USE_SPIFFS CONFIG_SPIFFS_ON_FSPIM_SFUD，使能SPIFFS

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

本例子已经提供好具体的编译指令，以下进行介绍:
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

- 完成平台选择和配置后，输入以下命令完成构建烧录，观察串口返回
```
make load_ft2004_aarch32
make clean boot
```

#### 开发板载入步骤

```
    setenv ipaddr 192.168.4.20            /* 设置开发板上ip */
    setenv serverip 192.168.4.50          /* 设置目标tftp服务器ip */
    setenv gatewayip 192.168.4.1          /* 设置网关ip */
    tftpboot f0000000 baremetal.elf        /* 通过tftp通信,将例程中 elf 拷贝至内存中 */
    bootelf -p f0000000                   /* 加载代码 */
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

- 例程支持的所有命令如下

![cmd](./figs/cmd.png)

#### 2.4.1 格式化和挂载 SPIFFS

- 从 nor-flash 中分配一块空间给 SPIFFS 使用，空间起始地址和 SPIFFS 的块大小（默认4096或者0x1000）对齐，这里起始地址设置为0x360000, 大小设置为0x80000
```
spiffs init 0x360000 0x80000
```

- 为 SPIFFS 格式化 nor-flash
```
spiffs mount format 
```

![init_mount](./figs/init_mount.png)

#### 2.4.2 在 SPIFFS 中读写文件

- 首先枚举下 SPIFFS 下当前的所有文件，刚格式化后应该是空的
```
spiffs ls
```

![empty_fs](./figs/empty_fs.png)

- 创建文件"test.txt"，然后进行读写
```
spiffs create "test.txt"
spiffs write "test.txt" "write anything to file 'test.txt'"
spiffs read  "test.txt"
```

![rw](./figs/rw.png)

- 创建一系列文件，枚举所有文件
```
spiffs create "1.txt"
spiffs create "3"
spiffs create "4.bin"
spiffs create "boot/4.elf"
spiffs ls
```

![ls](./figs/ls.png)

- 向部分文件中写入，枚举时文件的大小发生了变化
```
spiffs write "1.txt" "1234"
spiffs write "3" "9012"
spiffs ls
```

![wr_ls](./figs/wr_ls.png)

- 删除一部分文件
```
spiffs remove "4.bin"
spiffs ls
```

#### 2.4.3 SPIFFS自动测试读写文件

- 依次进行初始化SPIFFS，格式化，创建文件，写文件，读文件，删除文件的操作
```
spiffs auto
```

![auto](./figs/auto.png)


## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.17 2022-4-13 首次合入
v0.4.0  2022-11-3 进行部分修改，加入e2000描述


