#include "types.h"
#include "ov03_hb.h"

typedef struct {
    s32 a;
    s32 b;
    u8 *c;
} S_022340F8;

typedef struct {
    u8 pad[0x60];
    s32 f;
} G_022340F8;

extern G_022340F8 *data_02253A70;
extern S_022340F8 *sub_0224aabc(s32);
extern void *sub_02249f1c(s32, void *, s32);

S_022340F8 *func_ov03_022340F8(s32 a)
{
    s32 local;
    S_022340F8 *r = sub_0224aabc(data_02253A70->f);
    u8 *p;
    r->c = sub_02249f1c(a, &local, 4);
    p = r->c + 0x20;
    r->a = (s32)(p + 0x10);
    r->b = (s32)(p + *(s32 *)(p + 4) + 8);
    return r;
}
