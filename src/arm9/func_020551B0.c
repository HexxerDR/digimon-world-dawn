#include "types.h"
#include "arm9_ca.h"

extern s32 sub_0205600c(s32);

s32 func_arm9_020551B0(s32 a, s32 b, u8 *c)
{
    s32 buf[2];
    s32 r;
    s32 x;
    if (a != 1) {
        x = *(s16 *)(c + 0x4c);
    } else {
        x = *(s16 *)(sub_02032c38(b) + 0xe);
    }
    sub_02054e8c(a, b, (u32)c, (s32)buf);
    r = sub_02054ef0(3, x, buf);
    if (a != 1 && *(s32 *)c != 0 && *(s32 *)c != -1)
        r += sub_0205600c(a);
    return r;
}



