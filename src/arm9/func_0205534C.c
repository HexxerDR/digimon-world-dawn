#include "types.h"

extern u32 func_arm9_02032AE4(s32);
extern u8 *sub_02032c38(s32);
extern u32 sub_02053e6c(u32);
extern void sub_02054e8c(s32, s32, u32, s32);
extern s32 sub_02054ef0(u8, s32, void *);
extern s32 sub_020562dc(s32, s32);

s32 func_arm9_0205534C(s32 a, s32 b)
{
    s16 h;
    u8 *p;
    s32 r;
    u8 buf[8];
    if (a == 0) {
        p = (u8 *)func_arm9_02032AE4(b);
        h = *(s16 *)(p + 0x50);
    } else if (a == 1) {
        h = *(s16 *)(sub_02032c38(b) + 0x12);
    } else {
        p = (u8 *)sub_02053e6c(b);
        h = *(s16 *)(p + 0x50);
    }
    sub_02054e8c(a, b, (u32)p, (s32)buf);
    r = sub_02054ef0(0x14, h, buf);
    if (a != 1) {
        r += sub_020562dc(a, *(s32 *)p);
    }
    return r;
}
