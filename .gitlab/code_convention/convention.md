# Standalone SDK 编码规范 v0.2

last modification: 2022/5/12 

## 1. 前言

### 1.1. 目的

总体原则是，代码需要在保证功能正确的前提下，满足**可读**、**可维护**、**安全**、**可靠**、**可测试**、**高效**、**可移植**的特征要求

### 1.2 说明

**规则**：编程时必须遵守的约定
**建议**：编程时必须加以考虑的约定

> 无论是“规则”还是“建议”，都必须理解该条目这么规定的原因，并努力遵守

**例外**：在不违背总体原则，经过充分考虑，有充足的理由的前提下，可以适当违背规范中约定，**例外**情况常见于下面几种情况，
- 第三方代码，对于外部开源代码，外部开源代码，修改时尽量保持其本来的风格
- 历史遗留代码，对于编码规范发布前合入的代码，不需要专门进行修改
- 协议特殊字段，架构和协议官方文档中定义的专用字段（如ARM系统寄存器名，USB协议中的字段），可以考虑保留本身的命名，方便后续查阅和理解

**正例**：符合规范的例子
**反例**：不符合规范的例子

### 1.2. 适用范围

## 2. 组件接口规范

#### 【规则】组件模块要放置在合适的层次，模块的依赖关系要清晰

- 例如，驱动代码放在应用层不合适
- 比如下层驱动依赖上层组件不合适

#### 【建议】接口尽量保持了单一职责

- 一个接口做一件事，降低接口的使用和维护成本

#### 【建议】避免频繁修改接口，修改后的接口尽量保持兼容

- 尽量不改变接口的名称和接口的形式，避免在应用代码中频繁出现不兼容的现象

#### 【建议】接口中要进行充分的错误处理

- 接口处理了所有的输入情况，可以恢复的错误返回错误码，不能恢复的断言掉

#### 【建议】模块接口的参数合法性检查由接口函数负责

- 对于模块外部传入的参数，必须进行合法性检查，保护程序免遭非法输入数据的破坏

#### 【建议】模块内部函数参数的合法性检查，由调用者负责

- 模块内部函数调用，缺省由调用者负责保证参数的合法性，如果都由被调用者来检查参数合法性，可能会出现同一个参数，被检查多次，产生冗余代码，很不简洁

#### 【建议】函数的指针参数如果不是用于修改所指向的对象就应该声明为指向const的指针

- const 指针参数，将限制函数通过该指针修改所指向对象，使代码更牢固、安全

#### 【建议】接口函数参数个数不超过5个

- 函数的参数过多，会使得该函数易于受外部（其他部分的代码）变化的影响，从而影响维护工作。函数的参数过多同时也会增大测试的工作量
- 函数的参数个数不要超过5个，如果超过可以考虑:
1. 看能否拆分函数
2. 看能否将相关参数合在一起，定义结构体

#### 【建议】方法类接口尽量成对出现

- 有init就有deinit, 有set就有get, 除非对称的操作不存在


## 3. C语言编程规范

### 3.1 命名方法

#### 【规则】命令风格有大驼峰风格(FCamelCase)、内核风格(unix_like)和全大写风格(FMACRO_LIKE)三种，适用下表中的类型

- 大驼峰风格(FCamelCase)：大小写字母混用，单词连在一起，不同单词间通过单词首字母大写来分开
- 内核风格(unix_like/funix_like)：全小写，下划线分割
- 全大写风格(FMACRO_LIKE): 全大写，下划线分割

| 命名风格                  |   适用类型                 |
| ----------------------   | ---------------------------- | 
| 大驼峰风格(FCamelCase)    |   函数，结构体类型，枚举类型，联合体类型  | 
| 内核风格(unix_like)       |   文件名，变量，常量，函数参数，宏参数, 结构体中字段，联合体中成员, goto 标签 | 
| 全大写风格(FMACRO_LIKE)   |   宏，枚举值   | 

> Note: 常量是指const 修饰的基本数据类型，如const u8, 不包括数组、结构体和联合体

#### 【建议】暴露在头文件的外层符号要以F开头，符合名的组织方式是 F + "模块名" + "符号含义"

- 结构体类型，枚举类型，联合体类型，接口函数，extern的常量等可以直接被引用，属于外层符号，要以F开头
- 结构体中字段，联合体中成员，函数参数等不会被直接引用，不以F开头

#### 【建议】不推荐使用‘-’作为符号的分隔符，特别是在文件命名中

#### 【建议】函数命名要遵循阅读习惯

建议使用以下3种结构，
- 动作类函数名，可以使用动宾结构
```c
AddTableEntry() /* OK */
DeleteUser()    /* OK */
GetUserInfo()   /* OK */
```

- 判断型函数，可以用形容词
```c
DataReady()     /* OK */
IsRunning()     /* OK */
JobDone()       /* OK */
```

- 数据型函数，使用动词或者名词
```c
TotalCount()    /* OK */
GetTotalCount() /* OK */
```

【正例】
- 下面例子中，枚举类型FPinPull使用大驼峰风格，枚举值FPIN_PULL_NONE使用全大写风格，符号所属的模块名为Pin，同时符号对外可见，以F开头
```c
- fpinctrl.h
typedef enum
{
    FIOPAD_PULL_NONE = 0b00,
    FIOPAD_PULL_DOWN = 0b01,
    FIOPAD_PULL_UP = 0b10,

    FIOPAD_NUM_OF_PULL
} FPinPull; /* 引脚上下拉配置 */
```

【正例】
- 下面例子中，结构体类型FWdtConfig使用大驼峰风格，结构体中字段instance_id使用内核风格，不用以F开头
```c
- fwdt.h
typedef struct
{
    u32 instance_id;/* wdt id */
    uintptr refresh_base_addr;/* wdt refresh base addr */
    uintptr control_base_addr;/* wdt control base addr */
    u32 irq_num;    /* wdt ir num */
    u32 irq_prority;/* wdt irq priority */
    const char *instance_name;/* instance name */
}FWdtConfig;/* wdt config */
```

【反例】
- 接口函数FtDumpHexWord应该命名为FDebugDumpHexWord, 以F开头，体现模块名, 文件名ft_debug.h应该写成fdebug.h
```c
- fdebug.h
void FtDumpHexWord(const u32 *ptr, u32 buflen);
```

【反例】
- 枚举类型FtErrorCodeModuleMask应该写成FErrCodeModuleMask, 枚举值ErrorModGeneral应该写成FERR_CODE_MOD_GENERAL,
文件名ft_error_code.h应该写成ferror_code.h
```c
- ferror_code.h
typedef enum
{
    ErrorModGeneral = 0,
    ErrModBsp,
    ErrModAssert,
    ErrModPort,
    StatusModBsp,
    ErrModMaxMask = 255,

} FtErrorCodeModuleMask;
```

【反例】
- 不好的文件命名，比如大小写混用，或者使用'-'，可读性差，未标明源文件属于那个模块
```
farm_smccc.h
Cmd_md.c
```

> Note: 这里的命名针对c文件，不适用于makefile，Kconfig等文件命名
> Note: 不大小写混用的原因是，不同系统对文件名大小写处理会不同（如 MicroSoft 的 DOS, Windows 系统不区分大小写，但是 Unix / Linux, Mac 系统则默认区分）
> Note: 不使用使用'-'的原因是容易引起误解，而且变量名不支持'-'

- 好的文件命名，保持了较高的可读性
```
fgic_cpu_interface.h
```

#### 【建议】标识符的命名要清晰、明了，有明确含义

- 使用完整的单词或大家基本可以理解的缩写，避免使人产生误解
- 一些常见的缩写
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

- 用正确的反义词组命名具有互斥意义的变量或相反动作的函数
```
    add/remove begin/end create/destroy
    insert/delete first/last get/release
    increment/decrement put/get add/delete
    lock/unlock open/close min/max
    old/new start/stop  next/previous
    source/target show/hide  send/receive
    source/destination copy/paste up/down
```

【反例】

```c
u8 dat01;
void Set00(uint_8 c); /* Bad， 令人疑惑的命名 */
```


### 3.2 排版格式

#### 【规则】使用空格进行缩进，每次缩进4个空格

- 几乎所有的集成开发环境（IDE）和代码编辑器都支持配置将Tab键自动扩展为4空格输入，请配置你的代码编辑器支持使用空格进行缩进

#### 【规则】使用BSD缩进风格，花括号{新起一行

- 换行时，函数左右大括号另起一行放行首，并独占一行


【正例】

- 保持BSD缩进风格
```c
    else if (!strcmp(argv[1], "dump"))
    {
        EthLinkDumpInfo();
    }

    ...

static int FGmacCmdEntry(int argc, char *argv[])
{
    int ret = 0;

    ...
}
```

【反例】

- 不使用内核常用的K&R风格
```c
typedef struct {
	Elf32_Sword d_tag; /* controls meaning of d_val */
	union {
		Elf32_Word d_val; /* Multiple meanings - see d_tag */
		Elf32_Addr d_ptr; /* program virtual address */
	} d_un;
} Elf32_Dyn;
```

#### 【规则】禁止 if/else/else if 写在同一行


【反例】
- 不符合规范的案例
```
if (someConditions) { ... } else { ... } // Bad: else 与 if 在同一行
```

#### 【建议】函数声明、定义的返回类型和函数名在同一行；函数参数列表换行时应合理对齐

- 在声明和定义函数的时候，函数的返回值类型应该和函数名在同一行。
- 函数参数列表换行时，应合理对齐。
- 参数列表的左圆括号总是和函数名在同一行，不要单独一行；右圆括号总是跟随最后一个参数。

【正例】

- 保持对齐
```c
FError FGdmaBdlTransfer(FGdma *instance_p, FGdmaChIndex index,
                        u32 direction, struct FGdmaBdlDesc *bdl_desc_p,
                        u32 desc_num);
```

#### 【建议】条件语句/循环语句必须要使用大括号

- 条件语句都需要使用大括号，即便只有一条语句。

> Note: 代码逻辑直观，易读；
>       在已有条件语句代码上增加新代码时不容易出错；
>       对于在条件语句中使用函数式宏时，没有大括号保护容易出错（如果宏定义时遗漏了大括号）。


【反例】

```c
void FSdmmcSetWriteDMA(uintptr base_addr, 
        uintptr card_addr, u32 blk_cnt, const void *buf_p)
{
    ...
}
```

#### 【建议】switch 语句的 case/default 要缩进一层

【正例】

```
switch (var) 
{
    case 0:             /* Good: 缩进 */
        DoSomething1(); /* Good: 缩进 */
        break;
    case 1:             /* Good: 带大括号格式 */
    {           
        DoSomething2();
        break;
    }
    default:
        break;
}
```

#### 【建议】表达式换行要保持换行的一致性，操作符放行末

【正例】

- 操作符、连接符放在行末，表示“未结束，后续还有”
```
    do
    {
        int result = reallyReallyLongVariableName1 +    /* Good: 加号留在行末 */
                    reallyReallyLongVariableName2;
    } while ((FSDIO_CIU_CLK_READY != reg_val) && /* Good: && 留在行末 */
             (FSDIO_CIU_CLK_READY) && 
             (retries-- > 0));            
```

#### 【建议】多个变量定义和赋值语句不要写在一行

- 每行最好只有一个变量初始化的语句，更容易阅读和理解

【正例】

```c
u32 reg_val;
u8 i;
s8 mac_addr[6] = {0};
u32 rx_buf_num;
```

【反例】

```c
int max_count = 10; bool is_completed = false; /* Bad：多个初始化放在了同一行 */
int point_x;
int point_y;
...
point_x = 1; point_y = 2;  /* Bad：多个变量赋值语句放同一行 */
```

#### 【建议】使用"指定初始化"（designated initializer）初始化结构体和联合体成员

- 如果编译器支持的话，按照这种方式进行初始化，每个成员的初始化单独一行

【正例】
```c
const FDdmaConfig fddma_cfg_tbl[FDDMA_INSTANCE_NUM] =
{
    [FDDMA_INSTANCE_0] = 
    {
        .id = FDDMA_INSTANCE_0,
        .base_addr = FDDMA_INSTANCE_0_BASE_ADDR,
        .irq_num = FDDMA_INSTANCE_0_IRQ_NUM,
        .irq_prority = 0
    },
    
    [FDDMA_INSTANCE_1] = 
    {
        .id = FDDMA_INSTANCE_1,
        .base_addr = FDDMA_INSTANCE_1_BASE_ADDR,
        .irq_num = FDDMA_INSTANCE_1_IRQ_NUM,
        .irq_prority = 0
    }
};
```

【反例】
- 没有进行指定初始化，每行初始化不止一个
```c
FGdmaConfig fgdma_configtable[FGDMA_NUM] = {
    {FGDMA_INSTANCE0, FGDMA_INSTANCE0_IRQ_NUM,
     FGDMA_INSTANCE0_BASE_ADDRESS,
    }
};
```

#### 【建议】空格和空行突出关键字和重要信息，每行代码尾部不要加空格

- if, switch, case, do, while, for 等关键字之后加空格
- 小括号内部的两侧，不要加空格
- 二元操作符（= + ‐ < > * / % | & ^ <= >= == !=）左右两侧加空格
- 一元操作符（& * + ‐ ~ !）之后不要加空格
- 三目操作符（? :）符号两侧均需要空格
- 结构体中表示位域的冒号，两侧均需要空格
- 前置和后置的自增、自减（++ --）和变量之间不加空格
- 结构体成员操作符（. ->）前后不加空格
- 大括号内部两侧有无空格，左右必须保持一致
- 逗号、分号、冒号（不含三目操作符和表示位域的冒号）紧跟前面内容无空格，其后需要空格
- 函数参数列表的小括号与函数名之间无空格
- 类型强制转换的小括号与被转换对象之间无空格
- 数组的中括号与数组名之间无空格
- 涉及到换行时，行末的空格可以省去 

【正例】

```c
typedef struct
{
    pool_t pool_addr;
    FSListNode list;
} FMempPoolList; 

...

FMempTag *cur_tag = memp->tags_list; /* = 前后加空格 */
FMempTag *nxt_tag;

while (NULL != cur_tag) /* 大括号内部两侧有无空格，左右必须保持一致 */
{
    nxt_tag = cur_tag->next;
    FMempFree(memp, cur_tag);
    cur_tag = nxt_tag;
}

...

tag->id = head_tag->id + 1; /* + 前后加空格 */

...

x = *p;     /* Good：*操作符和指针p之间不加空格 */
p = &x;     /* Good：&操作符和变量x之间不加空格 */
x = r.y;    /* Good：通过.访问成员变量时不加空格 */
x = r->y;   /* Good：通过->访问成员变量时不加空格 */

```

#### 【建议】相对独立的程序块之间、变量说明之后须加空行

【正例】
```c
void DemoFunc(void)
{
	u8 i;
	                                /*<---- Good 局部变量和语句间空一行 */
	/* 功能块 1 */
	for (i = 0; i < 10; i++)
	{
		//...
	}
	                                /*<---- Good 不同的功能块间空一行 */
	/* 功能块 2 */
	for (i = 0; i < 20; i++)
	{
		//...
	}
}
```


### 3.3 注释方法

#### 【规则】添加文件注释，包含许可证说明、文件的内容、修改信息等

【正例】

- 使用如下文件头，
```c
 * Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
 *
 * Licensed under the BSD 3-Clause License (the "License"); you may not use
 * this file except in compliance with the License. You may obtain a copy of
 * the License at
 *
 *     https://opensource.org/licenses/BSD-3-Clause
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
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
```

#### 【规则】添加函数注释，描述函数功能和输入输出参数

【正例】

```c
/**
 * @name: FPinGetFunc
 * @msg: 获取IO引脚当前的复用功能
 * @return {FPinFunc} 当前的复用功能
 * @param {FPinIndex} pin IO引脚索引
 * @note 参考编程手册，使用 FIOCTRL_INDEX 宏定义index的值
 */
FPinFunc FPinGetFunc(const FPinIndex pin)
```

#### 【规则】使用 /* */ 而不是 // 添加注释

- C++注释“//”并不被所有 C 编译器支持

#### 【建议】在接口函数头文件声明初简述函数功能

【正例】

```c
/* 设置IO引脚的上下拉 */
void FPinSetPull(const FPinIndex pin, FPinPull pull);
```

#### 【建议】在代码上方相邻位置或右方添加实现注释

【正例】

- 实现注释添加在上方或者右方
```c
    /* add new tag node as header */
    FMempTag *head_tag = memp->tags_list;
    tag->mem_addr = (uintptr)mem_addr;
    tag->mem_size = size; /* size must not be 0 */
    tag->status = status;
```

### 3.4 头文件写法

- 头文件是模块或文件的对外接口
- 头文件中适合放置接口的声明，不允许放置实现（内联函数除外）
- 头文件应当职责单一，不要把不相干的内容放在同一个头文件
- 头文件的扩展名为.h，不使用.inc

#### 【规则】头文件必须编写#define保护，防止重复包含

【正例】

```c
#ifndef  BOARD_D2000_FIOCTRL_H
#define  BOARD_D2000_FIOCTRL_H

...

#endif
```

#### 【规则】头文件要加上extern "C"

- extern "C" 通常出现在 C，C++ 混合编程的情况下

【正例】

```c
#ifdef __cplusplus
extern "C"
{
#endif

...

```

#### 【建议】#include 的路径及顺序按照“库头文件”-》“SDK公共头文件”-》“组件头文件”-》“其它头文件”的顺序

【反例】

```c
#include "fgic.h"
#include "fgic_distributor.h"
#include "fgic_cpu_interface.h"
#include "fgic_redistributor.h" /* BAD 本模块组件头文件放在系统头文件前面 */
#include "fgic_hw.h"
#include "ftypes.h"
#include "fkernel.h" /* Bad, SDK公共头文件 放在本模块组件头文件后面 */
#include "fassert.h"
#include "fdebug.h"
```

【正例】

```c
#include <stdlib.h>
#include <string.h>
#include <stdio.h> /* 库头文件 */

#include "strto.h"
#include "fassert.h"
#include "fdebug.h"
#include "fparameters.h" /* SDK公共头文件 */

/* file system */
#include "ff.h"
#include "../src/shell.h" /* 组件头文件 */

#incldue "fxx.h" /* 其它头文件 */

```

#### 【建议】不用include用不到的头文件

### 3.4 编程实践

#### 3.4.1 宏和常量的使用

##### 【规则】定义宏时，宏参数要使用完备的括号

- 宏参数在宏展开时只是文本替换，在编译时再求值。文本替换后，宏包含的语句跟调用点代码合并。
- 合并后的表达式因为操作符的优先级和结合律，可能会导致计算结果跟期望的不同，尤其是当宏参数在一个表达式中时
- 但是要避免滥用括号。如下所示，单独的数字或标识符加括号毫无意义。

【正例】

```c
#define SUM(a, b) ((a) + (b))   /* Good */
```

【反例】

- 三种问题场景
```c
#define SUM(a, b) a + b         /* Bad. */
#define SUM(a, b) (a + b)       /* Bad. */
#define SUM(a, b) (a) + (b)     /* Bad. */
```

- 但是要避免滥用括号。如下所示，单独的数字或标识符加括号毫无意义
```c
#define MAKE_STR(x) #x                  /* x 不要加括号 */

#define HELLO_STR(obj) "Hello, " obj    /* obj 不要加括号 */

#define ADD_3(sum, a, b, c) (sum = (a) + (b) + (c)) /* a, b, c 需要括号；而 sum 无需括号 */

#define FOO(a, b) Bar((a) + 1, b)       /* a 需要括号；而 b 无需括号 */
```

##### 【规则】不允许把带副作用的表达式作为参数传递给函数式宏

- 由于宏只是文本替换，对于内部多次使用同一个宏参数的函数式宏，将带副作用的表达式作为宏参数传入会导致非预期的结果。
- 如下所示，宏SQUARE本身没有问题，但是使用时将带副作用的a++传入导致a的值在SQUARE执行后跟预期不符

【反例】

- SQUARE(a++)展开后为((a++) * (a++))，变量a自增了两次，其值为7，而不是预期的6
```c
#define SQUARE(a) ((a) * (a))

int a = 5;
int b;
b = SQUARE(a++);    /* Bad: 实际 a 自增加了 2 次 */
```

##### 【建议】函数式的宏要用do..while包装，放置临时变量污染

【正例】

- 如果不用do...while, SWAP宏中的临时变量tmp会和外面的tmp打架
```c
#define SWAP(type, a, b) do{\
    type tmp = a; \
    a = b;\
    b = tmp;\
}while(0)

...
int a = 1;
int b = 2;
int tmp; /* 另一个tmp */
SWAP(int, a, b)
```

##### 【建议】使用函数代替函数式宏

定义函数式宏前，应考虑能否用函数替代。对于可替代场景，建议用函数替代宏。
函数式宏的缺点如下：

- 函数式宏缺乏类型检查，不如函数调用检查严格。示例代码见下。
- 宏展开时宏参数不求值，可能会产生非预期结果，详见规则6.1和规则6.3。
- 宏没有独立的作用域，跟控制流语句配合时，可能会产生如规则6.2描述的非预期结果。
- 宏的技巧性太强（参见下面的规则），例如#的用法和无处不在的括号，影响可读性。
- 在特定场景下必须用特定编译器对宏的扩展，如 gcc 的 statement expression，可移植性也不好。
- 宏在预编译阶段展开后，在其后编译、链接和调试时都不可见；而且包含多行的宏会展开为一行。函数式宏难以调试、难以打断点，不利于定位问题。
- 对于包含大量语句的宏，在每个调用点都要展开。如果调用点很多，会造成代码空间的膨胀。

【反例】

- 由于宏缺乏类型检查，MAX中的a和b的比较提升为无符号数的比较，结果是a < b

```
int Max(int a, int b)
{
    return (a < b) ? b : a;
}

int TestMacro(void)
{
    unsigned int a = 1;
    int b = -1;

    (void)printf("MACRO: max of a(%u) and b(%d) is %d\n", a, b, MAX(a, b));
    (void)printf("FUNC : max of a(%u) and b(%d) is %d\n", a, b, Max(a, b));
    return 0;
}
```

##### 【建议】使用常量时要用U, ULL/LL等后缀，不要使用UL/L

- 指明常量的类型又便于编译器告警，避免隐式类型转换造成的问题
- 无后缀的常量缺省为int类型；采用L/UL为后缀时，在32位和64位系统下，长度可能发生变化；确定需要64位时，采用LL/ULL为后缀定义以确保在32位和64位系统下均为64位长度。
- 从上表中可看出，使用L或UL后缀的常量，其长度在32位和64位下发生变化，不利于代码的可移植性，因此禁止使用这个后缀

| 常量定义       | ILP32     | LP64  | 使用场景                                                     |
| -------------- | --------- | ----- | ------------------------------------------------------------ |
| 1              | 4         | 4     | 默认为int32_t类型，长度固定                                  |
| 1U             | 4         | 4     | 默认为uint32_t类型，长度固定                                 |
| 1L             | **4**     | **8** | 后缀为L或UL，长度不同，应当避免使用                          |
| 1UL            | **4**     | **8** | 后缀为L或UL，长度不同，应当避免使用                          |
| 1LL            | 8         | 8     | 默认为int64_t类型，长整形数据，直接使用LL，确定为64位，长度固定 |
| 1ULL           | 8         | 8     | uint64_t类型，无符号长整形数据                               |
| 0x7FFFFFFF     | 4         | 4     | 不携带附加符号的数字，不超过int32_t的范围，默认为int32_t类型 |
| 0x7FFFFFFFL    | **4**     | **8** | 长度不同，避免使用                                           |
| 0x7FFFFFFFLL   | 8         | 8     | 长度固定                                                     |
| 0x80000000     | 4         | 4     | 小于uint32_t范围，类型为uint32_t类型                         |
| 0x80000000L    | **4**     | **8** | 后缀为L，小于uint32_t范围，增加该参数没有意义，应当避免使用  |
| 0x80000000LL   | 8         | 8     | 增加LL后缀，小于uint32_t范围，长度固定                       |
| 0x8000000000   | **NA或8** | **8** | 无后缀，超过uint32_t的范围，编译器默认为LL或无效，64位下固定为uint64_t类型 |
| 0x8000000000L  | **NA或8** | **8** | 后缀为L，对超过uint32_t的范围常数，增加该参数没有意义，应当避免使用 |
| 0x8000000000LL | 8         | 8     | 后缀为LL，uint64_t类型                                       |

#### 3.4.2 变量的使用

##### 【规则】模块间，禁止使用全局变量作接口

- 全局变量是模块内部的具体实现，不推荐但允许跨文件使用，但禁止作为模块接口暴露出去
- 对全局变量的使用应该尽量集中，如果本模块的数据需要对外部模块开放，应提供对应函数接口

##### 【规则】禁止使用未经初始化的变量

【反例】

```c
void Foo(...)
{
    int data;
    Bar(data);  /* Bad: 未初始化就使用 */
    ...
}

void Foo(...)
{
    int data;
    if (...) {
        data = 100;
    }
    Bar(data);  /* Bad: 部分分支该值未初始化 */
    ...
}
```

##### 【建议】尽量不使用无效、冗余的变量初始化

如果没有确定的初始值，而仍然进行初始化，不仅不简洁，反而不安全，可能会引入更难发现的问题

【正例】

```c
char *buf = NULL;   /* Good: 这里用 NULL 代表默认值 */
if (condition) 
{
    buf = malloc(MEM_SIZE);
}
...
if (buf != NULL)   /* 判断是否申请过内存 */
{
    free(buf);
}
```

【反例】

```c
int cnt = 0;    /* Bad: 冗余初始化，将会被后面直接覆盖 */
...
cnt = GetXxxCnt();
...


char buf[VERY_BIG_SIZE] = {0};  
memset(buf, 0, sizeof(buf));    /* Bad: 冗余清零, 会影响到性能 */
```

##### 【建议】尽量不使用魔鬼数字

- 所谓魔鬼数字即看不懂、难以理解的数字。
- 魔鬼数字并非一个非黑即白的概念，看不懂也有程度，需要结合代码上下文和业务相关知识来判断

例如数字 12，在不同的上下文中情况是不一样的：
type = 12; 就看不懂，但 month = year * 12; 就能看懂。
数字 0 有时候也是魔鬼数字，比如 status = 0; 并不能表达是什么状态。

- 解决途径：
1. 对于单点使用的数字，可以增加注释说明
2. 对于多处使用的数字，必须定义宏或const 变量，并通过符号命名自注释。

- 禁止出现下列情况：
1. 没有通过符号来解释数字含义，如 #define ZERO 0
2. 符号命名限制了其取值，如 #define XX_TIMER_INTERVAL_300MS 300

#### 3.4.3 表达式的使用

##### 【规则】含有变量自增或自减运算的表达式中禁止再次引用该变量

【反例】

```c

x = b[i] + i++; /* Bad: b[i]运算跟 i++，先后顺序并不明确 */
...
Func(i++, i);   /* Bad: 传递第2个参数时，不确定自增运算有没有发生 */
```
【正例】

```c
x = b[i] + i;
i++;            /* Good: 单独一行 */
...
i++;            /* Good: 单独一行 */
x = Func(i, i);
```

##### 【建议】用括号明确表达式的操作顺序，避免过分依赖默认优先级

- 可以使用括号强调表达式操作顺序，防止因默认的优先级与设计思想不符而导致程序出错

【正例】
```
c = (a & 0xFF) + b;     /* 涉及位操作符，需要括号 */
```

##### 【建议】不要滥用断言，断言只用于无法恢复的错误

- 区分"错误情况"和"非法情况"是不滥用断言的前提
- "非法情况"使用断言是比较合适的，例如
1. 断言检查参数的合法性
2. 断言报警“不可能发生”的事情的确发生了

【正例】

```c
void FUsbDeInitialize(FUsb *instance)
{
	FASSERT(instance); /* Good, 断言检查参数的合法性 */
    FASSERT(FT_COMPONENT_IS_READY != instance->is_ready);

    ...
    switch(a)
    {
        case 1:

        break;
        ...

        default:
            FASSERT(0); /* Good, 断言不可能达到的分支 */
    }
```

【反例】

```

    void *mem = malloc(10);
    FASSERT(mem); /* Bad, 内存分配失败是错误不是非法，不应该直接断言 */

```

#### 3.4.4 分支语句的使用

##### 【规则】switch语句要有default分支，fall through要用注释明确标注

- 大部分情况下，switch语句中要有default分支，保证在遗漏case标签处理时能够有一个缺省的处理行为
- switch语句每个case都有加break，如果需要fall through到下一个case，要用注释显示标注
- 如果default分支不可能出现，要加上断言

【正例】
```c
    switch (evt)
    {
        case FI2C_EVT_SLAVE_WRITE_RECEIVED:
            ...

            break;
        case FI2C_EVT_SLAVE_READ_PROCESSED:
            ...
            /* fallthrough */   /* Good, 注释fall through */
        case FI2C_EVT_SLAVE_READ_REQUESTED:
            ...
            break;
        case FI2C_EVT_SLAVE_STOP:
            /* fallthrough */
        case FI2C_EVT_SLAVE_WRITE_REQUESTED:
            ...
            break;
        default:  /* Good, 有default分支 */
            FASSERT(0);  /* Good, 断言，进入default分支表示出现逻辑错误 */
            break;
    }
```

##### 【规则】goto语句只能用于函数单点返回

- goto语句会破坏程序的结构性，所以除非确实需要，（例如，函数中分配了动态资源，发生处理错误后需要统一释放资源），最好不使用goto语句
- goto语句通常用来实现函数单点返回

【正例】
```c
int FLfsOpsCreateFile(const char *file_name)
{
    FASSERT_MSG(((file_name) && (strlen(file_name) > 0)), "invalid file name");
    if (FALSE == lfs_mounted)
    {
        FLFS_ERROR("little-fs not yet mounted !!!");
        return FLFS_OPS_ALREADY_MOUNTED;
    }

    lfs_t *lfs = &instance.lfs;
    static lfs_file_t file;
    int ret = FLFS_OPS_OK;

    memset(&file, 0, sizeof(file));
    int err = lfs_file_open(lfs, &file, file_name, LFS_O_RDWR | LFS_O_CREAT);
    if (LFS_ERR_OK > err)
    {
        FLFS_ERROR("open file %s failed: %d", file_name, err);
        ret = FLFS_OPS_OPEN_FILE_FAILED;
        goto err_exit; /* Good, 函数单点返回 */
    }

    printf("create file %s success !!!\r\n", file_name);

err_exit:
    (void)lfs_file_close(lfs, &file); /* goto 后来释放动态资源 */
    return ret;    
}
```

##### 【建议】检查代码路径是否有可能会执行

- 如果一个if分支一定不会执行，要小心编码是否有错误，或者是冗余代码

#### 3.4.5 函数的使用

##### 【建议】函数只有 10 行甚至更少时才将其定义为内联函数

##### 【建议】函数的参数顺序为: 输入参数在先, 后跟输出参数

##### 【建议】将多次用到的代码片段封装成函数

- 相同的代码超过6行用在三个及以上的地方，就考虑要封装成函数
#### 3.4.6 32/64位可移植性

##### 【规则】32位/64位系统的类型存在差异, long/size_t/pointer的长度跟随字长

- 大部分的32位系统采用的是ILP32，即int、long和pointer是32位长度。大部分的64位系统采用的是LP64，即long、long long、pointer是64位长度。Windows系统采用的是LLP64，即long long和pointer是64位长度。各系统基本数据长度对比如下表所示：

| **TYPE**  | **ILP32** | **LP64** | **LLP64** | **LP32** | **ILP64** |
| --------- | --------- | -------- | --------- | -------- | --------- |
| char      | 1         | 1        | 1         | 1        | 1         |
| short     | 2         | 2        | 2         | 2        | 2         |
| int       | 4         | 4        | 4         | 2        | 8         |
| long      | **4**     | **8**    | **4**     | 4        | 8         |
| long long | 8         | 8        | 8         | 8        | 8         |
| float     | 4         | 4        | 4         | 4        | 4         |
| double    | 8         | 8        | 8         | 8        | 8         |
| size_t    | **4**     | **8**    | **8**     | 4        | 8         |
| pointer   | **4**     | **8**    | **8**     | 4        | 8         |

##### 【规则】使用系统给定的基本数据类型，保证程序可以在32/64位下通用

- 要使用32/64位基本数据类型, 无特殊意义或要求避免自行定义基本数据类型
- 对于数据宽度指定的，如寄存器访问, 协议字段等，使用u32, u8等32/64位可移植数据类型
- 对于数据宽度跟随字宽的，如指针，长度，偏移量等，使用fsize_t, void *等自动调整宽度的类型
```c
typedef uint8_t u8;            /* unsigned 8-bit */
typedef char s8;               /* signed 8-bit */
typedef uint16_t u16;          /* unsigned 16-bit */
typedef short s16;             /* signed 16-bit */
typedef uint32_t u32;          /* unsigned 32-bit */
typedef int32_t s32;           /* signed 32-bit */
typedef uint64_t u64;          /* unsigned 64-bit */
typedef int64_t s64;           /* unsigned */
typedef float f32;             /* 32-bit floating point */
typedef double f64;            /* 64-bit double precision FP */
typedef unsigned long boolean; /* boolean */
typedef uint64_t time_t;
typedef size_t fsize_t;
```

| 类型定义         | ILP32 | LP64  | PRINT   | 使用场景及代替类型                                           |
| ---------------- | ----- | ----- | ------- | ------------------------------------------------------------ |
| void             | -     | -     | -       | void，无类型，仅用于占位和通用指针定义                       |
| char             | 1     | 1     | %c      | 对于字符串、数组直接使用原生char                             |
| s8           | 1     | 1     | %d      | 对于1字节整型使用s8，u8                             |
| u8          | 1     | 1     | %u      | 对于1字节整型使用s8，u8                             |
| s16          | 2     | 2     | %d      | 代替short                                                    |
| u16         | 2     | 2     | %u      | 代替unsigned short                                           |
| s32          | 4     | 4     | %d      | 代替int                                                      |
| u32         | 4     | 4     | %u      | 代替unsigned int                                             |
| s64          | 8     | 8     | %PRId64 | 代替long long、宏实现代码兼容                                |
| u64         | 8     | 8     | %PRIu64 | 代替unsigned long long、宏实现代码兼容                        |
| f32            | 4     | 4     | %f      | 单精度浮点数                                                 |
| f64           | 8     | 8     | %lf     | 双精度浮点数                                                 |
| boolean             | 1     | 1     | %d      | 布尔类型                                                     |
| uintptr        | **4** | **8** | %zu     | 会根据32位和64位的不同定义为不同的长度，用于可能存储指针的场景 |
| intptr        | **4** | **8** | %zd     | 会根据32位和64位的不同定义为不同的长度，用于可能存储指针偏移量的场景 |
| type *           | **4** | **8** | %p      | type *，可变长度类型，与uintptr等价，存在类型转换时建议使用uintptr |
| NULL        | **4** | **8** | %p      | 指针初始化                                                   |
| foffset/ftime     | **4** | **8** | %zd     | 可变长类型，有符号                                           |
| fsize | **4** | **8** | %zu     | 可变长度类型，无符号，仅用于调用库函数的兼容性要求（比如底层API中使用了size_t） |
| fssize | **4** | **8** | %zd     | 可变长度类型，有符号，仅用于调用库函数的兼容性要求（比如底层API中使用了size_t） |

【正例】

- 使用可移植类型
```c
    u32 max_ints_mun,int_id,int_index; 
    fsize_t dis_base = instance_p->config.dis_base; /* Good 使用可移植的类型 u32和fsize_t */
```

- 将可移植类型定义为有特定意义的类型
``` c
/* Good 已经有内置的u32完全可代替上述定义，因此上述定义没有存在的必要。但如果定义的类型有明确的专用意义，则可以保留定义 */
typedef u32 FDBTblId;
```

【反例】

- 不使用可移植类型
```c
static s32_t FSpiffsRead(struct spiffs_t *fs, u32_t addr, u32_t size, u8_t *buf); /* Bad u32_t和u8_t不是可移植数据类型 */
```

- 重复定义类型
```c
/* Bad 禁止使用下面代码来重定义 */
typedef unsigned int UINT32;
```

##### 【规则】32位/64位系统类型的长度不同，打印符号不同

- 参考上表

##### 【规则】32/64位系统的结构体对齐方式不同，结构体的大小也不同
```c
typedef struct Foo_
{
    void *p;
    u32 i;
} Foo;
```
- 在32位系统上，指针长度为4，Foo 4字节对齐，sizeof(Foo) 等于8
- 在64位系统上，指针长度为8，Foo 8字节对齐，sizeof(Foo) 等于16

##### 【规则】如果结构体包含64位数据类型，32/64位系统的结构体大小也不同

```c
typedef struct Foo_ 
{
    u64 p;
    u32 i;
} Foo;
```

- 在32位系统上，Foo 4字节对齐，sizeof(Foo) 等于12
- 在64位系统上，Foo 8字节对齐，sizeof(Foo) 等于16
- uint64_t替换为double，上述结论依然成立

##### 【规则】禁止采用常量硬编码来指定变量长度、结构体长度，应当使用sizeof等内建类型来获取

- sizeof可自动计算相关变量和结构的长度，避免硬编码错误；同时在编译时即完成了所属变量长度的计算，不会影响运行性能

【反例】

```c
s32 *p;
p = (s32 *)malloc(4 * ELEMENTS_NUMBER);
/* Bad 这行代码假定指针的长度为4字节，而这在LP64中是不正确的，此时是8字节 */
```

【正例】

```c
/* Good 正确的方法应使用sizeof() */
s32 *p;
p = (s32 *)malloc(sizeof(p) * ELEMENTS_NUMBER);
```

##### 【规则】用#pragma pack (n)指定编译器指定对齐方式，不用之后必须用#pragma pack ()取消，否则可能影响后续结构体的对齐方式，造成难以预料的后果，特别是在头文件中

- 更推荐的方式是用__attribute__((packed))等指定特定结构体的对齐方式

【正例】

```c
#pragma pack(push) # 保存当前的对齐方式
#pragma pack(1) # 设置对齐方式为1字节对齐
struct FTest
{
    ......
};
#pragma pack(pop) # 恢复之前的对齐方式 /* Good, 用完之后马上恢复默认对齐方式 */
```
【正例】

```c
typedef union
{
	struct
	{
		u8	len;
		u8  type;
	} header;
#define FUSB_DESCRIPTOR_HEADER_SIZE		2
	FUsbConfigurationDescriptor configuration;
	FUsbInterfaceDescriptor 	interface;
	FUsbEndpointDescriptor  	endpoint;
} __attribute__((packed)) FUsbDescriptor; /* Good, 指定特定结构体的对齐方式 */
```

##### 【规则】使用偏移方式访问结构体成员时必须考虑32/64位的填充方式不同

- 数据结构成员的偏移在32位和64位对齐情况下，其偏移值不同，不能直接计算每个成员的大小之后作为偏移
- 在32位系统上没有自动填充的数据结构，到了64位上有可能出现自动填充

```c
Struct A
{
    uint32_t a;
    uint32_t *p;
    uint32_t b;
};
```

- 成员b的偏移等于sizeof(a) + sizeof(p)在32位系统上成立，在64位系统上不成立

##### 【规则】 应当使用统一的定义表示常量的无效值，避免直接使用全F等表示方法以适应不同的长度

- 同一个数字常量值在64位系统和32位系统上，按照32位系统有无符号类型，理解的结果可能不一样；特别是32位系统上最高bit位为1的，在32位系统上按照有符号类型理解成一个负数，在64位系统上是一个正数。要求统一使用typedef.h中的统一定义，表示数据的无效值

【正例】

```c
#define INVALID_INT8((s8)(-1))
#define INVALID_UINT8((u8)(-1))
```

【反例】

```c
/* 在32位系统上，n是一个负数 */
long n = 0xFFFFFFFF;
/* 在64位系统上，n是一个正数，实际值为0x00000000FFFFFFFF */
long n = 0xFFFFFFFF;
```

##### 【规则】 避免不同类型数据之间的隐式类型转换，采用显式类型转换，避免在32位和64位系统结果不一致

隐式类型转换可能带来不符合原意的结果，需要谨慎对待，需要关注的几个重要点
- 1. 64位长度的变量给32长度变量赋值，低32位直接赋值，高32位被截断丢失；低32位再根据左值变量类型理解成有符号或者无符号
- 2. 反之，32位长度的变量给64长度变量赋值，根据源32位为有符号或者无符号进行符号扩展，目的64位数再根据变量类型理解成有符号或者无符号
- 3. 有符号数与无符号数进行运算，如果不指定结果类型，系统默认按照无符号方式理解

【反例】数据截断

- t1是个32位数，t2是个64位数，在做运算之前，先把t1也扩展成64位的。加法完成之后结果是一个64位的int64_t类型，在内存中16进制存储值为：0xffffffffffffffff，在给32位int32_t类型赋值发生截断， 值为0xffffffff，再理解成有符号32位，值为-1。此结果虽然看上去正确，但发生了数据截断，可能并不符合作者的本意

```c
s32 t1 = -2;
s64 t2 = 1;
s32 t3 = t1 + t2; /* -1, 0xffffffffffffffff --> 0xffffffff */
printf("t3 = %d\n", t3);

/* Bad 打印结果： t3 = -1 */
```
【反例】有符号向无符号转换

- t1是个64位int64_t类型，用二进制表示为0xffffffffffffffff，如果赋值给一个32位int类型，高32位丢失，直接显示位低32位的值，二进制为0xffffffff，按照无符号方式理解，值为4294967295
```c
s64 t1 = -1;
u32 t2 = t1;
printf("t2=%u", t2);

/* Bad 打印结果：t2=4294967295 */
```

- 源32位是个有符号的负数，扩展时，应该带符号扩展，负数高位全部为f，扩展后值为0xffffffffffffffff。目的64位类型是个无符号的数，所以其值是一个很大的正数
```c
s32 t1 = -1;
u64 t2 = t1;

printf("t2 = %lu\n", t2);

/* Bas 打印结果：t2 = 18446744073709551615 */
```

##### 【规则】当需要将指针作为基址，再按照字节计算偏移时，指针需要强制转换为uintptr或u8 *等单字节指针类型

- 如果转换为整型，采用u32强转，会出现指针被截断的情况，因此需要转换为uintptr。也可转换为单字节宽度的指针类型，如u8 *、char *等，转为上述方式后，偏移均被理解为字节。
- void *类型实际也会按照1字节进行偏移，但为了类型明确化，建议使用前面更明确的类型代替。

【反例】

```c
void *pkt = (void *)((u32)MSG_GET_DATA_ADDR(msgAddr) + OFFSET); /* Bad, 发生数据截断 */
```

【正例】

```c
void *pPkt = (void *)((uintptr)MSG_GET_DATA_ADDR(msgAddr) + OFFSET); /* Good，不会发生截断 */
```

##### 【建议】尽量不要在指针与u32，fsize与s32/u32之间相互赋值

- LP64中fsize和指针赋值给一个s32/u32时，截断是必然发生的。而通常，截断只会在数据大于2GB时才会发生，需要引起注意

#### 3.4.7 平台可移植性

##### 【规则】和硬件平台相关的参数要定义在硬件平台头文件

- parameters.h里放置硬件标定参数，保证程序可以在多个平台兼容

## 4. 汇编语言编程规范

## 5. 日志打印规范

目前的日志打印，支持的级别从高到低有，
- FATAL, 重大致命异常，表明程序或功能即将崩溃，故障无法恢复
- ERROR, 程序或功能发生了错误, 错误会影响功能的正常运行或用户的正常使用
- WARN, 发生了较为严重的非预期情况，但是对用户影响不大
- INFO, 记录业务关键流程节点，可以还原业务的主要运行过程
- DEBUG, 比INFO级别更详细的流程记录，用于定位分析问题
- VERSBOSE, 主要用于打印大块数据，平常不需要打开

此外，printf用于显示系统信息和系统输出
### 【规则】需要一般用户感知的正常运行信息用printf打印，不要使用日志

- 用户必须看到的信息用printf打印

【正例】

```c
static void FGicUsage(void)
{
    printf("usage:\r\n");
    printf("    fgic init\r\n");
    printf("        -- init gic driver\r\n");
    ...
```

【反例】
- FGIC_VALUE_TEST_DEBUG_I里的信息是用户需要看到的，应该用printf代替
```c
        InterruptSetPriorityGroupBits(i);
        value = InterruptGetPriorityGroupBits();
        if(value != old_value)
        {
            old_value = value;
            FGIC_VALUE_TEST_DEBUG_I("Support group point is 0x%x",value); /* Bad，这个信息是测试结果，用户需要看到 */
        }
```

### 【规则】系统异常错误信息用ERROR日志打印

【正例】
```c
        if (GICR_CTLR_RWP_WAIT == wait_mode)
        {
            rwp_mask = FGIC_GICR_CTLR_RWP_MASK;
        }
        else
        {
            FGIC_DEBUG_E(" wait_mode not in WAIT_RWP_MODE "); /* Good，用ERROR日志 */
            return FGIC_CTLR_ERR_TYPE;
        }
```

### 【规则】高频代码的正常流程中不要使用打印日志

- 高频调用的接口函数，大数据量处理的循环中，高频的软硬件中断处理中

### 【建议】在基本不可能发生的点必须要打印日志

- 根据墨菲定律，只要有可能发生的是就一定会发生，一旦发生就是疑难杂症

### 【建议】日志形式可以参考下述方法

- 事件记录的日志使用who do what 主谓宾的形式打印
- 状态变化的日志打印使用state_name:s1->s2, reason:msg的形式打印
- 参数值的日志打印使用name1=value1, name2=value2…的形式打印
- 代码运行成功的日志使用xxx successful的形式打印
- 代码运行失败的日志使用xxx failed, please xxx的形式打印，且需包含可能的解决方案
如："Connect to server failed, please check network configuration"。


## 6. FAQ