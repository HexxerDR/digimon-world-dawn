#include "types.h"

extern u8 g_ov01_02207540[];

void sub_020823D8(s32);

void func_ov01_021FAC30(void)
{
    sub_020823D8(*(s32 *)(g_ov01_02207540 + 0xc));
}
