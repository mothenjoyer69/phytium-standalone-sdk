# PCIE枚举

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本司D2000、FT2000/4 4 内置两个 PCIE 单元（PCI-E Unit，PEU），分别为 PEU0 和 PEU1。PCIE 接口支持 PCIE 3.0 规范。

本例程主要展示D2000、FT2000/4 、E2000D 芯片PCIE 枚举功能与外接设备的信息获取功能。

## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

### 2.1 硬件配置方法

><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />

本例程在FT2000/4和D2000 、E2000平台测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境，
- FT2000/4或D2000、E2000开发板
- 为了展示PCIE功能，使用88SE9215的PCIE转Sata接口卡

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

使能例程所需的配置
- Letter Shell组件，依赖 USE_LETTER_SHELL
- PCIE组件，作为转接接口，依赖USE_PCIE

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

具体使用方法为：
- 在当前目录下
- 执行以上指令
    
### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 选择目标平台和例程需要的配置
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

### 2.4.1 查看pcie命令

```
$ pcie
```

![cmd](./fig/pcie.png)


### 2.4.2 枚举pcie

```
$ pcie probe
```

![probe](./fig/pcie_probe.png)

### 2.4.3 读pci标准头的数据

```
pcie header b.d.f
```

![header](./fig/pcie_header.png)

### 2.4.4 读b.d.f对应的pcie function的能力信息

```
pcie capability b.d.f
```
![capability](./fig/capability.png)

### 2.4.5 读出b.d.f对应的pcie function配置空间offset=address开始count长度的数据，数据打印以[.b, .w, .l]为单位
	
```
pcie display [.b, .w, .l] b.d.f [address] [count]
```
### 2.4.6 写b.d.f对应的pcie function的配置空间offset=address的数据，写入值为value，数据以[.b, .w, .l]为单位
		
```
pcie write [.b, .w, .l] b.d.f address value
```

注意：读出和写入需要根据规范手册查看对应寄存器是否可读可写

![display_write](./fig/display_write.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

V0.0.1 首次合入
v0.4.0 2022-11-3 完善例程，在e2000d上完成测试