#include "types.h"
#include "arm9_j.h"

s32 sub_020cd184(void);
void sub_0203e8ec(s32, s16);

void func_arm9_02044F70(void)
{
    s32 r = sub_020cd184();
    sub_0203e8ec(0xFFFF8021, (s16)r);
}
