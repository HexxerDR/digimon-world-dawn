#include "types.h"
#include "ov03_hb.h"

extern void sub_02007528(u8 *, s32, s32);
extern u8 *data_02253B8C;

void func_ov03_02249100(void)
{
    sub_02007528(data_02253B8C + 0x100, 0, 0x100);
    sub_02007528(data_02253B8C, 0, 0x100);
    *(u8 **)(data_02253B8C + 0xab0) = data_02253B8C;
}
