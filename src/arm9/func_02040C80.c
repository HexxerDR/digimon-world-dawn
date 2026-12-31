#include "types.h"
#include "arm9_j.h"

extern s32 sub_02049800(u8 *);
extern void sub_02203bc0(s32, s32, s32);

void func_arm9_02040C80(u8 *p)
{
    s32 a;
    s32 b;
    s32 c;
    a = sub_02049800(p);
    b = sub_02049800(p);
    c = sub_02049800(p);
    sub_02203bc0(a, b, c);
}
