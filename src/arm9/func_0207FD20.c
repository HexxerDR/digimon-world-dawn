#include "types.h"
#include "arm9_j.h"

void sub_0204d444(s32);
void sub_0204d430(s32);
void sub_0207f990(u8 *p);
void sub_0207ac0c(void);
void sub_0207ac30(void);
void sub_02080100(void);

void func_arm9_0207FD20(u8 *s)
{
    sub_0204d444(*(s32 *)(s + 0x28));
    sub_0204d430(*(s32 *)(s + 0x2c));
    sub_0207f990(*(u8 **)(s + 0x1c));
    sub_0207f990(*(u8 **)(s + 0x1c) + 0x18);
    sub_0207ac0c();
    sub_0207ac30();
    sub_02080100();
}
