# 51-MCU-Learning

## 📌 项目简介
记录我在大一学习51单片机的代码，使用普中开发板，跟随江协科技教程。

## 🛠️ 硬件环境
- 开发板：普中51单片机开发板
- 主控芯片：STC89C52RC
- 开发环境：Keil uVision5

## 📂 已上传内容

| 章节 | 学习内容与笔记 |
| --- | --- |
| 01_LED | [点亮 LED、LED 闪烁](01_LED/README.md) |
| 02_Independent button | [独立按键控制 LED](02_Independent%20button/README.md) |
| 03_Nixie tube | [静态数码管](03_Nixie%20tube/4-1%20README.md)、[动态数码管](03_Nixie%20tube/4-2%20READEME.md) |
| 04_Modular Programming and Debugging Tools | [模块化编程](04_Modular%20Programming%20and%20Debugging%20Tools/5-1%20README.md)、[LCD1602 调试工具](04_Modular%20Programming%20and%20Debugging%20Tools/5-2%20README.md) |
| 05_ matrix keyboard | [矩阵键盘](05_%20matrix%20keyboard/6-1%20README.md) |
| 06_Timer | [定时器原理与寄存器](06_Timer/7-1%20README.md)、[按键控制 LED 与定时器流水灯](06_Timer/7-2%20README.md) |

## 📝 最新学习记录

### 2026-11-30：独立按键与定时器流水灯

- 理解 `Key()` 返回值、`KeyNum` / `KeyNumber` 的作用，以及变量编号与硬件电平的区别。
- 区分 `&` / `|`、`&&` / `||`、`!` 与 `!=`，学习端口初始化和模式切换。
- 实现按键控制前四颗 LED，以及定时器中断驱动的循环流水与方向切换。
- 记录重复 `main()`、中文分号、按键编号重复、LED 引脚偏一位、未启动定时器和旧 HEX 等排错过程。
- 蜂鸣器随部分 LED 发声的现象仍待核对开发板原理图，暂不写成已解决。

详见 [7-2 学习记录与 Bug 修复](06_Timer/7-2%20README.md)。

## 🔧 编译与下载提醒

- 每个实验单独构建；多个文件中若都定义了 `main()`，只能选择其中一个主程序加入当前目标。
- 7-2 的 `main.c` 是独立按键示例，`main led chaser.c` 是流水灯示例。构建文件清单见 [7-2 笔记](06_Timer/7-2%20README.md)。
- 使用 Keil C51；示例中的 `<REGX52.H>`、`<INTRINS.H>` 和 `interrupt 1` 属于该环境。
- 流水灯计时示例按 **12MHz、12T** 计算，约每 0.5 秒移动一位；其他时钟配置需重新计算初值。
- 保存全部文件并重新构建，确认无错误后，再下载当前工程新生成的 HEX。已有的 `Objects` / `Listings` 是历史构建记录，不代替重新编译。

## 利用51单片机完成的事项
备战蓝桥杯电子赛省赛
