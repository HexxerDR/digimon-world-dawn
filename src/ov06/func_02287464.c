#include "types.h"
#include "ov06_v.h"

extern void *sub_0204d85c(s32);
extern void sub_0200745c(void *, void *, s32);

void func_ov06_02287464(u8 *a)
{
    sub_0200745c(sub_0204d85c(0x88), a + 0x5a, 0x10);
    sub_0200745c(sub_0204d85c(0x98), a + 0x4a, 0x10);
}
