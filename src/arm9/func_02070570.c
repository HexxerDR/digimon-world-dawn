#include "types.h"

typedef struct {
    u32 w0;
    s16 a4;
    s16 a6;
    s16 a8;
    s16 a10;
    s16 a12;
    u8 pad0e[4];
    s16 a18;
    s16 a20;
    u8 pad16[6];
    u32 p1c;
    u32 p20;
    u8 pad24[4];
} Sub;

typedef struct {
    u8 b0;
    u8 b1;
    s16 x2;
    s16 y4;
    s16 x6;
    s16 y8;
    u16 h0a;
    u32 p0c;
    u8 pad10[4];
    u32 p14;
    u8 pad18[4];
    u32 p1c;
    u16 h20;
    s16 h22;
    s16 h24;
    u16 h26;
    u16 h28;
    u8 pad2a[2];
    Sub sa;
    Sub sb;
} Obj;

typedef struct {
    u8 pad[0xe];
    s16 h0e;
    s16 h10;
} Pt;

typedef struct {
    u8 pad0[0x1d0];
    Obj card; /* 0x1D0 */
} Panels;

typedef struct {
    u8 pad0[0x10];
    u32 pad10 : 24;
    u32 stage6 : 1;
    u32 stage5 : 1;
    u32 stage4 : 1;
    u32 stage3 : 1;
    u32 stage2 : 1;
    u32 pad29 : 2;
    u32 stage1 : 1;
} Info;

extern Panels g_arm9_0217EA10;

Info *sub_02032d88(u16);
s16 *sub_0207c338(s32);
s16 *sub_0207c2f4(s32);
Pt *sub_0204fbdc(u8);
u16 *sub_0204d82c(s32);
u16 *sub_0204d86c(s32);
u16 *sub_0204d81c(s32);
u16 *sub_0204d85c(s32);
void sub_0200745c(s32, s32, s32);
void sub_02073524(u8, u8, u8, u8, u8, u8, s32, s32);
void sub_0204fe74(u8, s16, s16, s32, s32, s32);
void sub_020529AC(void);
void sub_020529C4(void);
void sub_02051BC4(u8 *);
void sub_0201A154(u8 *, s32, s32);
s32 sub_0203d528(s16);
s32 sub_0203d5d0(s16);
u32 sub_0204a05c(u32);
void sub_02051330(u8 *);
s32 sub_02052A0C(u8 *, s32, u16, s32);
void sub_020525B0(u8 *, s32, s32, u8);

void func_arm9_02070570(void)
{
    Pt *win;
    u16 *p;
    s32 v4;
    s16 *r;
    Info *info;
    Obj *o = &g_arm9_0217EA10.card;

    if (!(g_arm9_0217EA10.card.b1 & 1)) {
        return;
    }
    info = sub_02032d88(o->h0a);

    if (o->b0 == 0xff) {
        if (o->h28 & 1) {
            r = sub_0207c338(o->p0c);
        } else {
            r = sub_0207c2f4(o->p0c);
        }
        if (r != 0) {
            r[1] = o->x2 << 3;
            r[3] = (o->y4 - 1) << 3;
        }
        if (o->h28 & 1) {
            r = sub_0207c338(o->p14);
        } else {
            r = sub_0207c2f4(o->p14);
        }
        if (r != 0) {
            r[1] = o->x2 << 3;
            r[3] = (o->y4 - 6) << 3;
        }
        if (o->h28 & 1) {
            r = sub_0207c338(o->p1c);
        } else {
            r = sub_0207c2f4(o->p1c);
        }
        if (r != 0) {
            r[1] = (o->x2 + 4) << 3;
            r[3] = (o->y4 - 3) << 3;
        }
    } else {
        win = sub_0204fbdc(o->b0);
        if (o->h28 & 1) {
            r = sub_0207c338(o->p0c);
        } else {
            r = sub_0207c2f4(o->p0c);
        }
        if (r != 0) {
            r[1] = (win->h0e + o->x2) << 3;
            r[3] = (win->h10 + (o->y4 - 1)) << 3;
        }
        if (o->h28 & 1) {
            r = sub_0207c338(o->p14);
        } else {
            r = sub_0207c2f4(o->p14);
        }
        if (r != 0) {
            r[1] = (win->h0e + o->x2) << 3;
            r[3] = (win->h10 + (o->y4 - 6)) << 3;
        }
        if (o->h28 & 1) {
            r = sub_0207c338(o->p1c);
        } else {
            r = sub_0207c2f4(o->p1c);
        }
        if (r != 0) {
            r[1] = (win->h0e + (o->x2 + 4)) << 3;
            r[3] = (win->h10 + (o->y4 - 3)) << 3;
        }
    }

    if (!(o->b1 & 2)) {
        return;
    }
    o->b1 &= ~2;

    if (o->h28 & 1) {
        p = sub_0204d82c((o->h20 << 4) + 0x900);
        sub_0200745c((s32)sub_0204d86c((o->h20 << 4) + 0x900), (s32)p, 0x20);
        sub_02073524(info->stage1, info->stage2, info->stage3, info->stage4, info->stage5, info->stage6,
                     o->h20, 1);
    } else {
        p = sub_0204d81c((o->h20 << 4) + 0x900);
        sub_0200745c((s32)sub_0204d85c((o->h20 << 4) + 0x900), (s32)p, 0x20);
        sub_02073524(info->stage1, info->stage2, info->stage3, info->stage4, info->stage5, info->stage6,
                     o->h20, 0);
    }

    sub_0204fe74(o->b0, o->x6, o->y8, 8, 2, 0);
    sub_0204fe74(o->b0, o->x2, o->y4, 0xd, 8, 0);
    sub_020529AC();

    if (o->sa.a18 != 0 && o->sa.a20 != 0) {
        sub_02051BC4((u8 *)&o->sa);
        sub_0201A154((u8 *)&o->sa, 0, 0x28);
    }
    {
        v4 = sub_0203d528((s16)o->h0a);
        o->sa.a4 = o->h22;
        o->sa.a10 = o->h24 + 1;
        o->sa.a12 = o->h26;
        o->sa.a18 = 0xb;
        o->sa.a20 = 2;
        o->sa.p1c = sub_0204a05c(0x2c0);
        o->sa.p20 = sub_0204a05c(0x2c);
        o->sa.w0 = o->h28;
        sub_02051330((u8 *)&o->sa);
        sub_02052A0C((u8 *)&o->sa, v4, 0, 0x270f);
        sub_020525B0((u8 *)&o->sa, o->x6, o->y8, o->b0);
    }

    if (o->sb.a18 != 0 && o->sb.a20 != 0) {
        sub_02051BC4((u8 *)&o->sb);
        sub_0201A154((u8 *)&o->sb, 0, 0x28);
    }
    {
        v4 = sub_0203d5d0((s16)o->h0a);
        o->sb.a4 = o->h22;
        o->sb.a10 = o->h24 + 0x17;
        o->sb.a12 = o->h26;
        o->sb.a18 = 0xd;
        o->sb.a20 = 8;
        o->sb.p1c = sub_0204a05c(0xd00);
        o->sb.p20 = sub_0204a05c(0xd0);
        o->sb.w0 = o->h28;
        sub_02051330((u8 *)&o->sb);
        sub_02052A0C((u8 *)&o->sb, v4, 0, 0x270f);
        sub_020525B0((u8 *)&o->sb, o->x2, o->y4, o->b0);
    }

    sub_020529C4();
}
