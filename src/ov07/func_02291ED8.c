#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad[8];
    s16 idx;
} A02291ED8;

typedef struct {
    u8 pad0[0x20];
    A02291ED8 *a;
    u8 *b;
    s16 v;
} O2;

s32 sub_0203d800(s32);
void sub_0203db84(s32, s32);
void sub_0202c1a8(s32, s32, s32, s32, s32, s32);

void func_ov07_02291ED8(O2 *o)
{
    s32 t;

    t = sub_0203d800(o->v);
    sub_0203db84(0, t);
    t = sub_0203d800(*(s16 *)(o->b + o->a->idx * 2 + 0x22));
    sub_0203db84(1, t);
    sub_0202c1a8(0x62, 1, 8, 0xb, 0xd, 4);
}
