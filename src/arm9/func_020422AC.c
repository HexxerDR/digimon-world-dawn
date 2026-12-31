#include "types.h"

typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} Rect;

extern char g_arm9_020423D8[];
extern s32 func_arm9_02049800(s32);
extern Rect sub_0202b6e8(s32);
extern u8 *sub_02082320(char *, s32);
extern s32 sub_0207aaa8(s32, s32, s32, s32, s32);
extern void sub_0207c078(s32, s32, s32);
extern void sub_0203e950(u8);
extern void func_arm9_0203EC50(void *);
extern void sub_0204bfa4(s32);

void func_arm9_020422AC(u8 *p)
{
    s32 a = func_arm9_02049800((s32)p);
    s32 b = func_arm9_02049800((s32)p);
    Rect r;
    u8 *q;

    r = sub_0202b6e8(b);
    q = sub_02082320(g_arm9_020423D8, 0xf000);
    *(s32 *)(q + 0x1c) = 0;
    *(u16 *)(q + 0x24) = *(u16 *)(p + 2);
    *(u16 *)(q + 0x26) = 0x46;
    *(u16 *)(q + 0x28) = sub_0207aaa8(0xe2, r.a + r.c, r.b, 0xf, 0);
    *(u16 *)(q + 0x2a) = a;
    sub_0207c078(*(s16 *)(q + 0x28), a & ~0x100, 1);
    if ((a & 0x100) == 0) {
        sub_0203e950(*(u16 *)(p + 2));
        sub_0204bfa4(0x15);
        func_arm9_0203EC50(p);
    }
}

