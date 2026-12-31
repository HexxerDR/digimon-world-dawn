#include "types.h"

typedef struct {
    u32 w;
    u16 h;
    u16 pad;
} Ov03Ent8;

static inline void set_0224A4D8(Ov03Ent8 *e, s32 a, s32 b)
{
    e->w = (e->w & ~0xc00) | (a << 10);
    e->h = (e->h & ~0xf000) | (b << 12);
}

void func_ov03_0224A4D8(u8 *p, s32 idx, s32 a, s32 b)
{
    Ov03Ent8 *t;
    s32 i;

    t = *(Ov03Ent8 **)(p + 8);
    if (idx >= 0) {
        set_0224A4D8(&t[idx], a, b);
    } else {
        for (i = 0; i < p[0xc]; i++) {
            set_0224A4D8(&t[i], a, b);
        }
    }
}