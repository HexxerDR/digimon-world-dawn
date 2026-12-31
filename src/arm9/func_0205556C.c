#include "types.h"
#include "arm9_ca.h"

extern void sub_02054e40(s32, s32, void *);
extern s32 sub_02056798(s32, s32);

s32 func_arm9_0205556C(s32 a, s32 b)
{
    u8 buf[8];
    s32 r;
    sub_02054e40(a, b, buf);
    r = sub_02054ef0(0x19, 0, buf);
    if (a != 1) {
        r += sub_02056798(a, b);
    }
    return r;
}
