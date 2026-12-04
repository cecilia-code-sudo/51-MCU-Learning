#include <REGX52.H>
#include "key.h"

unsigned char KeyNum;

/* Independent-key demo: build this OR main led chaser.c, never both. */
void main(void)
{
    P2 = 0xFF;
    P3 = 0xFF;

    while (1)
    {
        KeyNum = Key();
        if (KeyNum == 1) { P2_0 = !P2_0; }
        if (KeyNum == 2) { P2_1 = !P2_1; }
        if (KeyNum == 3) { P2_2 = !P2_2; }
        if (KeyNum == 4) { P2_3 = !P2_3; }
    }
}
