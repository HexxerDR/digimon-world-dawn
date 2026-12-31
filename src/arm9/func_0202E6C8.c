#include "types.h"
#include "arm9_j.h"

extern s32 *sub_02032B4C(s32);

void func_arm9_0202E6C8(u32 mask)
{
    s32 *p;
    s32 i;
    u32 m;
    m = ~mask;
    i = 0;
    do {
        p = sub_02032B4C(i);
        i++;
        if (*p != 0) {
            p[0x47] = p[0x47] & m;
        }
    } while (i < 0x28);
}
