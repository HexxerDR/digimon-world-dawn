#include "types.h"
#include "arm9_ca.h"

extern s32 sub_02055f1c(s32);

s32 func_arm9_020550E8(s32 a, s32 b, u8 *c)
{
    s32 buf[2];
    s32 r;
    s32 x;
    if (a != 1) {
        x = *(s16 *)(c + 0x4a);
    } else {
        x = *(s16 *)(sub_02032c38(b) + 0xc);
    }
    sub_02054e8c(a, b, (u32)c, (s32)buf);
    r = sub_02054ef0(2, x, buf);
    if (a != 1 && *(s32 *)c != 0 && *(s32 *)c != -1)
        r += sub_02055f1c(a);
    return r;
}



