#include "types.h"


extern void sub_02054e40(s32, s32, void *);
extern s32 sub_02056994(s32, s32, s32);
extern s32 sub_02054ef0(u8, s32, void *);

s32 func_arm9_020556C4(s32 a, s32 b, s32 c)
{
    u8 buf[8];
    s32 r;
    sub_02054e40(a, b, buf);
    r = sub_02054ef0(c + 0xd, 0, buf);
    r += sub_02054ef0(0x12, 0, buf);
    if (a != 1) {
        r += sub_02056994(a, b, c);
    }
    return r;
}
