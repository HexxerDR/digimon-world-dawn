#include "types.h"

extern s32 sub_0207a294(s32);
extern u8 *func_arm9_02082478(s32);
extern void sub_0203d174(s32);
extern void sub_020823e8(s32);
extern s32 g_arm9_02181C50[];

void func_arm9_0207A22C(s32 a)
{
    s32 i = sub_0207a294(a);
    if (i == -1) {
        return;
    }
    sub_0203d174(*(s32 *)(func_arm9_02082478(a) + 0x20));
    sub_020823e8(a);
    g_arm9_02181C50[i] = -1;
}
