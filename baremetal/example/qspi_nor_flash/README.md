<!--
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-06-23 18:47:28
 * @LastEditTime: 2021-08-11 09:11:13
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->

# host侧设置
- 重启host侧tftp服务器
```
sudo service tftpd-hpa restart
```

# 开发板侧设置

## 使用go命令跳转
- 关闭D-cache和I-cache
```
icache off
dcache off
```

- 下载新版本到FT2000-4
```
setenv ipaddr 192.168.4.20  
setenv serverip 192.168.4.50 
setenv gatewayip 192.168.4.1 
tftpboot 0x80100000 baremetal.bin
dcache flush
go 0x80100000
```

```
tftpboot 80100000 ft2004_test_irq.bin
```

## 使用bootvx32命令跳转
- 下载新版本到FT2000-4
```
setenv ipaddr 192.168.4.20  
setenv serverip 192.168.4.50 
setenv gatewayip 192.168.4.1 
tftpboot 80100000 ft2004_baremetal.bin
bootvx32
```

# 使用bootelf命令跳转

## aarch32
```
setenv ipaddr 192.168.4.20  
setenv serverip 192.168.4.50 
setenv gatewayip 192.168.4.1 
tftpboot 0x90100000 baremetal.elf
bootelf -p 0x90100000
```

## aarch64
```
setenv ipaddr 192.168.4.20  
setenv serverip 192.168.4.50 
setenv gatewayip 192.168.4.1 
tftpboot 0x90100000 baremetal.elf
bootelf_ft -p 0x90100000 1
```