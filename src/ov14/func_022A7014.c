#include "types.h"
#include "ov14_p.h"

typedef struct Ov14Obj {
    u8 pad00[0x1c];
    u32 f1c;
    u8 pad20[0x11];
    u8 f31;
    u8 f32;
    u8 pad33;
    s32 f34;
    u8 pad38[8];
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
} Ov14Obj;

s32 sub_0204a05c(s32);
s32 sub_020cdf4c(u8 *, u8 *);
s32 sub_020ce040(u8 *, u8 *, s32, s32);
s32 sub_020ce2e0(u8 *, u8 *, u8 *);
void sub_0204fe74(u8, s32, s32, s32, s32, s32);
void sub_0203dbac(s16, s32, s32);
s32 sub_0203da18(s32, s32, s32);

void func_ov14_022A7014(Ov14Obj *p, s32 idx)
{
    u8 *elem;
    s32 sb;
    s32 r8;
    s32 ret;
    s32 t8;
    u16 *w;

    if (idx < 0) return;
    if (idx >= 4) return;
    if (p->f40 == idx) return;

    elem = g_021391FC_P[idx];
    sb = sub_0204a05c(0x14);
    r8 = sub_0204a05c(0x14);
    sub_0204a05c(0x20);
    p->f40 = idx;
    p->f44 = sub_020cdf4c(elem, &g_021393DC_P);
    p->f48 = sub_020ce040(elem, &g_02135A50_P, sb, r8);
    p->f50 = sub_020ce2e0(elem, &g_02135A50_P, &g_021393DC_P);

    switch (p->f50) {
    case -1:
    default:
        p->f4c = 0;
        idx = 0;
        break;
    case 0:
        p->f4c = 0x1e;
        idx = 4;
        break;
    case 1:
        p->f4c = 0x14;
        idx = 3;
        break;
    case 2:
        p->f4c = 0xa;
        idx = 2;
        break;
    case 3:
        p->f4c = 0;
        idx = 5;
        break;
    case 4:
        p->f4c = -10;
        idx = 1;
        break;
    case 5:
        p->f4c = -20;
        idx = 0;
        break;
    }

    sub_0204fe74(p->f32, -1, -1, -1, -1, 0xFFFF);
    sub_0204ff40(p->f32);
    ret = sub_020cd308((s32)elem);
    func_02051A04_a(p->f31, 0x12, 1, 9, 2, ret, 0, (u8)p->f1c, 3, 2, 4);

    ret = sub_0203deb4(0x193);
    sub_02051724(p->f32, 2, 1, 0x10, 2, ret, 0, 2, 0x88);
    ret = sub_0203deb4(0x194);
    sub_02051724(p->f32, 2, 3, 0x10, 2, ret, 0x20, 2, 0x88);
    sub_0203dbac(0, p->f44, 4);
    ret = sub_0203deb4(0xf5);
    sub_02051724(p->f32, 0x13, 1, 5, 2, ret, 0x40, 2, 0x8a);
    sub_0203dbac(0, p->f48, 4);
    ret = sub_0203deb4(0xf5);
    sub_02051724(p->f32, 0x13, 3, 5, 2, ret, 0x4a, 2, 0x8a);

    if (p->f50 < 0) {
        sub_020cfec4(p->f34, 5, 0x3e7, 0);
        return;
    }
    sub_020cfec4(p->f34, 5, 0x70, 0);
    func_020CFC44_a(p->f34, 5, idx, -1);

    t8 = sub_0204a05c(8);
    w = (u16 *)sub_0203da18(p->f4c, t8, 7);
    w[0] = 0xc;
    w[1] = 0xffff;
    sub_02051724(p->f32, 0xd, 9, 0xe, 4, t8, 0x54, 6, 6);
}
