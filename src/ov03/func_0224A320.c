#include "types.h"
#include "ov03_h.h"

typedef struct { u32 v; u32 w; } Ent8;

void func_ov03_0224A320(u8 *p, s32 i, u32 *a, u32 *b)
{
    Ent8 *t = *(Ent8 **)(p + 8);
    *a = (t[i].v & 0x1ff0000) >> 16;
    *b = t[i].v & 0xff;
}
