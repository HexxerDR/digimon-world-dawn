#include "types.h"

void func_arm9_0204D058(s32 a, u8 *b)
{
    if (a == -1) {
        s32 i = 0;
        do {
            *b = 0;
            b += 0x18;
            i++;
        } while (i < 16);
    } else {
        b[a * 0x18] = 0;
    }
}
