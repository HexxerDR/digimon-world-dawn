#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 a;
    u8 pad;
    s16 b;
    s16 c;
    s16 pad2;
    s32 d;
    s16 e, f, g, h, i, j;
} Msg18;

void func_0206F0DC(s32, Msg18 *);

void func_ov07_02296BD8(u8 *p)
{
    Msg18 m;
    m.a = *(u8 *)(p + 0x82);
    m.b = 0;
    m.c = 0;
    m.d = *(s32 *)(*(u8 **)(p + 0x24) + 0x1c4);
    m.e = 5;
    m.f = 6;
    m.g = 2;
    m.h = 0xb1;
    m.i = 2;
    m.j = 0;
    func_0206F0DC(0, &m);
}
