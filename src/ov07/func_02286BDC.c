#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[8];
    s16 h08;
    s16 h0a;
} In02286BDC;

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u8 pad1[0x34 - 0x1e];
    In02286BDC *p34;
    u8 pad2[0x74 - 0x38];
    s32 w74;
    u8 pad3[0x98 - 0x78];
    u16 h98;
} G02286BDC;

typedef struct {
    u8 pad0[6];
    s16 h6;
    u8 pad1[2];
    u8 b0a;
} Ent02286BDC;

extern G02286BDC *g_022A4780;

Ent02286BDC *sub_02032d88(u16);
s32 sub_0202eafc(s16);

void func_ov07_02286BDC(s32 p, s32 unused, s32 q)
{
    s32 changed;
    s32 h;
    G02286BDC *g;
    Ent02286BDC *x;

    g = g_022A4780;
    changed = 0;
    h = func_020824B8(q);
    sub_0208118c();
    sub_0208119c();
    switch (p) {
    case 0:
        if (g->p34->h08 != p) {
            g->p34->h0a = g->p34->h08;
            changed = 1;
            g->p34->h08 = p;
        }
        break;
    case 1:
        if (g->p34->h08 != p) {
            g->p34->h0a = g->p34->h08;
            changed = 1;
            g->p34->h08 = p;
        }
        break;
    case 2:
        if (g->p34->h08 != p) {
            g->p34->h0a = g->p34->h08;
            changed = 1;
            g->p34->h08 = p;
        }
        break;
    }
    if (changed == 1) {
        sub_0207c034(g->w74, g->p34->h08, -1);
    }
    if ((func_02080ABC() & 1) == 0 && sub_0202b828(h) == 0) {
        return;
    }
    switch (g->p34->h08) {
    case 0:
        x = sub_02032d88(g->h98);
        if (x != 0 && x->h6 != 2) {
            if (x->b0a == 0xe || (x->b0a == 0xc && sub_0202eafc(0xbce) != 0)) {
                sub_0204bfa4(4);
                return;
            }
            sub_0204bfa4(1);
            g->h1c = 0x41a;
            return;
        }
        sub_0204bfa4(4);
        return;
    case 1:
        sub_0204bfa4(1);
        g->h1c = 0x802;
        return;
    case 2:
        g->h1c = 0x235a;
        return;
    }
}
