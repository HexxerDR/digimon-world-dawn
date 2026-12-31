#include "types.h"
#include "arm9_lib9.h"

typedef struct {
    u16 *buf;
    u32 cap;
    u32 pos;
} Buf21AE4;

void *sub_0201fc08(void *dst, const void *src, u32 n);

void *func_arm9_02021AE4(Buf21AE4 *p, const void *src, u32 n)
{
    void *r;
    if (p->pos + n > p->cap) {
        n = p->cap - p->pos;
    }
    r = sub_0201fc08(p->buf + p->pos, src, n);
    p->pos += n;
    return r;
}
