#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02182768[];

s32 func_arm9_0207B1B8(void)
{
    s32 i;
    u8 *p;
    i = 0;
    p = g_arm9_02182768;
    do {
        if (*(s16 *)p == -1) {
            return i;
        }
        i = (s16)(i + 1);
        p += 0x8c;
    } while (i < 0x40);
    return -1;
}
