#include "types.h"
#include "arm9_j.h"
extern u32 *sub_02032ae4(void);
void func_arm9_02033CDC(s32 p, s32 r)
{
    u32 *q;
    if (p == 0 || p == (r = -1)) return;
    q = sub_02032ae4(); if (q == NULL) return; q[0x3c / 4] = q[0x40 / 4]; *(u16 *)((u8 *)q + 0x44) = *(s16 *)((u8 *)q + 0x46);
}
