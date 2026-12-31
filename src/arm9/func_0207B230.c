#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02182068[];

s32 func_arm9_0207B230(void)
{
    s32 i;
    u8 *p;
    i = 0;
    p = g_arm9_02182068;
    do {
        if (*(s16 *)p == -1) {
            return i;
        }
        i = (s16)(i + 1);
        p += 0x1c;
    } while (i < 0x40);
    return -1;
}
