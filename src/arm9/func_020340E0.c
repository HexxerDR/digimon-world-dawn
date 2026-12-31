#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_02135A50[];

s32 func_arm9_020340E0(void)
{
    s32 n = 0;
    s32 i = 0;
    u8 *p = g_arm9_02135A50;
    do {
        s32 k = *(s32 *)p;
        if (k != 0 && k != -1) {
            u16 f = *(u16 *)(p + 0x120);
            if ((f & 2) != 0 || (f & 4) != 0) {
                n++;
            }
        }
        i++;
        p += 0x164;
    } while (i < 0x28);
    return n;
}
