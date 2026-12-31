#include "types.h"
#include "arm9_j.h"

extern u8 *sub_021FA95C(void);
extern void sub_021FA9A8(s32, s32);

void func_arm9_020465CC(void)
{
    s32 v;
    u8 *p;
    v = func_arm9_02049800();
    p = sub_021FA95C();
    sub_021FA9A8(v, *(s16 *)(p + 0x32) + -65535);
}
