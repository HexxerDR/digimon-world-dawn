#include "types.h"

extern u8 *sub_020623f4(s32);
extern s32 sub_02032EAC(s16);
extern u8 *func_arm9_02062370(s32);

void func_arm9_02040218(void)
{
    s32 *src;
    s32 *dst;

    src = (s32 *)sub_020623f4(0x10);
    if (src == 0) {
        return;
    }
    if (sub_02032EAC(0) == 0) {
        return;
    }
    dst = (s32 *)func_arm9_02062370(1);
    dst[0] = src[0];
    dst[1] = src[1];
    if (sub_02032EAC(1) == 0) {
        return;
    }
    dst = (s32 *)func_arm9_02062370(2);
    dst[0] = src[0];
    dst[1] = src[1];
    if (sub_02032EAC(2) == 0) {
        return;
    }
    dst = (s32 *)func_arm9_02062370(3);
    dst[0] = src[0];
    dst[1] = src[1];
}
