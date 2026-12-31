#include "types.h"
#include "arm9_ca.h"

extern void *sub_0204d83c(s32);
extern void sub_0204ce0c(s32, s32, void *, s32, s16);

void func_arm9_0204CD5C(s32 a, s32 b, s32 c, s32 d, s16 e)
{
    void *p = sub_0204d83c(a);
    sub_02007528(p, c, b << 1);
    sub_0204ce0c(a, b, p, d, (s16)(e | (e << 5) | (e << 10)));
}
