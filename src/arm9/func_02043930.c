#include "types.h"
#include "arm9_d.h"

extern s32 func_arm9_02049800(s32);
extern s32 func_arm9_0202EAFC(s32 a);
extern u8 *sub_02082320(void *, s32);
extern u32 func_arm9_02082478(s32);
extern u8 *func_arm9_02032B4C(s32);
extern s16 sub_020306ec(s32);
extern void sub_0203e950(u8);
extern void func_arm9_0203EC50(s32);
extern u8 g_arm9_02042F88[];
extern s32 g_arm9_021699F0;
extern u16 g_arm9_0211DA6C[];
extern u16 g_arm9_0211DA6C_h[];

void func_arm9_02043930(u8 *p)
{
    s32 px = func_arm9_02049800((s32)p);
    s32 py = func_arm9_02049800((s32)p);
    u8 *o;
    u8 *a;
    u8 *c;
    u16 t;
    u32 k;
    s32 d;
    s32 v;

    if (func_arm9_0202EAFC(0xc27) != 0) return;
    o = sub_02082320(g_arm9_02042F88, 0x107);
    a = (u8 *)func_arm9_02082478(g_arm9_021699F0);
    c = func_arm9_02032B4C(py - 10000);
    k = c[0x1d];
    d = (s16)(px - g_arm9_0211DA6C_h[6]);
    v = g_arm9_0211DA6C[k] + d;
    *(s32 *)(o + 0x1c) = 0;
    *(s32 *)(o + 0x20) = 0;
    *(u16 *)(o + 0x24) = 1;
    *(s16 *)(o + 0x26) = v;
    *(s16 *)(o + 0x28) = py - 8490;
    *(s16 *)(o + 0x2a) = sub_020306ec(*(s32 *)(c + 4));
    *(u8 *)(o + 0x32) = a[0x25];
    *(u16 *)(o + 0x30) = *(u16 *)(a + 0x2e);
    *(u16 *)(o + 0x64) = *(u16 *)(a + 0x26);
    *(u16 *)(o + 0x38) = *(u16 *)(p + 2);
    sub_0203e950(*(u16 *)(p + 2));
    func_arm9_0203EC50((s32)p);
}
