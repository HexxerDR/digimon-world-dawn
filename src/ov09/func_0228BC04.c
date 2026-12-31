#include "types.h"

typedef struct {
    u8 pad0[0x54];
    u16 h54;
    u8 pad56[0xb];
    s8 b62;
    u8 pad62[0xf];
    u8 b72;
    u8 pad72[0x16];
    u16 h88;
} Ov09KBC04;

typedef struct {
    u16 a0;
    u8 pad2[2];
    s32 a4;
    s32 a8;
    s8 ac;
    u8 padd[3];
    s32 b10;
    s32 b14;
    s32 b18;
    s32 b1c;
    u16 b20;
    u16 b22;
    u16 b24;
    u16 b26;
    u16 b28;
    u8 pad2a[2];
    s32 b2c;
} Ov09KBC04Arg;

extern u8 g_021391FC[];
extern s32 D_0228F0D4[];
extern s32 D_0228F0F4[];
extern u8 g_021357C8[];
extern s8 sub_0204e8d4(s32, s32, s32);
extern u8 sub_0204f510(void *);
extern void sub_0204fe74(u8, s32, s32, s32, s32, u16);
extern void sub_02051a04(u8, s32, s32, s32, s32, u16 *, s32, s32, u8, s32, u16);
extern void sub_0203d86c(s32, s32, void *, s32);
extern u16 *sub_0203decc(u16);
extern void sub_020cc7e0(u16, s32);
extern void sub_020cc7b4(u16, u16);
extern void sub_020cc81c(u16, s16, s16);

void func_ov09_0228BC04(Ov09KBC04 *o, s32 p)
{
    u8 *ent;
    u32 i;
    u32 v;
    Ov09KBC04Arg s;
    s32 idx;
    u16 x;
    u32 cnt;
    s32 j;
    u16 *t;
    u16 buf[10];

    if (!(o->h54 & 0x800)) {
        sub_020cc7e0(0x15, 1);
        sub_020cc7b4(0x15, 3);
        o->h54 = o->h54 | 0x800;
        o->b62 = sub_0204e8d4(0xb2, -1, 0);
        s.a0 = 0;
        s.a4 = 7;
        s.a8 = 5;
        s.ac = o->b62;
        s.b10 = 7;
        s.b14 = 0xf;
        s.b18 = 0x18;
        s.b1c = 0xe;
        s.b20 = s.b22 = 0;
        s.b24 = 0xffff;
        s.b26 = 0x150;
        s.b28 = 0xffff;
        s.b2c = 0;
        o->b72 = sub_0204f510(&s);
    }
    sub_0204fe74(o->b72, -1, -1, -1, -1, 0xffff);
    ent = g_021391FC + p * 0x78;
    x = 0;
    j = 1;
    for (i = 0; i < 6; j += 2, i++) {
        idx = D_0228F0D4[i + o->h88];
        if (idx != 0) {
            v = D_0228F0F4[idx];
            sub_020cc7e0(i + 0xf, 1);
            if (*(s32 *)(ent + 0x2c) & (1 << D_0228F0D4[i + o->h88])) {
                sub_020cc7b4(i + 0xf, 1);
            } else {
                sub_020cc7b4(i + 0xf, 0);
            }
            t = sub_0203decc(D_0228F0D4[i + o->h88] + 0x11);
            if ((*(s32 *)(ent + 0x2c) & (1 << D_0228F0D4[i + o->h88])) || v > *(u32 *)(g_021357C8 + 0x244)) {
                sub_02051a04(o->b72, 4, j, 8, 2, t, x, 0, 3, 2, 0x40);
            } else {
                sub_02051a04(o->b72, 4, j, 8, 2, t, x, 0, 3, 2, 0);
            }
            x += 0x10;
            sub_0203d86c(v, 7, buf, 0);
            buf[7] = 0x5c;
            buf[8] = 0xffff;
            if ((*(s32 *)(ent + 0x2c) & (1 << D_0228F0D4[i + o->h88])) || v > *(u32 *)(g_021357C8 + 0x244)) {
                sub_02051a04(o->b72, 0xc, j, 8, 2, buf, x, 0, 3, 2, 0x48);
            } else {
                sub_02051a04(o->b72, 0xc, j, 8, 2, buf, x, 0, 3, 2, 8);
            }
            x += 0x10;
        }
    }
    cnt = 0;
    for (i = 0; i < 8; i++) {
        if (D_0228F0D4[i] != 0) {
            cnt++;
        }
    }
    if (cnt > 6) {
        sub_020cc7e0(0x16, 1);
        sub_020cc81c(0x16, 0xe8, (s16)(o->h88 * (0x60 / (cnt - 6)) + 0x28));
    }
}









