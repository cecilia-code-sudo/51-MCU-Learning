#include <REGX52.H>
#include <INTRINS.H>
#include "key.h"
#include "Timer0.h"

unsigned char KeyNum;
volatile unsigned char LEDMode = 0;

void main(void)
{
    P2 = 0xFE;          /* Active-low LEDs: start at P2.0. */
    P3 = 0xFF;          /* Release the quasi-bidirectional key inputs. */
    Timer0_Init();

    while (1)
    {
        KeyNum = Key();
        if (KeyNum == 1)
        {
            LEDMode = !LEDMode;  /* Toggle between modes 0 and 1. */
        }
    }
}

void Timer0_Routine(void) interrupt 1
{
    static unsigned int T0Count = 0;

    /* Approximately 1 ms at 12 MHz in 12T mode. */
    TL0 = 0x18;
    TH0 = 0xFC;

    T0Count++;
    if (T0Count >= 500)
    {
        T0Count = 0;
        if (LEDMode == 0)
        {
            P2 = _crol_(P2, 1);
        }
        else
        {
            P2 = _cror_(P2, 1);
        }
    }
}
