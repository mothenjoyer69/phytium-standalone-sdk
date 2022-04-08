## 1. 头文件

- 为保证唯一性, 头文件的命名应该基于所在项目源代码树的全路径. 例如, 项目 foo 中的头文件 foo/src/bar/baz.h 可按如下方式保护:

``` c
  #ifndef FOO_BAR_BAZ_H
  #define FOO_BAR_BAZ_H
  ...
  #endif // FOO_BAR_BAZ_H
```

### 1.1 内联函数

- 只有当函数只有 10 行甚至更少时才将其定义为内联函数.

### 1.2 #include 的路径及顺序

- 项目内头文件应按照项目源代码目录树结构排列, 避免使用 UNIX 特殊的快捷目录 . (当前目录) 或 .. (上级目录).

-禁止包含用不到的头文件 
很多系统中头文件包含关系复杂，开发人员为了省事起见，可能不会去一一钻研，直接包含一切想到的头文件，甚至有些产品干脆发布了一个god.h，其中包含了所有头文件，然后发布给各个项目组使用，这种只图一时省事的做法，导致整个系统的编译时间进一步恶化，并对后来人的维护造成了巨大的麻烦。
按字母顺序分别对每种类型的头文件进行二次排序是不错的主意。
举例来说, `foo/internal/fooserver.c` 的包含次序如下:

```
#include "foo/public/fooserver.h" // 优先位置
#include <sys/types.h>
#include <unistd.h>

#include <hash_map>
#include <vector>

#include "base/basictypes.h"
#include "base/commandlineflags.h"
#include "foo/public/bar.h"
```
您所依赖的符号 (symbols) 被哪些头文件所定义，您就应该包含（include）哪些头文件，前置声明 (forward declarations) 情况除外。比如您要用到 bar.h 中的某个符号, 哪怕您所包含的 foo.h 已经包含了 bar.h, 也照样得包含 bar.h, 除非 foo.h 有明确说明它会自动向您提供 bar.h 中的 symbol. 不过，凡是 c 文件所对应的「相关头文件」已经包含的，就不用再重复包含进其 c 文件里面了，就像 foo.c 只包含 foo.h 就够了，不用再管后者所包含的其它内容.

### 1.3 调用外部函数接口
建议通过包含头文件的方式使用其他 .c 提供的接口，不建议在.c 中通过 extern 的方式使用外部函数接口、变量 
若a.c使用了b.c定义的foo()函数，则应当在b.h中声明extern int foo(int input)；并在a.c中通过#include <b.h>来使用foo。不建议通过在a.c中直接写extern int foo(int input);来使用foo，后面这种写法容易在foo改变时可能导致声明和定义不一致。

## 2. 函数

### 2.1 参数顺序

- 函数的参数顺序为: 输入参数在先, 后跟输出参数.

- 输入参数通常是值参或 const 引用, 输出参数或输入/输出参数则一般为非 const 指针.

- 特别要注意, 在加入新参数时不要因为它们是新参数就置于参数列表最后, 而是仍然要按照前述的规则, 即将新的输入参数也置于输出参数之前.

### 2.2 编写简短函数

- 我们倾向于编写简短, 凝练的函数.

- 我们承认长函数有时是合理的, 因此并不硬性限制函数的长度. 如果函数超过 40 行, 可以思索一下能不能在不影响程序结构的前提下对其进行分割.

## 3 命名约定

### 3.1 通用命名规则

- 函数命名, 变量命名, 文件命名要有描述性; 少用缩写.

- 尽可能使用描述性的命名, 别心疼空间, 毕竟相比之下让代码易于新读者理解更重要. 不要用只有项目开发者能理解的缩写, 也不要通过砍掉几个字母来缩写单词.

```
int price_count_reader;    // 无缩写
int num_errors;            // "num" 是一个常见的写法
int num_dns_connections;   // 人人都知道 "DNS" 是什么
```
错误示例：
```
int n;                     // 毫无意义.
int nerr;                  // 含糊不清的缩写.
int n_comp_conns;          // 含糊不清的缩写.
int wgc_connections;       // 只有贵团队知道是什么意思.
int pc_reader;             // "pc" 有太多可能的解释了.
int cstmr_id;              // 删减了若干字母.
```
除了常见的通用缩写以外，不使用单词缩写，不得使用汉语拼音；寄存器缩写遵循芯片手册命名。
一些单词有大家公认的缩写，常用单词的缩写必须统一。
对于某个系统使用的专用缩写应该在注释或者某处做统一说明。
```
argument 可缩写为 arg
buffer 可缩写为 buff
address可缩写为 addr
clock 可缩写为 clk
command 可缩写为 cmd
compare 可缩写为 cmp
configuration 可缩写为 cfg
device 可缩写为 dev
error 可缩写为 err
hexadecimal 可缩写为 hex
increment 可缩写为 inc
initialize 可缩写为 init
maximum 可缩写为 max
message 可缩写为 msg
minimum 可缩写为 min
parameter 可缩写为 para
previous 可缩写为 prev
register 可缩写为 reg
semaphore 可缩写为 sem
statistic 可缩写为 stat
synchronize 可缩写为 sync
```
用正确的反义词组命名具有互斥意义的变量或相反动作的函数
```
add/remove begin/end create/destroy
insert/delete first/last get/release
increment/decrement put/get add/delete
lock/unlock open/close min/max
old/new start/stop  next/previous
source/target show/hide  send/receive
source/destination copy/paste up/down
```
### 3.2 文件命名

- 文件名要全部小写, 使用下划线 (\_) 作为连接
例如wdt的驱动文件命名为
```
fwdt/fwdt_hw.c
```

### 3.3 类型命名 (结构体，枚举等数据类型)
所有类型命名 —— 结构体, 类型定义 (typedef), 枚举, 类型模板参数,
均使用相同约定, 即以大写字母开始, 每个单词首字母均大写, 不包含下划线. 
例如:
函数、结构体、宏、枚举的命名需要加上子模块名
函数名定义：
```
void FWdtRefresh（）；
```
结构体名定义：
```
typedef struct
{
    UrlTableProperties *, 
    int
}FWdtProperty;
```
枚举和宏命名参考函数名和结构体命名


### 3.4 变量命名

禁止使用单字节命名变量，但允许定义i 、j、k作为局部循环变量；

- 变量 (包括函数参数) 和数据成员名一律小写, 单词之间用下划线连接. 结构体的成员变量和变量一致, 如:  
```
a_struct_data_member, a_class_data_member*
```

* 普通变量命名

```
char table_name;  /*用下划线.*/
```

- 结构体变量

* 结构体数据成员可以和普通变量一样, 不用像类那样接下划线:

```
struct 
{
  char name;
  int num_entries;
  
};
```

### 3.5 常量命名

- const 的变量, 或在程序运行期间其值始终保持不变的, 基本类型的命名例如:

```
const int DAYS_IN_WEEK = 7;
```

### 3.6 函数命名
注：参考 3.3 类型命名
都以模块名开头FWdtxxxx
- 常规函数使用大小写混合(大驼峰), 取值和设值函数则要求与变量名匹配:
一般来说, 函数名的每个单词首字母大写 (即 “驼峰变量名” 或 “帕斯卡变量名”), 没有下划线. 
对于首字母缩写的单词, 更倾向于将它们视作一个单词进行首字母大写 (例如, 写作 FWdtStartRpc() 而非 FWdt_StartRPC()).
```
FWdtAddTableEntry()
DeleteUrl()
OpenFileOrDie()
MyExcitingFunction()
GetCurrentDirectory(DWORD buff_length, DWORD buff)

```

### 3.7 枚举命名

- 单独的枚举值应该采用 const 常量 的命名方式 .

- 常规函数使用大小写混合, 取值和设值函数则要求与变量名匹配:

注： 枚举值和常量命名方式一致；
```
enum UrlTableErrors 
{
    FWDT_OK = 0,
    FWDT_ERR_OUT_OF_MEMORY,
    FWDT_ERR_GENERAL,
};
```

### 3.8 宏定义

- 采用全大写

```
MY_MACRO_THAT_SCARES_SMALL_CHILDREN.
```

## 4 注释

- 注释虽然写起来很痛苦, 但对保证代码可读性至关重要. 下面的规则描述了如何注释以及在哪儿注释. 当然也要记住: 注释固然很重要, 但最好的代码应当本身就是文档. 有意义的类型名和变量名, 要远胜过要用注释解释的含糊不清的名字.

### 4.1 文件注释

- 使用/*  */

### 4.2 文件注释

- 在每一个文件开头加入版权公告.

- 文件注释描述了该文件的内容. 如果一个文件只声明, 或实现, 或测试了一个对象, 并且这个对象已经在它的声明处进行了详细的注释, 那么就没必要再加上文件注释. 除此之外的其他文件都需要文件注释.

法律公告和作者信息

- 每个文件都应该包含许可证引用. 为项目选择合适的许可证版本.(比如, Apache 2.0, BSD, LGPL, GPL)

- 开源版本

```
<!--
 * Copyright : (C) 2022 Phytium Information Technology, Inc. 
 * All Rights Reserved.
 *  
 * This program is OPEN SOURCE software: you can redistribute it and/or modify it  
 * under the terms of the Phytium Public License as published by the Phytium Technology Co.,Ltd,  
 * either version 1.0 of the License, or (at your option) any later version. 
 *  
 * This program is distributed in the hope that it will be useful,but WITHOUT ANY WARRANTY;  
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the Phytium Public License for more details. 
 *  
 * 
 * FilePath: code_convention.md
 * Date: 2022-03-08 19:37:19
 * LastEditTime: 2022-03-10 10:12:05
 * Description:  This file is for 
 * 
 * Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->
```

### 4.3 函数注释

- 函数声明处的注释描述函数功能; 定义处的注释描述函数实现.

- 基本上每个函数声明处前都应当加上注释, 描述函数的功能和用途. 只有在函数的功能简单而明显时才能省略这些注释(例如, 简单的取值和设值函数). 注释使用叙述式 (“Opens the file”) 而非指令式 (“Open the file”); 注释只是为了描述函数, 而不是命令函数做什么. 通常, 注释不会描述函数如何工作. 那是函数定义部分的事情.

```
- 函数的输入输出.
  对类成员函数而言: 函数调用期间对象是否需要保持引用参数, 是否会释放这些参数.
  函数是否分配了必须由调用者释放的空间.
  参数是否可以为空指针，参数的取值范围.
  是否存在函数使用上的性能隐患.
```

```
/**
 * @name: _set_cntfrq
 * @msg:  Set CNTFRQ,This register is provided so that software can discover the frequency of the system counter. It must
 *   be programmed with this value as part of system initialization.
 * @param {u32} clock_frequency:  , Indicates the system counter clock frequency, in Hz.
 *
 */
```

- 不要 从 .h 文件或其他地方的函数声明处直接复制注释. 简要重述函数功能是可以的, 但注释重点要放在如何实现上.
- 注释不是为了名词解释（what），而是说明用途（why）

### 4.4 变量注释

- 通常变量名本身足以很好说明变量用途. 某些情况下, 也需要额外的注释说明.

全局变量

- 和数据成员一样, 所有全局变量也要注释说明含义及用途, 以及作为全局变量的原因. 比如:

```
/* The total number of tests cases that we run through in this regression test. */
 const int NUM_TEST = 6;
```
全局变量要有较详细的注释，包括对其功能、取值范围以及存取时注意事项等的说明
```
/* The ErrorCode when SCCP translate */
/* Global Title failure, as follows */ /* 变量作用、含义*/
/* 0 －SUCCESS 1 －GT Table error */
/* 2 －GT error Others －no use */ /* 变量取值范围*/
/* only function SCCPTranslate() in */
/* this modual can modify it, and other */
/* module can visit it through call */
/* the function GetGTTransErrorCode() */ /* 使用方法*/
BYTE tranErrorCode;

```

### 4.5 实现注释

注释应放在其代码上方相邻位置或右方，不可放在下面，如放于上方则需与其上面的代码用空行隔开，且与下方代码缩进相同；

```
/* active statistic task number */
#define MAX_ACT_TASK_NUMBER 1000
#define MAX_ACT_TASK_NUMBER 1000 

```
可按如下形式说明枚举/数据/联合结构。

```
/* sccp interface with sccp user primitive message name */
enum SCCP_USER_PRIMITIVE
{
    N_UNITDATA_IND, /* sccp notify sccp user unit data come */
    N_NOTICE_IND, /* sccp notify user the No.7 network can not transmission this message */
    N_UNITDATA_REQ, /* sccp user's unit data transmission request*/
};

```

- 巧妙或复杂的代码段前要加注释. 比如:

```
/* Divide result by two, taking into account that x
 contains the carry from the add. */
for (int i = 0; i < result->size(); i++) 
{
  x = (x << 8) + (*result)[i];
  (*result)[i] = x >> 1;
  x &= 1;
}
```
