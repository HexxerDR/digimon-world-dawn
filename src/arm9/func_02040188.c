#include "types.h"

extern u8 *sub_020623a8(s32);
extern s32 sub_02032EAC(s16);
extern u8 *func_arm9_02062338(s32);

void func_arm9_02040188(void)
{
    s32 *src;
    s32 *dst;

    src = (s32 *)sub_020623a8(0x10);
    if (src == 0) {
        return;
    }
    if (sub_02032EAC(0) == 0) {
        return;
    }
    dst = (s32 *)func_arm9_02062338(1);
    dst[0] = src[0];
    dst[1] = src[1];
    if (sub_02032EAC(1) == 0) {
        return;
    }
    dst = (s32 *)func_arm9_02062338(2);
    dst[0] = src[0];
    dst[1] = src[1];
    if (sub_02032EAC(2) == 0) {
        return;
    }
    dst = (s32 *)func_arm9_02062338(3);
    dst[0] = src[0];
    dst[1] = src[1];
}
