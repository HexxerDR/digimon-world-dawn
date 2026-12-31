#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0217F258[];
extern void sub_020745b4(u8 *);

void func_arm9_02068ECC(s16 a, u32 b)
{
    u8 *e;
    e = g_arm9_0217F258 + (s16)a * 0x1b4;
    if ((e[1] & 1) == 0) {
        return;
    }
    e[1] = e[1] | 2;
    *(u32 *)(e + 8) = b;
    sub_020745b4(e);
}
