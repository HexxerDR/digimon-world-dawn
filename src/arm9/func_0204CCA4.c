#include "types.h"
#include "arm9_ca.h"

extern void *sub_0204d81c(void);
extern u16 sub_0204d85c(s32);
extern void sub_0204ce0c(s32, s32, void *, s32, s16);

void func_arm9_0204CCA4(s32 a, s32 b, s32 c, s32 d, s16 e)
{
    sub_02007528(sub_0204d81c(), c, b << 1);
    sub_0204ce0c(a, b, (void *)sub_0204d85c(a), d, e | (e << 5) | (e << 10));
}
