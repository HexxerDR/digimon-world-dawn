#include "types.h"

extern u32 g_0213D914[];
extern s32 sub_020824b8(u8 *);
extern void sub_0207c034(s32, s32, s32);
extern void sub_0203be18(void *, s32, s32, s32, s32, s32);
extern s32 sub_0202b828(s32);
extern void sub_020677e0(void);

void func_arm9_0203A5CC(s32 a, s32 unused, u8 *b)
{
    u8 *p = (u8 *)g_0213D914[1];
    s32 r = sub_020824b8(b);
    s32 chg;
    s32 i;

    if (a != -1 && a != *(s16 *)(*(u8 **)(p + 0x20) + 8)) {
        *(s16 *)(*(u8 **)(p + 0x20) + 8) = a;
        chg = 1;
    } else {
        chg = 0;
    }
    if (chg == 1) {
        for (i = 0; i < 6; i++) {
            sub_0207c034(((s32 *)(*(u8 **)(p + 0x1c) + 0x30))[i], 0, -1);
        }
        sub_0207c034(((s32 *)(*(u8 **)(p + 0x1c) + 0x30))[*(s16 *)(*(u8 **)(p + 0x20) + 8)], 1, -1);
        sub_0203be18(p, 6, 0x10, 2, 1, 4);
    } else {
        if (sub_0202b828(r) == 0) return;
        sub_020677e0();
        *(s16 *)(p + 0x24) = 0x3f2;
    }
}
