# 4-1 静态数码管显示

## 学习记录与源码状态

本课聊天截图中的程序设置 P2.4、P2.3、P2.2 后，向 P0 写入 0x7D，让选中的一位显示数字 6。这里记录原理和当时的问题。

[仓库中的 4-1 main.c](./4-1%20main.c) 当前内容实际是按键翻转 LED 的旧程序，不是上述静态数码管示例，尚待归档正确版本。本次文档整理没有替换该源码，也没有新增上板验证。

## 数码管的共阴、共阳与位选

数码管由 a、b、c、d、e、f、g 七段及小数点 dp 组成。

<img width="1182" height="682" alt="数码管引脚与共阴共阳课件" src="https://github.com/user-attachments/assets/426c581a-9f2b-4977-94c5-928939a97937" />

- 共阴极：公共阴极接低电位，段阳极电位足够高并有电流时点亮。
- 共阳极：公共阳极接高电位，段阴极拉低并有电流时点亮。
- **开发板控制引脚的位选有效电平，还取决于译码器和三极管等驱动电路。** 不能只根据共阴、共阳就断言某个单片机位选引脚必须写 0 或写 1。

本课通过 74HC138 译码器选位，P2.4、P2.3、P2.2 分别参与 C、B、A 地址选择。输出 Y0～Y7 为低电平有效，实际对应哪一位仍要对照板上接线和使能端配置。

<img width="608" height="604" alt="74HC138 译码器结构图" src="https://github.com/user-attachments/assets/041c3b68-e428-47f5-b9b1-41302279aeee" />

<img width="1034" height="454" alt="开发板数码管结构图" src="https://github.com/user-attachments/assets/34ddf978-6e98-4afd-ba52-7e56173b0cd2" />

## P0 是什么？

P0 是单片机第 0 组输入／输出端口，含 P0.0～P0.7，共 8 位。给 P0 赋值，是一次向这一组的 8 位写入数据，不是给“第 0 个数码管”赋值。

~~~c
P0 = 0x7D;  /* 输出段码，按本课接法显示6 */
~~~

在本课接法中，P0.0～P0.7 依次对应 a、b、c、d、e、f、g、dp。P0 作为普通 I/O 没有与 P1～P3 相同的内部上拉，需核对开发板提供的上拉和驱动电路，不直接将这套接法照搬到裸芯片。

## 为什么数字 0 是 0x3F，而不是 0xFC？

我最初按 a、b、c、d、e、f、g、dp 从左到右写成 1111 1100，认为应是 0xFC。问题在于：**a 接最低位 bit0，而二进制通常从最高位 bit7 写到最低位 bit0。**

| 位 | bit7 | bit6 | bit5 | bit4 | bit3 | bit2 | bit1 | bit0 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 段 | dp | g | f | e | d | c | b | a |
| 显示 0 | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 |

所以 a～f 亮、g 和 dp 灭，对应 0011 1111，即 0x3F。

数字 1 只亮 b、c，对应 0000 0110，即 0x06。0xFC 并非永远错误；如果硬件把 a 接到最高位且依次反排，段码就需要相应改变。

本课数字 0～9 的表为：

~~~c
unsigned char NixieTable[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66,
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};
~~~

该表以“bit0～bit7 对应 a～g、dp，1 点亮”为前提。段码由接线顺序和有效电平共同决定，不能当作所有数码管通用常量。

<img width="1140" height="466" alt="数码管段码表课件" src="https://github.com/user-attachments/assets/c993f896-601f-4b01-b7d2-b7b255d6fe7f" />

## 数组与子函数

<img width="1228" height="636" alt="C51 数组课件" src="https://github.com/user-attachments/assets/99db4ae2-5bb5-4fff-a524-272a427c8aff" />

~~~c
P0 = NixieTable[Number];
~~~

Number=0 取出第一个元素 0x3F，Number=6 取出 0x7D。数组下标从 0 开始，该表合法下标为 0～9。C 通常不会自动检查运行时越界，越界访问的行为未定义，不能认为“没有报错就是正确”。

<img width="1206" height="718" alt="C51 子函数课件" src="https://github.com/user-attachments/assets/d8d6f13f-9c71-49a0-a997-d0ee5b7afd52" />

后续封装 Nixie(Location, Number)，让调用者只提供位置和数字，具体选位与段码留在函数内部。

[返回本章导航](./README.md) · [下一课：动态数码管](./4-2%20READEME.md)
