#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad[0xa0];
    u16 a[8];
} S_020CF284;

void func_arm9_020CF284(s32 idx, S_020CF284 *p, s32 add)
{
    if (p == 0) return;
    if (idx < 0 || idx >= 8) return;
    if (add < 0) return;
    if (add + p->a[idx] >= 0xffff) {
        p->a[idx] = 0xffff;
        return;
    }
    {
        u16 *q = (u16 *)((u8 *)p + 0xa0);
        q[idx] += add;
    }
}
