#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad1[2];
    s16 y;
    u8 pad2[0x20 - 8];
    u16 id;
} Spr0229FEAC;

typedef struct {
    u8 pad0[2];
    s16 x;
    s16 y;
} Pos0229FEAC;

typedef struct {
    u8 pad0[2];
    s16 x;
    s16 w;
    s16 y;
} Gl0229FEAC;

extern Gl0229FEAC g_022A4880;

Spr0229FEAC *func_021FD930(s32, s32);
Spr0229FEAC *sub_0207c338(s32);
Spr0229FEAC *sub_0207c2f4(s32);
Pos0229FEAC *sub_0208020c(u16);
void sub_0207d298(s32, u16);
void sub_0207d260(s32, u16);
void func_021FEC18(s32, s32, s32);

void func_ov07_0229FEAC(void)
{
    Spr0229FEAC *c;
    Spr0229FEAC *d;
    Spr0229FEAC *a;
    Spr0229FEAC *b;
    Pos0229FEAC *p;

    a = func_021FD930(0, 0x40);
    b = func_021FD930(0, 0);
    c = sub_0207c338(1);
    d = sub_0207c2f4(5);
    if (c != 0) {
        c->x = g_022A4880.x + 0x48;
        c->y = g_022A4880.y + 0x90;
    }
    if (a != 0) {
        p = sub_0208020c(a->id);
        a->x = c->x + p->x;
        a->y = c->y - 0x60 + p->y;
    }
    if (d != 0) {
        d->x = g_022A4880.x + 0x48;
        d->y = g_022A4880.y - 0x90;
    }
    if (b != 0) {
        p = sub_0208020c(b->id);
        b->x = d->x + p->x;
        b->y = d->y - 0x60 + p->y;
    }
    sub_0207d298(1, 3);
    sub_0207d260(5, 3);
    func_021FEC18(0, 3, 0x40);
    func_021FEC18(0, 3, 0);
}
