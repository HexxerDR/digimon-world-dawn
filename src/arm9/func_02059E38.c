#include "types.h"

extern u8 sub_0205a3f8(s32);
extern void sub_02058dcc(s32);
extern void sub_02059860(u8 *);
extern void sub_0205a3ac(s32);
extern u8 g_arm9_0216FD60[];

void func_arm9_02059E38(s32 a)
{
    u8 *p = g_arm9_0216FD60 + sub_0205a3f8(a) * 0x220;
    if ((p[0] & 1) == 0) {
        return;
    }
    sub_02058dcc(p[7]);
    sub_02058dcc(p[6]);
    sub_02058dcc(p[5]);
    sub_02059860(p);
    p[0] &= ~1;
    sub_0205a3ac(a);
}
