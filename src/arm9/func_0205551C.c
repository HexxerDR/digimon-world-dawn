#include "types.h"
#include "arm9_ca.h"

extern void sub_02054e40(s32, s32, void *);
extern s32 sub_0205669c(s32, s32);

s32 func_arm9_0205551C(s32 a, s32 b)
{
    u8 buf[8];
    s32 r;
    sub_02054e40(a, b, buf);
    r = sub_02054ef0(0x18, 0, buf);
    if (a != 1) {
        r += sub_0205669c(a, b);
    }
    return r;
}
