#include "types.h"

typedef struct {
    u16 a, b, c, d;
} Q0204FFE4;

extern s16 *sub_0204fbdc(s32);
extern void sub_0205006c(u8, s8, Q0204FFE4, s16, s16, s32);

void func_arm9_0204FFE4(s32 a, s32 b, Q0204FFE4 q, s32 c, s32 d)
{
    s16 *p = sub_0204fbdc(a);
    sub_0205006c(a, b, q, c, d, *(s32 *)((u8 *)p + 0x24));
}



