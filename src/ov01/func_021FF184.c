#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02227BF4[];

u32 sub_02082478(u32);
void sub_020823d8(u32);

void func_ov01_021FF184(void)
{
    sub_020823d8(sub_02082478(*(u32 *)(DAT_02227BF4 + 0x1C)));
}
