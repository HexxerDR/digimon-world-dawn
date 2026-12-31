#include "types.h"
#include "ov03_h.h"
extern u8 data_027e0000[];

void sub_0224cd24(s32);

void func_ov03_0224C2B4(void)
{
    u8 *p = (u8 *)data_027e0000;
    sub_0224cd24(1);
    p += 0x3000;
    *(u32 *)(p + 0xff8) |= 1;
}
