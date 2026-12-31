#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216C118[];

u16 func_arm9_02053F40(s32 a)
{
    s32 i;
    u8 *p;
    p = g_arm9_0216C118;
    i = 0;
    do {
        if (*(s32 *)p == a) {
            return *(u16 *)(p + 4);
        }
        i++;
        p += 8;
    } while (i < 3);
    return 0xffff;
}
