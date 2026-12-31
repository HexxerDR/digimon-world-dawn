#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0xc4];
    s32 w[15];
} Arr0228C2DC;

typedef struct {
    u8 pad0[0x1c];
    Arr0228C2DC *arr;
} Obj0228C2DC;

s32 sub_0207a944(u16, s16, s16, s32, u16);
void sub_0207c21c(s32, s32);

void func_ov07_0228C2DC(Obj0228C2DC *o)
{
    s32 i;
    s32 n;

    i = 1;
    n = 3;
    do {
        o->arr->w[n] = sub_0207a944(0x225, 0, 0, 0xb, 0);
        sub_0207c21c(o->arr->w[n], 0x10);
        o->arr->w[n + 1] = sub_0207a944(0x225, 0, 0, 0xb, 0);
        sub_0207c21c(o->arr->w[n + 1], 0x10);
        o->arr->w[n + 2] = sub_0207a944(0x225, 0, 0, 0xb, 0);
        sub_0207c21c(o->arr->w[n + 2], 0x10);
        n += 3;
        i++;
    } while (i < 5);
}
