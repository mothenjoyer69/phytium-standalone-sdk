# lwip base on baremetal

## 1. 例程介绍

本例程示范了baremetal环境下的lwip移植。
本例程目前支持在baremetal下，移植lwip，使网络能够ping通，shell能够正常运行。

## 2. 如何使用例程

本例程需要用到

- Phytium开发板（E2000|D2000|FT2000-4）
- [Phytium standalone SDK](https://gitee.com/phytium_embedded/phytium-standalone-sdk)

### 2.1 硬件配置方法

本例程支持的硬件平台包括

- E2000D/Q
- D2000
- FT2000/4

对应的配置项是，

- CONFIG_TARGET_E2000D
- CONFIG_TARGET_E2000Q
- CONFIG_TARGET_D2000
- CONFIG_TARGET_FT2004

### 2.2 SDK配置方法

本例程需要，

- 使能LWIP

对应的配置项是，

- CONFIG_USE_LWIP
- CONFIG_USE_LETTER_SHELL

本例子已经提供好具体的编译指令，以下进行介绍:

- make 将目录下的工程进行编译
- make clean  将目录下的工程进行清理
- make image   将目录下的工程进行编译，并将生成的elf 复制到目标地址
- make list_kconfig  将支持的配置文件罗列出来
- make load_kconfig LOAD_CONFIG_NAME=e2000d_aarch32_demo_baremetal 预设32bit e2000d demo板下的配置加载至工程中
- make load_kconfig LOAD_CONFIG_NAME=e2000d_aarch64_demo_baremetal 预设64bit e2000d demo板下的配置加载至工程中
- make menuconfig   配置目录下的参数变量
- make backup_kconfig 将目录下的sdkconfig 备份到./configs下

具体使用方法为:

- 在当前目录下
- 执行以上指令

### 2.3 构建和下载

> `<font size="1">`描述构建、烧录下载镜像的过程，列出相关的命令 `</font><br />`

#### 2.3.1 构建过程

本文档将以E2000demo开发板为例，对于其它平台，使用对应的默认配置

- 在host端完成配置
- 选择目标平台

```
make load_kconfig LOAD_CONFIG_NAME=e2000d_aarch64_demo_baremetal
```

- 选择例程需要的配置

```
make menuconfig
```

- 进行编译

```
make
```

- 将编译出的镜像放置到tftp目录下

```
make image
```

#### 2.3.2 下载过程

- host侧设置重启host侧tftp服务器

```
sudo service tftpd-hpa start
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

> `<font size="1">`描述输入输出情况，列出存在哪些输出，对应的输出是什么（建议附录相关现象图片）`</font><br />`

- 启动进入后，根据连接的网口，输入指令完成网口初始化

#### 2.4.1 ipv4下的probe(默认情况下仅开启ipv4)

- lwip probe 指令介绍

```
lwip probe <driver id> <device id> <interface id> <dhcp_en> <ipaddr> <gateway> <netmask>
```

- 其中driver id 为驱动类型 ， 0为xmac ，1为gmac
- device id 为控制器id
- interface id ,0 为rgmii ,1 为sgmii ，2为 USXGMII
- dhcp en，0 表示关闭dhcp功能，1表示开启dhcp功能，网卡将根据dhcp协议获得ip地址（当协议栈支持dhcp时，该参数才具有实际作用）
- 输入以下命令，初始化LWIP网络协议栈, 依次设置网卡和dhcp使能，配置ip地址，子网掩码，网关地址，运行完成退出后LWIP协议栈会持续运行

```
lwip probe 0 0 1 0 192.168.4.10 192.168.4.1 255.255.255.0
```

![lwip_probe](pic/lwip_probe.png)

![ping](./pic/ping.png "ping.png")

#### 2.4.2 多网卡probe

- 以2.4.1 为基础，重新初始化一张新的网卡
- 输入以下命令，初始化LWIP网络协议栈, 依次设置网卡和dhcp使能，配置ip地址，子网掩码，网关地址，运行完成退出后LWIP协议栈会持续运行

```
lwip probe 0 1 1 0 192.168.4.11 192.168.4.1 255.255.255.0
```

![lwip_probe2](./pic/lwip_probe2.png)
![ping](./pic/ping2.png "ping2.png")

- ifconfig 查看已有网卡以及网卡绑定的ip信息
  ![ifconfig](./pic/ifconfig.png "ifconfig.png")

#### 2.4.3 ipv6与dhcp选择

该例程提供了ipv6和dhcp的支持，使用者可参考以下例子自行选择是否添加

- 先将配置恢复到初始配置状态，以E2000D为例

```shell
    make load_kconfig LOAD_CONFIG_NAME=e2000d_aarch64_demo_baremetal
```

- 输入以下命令

```
make menuconfig
```

- 将此项选择上

![dhcp_select](./pic/dhcp_select.png)

![ipv6_select](./pic/ipv6_select.png)

- 输入以下命令，初始化LWIP网络协议栈,

```
lwip probe 0 0 1 1 
```

- 此时dhcp_en 为1 ，网卡ip地址将根据dhcp协议获得
- 由于选择打开ipv6，网卡将同时具有ipv4和ipv6的地址

![probe_dhcp0](./pic/dhcp_probe.png "dhcp_probe.png")

#### 2.4.4 网卡去使能

该例程提供了网卡去使能指令

```
lwip deinit [name]
```

name 为网卡的名字 默认情况下为 "e"+"mac_instance id"

- 以2.4.3为基础，输入以下命令,关闭已经初始化好的网卡e0

```
lwip deinit e0
```

![lwip_deinit](./pic/lwip_deinit.png "lwip_deinit.png")

- 通过ifconfig 可以观察网卡挂载情况，确认网卡是否被删除

![deinit_ifconfig](./pic/deinit_ifconfig.png "deinit_ifconfig.png")

#### 2.4.5 网卡iperf测试

首先在菜单配置中勾选lwiperf 项

![iperf_config](./pic/iperf_config.png)

将程序烧录进开发板后，仿照2.4.1节 进行lwip probe 网卡初始化操作。网卡初始化成功后，输入下列指令,此时开发板作为iperf服务器端成功启动。接着在主机启动jperf客户端，输入对应的网卡ip后，点击运行，查看测试结果

```
lwiperf_test
```

![iperf_test](./pic/iperf_test.png)![iperf_test_tools](./pic/iperf_test_tools.png)

#### 2.4.6 网卡巨帧模式使能(目前仅支持xmac类型网卡驱动)

- 首先修改相应网卡的配置项初始值，按照下图提示，将相应config值 0 更改为 FXMAC_LWIP_PORT_CONFIG_JUMBO , jumbo 模式启动。
  ![jumbo_en](pic/mode_en.png)
- 开启巨帧后，注意调整内存空间大小 ，适合的内存大小为4MB
  ![memory_set](pic/memory_set.png)
- 开启巨帧后，我们可以使用以下命令手工调整mtu大小以适应网络传输路径上的mtu，避免出现数据发送接收问题。

```
ifconfig <netif_name> mtu <mtu value>
```

![mtu_set](pic/mtuset.png)

- 在进行巨帧实验时，我们要记得打开主机端网卡的巨帧模式，可以参考下图在设备管理器的网卡设置中设置，同时需要注意传输路径上不要有路由器等其他设备，保证开发板网卡和主机端直连
  ![jumbo_en_hsot](pic/jumbo_en_host.png)
- 在主机端使用ping -l 传输大数据帧 ，并利用wireshark进行抓包 ，可以看到开发板巨帧模式运行正确
  ![jumbo_wireshark](pic/jumbo_wireshark.png)

#### 2.4.7 网卡轮询模式使能(目前仅支持xmac类型网卡驱动)

- 首先修改相应网卡的配置项初始值，按照下图提示，将相应config值 0 更改为 FXMAC_LWIP_PORT_CONFIG_RX_POLL_RECV , 轮询模式启动。
  ![poll_en](pic/mode_en.png)
- 开启轮询模式后,注意在kconfig中选上poll mode,烧录完毕后，此时网卡将以轮询模式接收处理网络数据包
  ![poll_select](pic/poll_select.png)

#### 2.4.8 网卡组播hash过滤(目前仅支持IPV4协议和xmac类型网卡驱动)

- 首先修改相应网卡的配置项初始值，按照下图提示，将相应config值 0 更改为FXMAC_LWIP_PORT_CONFIG_MULTICAST_ADDRESS_FILITER ,组播hash过滤模式启动。
  ![hash_en](pic/mode_en.png)
- 在menuconfig中打开igmp协议使能,如下图所示：
  ![igmp_en](pic/igmp_en.png)
- 配置完成后，进行正常编译烧录流程，输入lwip probe 指令初始网卡后，在开发板上输入以下命令：

```
lwip igmp
```

![lwip_igmp](pic/lwip_igmp.png)

- 此时网卡成功添加组播地址，在主机端输入ping 指令可以收到网卡的回应。
  ![ping_multicast](pic/multicast_ping.png)
- 我们也可以在主机端利用iperf指令进行测试，开发板会在收到一定的数据包后，退出设置的组播组，此时igmp测试结束。
  ![igmp_leave](pic/igmp_leave.png)
- 关于组播地址，我们可以自行修改，只需修改源文件中的相关宏定义即可达成我们的自定义加入组播地址需求
  ![multicast_macro](pic/multicast_macro.png)

## 3. 如何解决问题

Q: 程序运行过程中queue.c的debug信息报错

A: 考虑自身任务创建时分配的栈空间大小，考虑tcpip_thread任务的栈空间大小TCPIP_THREAD_STACKSIZE

Q: 程序运行过程中ping大包异常

A: 考虑以下两个宏的大小：PBUF_POOL_SIZE定义缓冲池的个数，PBUF_POOL_BUFSIZE定义单个缓冲区的大小

## 4. 修改历史记录

v0.2.0  重构lwip
