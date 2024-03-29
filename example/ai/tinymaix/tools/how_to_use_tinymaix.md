## TinyMaix简介
TinyMaix是国内sipeed团队开发一个轻量级AI推理框架, 可以让在嵌入式设备上运行轻量级深度学习模型。

设计原则：**易用性** > **移植性** > **速度** > **空间**

**关键特性**
- 核心代码少于**400行**(tm_layers.c+tm_model.c+arch_cpu.h), 代码段(.text)少于**3KB**   
- 低内存消耗，甚至**Arduino ATmega328** (32KB Flash, 2KB Ram) 都能基于TinyMaix跑mnist(手写数字识别)
- 支持**INT8/FP32/FP16**模型，实验性地支持**FP8**模型，支持keras h5或tflite模型转换 
- 友好的用户接口，只需要load/run模型~
- 支持全静态的内存配置(无需malloc)
- [MaixHub](https://maixhub.com) **在线模型训练**支持

## API接口
### 加载模型
```c
tm_err_t tm_load  (tm_mdl_t* mdl, const uint8_t* bin, uint8_t*buf, tm_cb_t cb, tm_mat_t* in);  
```
mdl: 模型句柄;   
bin: 模型bin内容;   
buf: 中间结果的主缓存;如果NULL，则内部自动malloc申请；否则使用提供的缓存地址
cb: 网络层回调函数;   
in: 返回输入张量，包含输入缓存地址 //可以忽略之，如果你使用自己的静态输入缓存

### 移除模型
```c
void tm_unload(tm_mdl_t* mdl);   
```
mdl: 模型句柄; 

### 输入数据预处理
```c
tm_err_t tm_preprocess(tm_mdl_t* mdl, tm_pp_t pp_type, tm_mat_t* in, tm_mat_t* out);    
``` 
mdl: 模型句柄; 
pp_type:
    TMPP_FP2INT    //用户自己的浮点缓存转换到int8缓存
    TMPP_UINT2INT  //典型uint8原地转换到int8数据；int16则需要额外缓存
    TMPP_UINT2FP01 //uint8转换到0~1的浮点数 u8/255.0  
    TMPP_UINT2FPN11//uint8转换到-1~1的浮点数
in: 输入图片的参数
out: 输出处理后的数据
### 运行模型
```c
tm_err_t tm_run (tm_mdl_t* mdl, tm_mat_t* in, tm_mat_t* out);    
```
mdl: 模型句柄
in: 图片参数
out: 推理结果
## 如何进行配置
在`example/ai/tinymaix/`目录下输入`make menconfig`进入工程配置页面。
- Third-party configuration->Use TinyMaix->TinyMaix configuration

Arch type默认选择`ARM Cortex7 etc.`

![tinymaix_kconfig](./fig/tinymaix_kconfig.png)

Option level有两种优化方案，不开启优化或者对速度方面进行优化，速度优化会提升推理速度，但需要消耗更大资源

![opt_level](./fig/opt_level.png)

模型数据类型，支持两种方案，int8/fp32，具体要根据使用的模型框架来决定
(int8模型可以提升推理速度，fp32可以实现更高的准确性)

![model_type](./fig/model_type.png)

## 如何使用已适配模型
### mnist手写数字识别
使用已搭载的mnist模型，用于识别1-10的手写数字，需要将一张黑底白字的图片转化为28*28大小的灰度图，然后将灰度图转化为灰度数组，最后把灰度数组作为参数传入。
在当前`tools/`目录下，可以使用脚本`mnist_conv_imgs_to_arr.py`来实现上述操作，具体步骤如下：
1. 将待使用的图片`test.png`放入当前`tools/`目录下
2. 输入以下指令进行转换
```
python3 mnist_conv_imgs_to_arr.py 28 test.png out.png
```
3. 此时在当前目录下会创建`pic.h`文件，该文件中写入了转换后的灰度数组，如下图所示
![mnist_pic_arr](./fig/mnist_pic_arr.png)
4. 将该数组`mnist_pic[]`作为参数传入用例即可，具体可在用例中自行查看。

### vww人形判断
使用已搭载的vww模型，用于识别图片中是否有人，需要将一张96*96的图片转化为RGB数组，然后作为参数传入。
在当前`tools/`目录下，可以使用脚本`conv_imgs_to_rgb_arr.py`来实现上述操作，具体步骤如下：
1. 将待使用的图片`test.png`放入当前`tools/`目录下
2. 输入以下指令进行转换
```
python3 conv_imgs_to_rgb_arr.py 96 test.png out.png
```
3. 此时在当前目录下会创建`pic.h`文件，该文件中写入了转换后的灰度数组，如下图所示
![vww_pic_arr](./fig/vww_pic_arr.png)
4. 将该数组`vww_pic[]`作为参数传入用例即可，具体可在用例中自行查看。

### mbnet物品分类
使用已搭载的mbnet模型，用于对传入的图片进行识别分类，需要将一张`128*128`或`96*96`的图片转化为RGB数组，然后作为参数传入。
在当前`tools/`目录下，可以使用脚本`conv_imgs_to_rgb_arr.py`来实现上述操作，具体步骤如下：
1. 将待使用的图片`test.png`放入当前`tools/`目录下
2. 输入以下指令进行转换
```
python3 conv_imgs_to_rgb_arr.py 96 test.png out.png
python3 conv_imgs_to_rgb_arr.py 128 test.png out.png
```
3. 此时在当前目录下会创建`pic.h`文件，该文件中写入了转换后的灰度数组，如下图所示
![mbnet_pic_arr](./fig/mbnet_pic_arr.png)
4. 将该数组`mbnet_pic[]`作为参数传入用例即可，具体可在用例中自行查看。

## 如何训练并搭载模型

### 通过keras/tensorflow等训练模型，使用脚本工具进行格式转换

![how_to_trans_model](./fig/how_to_trans_model.png)

- 使用keras/tensorflow完成训练并保存h5模型，然后使用以下脚本完成模型转换，以已训练好的`mnist_valid.h5`为例

1. `h5_to_tflite.py`转换h5模型到浮点或者int8量化的tflite模型
参数1：脚本名`h5_to_tflite.py`
参数2：输入要转化的h5模型`mnist_valid.h5`
参数3：输出转化后的tflite模型`mnist_valid_test.tflite`
参数4：是否全整形化
参数5：样本路径，如果参数4为1，则需要准备一些样本，整形量化需要提取一些特征
参数6：`Oto1`或`n1to1`代码图片归一化的两种不同方式
```
python3 h5_to_tflite.py mnist_valid.h5 mnist_valid_test.tflite 1 quant_img_mnist/ 0to1
```
2. `ftlite2tmdl.py`将tflite格式转为tmdl格式
参数1：脚本名`ftlite2tmdl.py`
参数2：输入要转化的tflite模型`mnist_valid_test.tflite`
参数3：输出转化后地tmdl模型`mnist_valid_test_int8.tmdl`
参数4：数据类型(支持：fp32，int8，int16，fp16，fp8_143，fp8_152)
参数5：输出是否反量化
参数6：in_dims输入图像尺寸，多维使用逗号隔开
参数7：out_dims输出维度
参数8：大端小端，0为小端(默认)，1为大端
```
python3 ftlite2tmdl.py mnist_valid_test.tflite mnist_valid_test_int8.tmdl int8 1 28,28,1 1 0
```
3. 执行脚本后得到mnist_valid_test_int8.tmdl以及模型序列化数组mnist_valid_test_int8.h，便于嵌入式中使用，将.h文件移植进编译环境
### 通过MaixHub进行在线模型训练
上述训练步骤需要熟练使用keras/tensorflow等工具，如果只训练一些轻量级模型，推荐使用MaixHub在线训练
- 登录[MaixHub](https://maixhub.com/)网站，注册账号

![maixhub_sign_in](./fig/maixhub_sign_in.png)

- 点击模型训练，选择训练的方向，以手写数字识别为例，类型选择图像分类

![maixhub_new_project](./fig/maixhub_new_project.png)

- 准备好数据集，并上传数据集和验证集，要为上传图片打上对应标签，如手写数字3的图片，标签要写为3

![maixhub_new_dataset0](./fig/maixhub_new_dataset0.png)

![maixhub_new_dataset1](./fig/maixhub_new_dataset1.png)

![maixhub_new_dataset2](./fig/maixhub_new_dataset2.png)

- 开始训练模型平台选择TinyMaix

![maixhub_begin_tran](./fig/maixhub_begin_tran.png)

- 点击手动部署，现在压缩文件，解压后得到模型.h文件，加入编译进行测试

![maixhub_download_model](./fig/maixhub_download_model.png)




