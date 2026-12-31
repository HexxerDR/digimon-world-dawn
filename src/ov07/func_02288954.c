#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad1[2];
    s16 h6;
} In02288954;

typedef struct {
    u8 pad0[0x30];
    In02288954 *p30;
    u8 pad1[0x3c - 0x34];
    s32 w3c;
    u8 pad2[0x6c - 0x40];
    s32 w6c;
    s32 w70;
} G02288954;

typedef struct {
    u8 pad0[0x50];
    s16 h50;
    s16 h52;
} Obj02288954;

extern G02288954 *g_022A4780;
extern s16 g_022A42E4[];

s32 sub_02073428(s16 *, s32);

void func_ov07_02288954(s32 p, s32 unused, Obj02288954 *o)
{
    G02288954 *g;

    g = g_022A4780;
    if (sub_02073428(g_022A42E4, 2) == 0) {
        return;
    }
    func_020824B8((s32)o);
    sub_0208118c();
    sub_0208119c();
    if (p == -1) {
        o->h50 = 0x20;
        o->h52 = 0x20;
    }
    switch (p) {
    case 0:
        if (g->p30->h2 > 0) {
            o->h50 = o->h50 + 1;
            if (o->h50 >= o->h52) {
                g->p30->h2 = g->p30->h2 - 1;
                sub_020778c4(g->w3c, g->p30->h2);
                o->h50 = 0;
                o->h52 = o->h52 - 8;
                if (o->h52 < 4) {
                    o->h52 = 4;
                }
            }
        }
        break;
    case 1:
        if (g->p30->h2 < g->p30->h6) {
            o->h50 = o->h50 + 1;
            if (o->h50 >= o->h52) {
                g->p30->h2 = g->p30->h2 + 1;
                sub_020778c4(g->w3c, g->p30->h2);
                o->h50 = 0;
                o->h52 = o->h52 - 8;
                if (o->h52 < 4) {
                    o->h52 = 4;
                }
            }
        }
        break;
    }
    if (g->p30->h2 <= 0) {
        sub_0207c21c(g->w6c, 0x10);
    } else {
        sub_0207c284(g->w6c, 0x10);
    }
    if (g->p30->h2 >= g->p30->h6) {
        sub_0207c21c(g->w70, 0x10);
    } else {
        sub_0207c284(g->w70, 0x10);
    }
}
