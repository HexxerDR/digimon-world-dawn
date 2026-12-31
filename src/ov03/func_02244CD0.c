#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B50;
extern u8 *sub_0224bb48(s32, s32);
extern void sub_02019420(void *, s32);
extern void sub_020a9810(void *);

void func_ov03_02244CD0(void)
{
    data_02253B50 = sub_0224bb48(0x6f8, 0x20);
    sub_02019420(data_02253B50 + 0x4f8, 0xa001);
    sub_020a9810(data_02253B50);
}
