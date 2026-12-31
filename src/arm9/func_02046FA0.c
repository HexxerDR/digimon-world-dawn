#include "types.h"

extern s32 func_arm9_02082478(s32);
extern s32 func_arm9_02049800(s32);
extern u8 *sub_02082320(char *, s32);
extern s32 sub_020306ec(s32);
extern void sub_0203e950(u8);
extern void func_arm9_0203EC50(void *);
extern s32 g_arm9_021699FC;
extern char g_arm9_020430F0[];

void func_arm9_02046FA0(u8 *p) {
    u8 *q;
    u8 *o;
    s32 a;
    s32 b;
    q = (u8 *)func_arm9_02082478(g_arm9_021699FC);
    a = func_arm9_02049800((s32)p);
    b = func_arm9_02049800((s32)p);
    o = sub_02082320(g_arm9_020430F0, 0x107);
    *(s32 *)(o + 0x1c) = 0;
    *(s32 *)(o + 0x20) = 0;
    *(u16 *)(o + 0x24) = 0;
    *(u16 *)(o + 0x26) = a;
    *(u16 *)(o + 0x28) = b;
    *(u16 *)(o + 0x2a) = sub_020306ec(b);
    o[0x32] = q[0x25];
    *(u16 *)(o + 0x30) = *(u16 *)(q + 0x2e);
    *(u16 *)(o + 0x64) = *(u16 *)(q + 0x26);
    *(u16 *)(o + 0x38) = *(u16 *)(p + 2);
    sub_0203e950(*(u16 *)(p + 2));
    func_arm9_0203EC50(p);
}
