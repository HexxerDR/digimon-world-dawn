#include "types.h"

extern u16 data_022AA538[];

u8 *sub_02032ccc(s32);
u32 func_ov13_022A7A2C(u32);
void sub_020cc7e0(u16, s32);
void sub_020cc7b4(u16, u16);
void sub_0204fe74(u8, s32, s32, s32, s32, s32);
s32 sub_0203d528(s16);
void sub_02051724(u8, s32, s32, s32, s32, s32, s32, s32, s32);
s32 sub_0203d5d0(s16);
s32 sub_0203dc60(s32);
typedef struct { u16 a; u16 b; } P2_022A74DC;
void sub_0203d86c(s32, s32, P2_022A74DC *, s32);

void func_ov13_022A74DC(u8 *p, s32 a1, s32 a3)
{
    P2_022A74DC pair[2];
    u16 tab[7];
    u16 *d;
    u16 *s;
    u32 n;
    u8 *obj;
    s32 sb;
    u8 fbyte;
    u32 sl;
    u8 r4byte;
    u8 f;
    u16 flags;
    s16 a1s;
    u8 *q;
    s32 r;

    s = data_022AA538;
    d = tab;
    n = 3;
    do {
        d[0] = s[0];
        d[1] = s[1];
        s += 2;
        d += 2;
    } while (--n);
    *d = *s;

    obj = sub_02032ccc(a1);
    fbyte = obj[2];
    r4byte = obj[3];
    f = (u8)func_ov13_022A7A2C(a1);
    flags = *(u16 *)(p + 0xa2);

    if (a3 == 0) {
        if ((flags & 1) == 0) {
            return;
        }
        sb = 0;
        for (sl = 0; sl < 8; sl++) {
            sub_020cc7e0((u16)(sl + 7), 0);
        }
        if (r4byte < 8) {
            sub_020cc7e0((u16)(r4byte + 7), 1);
        }
        sub_020cc7e0(0x17, 1);
        sub_020cc7b4(0x17, f);
    } else {
        if ((flags & 2) == 0) {
            return;
        }
        sb = 1;
        for (sl = 0; sl < 8; sl++) {
            sub_020cc7e0((u16)(sl + 0xf), 0);
        }
        if (r4byte < 8) {
            sub_020cc7e0((u16)(r4byte + 0xf), 1);
        }
        sub_020cc7e0(0x18, 1);
        sub_020cc7b4(0x18, f);
    }

    q = p + 0x92;
    sub_0204fe74(q[sb], -1, -1, -1, -1, 0xffff);
    a1s = (s16)a1;
    r = sub_0203d528(a1s);
    sub_02051724(q[sb], 3, 1, 0xa, 2, r, 0, 2, 0x80);
    r = sub_0203d5d0(a1s);
    sub_02051724(q[sb], 1, 3, 0xd, 8, r, 0x14, 2, 0x80);
    r = sub_0203dc60(r4byte);
    sub_02051724(q[sb], 2, 0xe, 0xa, 2, r, 0x7c, 2, 0x80);
    sub_0203d86c(fbyte, 2, pair, 0);
    __memcpy(&tab[3], pair, sizeof(P2_022A74DC));
    sub_02051724(q[sb], 8, 0xe, 7, 2, (s32)tab, 0x90, 2, 0x80);
}


