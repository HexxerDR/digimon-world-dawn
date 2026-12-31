#include "types.h"
#include "ov00_t.h"

extern struct { u8 pad[4]; s32 h; } D_022141E0;
extern s32 func_020537C8(s32);
extern u8 *func_02082478(s32);
extern void sub_021fd288(u8, s16, u16, s16);

void func_ov00_021FDE30(s32 a, s32 b)
{
    u8 *e;
    if (func_020537C8(0x12) == 0) return;
    e = func_02082478(D_022141E0.h);
    *(s16 *)(e + 0x20) = a;
    *(s16 *)(e + 0x24) = b;
    sub_021fd288(e[0x29], b, a, *(s16 *)(e + 0x26));
}
