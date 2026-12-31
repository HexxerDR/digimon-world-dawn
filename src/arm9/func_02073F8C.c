#include "types.h"
#include "arm9_j.h"

extern u16 g_arm9_0217EC5C[];

s32 func_arm9_02073F8C(u32 a)
{
    u16 *b;
    s32 i;
    b = g_arm9_0217EC5C;
    i = 0;
    do {
        if (a == b[i]) {
            return i;
        }
        i++;
    } while (i < 8);
    return -1;
}
