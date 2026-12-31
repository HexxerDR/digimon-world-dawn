#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_021699E8[];
extern void sub_02050654(void);

void func_arm9_020505F8(s16 a, s16 b, s16 c, s16 d, u16 e)
{
    u8 *q;
    q = sub_02082320((char *)sub_02050654, 0x120);
    *(s32 *)(q + 0x1c) = 0;
    *(s32 *)(q + 0x20) = 0;
    *(s16 *)(q + 0x28) = a;
    *(s16 *)(q + 0x2c) = b;
    *(s16 *)(q + 0x2a) = c;
    *(s16 *)(q + 0x26) = e;
    *(s16 *)(q + 0x2e) = d;
    *(s32 *)(g_arm9_021699E8 + 0x10) = sub_020824b8(q);
}
