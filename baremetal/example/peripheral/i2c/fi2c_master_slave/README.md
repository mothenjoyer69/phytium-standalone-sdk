# I2C Master-Slave 通信测试

## 1. 例程介绍

><font size="1">介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作</font><br />

本例程实现了I2C主从（Master-Slave）通信，主机侧是D2000开发板的I2C0，负责发起I2C数据读写,此例程中我们master端仅采用poll模式去读写操作，从机侧是D2000开发板的I2C2模拟eeprom，负责响应I2C数据读写，采用中断响应方式，从机侧实现了一个虚拟的EEPROM缓冲区，模拟主机侧写入和读取数据的过程。
本例程实现了E2000 MIO_I2C主从（Master-Slave）通信，主机侧是E2000 B开发板的MIO_I2C14，负责发起I2C数据读写,此例程中我们master端仅采用poll模式去读写操作，从机侧是E2000开发板的MIO_I2C14模拟eeprom，负责响应I2C数据读写，采用中断响应方式，从机侧实现了一个虚拟的EEPROM缓冲区，模拟主机侧写入和读取数据的过程。（注意，E2000使用I2C主要是通过mio接口实现，但是由于mio兼容支持uart功能，所以使用期间，保持调用配置查看当前复用状态，上电mio默认功能为I2C，不支持SMBUS与PMBUS）
## 2. 如何使用例程

><font size="1">描述开发平台准备，使用例程配置，构建和下载镜像的过程</font><br />

本example在D2000上测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境。
本example在E2000上测试通过，您可以参考以下方法配置本例程所需要的硬件和软件环境。

### 2.1 硬件配置方法
><font size="1">哪些硬件平台是支持的，需要哪些外设，例程与开发板哪些IO口相关等（建议附录开发板照片，展示哪些IO口被引出）</font><br />
#### 2.1.2 硬件需求
本example需要一下硬件
- D2000开发板，I2C0作为主机
- D2000开发板, I2C2作为从机模拟eeprom
- 杜邦线若干，用于连接D2000的I2C0与I2C2
- 跳线帽，用于使用I2C的0,1,2,3端口

或者

- E2000开发板，MIO_I2C14作为主机
- E2000开发板, MIO_I2C15作为从机模拟eeprom
- 杜邦线若干，用于连接E2000的MIO_I2C14与MIO_I2C15
- 跳线帽，用于使用MIO_I2C的14,15端口
#### 2.1.2 硬件连接

按照如图所示的引脚，完成硬件对应引脚的连接。
|                           | SDA         | SCL         |
| ------------------------- | ------      | ------      |
| D2000 I2C0 Master         | I2C0 SDA    | I2C0 SCL    |
| D2000 I2C2 Slave          | I2C2 SDA    | I2C2 SCL    |
图中红色方框为杜邦线短接的两个I2C接口，分别为I2C0与I2C2。（注意：短接其它接口可能造成固件无法加载的情况）
图中蓝色跳线帽也需要连接，支持启用I2C0与I2C2。
![board](./fig/board.png)

按照如图所示的引脚，完成硬件对应引脚的连接。
|                           | SDA             | SCL             |
| ------------------------- | ------          | ------          |
| E2000 I2C0 Master         | MIO_I2C14 SDA   | MIO_I2C14 SCL   |
| E2000 I2C2 Slave          | MIO_I2C15 SDA   | MIO_I2C15 SCL   |
图中红色方框为杜邦线短接的两个I2C接口，分别为MIO_I2C14与MIO_I2C15。
![board_B](./fig/E2000_board_B.png)

### 2.2 SDK配置方法

><font size="1">依赖哪些驱动、库和第三方组件，如何完成配置（列出需要使能的关键配置项）</font><br />

- 使能I2C `CONFIG_USE_I2C`， 然后选择FI2C驱动 `CONFIG_USE_FI2C`

![选择I2C驱动](./fig/select_i2c.png)

- 使能Letter Shell `CONFIG_USE_LETTER_SHELL`

![选择LS](./fig/select_ls.png)

- E2000需要使能 `CONFIG_USE_MIO`,然后选择FMIO驱动 `CONFIG_ENABLE_MIO`
![选择MIO](./fig/select_mio.png)

### 2.3 构建和下载

><font size="1">描述构建、烧录下载镜像的过程，列出相关的命令</font><br />

- 切换到目标平台，`make config_d2000_aarch32`

- 按照2.2 选择配置，`make menuconfig`

- 或者跳过上面两个步骤，使用已经保存好的配置一键配置默认，` make load_d2000_aarch32 ` ，E2000D平台使用 ` make load_e2000d_aarch32 `。

- 完成编译构建，将编译出来的镜像复制到Tftp目录下，`make clean boot`

- 在D2000侧的u-boot命令行输入以下命令，下载镜像
```
setenv ipaddr 192.168.4.20
setenv serverip 192.168.4.50 
setenv gatewayip 192.168.4.1 
tftpboot 0x90100000 baremetal.elf
bootelf -p 0x90100000
```

### 2.4 输出与实验现象

><font size="1">描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）</font><br />

- 开发板加载镜像启动后，可以进行下列实验，

#### 从机进行绑定配置

- 命令参数含义

fi2c slave init [id] [address] [speed]

fi2c master [id] write [offset] [string]

fi2c master [id] read [offset] [len]

- D2000开发板

```
fi2c slave init 2 0x01 100
```

- i2c2做模拟eeprom从机，其地址被设置为0x01
 
![slave_init_d2000](./fig/Slave_init.png)

- E2000开发板

```
fi2c slave init 15 0x01 100
```

- MIO_i2c15 做模拟eeprom从机，其地址被设置为0x01

![slave_init_e2000](./fig/slave_init_e2000d.png)

#### 主机向从机写

- D2000开发板

```
fi2c master 0 write 0x05 "0123456789" 
```

- i2c0做主机，向模拟从机i2c2 地址偏移0x05的位置写入10个字节数据

![master_write_d2000](./fig/write.png)

- E2000开发板

```
fi2c master 14 write 0x5 "0123456789"
```

- MIO_i2c14做主机，向模拟从机i2c2 地址偏移0x05的位置写入10个字节数据

![master_write_e2000d](./fig/master_write_e2000d.png)

#### 主机读从机的值

- D2000开发板

- 通过上面步骤，我们通过i2c0读取刚刚写入偏移0x05的10个字节

```
fi2c master 0 read 0x05 a
```

![master_read_d2000](./fig/read.png)

- E2000开发板

- 通过上面步骤，我们通过MIO_i2c14读取刚刚写入偏移0x05的10个字节

```
fi2c master 14 read 0x05 0xa
```

![master_read_e2000d](./fig/master_read_e2000d.png)

#### 查看内存块的信息

- 如果我们不确定是否写入成功，可以打印分配的模拟eeprom的内存信息

```
fi2c slave dump
```

![dump_d2000](./fig/dump.png)
![dump_e2000d](./fig/dump_e2000d.png)

## 3. 如何解决问题

><font size="1">主要记录使用例程中可能会遇到的问题，给出相应的解决方案</font><br />

Q: I2C从机发送数据时，在中断内调用打印log导致发送数据失败
A: I2C的标准速率为400Kb/s，在中断中使用打印（假设串口波特率为115200）会阻塞I2C传输，导致I2C协议不正常

Q: I2C更改其他接口，无法使用
A: 在板子上电期间，请勿短接I2C*之间，等到启动完成到命令行后，再连接。再检查跳线帽，看看是否启用相关I2C接口。最后在程序初始化的代码中，更换使用I2C接口号。
## 4. 修改历史记录

><font size="1">记录例程的重大修改记录，标明修改发生的版本号 </font><br />

- 2021-10-28 ：v0.1.8  添加example
- 2022-04-29 ：v0.1.17 修改example，通过单机也能进行从机测试
- 2022-08-03 ：v0.2.0  修改example，新增E2000的MIO_I2C支持，更改命令，能够更加灵活的配置
