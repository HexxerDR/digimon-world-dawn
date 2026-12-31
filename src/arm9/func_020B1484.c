#include "types.h"

s32 sub_020065c8(void);
unsigned long long sub_02006490(void);
u32 sub_02028cd8(unsigned long long, unsigned long long);
void sub_02019ad4(void *, void *, s32, s32);
extern u8 g_arm9_0212B3C4[];
extern u8 g_arm9_0212B3E4[];

/* sibling of func_arm9_020B1C18 (tick read): stores the result through the pointer when it is not NULL */
void func_arm9_020B1484(u32 *p)
{
    u32 r;

    if (sub_020065c8() != 1) {
        sub_02019ad4(g_arm9_0212B3C4, g_arm9_0212B3E4, 0, 0x667);
    }
    r = sub_02028cd8(sub_02006490() << 6, 0x1ff6210);
    if (p != 0) {
        *p = r;
    }
}
