#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02227C14[];

void sub_020823d8(u32);

void func_ov01_021FFC60(void)
{
    sub_020823d8(*(u32 *)(DAT_02227C14 + 4));
}
