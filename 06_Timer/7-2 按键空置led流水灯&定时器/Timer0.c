#include <REGX52.H>
#include "Timer0.h"

/**
  * @brief 定时器0初始化，1ms@12.000MHZ
  * @param  参数 无
  * @retval 返回值 无
  */

void Timer0_Init(void)		//1毫秒@12.000MHz
{
	TR0 = 0;
	TMOD &= 0xF0;			//设置定时器模式
	TMOD |= 0x01;			//设置定时器模式
	TL0 = 0x18;				//设置定时初始值
	TH0 = 0xFC;				//设置定时初始值
	TF0 = 0;				//清除TF0标志
	ET0=1;
	EA=1;
	PT0=0;
	TR0 = 1;
}

/*定时器中断函数模板
void Timer0_Routine() interrupt 1
{
	static unsigned int T0Count;//statics静态变量 延长局部变量的生命周期，初始值为0
	TL0 = 0x18;				//设置定时初始值
	TH0 = 0xFC;				//设置定时初始值
	T0Count++;
	if(T0Count>=1000)
	{
		T0Count=0;
		P2_0=~P2_0;
	}
}
*/