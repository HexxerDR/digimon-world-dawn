#include "types.h"
#include "arm9_ca.h"

extern s32 func_021FAC88(void);
extern void func_arm9_020CB6BC(s32, s16 *, s16 *, s16 *, s16 *);
extern u8 *sub_021FA95C(s32);
extern s32 sub_0203e5b4(s32);
extern void func_022036B0(s32);
extern void sub_020479ac(s32, s32);
extern void sub_0203e8ec(s32, s16);

void func_arm9_02046530(s32 a)
{
    s32 id = func_arm9_02049800(a);
    s16 k = func_021FAC88();
    s16 x;
    s16 y;
    u8 *p;
    s32 r;
    func_arm9_020CB6BC(id, &x, &y, 0, 0);
    if (k != -1 && id == ((s8 *)(p = sub_021FA95C(k)))[3]) {
        x = *(s16 *)p;
        y = ((s8 *)p)[2];
    }
    r = sub_0203e5b4(x);
    func_022036B0(r);
    sub_020479ac(a, r);
    sub_0203e8ec(-0x7ff3, y);
}

