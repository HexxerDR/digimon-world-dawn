#include "types.h"
#include "arm9_j.h"

extern u8 g_02035A68[];
extern u8 g_0213D900[];

u8 *sub_02082320(void *, s32);
s32 sub_020824b8(void);
void sub_020537a0(s32);

void func_arm9_02035A2C(void)
{
    u8 *p;
    p = sub_02082320(g_02035A68, 0x114);
    *(s16 *)(p + 0x1c) = 0;
    *(s16 *)(p + 0x1e) = 0;
    *(s32 *)g_0213D900 = sub_020824b8();
    sub_020537a0(0xf);
}
