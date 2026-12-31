#include "types.h"

extern u8 *func_arm9_02082478(s32);
extern u32 sub_02080abc(void);
extern u32 sub_02080aec(void);
extern u8 *sub_0204fbdc(u8);
extern void sub_020662a4(s32);
extern void sub_02066194(s32, u16);
extern void sub_0203642c(u8, s32, s32);
extern void sub_0202b6e8(void *, s32);
extern void sub_0207c3c8(s32, s32, s32);
extern s32 sub_0202bf7c(u8);
extern void sub_0204bfa4(s32);
extern s32 g_arm9_0213D900[];

void func_arm9_02036330(s32 unused, s32 idx)
{
    s16 b[4];
    u8 *o;
    u32 fl;
    u8 *w;
    s32 cur;

    o = func_arm9_02082478(g_arm9_0213D900[4]);
    fl = sub_02080abc();
    sub_02080aec();
    w = sub_0204fbdc(o[0x31]);
    cur = *(s16 *)(o + 0x5c);
    if (cur != idx) {
        if (cur != -1) {
            sub_020662a4(*(u16 *)(o + ((s8 *)(o + cur))[0x54] * 2 + 0x38));
        }
        sub_02066194(*(u16 *)(o + ((s8 *)(o + 0x54))[idx] * 2 + 0x38), 0x421);
        sub_0203642c(o[0x30], *(s32 *)(o + 0x24), ((s8 *)(o + 0x54))[idx]);
        sub_0202b6e8(b, *(u16 *)(o + ((s8 *)(o + 0x54))[idx] * 2 + 0x38));
        sub_0207c3c8(w[0x3a], b[0] + b[2] / 2 + 8, b[1]);
        *(s16 *)(o + 0x5c) = idx;
    }
    if ((fl & 2) != 0 || sub_0202bf7c(w[0x39]) != 0) {
        sub_0204bfa4(3);
        *(s16 *)(o + 0x20) = 1;
    }
}
