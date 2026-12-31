#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    u8 pad1[0x1c - 0x14];
    s16 h1c;
    u8 pad2[0x30 - 0x1e];
    s32 w30;
    s16 h34;
    u8 pad3[2];
    s32 w38;
    s32 w3c;
    s32 w40;
    s16 h44;
    s16 h46;
    s16 h48;
    s16 h4a;
    s16 h4c;
    u8 pad4[2];
    s32 w50;
    s32 w54;
    s32 w58;
    s16 h5c;
} Task022920EC;

typedef struct {
    Task022920EC *t;
    s32 w4;
    u8 pad[0x38 - 8];
    s32 w38;
    s32 w3c;
    s32 w40;
    u8 pad2[0x68 - 0x44];
    s32 w68;
    s32 w6c;
    s32 w70;
} G022920EC;

extern G022920EC g_022A4790;

void sub_0229224c(void);
Task022920EC *sub_02082320(void (*)(void), s32);
s16 sub_02033064(void);
s32 sub_021fac98(void);
s32 sub_021facdc(void);
s32 sub_02033b1c(void);
void sub_02033d10(void);
s16 sub_02033d64(void);
s16 sub_02033c64(s32);
s16 sub_022935c8(void);
s16 sub_0204b8e4(s32, s32);
s16 sub_0204b90c(s32, s32);
void sub_022926f8(Task022920EC *);

void func_ov07_022920EC(void)
{
    Task022920EC *t;
    func_0202EB88(9);
    g_022A4790.w38 = 0;
    g_022A4790.w3c = 0;
    g_022A4790.w40 = 0;
    g_022A4790.w68 = 0;
    g_022A4790.w6c = 0;
    g_022A4790.w70 = 0;
    g_022A4790.w38 = 0;
    g_022A4790.w3c = 0;
    g_022A4790.w40 = 0;
    g_022A4790.w68 = 0;
    g_022A4790.w6c = 0;
    g_022A4790.w70 = 0;
    t = sub_02082320(sub_0229224c, 0x11d);
    g_022A4790.w4 = func_020824B8((s32)t);
    g_022A4790.t = t;
    t->w10 = 0;
    t->h1c = 0;
    t->w30 = -1;
    t->h34 = 0;
    t->w38 = (sub_02033064() * 1000) / 397;
    t->w3c = (sub_021fac98() * 1000) / sub_021facdc();
    t->w40 = sub_02033b1c();
    sub_02033d10();
    t->h44 = sub_02033d64();
    t->h46 = sub_02033c64(0);
    t->h48 = sub_022935c8();
    sub_0204b8e4(2, 0x80);
    t->h4a = sub_0204b8e4(2, 1);
    t->h4c = sub_0204b90c(2, 1);
    t->w50 = 0;
    t->w54 = 0;
    t->w58 = 0;
    t->h5c = -1;
    sub_0204edbc(2, 0, 0xf);
    sub_0204ef08(2, 1, 0xf);
    sub_022926f8(t);
}
