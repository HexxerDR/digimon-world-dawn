#include "types.h"
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; } S020D2CE8;
extern void sub_02051724(u8, s32, s32, s32, s32, void *, u16, u16, u16);
s32 func_arm9_020D2CE8(u8 a, void *b, s32 c, S020D2CE8 d, s32 e, s32 f)
{
    sub_02051724(a, d.b0, d.b1, d.b2, d.b3, b, f, e, c);
    return d.b3 * d.b2 + f;
}
