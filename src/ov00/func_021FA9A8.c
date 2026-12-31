#include "types.h"
#include "ov00_t.h"

extern s32 func_ov00_021FA95C(s32);
extern void sub_02033db8(s32);
extern void sub_021fac64(s16);
extern void sub_020e5bb0(s32);
extern void sub_021faa08(s32);
extern void sub_0202ea00(s32);
extern void sub_02030b64(s32, s32);

void func_ov00_021FA9A8(s32 a, s32 b)
{
    s16 *p = (s16 *)func_ov00_021FA95C(a);
    sub_02033db8(b);
    sub_021fac64(a);
    sub_020e5bb0(a);
    sub_021faa08(a);
    if (p[0x14] != 0x5b6) {
        sub_0202ea00(p[0x14]);
    }
    sub_02030b64(b, 8);
}
