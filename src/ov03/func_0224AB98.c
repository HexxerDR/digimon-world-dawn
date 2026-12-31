#include "types.h"
#include "ov03_h.h"

typedef struct { u8 pad[3]; u8 n; s32 v[1]; } Ov03ABuf;
Ov03ABuf *sub_0224abd8(void);

void func_ov03_0224AB98(s32 n, s32 a, s32 b)
{
    Ov03ABuf *p = sub_0224abd8();
    s32 i;
    for (i = 0; i < n; i++) {
        p->v[i] = a;
        a += b;
    }
    p->n = n;
}
