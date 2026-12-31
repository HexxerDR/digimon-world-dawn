#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x11c];
    s16 h11c;
    s16 h11e;
    u8 pad1[0x1e0 - 0x120];
    s16 h1e0;
    s16 h1e2;
} In0228CFBC;

typedef struct {
    u16 h0;
    u8 pad0[2];
    s32 w4;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
} St0228CFBC;

typedef struct {
    u8 pad0[0x1c];
    In0228CFBC *p1c;
    St0228CFBC *p20;
    u8 pad1[0x3c - 0x24];
    s32 w3c;
} Obj0228CFBC;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad1[2];
    s16 h6;
} Q0228CFBC;

Q0228CFBC *sub_02062338(s32);

void func_ov07_0228CFBC(Obj0228CFBC *o)
{
    s32 a = 0;
    s32 b = 0;

    switch (o->p20->h0) {
    case 0:
        if (o->p20->w4 != o->w3c) {
            o->p20->w4 = o->w3c;
            o->p20->h0++;
        }
        break;
    case 1: {
        Q0228CFBC *q = sub_02062338(o->p20->w4);
        o->p20->hc = o->p1c->h1e0 - (q->h2 - 0x80);
        o->p20->he = o->p1c->h1e2 - (q->h6 - 0x60);
        o->p20->h8 = (o->p1c->h1e0 >= o->p20->hc) ? -6 : 6;
        o->p20->ha = (o->p1c->h1e2 >= o->p20->he) ? -4 : 4;
        o->p20->h0 = 10;
        break;
    }
    case 10: {
        o->p1c->h1e0 += o->p20->h8;
        o->p1c->h1e2 += o->p20->ha;
        if (o->p20->h8 < 0 && (o->p1c->h1e0 <= o->p20->hc || o->p1c->h1e0 <= -0x100)) {
            if (o->p1c->h1e0 <= -0x100) {
                o->p1c->h1e0 = -0x100;
            } else {
                o->p1c->h1e0 = o->p20->hc;
            }
            a = 1;
        } else if (o->p20->h8 > 0) {
            if (!(o->p1c->h1e0 < o->p20->hc && o->p1c->h1e0 < 0)) {
                if (o->p1c->h1e0 >= 0) {
                    o->p1c->h1e0 = 0;
                } else {
                    o->p1c->h1e0 = o->p20->hc;
                }
                a = 1;
            }
        }
        if (o->p20->ha < 0 && o->p1c->h1e2 <= o->p20->he) {
            o->p1c->h1e2 = o->p20->he;
            b = 1;
        } else if (o->p20->ha > 0) {
            if (!(o->p1c->h1e2 < o->p20->he && o->p1c->h1e2 < 0)) {
                if (o->p1c->h1e2 >= 0) {
                    o->p1c->h1e2 = 0;
                } else {
                    o->p1c->h1e2 = o->p20->he;
                }
                b = 1;
            }
        }
        if (a && b) {
            o->p20->h0 = 0;
        }
        break;
    }
    }
    o->p1c->h11c = o->p1c->h1e0;
    o->p1c->h11e = 0;
}

