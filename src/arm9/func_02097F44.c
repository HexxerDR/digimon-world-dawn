#include "types.h"

extern s32 g_arm9_0212951C[];
extern u8 data_0212960C[];
extern u8 *g_arm9_021F5010;
extern u8 data_021F5014[];
extern u8 g_arm9_021308FC[];
extern s32 func_0201DCC0(void *a, void *b);
extern s32 sub_02099E60(s32 a);
extern void func_020A9970(void *t);
extern s32 sub_020975B8(s32 a, u8 *b, u8 *c);
extern s32 sub_02099DC8(s32 a);
extern s32 sub_02004BF4(s32 a);
extern void sub_02099CFC(s32 a, s32 b);

s32 func_arm9_02097F44(s32 mode) {
    u8 *b;
    s32 v;
    if (func_0201DCC0((void *)g_arm9_0212951C[0], data_0212960C) != 0) {
        g_arm9_0212951C[5] = 1;
    }
    b = g_arm9_021F5010;
    g_arm9_0212951C[3] = *(s32 *)(b + 0x1000 + 0x20c);
    g_arm9_0212951C[4] = *(s32 *)(b + 0x1000 + 0x210);
    if (sub_02099E60(*(s32 *)(b + 0x1000 + 0x314)) != 0) {
        return 4;
    }
    if (mode == 1) {
        func_020A9970(data_021F5014);
    }
    b = g_arm9_021F5010;
    v = sub_020975B8(*(s32 *)(b + 0x1000 + 0x314), b + 0x1200, b + 0x11cc);
    b = g_arm9_021F5010;
    *(s32 *)(b + 0x1000 + 4) = v;
    v = *(s32 *)(g_arm9_021F5010 + 0x1000 + 4);
    if (v != 0) {
        return 4;
    }
    if (sub_02099DC8(*(s32 *)(g_arm9_021F5010 + 0x1000 + 0x314)) != 0) {
        return 4;
    }
    v = sub_02004BF4(*(s32 *)(g_arm9_021308FC + 4));
    b = g_arm9_021F5010;
    sub_02099CFC(*(s32 *)(b + 0x1000 + 0x314), v - 1);
    return 0;
}
