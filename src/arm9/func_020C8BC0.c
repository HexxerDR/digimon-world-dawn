#include "types.h"

extern u32 sub_020c84ac(void *, u16);
extern void *sub_020c8448(void *, s32);

typedef struct {
    s8 *p;
    s32 data;
} GlyphRef;

typedef s32 (*BlxFn)(void *, void *, s32, s32, s32, GlyphRef *);

s32 func_arm9_020C8BC0(void *obj, void *a, s32 x, s32 y, s32 z, u16 idx)
{
    GlyphRef g;
    s32 r4;

    r4 = sub_020c84ac(a, idx);
    if (r4 == 0xffff)
    {
        r4 = *(u16 *)(*(u8 **)a + 2);
    }
    g.p = sub_020c8448(a, r4);
    g.data = r4 * *(u16 *)(*(u8 **)(*(u8 **)a + 8) + 2) + (s32)(*(u8 **)(*(u8 **)a + 8) + 8);
    ((BlxFn)*(u32 *)((u8 *)obj + 0x14))(obj, a, x + g.p[0], y, z, &g);
    if (*(u16 *)((u8 *)a + 8) != 0)
    {
        return g.p[0] + ((u8 *)g.p)[1];
    }
    return g.p[2];
}
