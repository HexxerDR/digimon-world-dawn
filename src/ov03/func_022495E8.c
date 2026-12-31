#include "types.h"
#include "ov03_h.h"
extern u8 data_ov003_02253b8c[];

void sub_02247938(s32, u16);

void func_ov03_022495E8(void)
{
    u8 *base = *(u8 **)data_ov003_02253b8c;
    sub_02247938(*(s32 *)(base + 0xAC8), *(u16 *)(base + 0x648));
}
