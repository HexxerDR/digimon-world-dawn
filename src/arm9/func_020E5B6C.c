#include "types.h"

extern void func_arm9_0202EA00(s32);
extern s16 g_arm9_0211CCD8[];

void func_arm9_020E5B6C(void)
{
    s32 i = 0;
    s32 v;
    do {
        v = g_arm9_0211CCD8[i];
        func_arm9_0202EA00(v);
        func_arm9_0202EA00(v + 0xcb);
        i = i + 1;
    } while (g_arm9_0211CCD8[i] != -1);
}
