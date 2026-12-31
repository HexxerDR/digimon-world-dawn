#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[4];
    u16 h4;
    u16 h6;
    u8 pad8[2];
    u16 ha;
} Res02064334;

typedef struct {
    s32 w0;
    s32 w4;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    u16 h10;
} Q02064334;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[8];
    s32 w10;
    s32 w14;
    u8 pad18[0xc];
    u32 w24;
    u8 pad28[2];
    u16 h2a;
    u16 h2c;
    u8 pad2e[0x74 - 0x2e];
    u16 h74;
    u8 pad76[2];
    u8 s78[2];
    u16 h7a;
    u8 pad7c[0x94 - 0x7c];
    s32 w94;
    Res02064334 *p98;
} Obj02064334;

extern s32 sub_02082090(u16);
extern void sub_02062bb4(Obj02064334 *);
extern Res02064334 *sub_02062440(s32, u16, u8 *);

void func_arm9_02064334(Obj02064334 *o)
{
    Q02064334 *q = (Q02064334 *)((u8 *)o + 0xf0);
    s32 r;
    s32 k;
    s32 x;
    s32 y;
    Res02064334 *res;

    if (q->h10 != 0) {
        o->w10 = 0;
        o->w14 = 0;
    } else {
        q->w4 = q->w4 + 1;
        if (q->w4 >= 0x10) {
            x = o->h2;
            y = o->h6;
            q->w4 = 0;
            r = sub_02082090(0xffff);
            o->w10 = 0;
            o->w14 = 0;
            if (r % 8 == 0) {
                r = sub_02082090(0xffff);
                k = r % 3;
                if (k == 0 && x < q->hc) {
                    o->w10 = o->w10 + 0x10000;
                    if (r < 0x5555 && y > q->ha) {
                        o->w14 = o->w14 - 0x8000;
                    } else if (r < 0xaaaa && y < q->he) {
                        o->w14 = o->w14 + 0x8000;
                    }
                } else if (k == 1 && x > q->h8) {
                    o->w10 = o->w10 - 0x10000;
                    if (r < 0x5555 && y > q->ha) {
                        o->w14 = o->w14 - 0x8000;
                    } else if (r < 0xaaaa && y < q->he) {
                        o->w14 = o->w14 + 0x8000;
                    }
                } else {
                    if (r < 0x5555 && y > q->ha) {
                        o->w14 = o->w14 - 0x10000;
                    } else if (r < 0xaaaa && y < q->he) {
                        o->w14 = o->w14 + 0x10000;
                    }
                }
            }
        }
        if ((o->w24 & 0x4000) == 0) {
            sub_02062bb4(o);
        }
    }
    if ((o->w24 & 0x8000) == 0) {
        res = sub_02062440(o->w94, o->h7a, o->s78);
        o->p98 = res;
        o->h74 = res->ha;
    }
    o->h2a = o->p98->h4 >> 1;
    o->h2c = o->p98->h6 >> 1;
}
