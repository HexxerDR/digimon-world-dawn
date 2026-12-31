#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad1[2];
    s16 y;
} Spr022A0210;

typedef struct {
    u8 pad0[0xe];
    s16 a;
    s16 b;
} Pos022A0210;

typedef struct {
    u8 pad0[8];
    s16 h8;
    s16 ha;
} Pt022A0210;

typedef struct {
    u8 pad0[0x5e];
    u8 b5e;
} Obj022A0210;

extern Pt022A0210 g_022A4880;
extern s32 g_022A4960[8];
Spr022A0210 *sub_0207c338(s32);
Spr022A0210 *sub_0207c2f4(s32);
Pos022A0210 *sub_0204fbdc(s32);

void func_ov07_022A0210(Obj022A0210 *o)
{
    Spr022A0210 *a = sub_0207c338(0);
    Spr022A0210 *b = sub_0207c2f4(0);
    s32 i;
    Pos022A0210 *pos;
    s32 k;
    if (a != NULL && b != NULL) {
        a->x = g_022A4880.ha;
        a->y = g_022A4880.h8 + 0x120;
        b->x = g_022A4880.ha;
        b->y = g_022A4880.h8;
    }
    pos = sub_0204fbdc(o->b5e);
    if (pos == NULL) {
        return;
    }
    i = 0;
    k = 1;
    for (; i < 8; i++) {
        Spr022A0210 *s = sub_0207c2f4(g_022A4960[i]);
        s->x = pos->a * 8 + 8;
        s->y = (pos->b + k) * 8;
        k += 2;
    }
}
