#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad[0x60];
    s32 h[5];
} Sub1C;

typedef struct {
    u8 pad[0x1c];
    Sub1C *sub;
} Obj0228C0BC;

s32 sub_0207a944(u16, s16, s16, s32, u16);
void sub_0207c21c(s32, s32);

void func_ov07_0228C0BC(Obj0228C0BC *o)
{
    s32 i = 1;
    do {
        o->sub->h[i] = sub_0207a944(0x22a, 0, 0, 10, 0);
        sub_0207c21c(o->sub->h[i], 0x10);
        i++;
    } while (i < 5);
}
