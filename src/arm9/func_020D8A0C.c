#include "types.h"

typedef struct {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
} Quad020D8A0C;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2[14];
    s32 w10;
    u8 pad14[0x3c];
} Rec020D8A0C;

typedef struct {
    u8 pad0[0x48];
    s32 w48;
    u8 b4c;
    u8 b4d;
} Obj020D8A0C;

extern Quad020D8A0C g_arm9_0211C074[];
extern s32 sub_020dc0d4(s32);
extern s32 sub_020dc194(s32);
extern u8 *sub_0204a05c(u32);
extern s32 sub_020dc1c8(s32, Rec020D8A0C *);
extern u16 *sub_020df8c8(u8 *, u8 *, u8);
extern void sub_02051724(u8, s32, s32, s32, s32, void *, s32, s32, s32);
extern void *sub_0203df14(u16);
extern u16 *sub_0203d86c(u32, u32, u8 *, s32);

s32 func_arm9_020D8A0C(Obj020D8A0C *o)
{
    Rec020D8A0C rec;
    u8 tmp[16];
    Quad020D8A0C qa;
    Quad020D8A0C qb;
    Quad020D8A0C qc;
    s32 n;
    s32 i;
    u16 base;
    u8 *buf;
    void *r;
    s32 t;

    qa = g_arm9_0211C074[3];
    qb = g_arm9_0211C074[2];
    qc = g_arm9_0211C074[0];
    if (o->w48 == -1) {
        return -1;
    }
    if (o->b4c == 0xff) {
        return -1;
    }
    if (o->b4d == 0xff) {
        return -1;
    }
    t = sub_020dc0d4(2);
    if (t == 0) {
        return -1;
    }
    n = sub_020dc194(t);
    buf = sub_0204a05c(0x18);
    base = 0;
    for (i = 0; i < n; i++) {
        if (sub_020dc1c8(i, &rec) == 0) {
            break;
        }
        *sub_020df8c8(rec.b2, buf, rec.b1) = 0xffff;
        sub_02051724(o->b4c, qa.x, qa.y, qa.w, qa.h, buf, base, 2, 0x80);
        base += qa.w * qa.h;
        qa.y += qa.h;
        if ((rec.b0 & 0xf) == 0) {
            r = sub_0203df14(0x3a);
        } else if ((rec.b0 & 0xf) == 1) {
            r = sub_0203df14(0x3b);
        } else {
            r = sub_0203df14(0x3c);
        }
        sub_02051724(o->b4c, qb.x, qb.y, qb.w, qb.h, r, base, 2, 0x80);
        base += qb.w * qb.h;
        qb.y += qb.h;
        *sub_0203d86c(rec.w10, 6, tmp, 0) = 0xffff;
        sub_02051724(o->b4c, qc.x, qc.y, qc.w, qc.h, tmp, base, 2, 0x82);
        base += qc.w * qc.h;
        qc.y += qc.h;
    }
    for (; i < 4; i++) {
        r = sub_0203df14(0x3d);
        sub_02051724(o->b4c, qa.x, qa.y, qa.w, qa.h, r, base, 2, 0x82);
        base += qa.w * qa.h;
        qa.y += qa.h;
        r = sub_0203df14(0x3c);
        sub_02051724(o->b4c, qb.x, qb.y, qb.w, qb.h, r, base, 2, 0x82);
        base += qb.w * qb.h;
        qb.y += qb.h;
        r = sub_0203df14(0x3e);
        sub_02051724(o->b4c, qc.x, qc.y, qc.w, qc.h, r, base, 2, 0x82);
        base += qc.w * qc.h;
        qc.y += qc.h;
    }
    sub_02051724(o->b4d, 0, 0, 0x20, 2, sub_0203df14(0x2f), 0, 0, 0x84);
    return -1;
}
