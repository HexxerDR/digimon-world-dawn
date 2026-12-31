#include "types.h"

typedef struct R { u8 p0[2]; s16 a2; u8 p4[2]; s16 a6; } R;
typedef struct Ent { u8 p0[0xe]; s16 e0e; s16 e10; u8 p12[2]; s16 e14; } Ent;
typedef struct P8 { u8 p0[0x1a]; u8 b1a; u8 p1b[0x21]; u32 p3c; u32 p40; s16 s44; s16 s46; } P8;
typedef struct Blk {
    u32 flags;
    s16 x;
    u8 p6[4];
    s16 y;
    s16 c;
    u8 pe[4];
    s16 d;
    s16 e;
    u8 p16[6];
    u32 p1c;
    u32 p20;
    u8 p24[4];
} Blk;
typedef struct G {
    u8 mode;
    u8 flags;
    s16 x;
    s16 y;
    u8 p6[2];
    P8 *p8;
    u32 pc;
    u32 p10;
    u32 p14;
    u8 p18[4];
    s16 x1c;
    s16 y1e;
    u16 f20;
    u8 p22[2];
    Blk a;
    Blk b;
    Blk c;
    u8 d[0xa4];
    u8 e[0xa4];
} G;

extern void sub_0207c250(s32, s32);
extern void sub_0207c21c(s32, s32);
extern void sub_0207c2bc(s32, s32);
extern void sub_0207c284(s32, s32);
extern R *sub_0207c338(s32);
extern R *sub_0207c2f4(s32);
extern Ent *sub_0204fbdc(u8);
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_0204ff40(u8);
extern void sub_020334f8(u8, u16);
extern void sub_020334cc(u8, u16);
extern void sub_020533b4(void *, s32, s32, u8);
extern void sub_02051bc4(u8 *);
extern void sub_0201a154(u8 *, s32, s32);
extern u32 sub_0204a05c(u32);
extern void sub_02051330(void *);
extern s32 sub_02052a0c(void *, s32, u16, s32);
extern void sub_020525b0(void *, s32, s32, u8);
extern void sub_0203d86c(u32, u32, u8 *, s32);

extern G g_arm9_021803F0[];

void func_arm9_020729F4(void)
{
    s32 i;
    Ent *e;
    R *r;
    u32 pv;
    u32 qv;
    G *o = g_arm9_021803F0;
    u8 *sl;

    for (i = 0; i < 3; o++, i++) {
        if (o->flags & 1) {
            if (o->p8 == 0) {
                if (o->f20 & 1) {
                    sub_0207c250((s32)o->pc, 0x10);
                    sub_0207c250((s32)o->p14, 0x10);
                } else {
                    sub_0207c21c((s32)o->pc, 0x10);
                    sub_0207c21c((s32)o->p14, 0x10);
                }
            } else {
                if (o->f20 & 1) {
                    sub_0207c2bc((s32)o->pc, 0x10);
                    sub_0207c2bc((s32)o->p14, 0x10);
                } else {
                    sub_0207c284((s32)o->pc, 0x10);
                    sub_0207c284((s32)o->p14, 0x10);
                }
            }

            if (o->mode == 0xff) {
                if (!(o->f20 & 1)) r = sub_0207c2f4((s32)o->pc);
                else r = sub_0207c338((s32)o->pc);
                if (r != 0) {
                    r->a2 = o->x << 3;
                    r->a6 = (o->y + 1) << 3;
                }
                if (!(o->f20 & 1)) r = sub_0207c2f4((s32)o->p14);
                else r = sub_0207c338((s32)o->p14);
                if (r != 0) {
                    r->a2 = o->x << 3;
                    r->a6 = (o->y + 6) << 3;
                }
            } else {
                e = sub_0204fbdc(o->mode);
                if (!(o->f20 & 1)) r = sub_0207c2f4((s32)o->pc);
                else r = sub_0207c338((s32)o->pc);
                if (r != 0) {
                    r->a2 = (e->e0e + o->x) << 3;
                    r->a6 = (e->e10 + (o->y + 1)) << 3;
                }
                if (!(o->f20 & 1)) r = sub_0207c2f4((s32)o->p14);
                else r = sub_0207c338((s32)o->p14);
                if (r != 0) {
                    r->a2 = (e->e0e + o->x) << 3;
                    r->a6 = (e->e10 + (o->y + 6)) << 3;
                }
            }

            if (o->flags & 2) {
                o->flags &= ~2;
                sub_0204fe74(o->mode, o->x, 0, 8, e->e14, 0);
                if (o->p8 == 0) {
                    sub_0204ff40(o->mode);
                    return;
                }
                if (o->f20 & 1) sub_020334f8(o->p8->b1a, (u16)o->p14);
                else sub_020334cc(o->p8->b1a, (u16)o->p14);
                sub_020533b4(o->d, o->x + 4, o->y + 3, o->mode);
                sub_020533b4(o->e, o->x + 4, o->y + 5, o->mode);

                if (o->a.d != 0 && o->a.e != 0) {
                    sub_02051bc4((u8 *)&o->a);
                    sub_0201a154((u8 *)&o->a, 0, 0x28);
                }
                {
                    sl = (u8 *)o->p8;
                    o->a.x = o->x1c;
                    o->a.y = o->y1e + 1;
                    o->a.c = 1;
                    o->a.d = 8;
                    o->a.e = 2;
                    o->a.p1c = (u32)sub_0204a05c(0x200);
                    o->a.p20 = (u32)sub_0204a05c(0x20);
                    o->a.flags = o->f20;
                    sub_02051330(&o->a);
                    sub_02052a0c(&o->a, (s32)(sl + 8), 0, 0x270f);
                    sub_020525b0(&o->a, o->x, o->y, o->mode);
                }

                if (o->b.d != 0 && o->b.e != 0) {
                    sub_02051bc4((u8 *)&o->b);
                    sub_0201a154((u8 *)&o->b, 0, 0x28);
                }
                {
                    sl = (u8 *)sub_0204a05c(0x14);
                    sub_0203d86c(o->p8->p3c, 4, sl, 0);
                    *(s16 *)(sl + 8) = 0xb;
                    sub_0203d86c(o->p8->p40, 4, sl + 0xa, 0);
                    o->b.x = o->x1c;
                    o->b.y = o->y1e + 0x11;
                    o->b.c = 4;
                    o->b.d = 7;
                    o->b.e = 1;
                    o->b.p1c = (u32)sub_0204a05c(0xe0);
                    o->b.p20 = (u32)sub_0204a05c(0xe);
                    o->b.flags = o->f20;
                    sub_02051330(&o->b);
                    sub_02052a0c(&o->b, (s32)sl, 0, 0x270f);
                    sub_020525b0(&o->b, o->x + 2, o->y + 4, o->mode);
                }

                if (o->c.d != 0 && o->c.e != 0) {
                    sub_02051bc4((u8 *)&o->c);
                    sub_0201a154((u8 *)&o->c, 0, 0x28);
                }
                {
                    sl = (u8 *)sub_0204a05c(0x14);
                    sub_0203d86c((u32)(s32)o->p8->s44, 4, sl, 0);
                    *(s16 *)(sl + 8) = 0xb;
                    sub_0203d86c((u32)(s32)o->p8->s46, 4, sl + 0xa, 0);
                    o->c.x = o->x1c;
                    o->c.y = o->y1e + 0x18;
                    o->c.c = 4;
                    o->c.d = 7;
                    o->c.e = 1;
                    o->c.p1c = (u32)sub_0204a05c(0xe0);
                    o->c.p20 = (u32)sub_0204a05c(0xe);
                    o->c.flags = o->f20;
                    sub_02051330(&o->c);
                    sub_02052a0c(&o->c, (s32)sl, 0, 0x270f);
                    sub_020525b0(&o->c, o->x + 2, o->y + 6, o->mode);
                }
            }
        }
    }
}
