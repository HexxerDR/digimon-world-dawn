#include "types.h"
#include "ov00_t.h"

extern s32 func_ov00_021FAC88(void);
extern s32 func_ov00_021FA95C(s32);
extern void sub_0202ea00(s32);
extern void sub_020e5c54(void);
extern void sub_020e5c14(void);
extern s32 sub_02033ddc(void);
extern void sub_02030b98(s32, s32);
extern void sub_02033dc8(void);
extern void sub_021fac64(s16);

void func_ov00_021FABAC(void)
{
    s8 *p;
    if (func_ov00_021FAC88() == -1) return;
    p = (s8 *)func_ov00_021FA95C(func_ov00_021FAC88());
    if (p[3] != -1) {
        sub_0202ea00(p[3] + 0xcf1);
    }
    sub_0202ea00(*(s16 *)(p + 0x30));
    sub_020e5c54();
    sub_020e5c14();
    sub_02030b98(sub_02033ddc(), 8);
    sub_02033dc8();
    sub_021fac64(-1);
}
