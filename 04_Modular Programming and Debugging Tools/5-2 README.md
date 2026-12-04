# 5-2 LCD1602 调试工具

原标题中的“LED1602”更正为 LCD1602。本课利用液晶显示字符、字符串和数字，观察变量变化，帮助调试程序。

## 已归档材料

[源码目录](./5-2%20lcd1602调试工具/) 包含 LCD1602.c、LCD1602.h、Delay.c、Delay.h 和两份主程序：

- [main.c](./5-2%20lcd1602调试工具/main.c)：字符串显示练习。
- [2main.c](./5-2%20lcd1602调试工具/2main.c)：递增计数显示练习，仍保留历史全角分号错误，需先修复再构建。

两份文件都包含 main()，不能同时加入同一个目标。聊天讨论过编辑器跳转和编译错误，但未记录本课最终上板验证成功；现有编译日志也不能作为本次新构建成功的证据。

## LCD 函数怎么使用？

以下名称与仓库 LCD1602.h 中的声明一致：

| 函数 | 用途 |
| --- | --- |
| LCD_Init() | 初始化显示屏 |
| LCD_ShowChar(Line, Column, Char) | 在指定行列显示单个字符 |
| LCD_ShowString(Line, Column, String) | 在指定行列显示字符串 |
| LCD_ShowNum(Line, Column, Number, Length) | 显示无符号十进制数 |
| LCD_ShowSignedNum(...) | 显示带符号十进制数 |
| LCD_ShowHexNum(...) | 显示十六进制数 |
| LCD_ShowBinNum(...) | 显示二进制数 |

~~~c
LCD_Init();
LCD_ShowChar(1, 1, 'A');
LCD_ShowString(1, 2, "Hello");
LCD_ShowNum(2, 1, 123, 3);
~~~

单字符用单引号，字符串用双引号。Line、Column 是显示的起始行列，Length 是数字显示宽度，具体范围以模块实现和屏幕尺寸为准。

## 问题 1：为什么“转到定义”提示 undefined？

截图中的提示是：

~~~text
Source Browser: 'LCD_ShowString();' is undefined!
~~~

这是源代码浏览器的查找提示，不能直接当作“编译器已证明 LCD1602.c 没有这个函数”。

当时选中了整条 LCD_ShowString();，包括括号、分号。可取消整条选中，将光标放在函数名 LCD_ShowString 上，再右键选择 Go To Definition。菜单的意思是“转到定义”，不是“取消定义”。

它会根据浏览信息找到函数实现所在的位置；只改变编辑器显示位置，不执行函数，也不删除代码。若仍找不到：

1. 保存全部文件，确认 LCD1602.c 在工程中。
2. 在 Options for Target → Output 检查 Browse Information。
3. 重新构建，更新浏览信息。
4. 核对函数名及大小写。

上述是排查路径，聊天中没有确认究竟哪一步解决了跳转，因此不写成已验证修复。

## 问题 2：声明、定义、调用混淆

~~~c
/* LCD1602.h 中的声明 */
void LCD_ShowString(unsigned char Line,
                    unsigned char Column,
                    char *String);
~~~

LCD1602.c 中带函数体的是定义；main.c 中 LCD_ShowString(1, 2, "Hello") 是调用。三者职责不同，不应为了跳转而删掉声明或定义。

当前接口需要三个参数，LCD_ShowString() 并不是完整有效的示例调用。C 标识符区分大小写，LCD_ShowString 与 lcd_ShowString 是两个名字；不能依据旧注释“lcd不区分大小写”来混写函数名。

## 问题 3：明明添加了 Delay，为什么还报未定义？

截图底部曾报：

~~~text
unprintable character 0xA3 skipped
unprintable character 0xBB skipped
'Delay1000': undefined identifier
~~~

0xA3、0xBB 对应 GBK 编码的全角分号。Delay1000 是一个名字；Delay(1000) 才是调用函数并传入参数，不能当作同一写法。

此外，截图正在查看的代码与错误文件、行号不完全一致。应双击第一条错误进入实际报错文件，保存后重新构建，不根据旧输出继续猜测。

检查顺序：

- 将语句中的中文分号、括号、逗号换成英文半角。
- Delay.h 中应有完整原型，Delay.c 中有对应实现。
- 调用、声明、定义保持相同名称和参数。
- 将 Delay.c 加入工程；仅添加头文件不能提供函数实现。

## 问题 4：LCD 显示函数名写错

截图曾写 LED_ShowNumber(...)，而当前模块实际提供的是 LCD_ShowNum(...)。应按现有头文件调用：

~~~c
Delay(1000);
LCD_ShowNum(1, 1, Result, 3);
~~~

不能仅凭“含义差不多”自行改调用名；若要改接口，声明、定义和使用处都必须同步。

## 当前源码快照中还存在的错误

2main.c 的 Result++ 后仍是中文分号。历史构建日志明确记录：

~~~text
2main.c(12): error C100: unprintable character 0xA3 skipped
2main.c(12): error C100: unprintable character 0xBB skipped
2main.c(13): error C141: syntax error near 'Delay'
Target not created.
~~~

应改成英文半角：

~~~c
Result++;
Delay(1000);
LCD_ShowNum(1, 1, Result, 3);
~~~

报错在 Delay 附近，真正原因可能在前一行。先修第一处错误、重新构建，再判断剩下的错误，避免把连锁报错误当成多个独立问题。上述为文档中的修复说明，历史源文件本次未改写，修复后的 C51 构建和上板结果待补。

[返回本章导航](./README.md) · [上一课：模块化编程](./5-1%20README.md)
