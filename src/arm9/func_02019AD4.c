#include "types.h"
#include "arm9_lib9.h"

extern void sub_0201c364(void *, s32, s32, s32, s32);
extern void sub_020198b0(void);
extern u8 data_0211D104[];

void func_arm9_02019AD4(s32 a, s32 b, s32 c, s32 d)
{
    sub_0201c364(data_0211D104, a, b, c, d);
    sub_020198b0();
}
