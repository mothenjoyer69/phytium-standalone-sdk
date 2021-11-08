<!--
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-11-05 15:37:27
 * @LastEditTime: 2021-11-05 16:34:57
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->
# rtc

## 1. 例程介绍

本例程示范了baremetal环境中的RTC功能使用。

本例程目前支持的demo包括使用时间设置函数设置RTC初始时间，读取RTC时间的操作。

## 2. 如何使用例程


本例程需要用到
- Phytium开发板（FT2000-4/D2000）
- [Phytium Standalone SDK](https://gitee.com/phytium_embedded/phytium-standalone-sdk)

### 2.1 硬件配置方法

本例程支持的硬件平台包括

- FT2000-4
- D2000

对应的配置项是，

- CONFIG_TARGET_F2000_4
- CONFIG_TARGET_D2000

### 2.2 SDK配置方法

本例程需要，

- 使能FRTC

对应的配置项是，

- Use FRTC

### 2.3 构建和下载

#### 2.3.1 构建过程

- 在host侧完成配置
>配置成FT2004，对于其它平台，使用对于的默认配置，如D2000 `make config_d2000_aarch32`
```
$ make config_ft2004_aarch32 
$ make menuconfig
```

- 在host侧完成构建
```
$ make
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

- 启动进入rtc测试，分为设置初始时间和不设置初始时间。

#### 2.4.1 设置初始时间

- 软件中执行FRtcSetTime操作, 设置RTC初始时间, 随后读取RTC

![设置时间](./pic/rtc_set.png "rtc_set.png")

- 在执行上述设置RTC初始时间后, 注释FRtcSetTime(即软件不再设置RTC初始时间), 重新上电后加载程序直接读取时间, 此时时间为上次设置时间的正常运行值(开发板下电时间段RTC正常计数)。

![有初始化不设置时间](./pic/rtc_noset_init.png "rtc_noset_init.png")

#### 2.4.2 不设置初始时间
- 如果开发板此前从未设置过RTC初始时间, 上电后加载程序直接读取时间, 则为1970-01-01。

![未初始化不设置时间](./pic/rtc_noset_noinit.png "rtc_noset_noinit.png")

## 3. 如何解决问题

Q: 初始化RTC时间未生效

A: 检查设置的RTC时间的年月日、时分秒是否是有效值。

Q: 初始化RTC时间后重新上电，时间恢复1970-01-01

A: 检查开发板上的电池是否接触正常，电池电量是否充足。


## 4. 修改历史记录

v0.1.10  初次合入rtc

