#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x130];
    u32 w130;
} Sub0228B3F4;

typedef struct {
    u8 pad0[8];
    s16 h8;
} Id0228B3F4;

typedef struct {
    u8 pad0[0x1c];
    Sub0228B3F4 *p1c;
    u8 pad1[0x24 - 0x20];
    Id0228B3F4 *p24;
    Id0228B3F4 *p28;
    u8 pad2[0x38 - 0x2c];
    s32 w38;
    s32 w3c;
    s32 w40;
    u16 h44;
} G0228B3F4;

typedef struct {
    u8 pad0[0x50];
    u8 b50;
} Obj0228B3F4;

typedef struct {
    u8 pad0[2];
    u16 h2;
} P0228B3F4;

typedef struct {
    u8 pad0[0x1e];
    u16 h1e;
} Q0228B3F4;

extern struct {
    s32 w0;
    G0228B3F4 *p4;
} g_022A4784;

P0228B3F4 *sub_0202b8fc(s32, s32);
Q0228B3F4 *sub_02062338(s32);
s32 sub_020306a8(u16);
void sub_02066c34(u16);
void sub_02062b9c(Q0228B3F4 *, s32);
void sub_0228d870(G0228B3F4 *);
void sub_0228cdf4(G0228B3F4 *);
s32 sub_0228b398(G0228B3F4 *);
s32 sub_0202bf7c(u16);

void func_ov07_0228B3F4(s32 p, s32 unused, Obj0228B3F4 *o)
{
    G0228B3F4 *g;
    s32 h;
    P0228B3F4 *q;
    s32 flag;
    Q0228B3F4 *x;
    Q0228B3F4 *y;

    g = g_022A4784.p4;
    h = func_020824B8((s32)o);
    flag = 0;
    switch (o->b50) {
    case 0:
        o->b50 = o->b50 + 1;
        return;
    case 1:
        if (g->h44 != 10) {
            return;
        }
        if (p != -1 && p != g->p24->h8) {
            g->p24->h8 = p;
            flag = 1;
        }
        if (flag == 1) {
            q = sub_0202b8fc(g->p24->h8, h);
            if (q != 0) {
                x = sub_02062338(q->h2);
                y = sub_02062338(g->w3c);
                g->w38 = sub_020306a8(x->h1e);
                g->w3c = q->h2;
                sub_02066c34(g->w3c);
                sub_02062b9c(y, 7);
                sub_02066c34(q->h2);
                sub_02062b9c(x, 0x11);
                sub_0228d870(g);
                sub_0228cdf4(g);
            }
        }
        if ((func_02080ABC() & 1) != 0 || sub_0202b828(h) != 0 || sub_020801a8(0x38, 0xa8, 0x38, 0x10) != 0) {
            if (sub_0228b398(g) != 0) {
                g->w40 = g->w3c;
                g->h44 = 0x3f2;
                sub_0204bfa4(1);
                return;
            }
            sub_0204bfa4(3);
            return;
        }
        if ((func_02080ABC() & 0x400) == 0 && sub_0202bf7c(g->p1c->w130) == 0) {
            return;
        }
        g->p28->h8 = 0;
        g->h44 = 0x7da;
        return;
    }
}
