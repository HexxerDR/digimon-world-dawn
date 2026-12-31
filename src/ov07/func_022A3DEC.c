#include "types.h"
#include "ov07_u.h"

typedef struct {
    u32 lo : 20;
    u32 key : 10;
    u32 hi : 2;
} Ent022A3DEC;

extern u8 g_022A4880[];
extern Ent022A3DEC g_0213A23C[];
void sub_0207c078(s32, s8, s32);

void func_ov07_022A3DEC(u8 *p)
{
    Ent022A3DEC *e = &g_0213A23C[((u16 *)*(u32 *)(g_022A4880 + 0x10))[*(s16 *)(p + 0x66) + *(s8 *)(p + 0x63)]];
    s32 k = e->key;
    sub_0207c078(8, k % 10, -1);
    sub_0207c078(9, (k % 100) / 10, -1);
    sub_0207c078(10, (k % 1000) / 100, -1);
}
