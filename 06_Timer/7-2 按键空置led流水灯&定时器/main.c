#include <REGX52.H>
//#include "Timer0.h"
#include "key.h"

unsigned char KeyNum;

//	void Timer0_Init(void)		//1毫秒@12.000MHz
//{
//	TMOD &= 0xF0;			//设置定时器模式
//	TMOD |= 0x01;			//设置定时器模式
//	TL0 = 0x18;				//设置定时初始值
//	TH0 = 0xFC;				//设置定时初始值
//	TF0 = 0;				//清除TF0标志
//	TR0 = 1;				//定时器0开始计时


////	TMOD=0x01; //0000 00 01
////	TMOD=TMOD&0xF0; //把TMOD的低四位清零，高四位保持不变
////	TMOD=TMOD|0x01;//         最低位置1
////	TF0=0;  //中断溢出标志位 清零防止产生中断
////	TR0=1; //定时器开始工作
////	TH0=64535/256;//赋初值 高八位 大于65535溢出从0开始计
////	TL0=64535%256;//赋初值 低八位
//	ET0=1;
//	EA=1;
//	PT0=0;
//}

void main()
{
//   Timer0_Init();//注意分号
	 P2 = 0xFF;  // 先关闭LED
    P3 = 0xFF;  // 释放引脚，用于读取按键
  while(1)
  {
    KeyNum=Key();
	  if(KeyNum)
	  {
		  if(KeyNum==1)P2_1=~P2_1;
		  if(KeyNum==2)P2_2=~P2_2;
		  if(KeyNum==3)P2_3=~P2_3;
		  if(KeyNum==4)P2_4=~P2_4;
	  }
  }
}


//void Timer0_Routine() interrupt 1
//{
//	static unsigned int T0Count;//statics静态变量 延长局部变量的生命周期，初始值为0
//	TL0 = 0x18;				//设置定时初始值
//	TH0 = 0xFC;				//设置定时初始值
//	T0Count++;
//	if(T0Count>=1000)
//	{
//		T0Count=0;
//		P2_0=~P2_0;
//	}
//}