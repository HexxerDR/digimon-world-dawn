#include "types.h"
#include "arm9_j.h"

void sub_0203D390(void);
u32 sub_0204A05C(u32 a);
u32 func_arm9_0203D40C(s32 a);
void func_arm9_0203D840(u32 a, s32 b);

u32 func_arm9_0203D4A0(u32 a, s32 b) {
    u32 r;
    sub_0203D390();
    r = sub_0204A05C(0x200);
    {
        u32 x = func_arm9_0203D40C(b);
        func_arm9_0203D840(x, (s32)r);
    }
    return r;
}
