#include "types.h"

typedef struct {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} Quad4;

void sub_0204AE50(Quad4 q, s16 k, u32 m, u32 z0, u32 z1, u32 c, u32 g, s32 h, u32 i);

void func_arm9_0204ADD4(u16 a, u16 b, u32 c, u16 d, s16 e, u32 f, u32 g, s16 h, u16 i)
{
    Quad4 q;

    q.a = a;
    q.b = b;
    q.c = c;
    q.d = d;
    sub_0204AE50(q, e, f, 0, 0, c, g, h, i);
}
