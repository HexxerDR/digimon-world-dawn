#include "types.h"
#include "arm9_aa.h"

extern s16 sub_020497b0(u8 *, s16);
extern s16 g_0214B048[];

void func_arm9_02041E14(u8 *o)
{
    s32 ok = 0;
    s16 idx;
    s32 v;
    u16 *pc;

    pc = *(u16 **)(o + 0x18);
    idx = pc[1] & 0xfff;
    v = sub_020497b0(o, *(s16 *)(*(u8 **)(o + 0x18) + 4));
    switch (((u16 *)*(u8 **)(o + 0x18))[1] & 0xf000) {
    case 0:
        if (v == g_0214B048[idx]) ok = 1;
        break;
    case 0x1000:
        if (g_0214B048[idx] < v) ok = 1;
        break;
    case 0x2000:
        if (g_0214B048[idx] > v) ok = 1;
        break;
    case 0x3000:
        if (g_0214B048[idx] <= v) ok = 1;
        break;
    case 0x4000:
        if (g_0214B048[idx] >= v) ok = 1;
        break;
    case 0x5000:
        if (v != g_0214B048[idx]) ok = 1;
        break;
    }
    if (ok == 1) {
        *(u8 **)(o + 0x18) = *(u8 **)(o + 0x18) + 6;
    } else {
        *(u8 **)(o + 0x18) = *(u8 **)(o + 0x18) + **(u16 **)(o + 0x18) * 2;
    }
}
