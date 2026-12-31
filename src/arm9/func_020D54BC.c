#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u16 a, b, c, d;
} Q020D54BC;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
} C020D54BC;

typedef struct {
    u8 pad0[4];
    C020D54BC c;
    Q020D54BC q;
} G020D54BC;

typedef struct {
    s16 id;
    u16 d[8];
} E020D54BC;

typedef struct {
    u8 pad0[0x28];
    s8 b28;
    u8 b29;
    u8 b2a;
    u8 pad2b;
    s32 w2c;
    u8 pad30[2];
    s16 h32;
    u8 pad34[4];
    E020D54BC *p38;
    s32 w3c;
} O020D54BC;

extern G020D54BC g_arm9_0211C054;
extern void sub_0204ff5c(u8, s8, Q020D54BC, s32, s32);
extern void sub_02051a04(u8, s32, s16, s32, s16, u16 *, s32, s32, s32, s32, u16);
extern void sub_020cfc44(s32, s32, s32, s32);
extern void sub_020cfe24(s32, s32, s32, s32);
extern u16 *sub_0203d86c(u32, u32, u8 *, s32);
extern void sub_02051940(u8, s32, s32, s32, s32, void *, s32, u16, s32);

void func_arm9_020D54BC(O020D54BC *o)
{
    u8 buf[0x10];
    C020D54BC col;
    u16 *p;
    u16 *q;
    s32 i;
    s32 h;
    u16 acc;
    s32 k;
    s32 off;

    col = g_arm9_0211C054.c;
    acc = 0;
    if (o->b29 != 0xff) {
        sub_0204ff5c(o->b29, o->b28, g_arm9_0211C054.q, 0, 0);
        if (o->p38 == 0) {
            return;
        }
        h = o->h32;
        i = 0;
        k = 0;
        off = h * 0x12;
        while (i < 6 && h + i < o->w3c) {
            if (*(s16 *)(k + (off + (s32)o->p38)) < 0) {
                break;
            }
            sub_02051a04(o->b29, col.b0, col.b1, col.b2, col.b3, &o->p38[h + i].d[0], acc, 2, 3, 2, 0);
            acc = acc + col.b2 * col.b3;
            switch (*(s16 *)(k + (off + (s32)o->p38))) {
            case 0:
                sub_020cfc44(o->w2c, i + 8, 0, 1);
                sub_020cfe24(o->w2c, i + 8, 0x68, 0);
                break;
            case 1:
                sub_020cfc44(o->w2c, i + 8, 1, 1);
                sub_020cfe24(o->w2c, i + 8, 0x68, 0);
                break;
            case 2:
                sub_020cfc44(o->w2c, i + 8, 2, 1);
                sub_020cfe24(o->w2c, i + 8, 0x68, 0);
                break;
            }
            col.b1 += col.b3;
            k = k + 0x12;
            i = i + 1;
        }
        while (i < 6) {
            sub_020cfe24(o->w2c, i + 8, 0x3e7, 0);
            i = i + 1;
        }
    }
    if (o->b2a == 0xff) {
        return;
    }
    p = sub_0203d86c(o->w3c, 2, buf, 0);
    p[0] = 0xb;
    p[1] = 0;
    q = sub_0203d86c(0x10, 2, (u8 *)(p + 2), 0);
    q[0] = 0xffff;
    sub_02051940(o->b2a, 0, 0, 6, 2, buf, 0, 4, 2);
}
