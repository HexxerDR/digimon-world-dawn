#include "types.h"
#include "arm9_j.h"
extern s32 sub_02049864(u8 *, s32);
extern s32 sub_02033948(void);
void func_arm9_02046118(u8 *p)
{
    s32 a;
    s32 b;
    u16 *q;
    u16 *t;
    a = sub_02049864(p, 1);
    b = sub_02033948();
    if (a <= b) { q = *(u16 **)(p + 0x18) + 3; } else { t = *(u16 **)(p + 0x18); q = t + *t; }
    *(u16 **)(p + 0x18) = q;
}
