#include "types.h"

extern void sub_0203D43C(void);
extern s32 sub_0203d4a0(s16, s16);
extern void func_arm9_0203D524(void);

s32 func_arm9_0203D794(s32 a)
{
    s32 r;
    s16 v;
    sub_0203D43C();
    v = a + 0x25da;
    r = sub_0203d4a0(v / 100 + 0x22, v % 100);
    func_arm9_0203D524();
    return r;
}
