#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x160];
    s32 h[4];
} Sub0228B744;

typedef struct {
    u8 pad0[0x1c];
    Sub0228B744 *sub;
    u8 pad1[0x57 - 0x20];
    u8 flag;
} Obj0228B744;

typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad1[2];
    s16 y;
} Spr0228B744;

typedef struct {
    u8 pad0[0xe];
    s16 a;
    s16 b;
} Pos0228B744;

Pos0228B744 *sub_0204fbdc(void);
Spr0228B744 *sub_0207c2f4(s32);

void func_ov07_0228B744(Obj0228B744 *o)
{
    Pos0228B744 *pos;
    Spr0228B744 *s;
    s32 i;
    s32 off;

    if (o->flag == 0xff) {
        return;
    }
    pos = sub_0204fbdc();
    i = 0;
    off = 0;
    do {
        s = sub_0207c2f4(o->sub->h[i]);
        if (s != 0) {
            s->x = (pos->a + 2) * 8;
            s->y = off + (pos->b + 1) * 8;
        }
        i++;
        off += 0x10;
    } while (i < 4);
}
