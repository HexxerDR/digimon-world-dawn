#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_021357C8[];
extern void sub_0202e8d8(void *);
extern void sub_0202a7a0(void);
extern void sub_0204e458(s32, s32);
extern void sub_0203bfa8(void);
extern void sub_02033dec(void);
extern void sub_021fe6c8(void);
extern void sub_020540a4(void);

void func_arm9_0202A56C(void)
{
    sub_0202e8d8(g_arm9_021357C8);
    sub_0202a7a0();
    sub_0204e458(0, 1);
    sub_0203bfa8();
    sub_02033dec();
    sub_021fe6c8();
    sub_020540a4();
}
