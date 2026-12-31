#include "types.h"
#include "arm9_ca.h"

extern s16 *sub_0204fbdc(u8);
extern u8 *sub_0204F4FC(u32);

void func_arm9_020518C0(u8 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, u8 i, u16 j, u16 k)
{
    s16 *p = sub_0204fbdc(a);
    u8 *q = sub_0204F4FC(((u8 *)p)[0x29]);
    sub_020517e8(a, b, c, d, e, f, g, h + *(s16 *)(q + 0xa), i, j, k);
}

