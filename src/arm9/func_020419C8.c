#include "types.h"
#include "arm9_ca.h"

extern s32 sub_02030c64(u16);
extern void sub_02033000(s32);
extern void func_arm9_0202E85C(s32 *, s32);

void func_arm9_020419C8(s32 p)
{
    u16 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    s32 *q;
    q = sub_02032B4C(sub_02030c64(a));
    sub_02033000(*q);
    sub_020588f8(*q);
    func_arm9_0202E85C(q, b);
}
