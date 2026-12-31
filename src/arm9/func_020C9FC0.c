#include "types.h"

extern u8 *sub_02082320(char *, s32);
extern s32 sub_020824b8(u8 *);
extern char g_arm9_020CA028[];
extern s32 g_arm9_021F7C20;
extern s32 g_arm9_0212CDCC;

void func_arm9_020C9FC0(s32 a0) {
    u8 *p = sub_02082320(g_arm9_020CA028, 0x400);
    g_arm9_021F7C20 = sub_020824b8(p);
    g_arm9_0212CDCC = -1;
    ((s32 *)p)[8] = a0;
}


