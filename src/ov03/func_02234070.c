#include "types.h"
#include "ov03_h.h"

typedef struct { s32 *a; s32 b; } P2;

static inline s32 Get2(P2 *p, s32 i)
{
    return p->b + p->a[i & 0xffff];
}

s32 func_ov03_02234070(P2 *p, s32 i, s32 x, s32 v)
{
    s32 base = Get2(p, i);
    if (x >= 0) {
        v += 0x30;
        *(u16 *)(base + x * 2) = v;
    }
    return base;
}

