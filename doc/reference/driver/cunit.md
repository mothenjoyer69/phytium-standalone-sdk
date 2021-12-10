<!--
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-10-21 10:19:01
 * @LastEditTime: 2021-10-21 10:26:29
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->

# CUNIT

## 1. 概述

- CUnit 是一个通过 C 语言编写的用于编写、管理和执行单元测试用例的C语言单元测试框架。它提供了一个简单的单元测试框架，并且为常用的数据类型提供了丰富的断言语句支持。

- CUnit是平台无关的框架与各种用户接口的组合。核心框架为管理测试注册表，套件和测试用例提供了基本支持。用户接口便于与框架交互以运行测试和查看结果。

- 本模块提供了FT2000/4、D2000平台的CUNIT单元测试功能

- 本模块需使用FATFS生成xml格式的测试报告，使用YMODEM协议上传xml文件到PC端


## 2. 功能


- cunit相关的源文件如下，
- third-party/cunit

```
.
├── Automated.c
├── Basic.h
├── Console.c
├── CUError.c
├── TestDB.c
└── TestRun.c
```

## 3. 配置方法


以下部分将指导您完成 CUNIT 的软件配置:

### 3.1 使用 CUNIT 单元测试框架

- 使能 CONFIG_USE_CUNIT 配置
- 初始化 cunit 框架
- 调用 cunit 提供的 API 添加测试用例

### 3.2 使用 FATFS 文件系统模块

- 使能 CONFIG_USE_FATFS 配置
- 初始 fatfs 模块
- 调用 fatfs 提供的 API 生成 xml 格式的测试报告

### 3.3 使用 YMODEM 协议上传文件

- 使能 CONFIG_USE_YMODEM 配置
- 调用 ymodem 提供的 API 上传 xml 格式的测试报告到PC端
- 使用IE浏览器查看测试报告

## 4 应用示例

### [fcunit](../../../baremetal/example/system/cunit_test/README.md)

## 4. API参考

- 参考[CUNIT 指南](http://cunit.sourceforge.net/)