#include "types.h"
#include "ov00_t.h"

extern s32 func_ov00_021FAC88(void);
extern s32 func_ov00_021FA95C(s32);
extern void sub_0202ea98(s32);
extern void sub_020e5c14(void);
extern void sub_021faa08(s32);
extern s32 sub_02033ddc(void);
extern void sub_02030b98(s32, s32);
extern void sub_02033dc8(void);
extern void sub_021fac64(s16);

void func_ov00_021FAB4C(void)
{
    s32 v;
    s8 *p;
    v = func_ov00_021FAC88();
    if (v == -1) return;
    p = (s8 *)func_ov00_021FA95C(v);
    if (p[3] != -1) {
        sub_0202ea98(p[3] + 0xcb2);
    }
    sub_020e5c14();
    sub_021faa08(v);
    sub_02030b98(sub_02033ddc(), 8);
    sub_02033dc8();
    sub_021fac64(-1);
}
