#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[2];
    s16 x;
    s16 y;
    s16 y6;
} Pos0229FD60;

typedef struct {
    u8 pad0[0x18];
    u16 h18;
    u8 pad1[0x63 - 0x1a];
    s8 b63;
    u8 pad2[2];
    s16 h66;
    u8 pad3[0x7a - 0x68];
    u8 b7a;
} Obj0229FD60;

typedef struct {
    u8 pad0[0x10];
    u16 *tbl;
} G0229FD60;

extern G0229FD60 g_022A4880;

s32 sub_020306dc(s32);
Pos0229FD60 *sub_0208020c(u16);
Pos0229FD60 *sub_0207c338(s32);
Pos0229FD60 *sub_0207c2f4(s32);
void func_021FCD24(u16, s32, s32, s32, s32, s32, s32, s32, s32, u16, s32, s32);

void func_ov07_0229FD60(Obj0229FD60 *o)
{
    u16 v;
    s32 id;
    Pos0229FD60 *a;
    Pos0229FD60 *b;
    if (o->b7a == 0) return;
    o->b7a = 0;
    v = g_022A4880.tbl[o->h66 + o->b63];
    if ((u16)(v + 2) <= 1) {
        func_021FD258(0, 0x40);
        return;
    }
    id = sub_020306dc(v);
    a = sub_0208020c(id);
    b = sub_0207c338(1);
    func_021FCD24(id, b->x + a->x, b->y6 + a->y, 0, 0, 0, 0, 0, 4, o->h18, 1, 0x40);
    b = sub_0207c2f4(5);
    func_021FCD24(id, b->x + a->x, b->y6 + a->y, 0, 0, 0, 0, 0, 8, o->h18, 0, 0);
}
