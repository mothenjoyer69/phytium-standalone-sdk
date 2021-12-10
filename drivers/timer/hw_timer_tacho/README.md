<!--
 * Copyright (c) 2021 Phytium Information Technology, Inc.
 *
 * SPDX-License-Identifier: Apache-2.0.
 *
 * @Date: 2021-07-14 08:58:15
 * @LastEditTime: 2021-07-16 11:32:09
 * @Description:  This files is for
 *
 * @Modify History:
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->

# 代码结构

- timer_tacho.h --> 用户接口
- timer.c --> 定时器功能实现
- tacho.c --> 转速计功能实现
- timer_tacho_g.c --> 相关配置和全局变量
- timer_tacho_hw.h --> 寄存器操作
- timer_tacho_intr.c --> 中断相关处理
- timer_selftest.c --> 定时器功能自测
- tacho_selftest.c --> 转速计功能自测

# timer 测试用例

1. 软复位
   1.1. timer 不进行 count 时，进行软复位
   1.2. timer 进行 count 是，进行软复位

2. 读 count 值
   2.1. 复位后读 count 值
   2.2. 计数时读 count 值
   2.3. 读 64bit count 值
   2.4. 设置 start_val 后读 count 值

3. 中断
   3.1. 设置 cmp_val，触发 once_cmp 中断
   3.2. 触发 cyc_cmp 中断
   3.3. 触发 roll_over 中断
   3.4. restart 模式中断后重新计数
   3.5. free-run 模式中断后继续计数

# 基本参数

- pclk 50MHz
- restart/free_run 两种计数模式
- 支持 32/64 bit
- 支持上升/下降沿捕获检测
- 支持捕获/比较/翻转事件中断

# Timer 模块

## 说明

- 计数时钟， 50MHz
- 计时精度，20ns
- restart 模式，递增到 cmp_value，产生中断，计数器从 0 开始重新计数
- free-run 模式，递增到 cmp_value，产生中断，继续计数到满刻度，翻转到 0，产生 roll_over 中断

## 配置 Timer

- 关闭全局中断
- 关闭中断使能位
- 写 ctrl 寄存器
  - work mode: 00
  - force load: 1/0， 1 表示立即从 start_val 开始计数，0 表示下一个周期从 start_val 开始计数
  - timer bits: 32/64
  - timer type: once/cyc
  - timer mode: free-run/restart, 选择 once 类型时，只能配置为 free-run 模式
  - clr cnt: 1/0
- 写 cmp_val, 64bit timer 先写低 32 位，后写高 32 位，once cmp 中，需要先读取 time_cnt 的值，加上需要计数的时间，然后写入 cmp_val 中，修改 cmp_val 的值，如果修改后的值比之前的大，会出现两次中断，设置 force_load=1，前一次的值会无效；如果修改的值比第一次小，必须设置 force_load=1
- 配置 start_val，64bit 先低 32 位后高 32 位，改变初始计数值
- 使能部分中断，intr_en
  - cyc_cmp_int, 重复定时中断，每隔一定时间中断一次
  - once_cmp_int, 单次定时中断
  - rollover_int, free-run 模式下，从满刻度到 0，产生中断
- 使能 timer，写 ctrl 寄存器

## 软复位 Timer

- 写 ctrl.tim_swr 为 1
- 等待软复位信号变为 0

## 暂停计数器

- 写 ctrl_en=0，暂停
- 写 ctrl_en=1, 开始计数
- 写 ctrl_clr=1, ctrl_en=1, 从 0 开始重新计数

## 切换模式

- 写 ctrl_en=0, ctrl_clr=1，去使能清零计数器
- 写 ctrl.mode 进行模式切换

## 关键功能

- timer_disable，去使能或者暂停计数器
- timer_enable， 使能开始计数
- update_counter,
- clear_intr, 清中断标记
- shut_down,
- set_periodic, 设置中断周期
- timer_intr, 计时器中断处理
- timer_read, 读计时器计数值
- timer_clear, 清空计数值
- init_timer, 计时器初始化

# Tacho 模块

- 转速计用于直接计算一段转速周期中计数器增加的个数，由一个外部引脚输入此转速信号，信号可以采用上升/下降/双边沿进行采样，计算 RPM
- 外部信号计数器，直接将运行是增加的次数记录下来，不计算 RPM
-

## 相关概念

- tachometer 模式，计算 rpm
- tachometer 使能
- tach result
- tach over 值，tach_val 高于时产生中断
- tach under 值，tach_val 低于时产生中断

- in-capture 模式,计数 tacho 输入的脉冲个数
- 计数到 cap_cnt，产生中断
- 软件可以随时读 cap_val 获取当前计数值，读完后计数器会清零，重新开始计数
- tach-in 消除抖动级别
- in-captrue 使能
- in-capture 模式，计数到 cap_cnt 产生中断，并重新计数

## 模式切换

三种计数模式可以实现切换，必须先 disable 计数器，然后清零计数器，再进行模式切换

## tachometer 配置方法

- 写 ctrl 寄存器，01，选择 tachometer 模式
- 写 ctrl 寄存器，选择计数模式（restart/free-run），32/64 位，tach 输入模式(上升/下降等)，tach 计数周期(cmp_l=plus_num)，使能时钟，配置 tach_in 消除抖动计数
- 写 ctrl 寄存器，使能计数器
- 写 intr_en 寄存器，使能中断
- 写 tach_under/tach_over 值，使能 tach_in 输入
- 读 tach_result 寄存器，bit[31]为 1 时，表示 result 有效，是转速周期内的时钟计数

### 驱动配置方法

- 选择 work_mode，使能 tacho bit[31], 使能计数器 bit[25]，选择 egde_mode, debounce (消抖)
- 写入 cmp_l 0xfff

## in-capture 配置方法

- 写 ctrl 寄存器，10，选择 capture 模式
- 选 tach 择输入模式,使能时钟，配置 tach_in 消除抖动计数，cap_cnt
- 写 intr_en，使能中断
- 写 ctrl, 使能 tach_in

## 主要功能接口

rpm_calculate
show_rpm
set_plus_num
reset
