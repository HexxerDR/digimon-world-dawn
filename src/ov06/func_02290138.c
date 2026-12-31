#include "types.h"
#include "ov06_v.h"

extern s32 sub_02290034(void);
extern void sub_022908c4(s32 a, s32 b);

void func_ov06_02290138(s32 a)
{
    s32 r = sub_02290034();
    if (a >= 0x4e) {
        a = -1;
    }
    sub_022908c4(r, a);
}
