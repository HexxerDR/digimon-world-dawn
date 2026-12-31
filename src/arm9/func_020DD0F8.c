#include "types.h"
#include "arm9_ha.h"

extern void sub_020075bc(u8 *, void *, s32);

void func_arm9_020DD0F8(u8 *a, void *b)
{
    sub_020075bc(a, b, 0x10);
}
