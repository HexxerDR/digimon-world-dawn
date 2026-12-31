#include "types.h"
#include "ov03_h.h"

typedef struct { s32 *a; s32 b; } P3;

s32 func_ov03_022340AC(P3 *p, s32 i)
{
    return p->b + p->a[i & 0xffff];
}
