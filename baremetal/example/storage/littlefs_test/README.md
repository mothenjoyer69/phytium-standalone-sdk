
# Little-FS 文件系统测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

[LittleFS](https://github.com/littlefs-project/littlefs) 是一个面向 Flash 用于嵌入式设备的文件系统，具有一系列特点，包括
- 1. 提供负载均衡功能，可以有效延迟 Flash 的使用寿命
- 2. 支持掉电保护，即使在写入时发送复位或者掉电也可以恢复到上一个正确的状态
- 3. 需要的ROM和RAM小，相比于 FATFS，可以用更小的 RAM 空间和堆开销管理文件系统

本例程支持两个模式的测试
- 1. SPI 模式，可以通过挂载在SPI Nor-flash 的 LittleFS 完成一系列基本功能，包括文件系统格式化，文件的创建、读写、删除和枚举等
- 2. Dry-Run 模式，依赖 LittleFS 内置的 testbd 组件，可以将 LittleFS 挂载到 RAM 或者文件模拟的块设备上，后者通过SD卡/SATA盘中的介质，可以将LittleFS持久化，Dry-Run模式不仅可以覆盖 SPI 模式的基础功能（文件操作），还可以设计场景验证 LittleFS 的负载均衡，断电保护和坏块处理功能

本例程在FT2000/4上测试通过，SPI 模式使用的Nor Flash介质型号是GD25B257D，容量为32MB

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

- FT2000/4或者D2000开发板
- GD25B257D或其它16脚封装的Nor-Flash芯片

![board](./figs/board.jpg)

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
- CONFIG_USE_LITTLE_FS 使能LittleFS文件系统
- CONFIG_LITTLE_FS_ON_FSPIM_SFUD，设置为 SPI 模式
- CONFIG_LITTLE_FS_DRY_RUN, 设置为 Dry-run 模式

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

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

- 完成平台选择和配置后，输入以下命令完成构建烧录，观察串口返回
```
make load_ft2004_aarch32
make boot flash monitor
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

#### 2.4.1 SPI Nor-flash 中使用 Little-FS

- 按照 SPI 模式配置例程进行编译
- SPI 模式下，例程支持的所有命令如下

![cmd](./figs/cmd_spi.png)

##### 2.4.1.1 格式化和挂载 Little-FS

- 将 Little-FS 和 Nor-flash 绑定
```
lfs init
```

- 为 Little-FS 格式化 nor-flash
```
lfs mount format 
```
> 如果不需要格式化，直接挂载 Little-FS 即可
```
lfs mount
```

![init_mount](./figs/init_mount.png)

##### 2.4.1.2 在 Little-FS 中读写文件

- 首先枚举下 Little-FS 下当前的所有文件，刚格式化后应该只有当前目录`.`和上层目录`..`
```
lfs ls
```

![empty_fs](./figs/empty_fs.png)

- 创建文件"test.txt"，然后进行读写
```
lfs create "test.txt"
lfs write "test.txt" "write anything to file 'test.txt'"
lfs read  "test.txt"
```

![rw](./figs/rw.png)

- 创建一系列文件，然后查看 Little-fs 的状态
```
lfs create "1.txt"
lfs create "3"
lfs create "4.bin"
lfs create "4.elf"
lfs ls
lfs status
```

![status](./figs/status.png)

- 删除几个文件，然后查看状态
```
lfs remove "3"
lfs remove "4.bin"
lfs ls
lfs status
```

![remove](./figs/remove.png)

- 断电后重启开发板，查看 Little-fs 的状态是否与断电前一致

#### 2.4.2 Little-FS 的 Dry-run 测试

- 安装 Dry-Run模式配置例程完成编译
- Dry-run模式下，例程支持的所有命令如下

![cmd](./figs/cmd_dryrun.png)

##### 2.4.2.1 在 RAM 中完成 Dry-run

- 初始化 Little-fs, 使用 RAM 空间模拟块设备，不能持久保存数据，每次掉电重启 Little-fs 都必须 format 才能使用
```
lfs init ram
lfs mount format
```

- 启动 Dry-run 循环测试，测试 10 次，每次有 100 个文件被创建，读写和删除
```
lfs dry-run 10 100
```

- 通过 Dry-run 测试模拟文件系统的使用，观测每个块的擦除次数，从而验证了 Little-fs 具有负载均衡特性 

![dryrun](./figs/dryrun.png)

![dryrun-details](./figs/dryrun_details.png)

##### 2.4.2.2 在存储介质中完成 Dry-run

- 初始化 Little-fs，使用文件模拟块设备，如果文件保存在SD或者SATA盘介质中，可以持久保存数据
```
lfs init file
lfs mount format
```

- 启动 Dry-run 循环测试，测试 10 次，每次有 100 个文件被创建，读写和删除
```
lfs dry-run 10 100
```

- 通过设置 Dry-run 测试参数 lfs_testbd_config，可以验证坏块处理和断电保护特性

- Dry-run 模式下也支持一般的文件系统操作
```
lfs ls
lfs create "tmp.txt"
lfs write "tmp.txt" "write 'tmp.txt' in dry-run"
lfs read "tmp.txt"
lfs ls
```

![dryrun_files](./figs/dryrun_files.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

v0.1.17 2022-4-13 首次合入

