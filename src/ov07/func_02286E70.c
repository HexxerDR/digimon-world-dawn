#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[8];
    s16 h08;
    s16 h0a;
} In02286E70;

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u8 pad1[0x34 - 0x1e];
    In02286E70 *p34;
    u8 pad2[0x78 - 0x38];
    s32 w78;
    u8 pad3[0x98 - 0x7c];
    u16 h98;
} G02286E70;

typedef struct {
    u8 pad0[0x50];
    u8 b50;
} Obj02286E70;

extern G02286E70 *g_022A4780;

void sub_0205f300(s32, s16);

void func_ov07_02286E70(s32 p, s32 unused, Obj02286E70 *o)
{
    s32 changed;
    s32 h;
    G02286E70 *g;

    g = g_022A4780;
    changed = 0;
    h = func_020824B8((s32)o);
    sub_0208118c();
    sub_0208119c();
    switch (o->b50) {
    case 0:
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
        }
        if (changed == 1) {
            sub_0207c034(g->w78, g->p34->h08, -1);
        }
        if ((func_02080ABC() & 1) == 0 && sub_0202b828(h) == 0) {
            return;
        }
        sub_0204bfa4(1);
        switch (g->p34->h08) {
        case 0:
            g->h1c = 0xfd2;
            return;
        case 1:
            sub_0205f300(g->h98, -99);
            sub_020677e0();
            o->b50 = 10;
            return;
        }
        return;
    case 10:
        sub_0207c034(g->w78, 2, -1);
        o->b50 = o->b50 + 1;
        return;
    case 11:
        if ((func_02080ABC() & 1) == 0 && sub_0202b828(h) == 0) {
            return;
        }
        sub_0204bfa4(1);
        g->h1c = 0x13ba;
        return;
    }
}
