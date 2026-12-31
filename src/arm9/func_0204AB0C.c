#include "types.h"
#include "arm9_ca.h"

extern s32 sub_0204a4a0(u8);
extern s32 sub_0204a528(u8);
extern void sub_0204abb4(s32, s32, s32, s16, s32, s32, s32);

void func_arm9_0204AB0C(u8 a, s32 b, s32 c, s32 d, s16 e, s32 f)
{
    s32 x = sub_0204a4a0(a);
    s32 y = sub_0204a528(a);
    sub_0204abb4(b, c, d, e, f, x, y);
}
