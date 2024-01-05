# 多核混合部署

## 1. 例程介绍

> `<font size="1">`介绍例程的用途，使用场景，相关基本概念，描述用户可以使用例程完成哪些工作 `</font><br />`

1. 随着硬件技术的快速发展，嵌入式芯片的硬件能力越来越强大，从单核到多核、从多核到异构多核，为在一个片上系统（SoC）中部署多个OS提供了坚实的物理基础。多核混合部署是为了在多核片上实现多个操作系统镜像打包并同时运行，包含了裸机、freertos等多种实现形态。不同的形态有各自的特点，例如裸机可以得到最佳的性能、嵌入式系统具有更好的易用性与灵活性等等。实践中也往往需要将不同形态根据用户的需求构建选项（芯片类型，功能特性等等），创建出定制化的镜像文件。
2. 本例程仅仅演示纯裸机多核编译启动原理，暂不涉及openamp库的调用，以及核间通信

## 2. 结构介绍

.
├── amp                     --> 主配置目录，也是测试例程0，本例程配置用于核心0启动运行。存放多核配置文件，混合编译文件（可由其他普通例程改造）
│    └── amp_config.conf    --> 配置文件，可以根据需要修改新增配置项目，后面第三点会解释如何进行配置
│
├── amp1                    --> 测试例程1，本例程配置用于核心1启动运行
└── amp2                    --> 测试例程2，本例程配置用于核心2启动运行

## 3. 如何构建

### 3.1 以本例程文件结构为例，在amp文件夹中,新建amp_config.conf文件，如下所示:

```
# AMP关联路径配置
# 格式：amp_path<num> = 绝对路径或相对路径
amp_path1 = ./
amp_path2 = ../amp1
amp_path3 = ../amp2

# ... 其他路径

# 配置文件列表
# 格式：configs<num> = 路径1:配置文件1,路径2:配置文件2;路径3:配置文件3;...
# configs[num]：变量名，指定编译上述amp_path[num]路径的例程使用它./configs目录下的那种配置项来编译
# 配置文件：可以是不同例程的不同配置文件，但是需要保证芯片型号以及aarch架构一致性

configs1 = amp_path1:e2000q_aarch64_demo_template.config;amp_path2:e2000q_aarch64_demo_template.config;amp_path3:e2000q_aarch64_demo_template.config
configs2 = amp_path1:e2000q_aarch32_demo_template.config;amp_path2:e2000q_aarch32_demo_template.config;amp_path3:e2000q_aarch32_demo_template.config
configs3 = amp_path1:e2000d_aarch64_demo_template.config;amp_path2:e2000d_aarch64_demo_template.config
configs4 = amp_path1:e2000d_aarch32_demo_template.config;amp_path2:e2000d_aarch32_demo_template.config
configs5 = amp_path1:phytiumpi_aarch64_firefly_template.config;amp_path2:phytiumpi_aarch64_firefly_template.config;amp_path3:phytiumpi_aarch64_firefly_template.config
configs6 = amp_path1:phytiumpi_aarch32_firefly_template.config;amp_path2:phytiumpi_aarch32_firefly_template.config;amp_path3:phytiumpi_aarch32_firefly_template.config
configs7 = amp_path1:d2000_aarch64_test_template.config;amp_path2:d2000_aarch64_test_template.config;amp_path3:d2000_aarch64_test_template.config
configs8 = amp_path1:d2000_aarch32_test_template.config;amp_path2:d2000_aarch32_test_template.config;amp_path3:d2000_aarch32_test_template.config
# 引导程序加载地址值
# 格式：bootstrap<num> = configs<num>:new_boot_code(用来引导多核心启动镜像的代码)目录中代码的链接地址

bootstrap1 = configs1:0xb0120000
bootstrap2 = configs2:0xb0120000
bootstrap3 = configs3:0xb0120000
bootstrap4 = configs4:0xb0120000
bootstrap5 = configs5:0xb0120000
bootstrap6 = configs6:0xb0120000
bootstrap7 = configs7:0xb0120000
bootstrap8 = configs8:0xb0120000
```

1. 配置格式` amp_path[num] `时，请根据实际amp_path例程的路径进行配置，可以不是同一目录下，使用其他路径地址来索引代替(但是需要修改部分参数)

2. 变量` configs[num] `配置的格式如代码中注释所示，注意区分 配置文件的名字，具体名字查阅例程中configs目录下的名称，以 ` ../amp1/configs `目录下运行e2000q AArch64为例，则是使用` amp_path2:e2000q_aarch64_demo_template.config `，因为` amp_path2 = ../amp1 `。你可以在` ../amp1/configs `目录下找到e2000q_aarch64_demo_template.config文件，我们会以此配置编译此目录的代码。

3. bootstrap的<num>，保持与configs的<num>一致，可以只写单个configs的加载配置如:

```
# 引导程序加载地址值
# 格式：bootstrap<num> = configs<num>:new_boot_code(用来引导多核心启动镜像的代码)目录中代码的链接地址

bootstrap4 = configs4:0xb0120000
```

### 3.2 如果不采用amp1或者amp2例程配置您的多核镜像，请 分别 在例程中进行以下操作

1. 确定好多核加载例程后，需要配置amp_path指向的例程运行在那个核心（注意soc型号区别），以及镜像加载地址保持区分

>  注：E2000Q采用的4核心，core0与core1为大核，core2与core3是小核，E2000D则是双小核心，core0与core1均为小核心

- 在所在amp_path例程目标路径下输入：

```
make menuconfig
```

- 进入 `Image information configuration` 推荐将amp例程放在core0启动，无启动延时,amp_path<num>放在core<num-1>上

![config](./figs/amp_config_image.png)

- 进入 ` Build setup → Linker Options ` 配置好镜像链接地址，推荐amp_path<num>例程镜像链接地址 ` Image load address `: 0x80100000、0x90100000、0xa0100000等位置

![linker](./figs/linker_options.png)

- 完成配置后，输入：

```
make backup_kconfig
```

- 将配置保存，方便步骤2 将配置文件正确的调用，用来编译出多核镜像，多个amp_path的配置项需要进行多次配置，根据 ` configs[num] =  ` 右侧进行一一对应，配置好后务必 ` make backup_kconfig `保存好配置到` ./configs/ `目录下，方便 ` amp_config.conf `文件使用。每个配置项只需要首次配置保存即可，当前例程为配置好的配置项，可以作为参考。

### 3.3 tools\build\makeall.mk文件中，添加多镜像打包操作以及多核唤醒boot_code的编译过程，如下所示:

- 完成好 ` configs<num> `的配置项后，在 ` amp_config.conf `文件所在例程文件夹的路径下,输入：

```
make amp_make
```

- 可以列出配置项：

![list_configs](./figs/list_configs.png)

- 使用configs1，E2000Q平台，aarch64模式，输入：

```
make amp_make AMP_CONFIG=configs1
```

![build_amp](./figs/build_amp.png)

- 此编译编译启动框架利用Python脚本来进行自动化操作：

```
amp_make:
# 基于当前目录下current_config.config 进行amp 操作
	@$(PYTHON) $(SDK_PYTHON_TOOLS_DIR)/amp_parse_config.py
	$(MAKE) -C  $(SDK_DIR)/tools/build/new_boot_code all -j AMP_IMG_EXPORT_IMG=$(PROJECT_DIR)/packed.bin BUILD_OUT_PATH=$(PROJECT_DIR)/build/boot_build IMAGE_OUT_NAME=packed_image IMAGE_OUTPUT=$(PROJECT_DIR)/
	cp ./packed_image.elf $(USR_BOOT_DIR)/baremetal.elf
```

1. 通过 ` tools/build/py_tools/amp_parse_config.py `文件，对amp_path[*]指向的目录进行自动化编译

2. 将编译好的多个例程可执行文件与启动引导程序` tools/build/new_boot_code `进行编译打包整合


## 4. 如何解决问题

> `<font size="1">`主要记录使用例程中可能会遇到的问题，给出相应的解决方案 `</font><br />`

1. 如果使用空白例程(未进行修改配置项，或者修改未使用` make backup_kconfig `保存就被amp_config.conf文件中变量调用的)进行amp编译：

![error0_pic](./figs/error0_pic.png)

- 链接地址冲突，这种状况需要按照3.2描述修改各个例程路径` Build setup → Linker Options `的链接地址以及镜像大小，调整提示的参数

2. 如果编译镜像没问题，镜像启动阶段发生如下错误：

![error1_pic](./figs/error1_pic.png)

- 则是没有配置指定镜像在那个核心启动，找不到elf头的`.image_info section`，boot程序无法指定核心去启动镜像，也只需按照3.2描述去配置`Image information configuration`
- 配置完成切记使用` make backup_kconfig `保存好配置
