# 7-2 定时器时钟子实验

**目标**：用定时器中断累计秒数，主循环让 LCD1602 更新显示。本次确认 Keil 生成了 HEX，板上计时效果还没有记录。

## 原理与步骤

按原实验 12 MHz、12T 的条件，模式 1 从 `0xFC18` 数到溢出约需 1 ms。中断里重装初值，`T0Count` 每次加 1，累计到 1000 就清零并让 `Sec` 加 1。软件重装有额外耗时，实际计时需要对照硬件验证。主循环使用 `LCD_ShowNum(2, 1, Sec, 2);` 刷新秒数。

`static unsigned int T0Count = 0;` 的初值只设置一次，退出本次中断后还保留值。普通局部变量每次进入都赋值为 0，则无法累计。若 `Sec` 由中断更新、主程序读取，按共享变量声明为 `volatile unsigned char Sec = 0;`。

## Bug 修复

| 现象 | 实际问题 | 修复与结果 |
| --- | --- | --- |
| `C318: can't open file`，但左侧显示 `Timer0.c` | 项目保留着指向旧目录的相对路径（`..` 表示上一级） | 移除旧引用，添加当前工程目录里的实际文件 |
| `T0Count` 未定义 | 第 22 行把 `static` 拼成 `statics` | 改回 `static`，声明和三处使用的名字保持一致 |
| 构建显示 0 错误、9 条警告，含 `C206`、`L1` 和 `L2` | 主程序调用了 `Timer0Init()`，而实际函数名是 `Timer0_Init()` | 补上 `_`，声明、定义和调用逐字一致 |
| 拼写改完还剩 5 条 `L16` | `Delay`、`LCD_ShowChar`、`LCD_ShowSignedNum`、`LCD_ShowHexNum`、`LCD_ShowBinNum` 暂未调用 | 查看警告指向的函数，确认它们不属于当前显示路径。最新日志为 0 错误、5 警告，已生成 HEX |

前置知识：[7-1 定时器初值](7-1%20README.md)与 [5-2 LCD1602 调试工具](../04_Modular%20Programming%20and%20Debugging%20Tools/5-2%20README.md)。
