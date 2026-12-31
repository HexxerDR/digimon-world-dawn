#include "types.h"
#include "ov03_hb.h"

extern void sub_02248e60(u8 *);
extern u8 *data_02253B68;

void func_ov03_02247A54(u8 *a)
{
    u8 *p;
    data_02253B68 = a;
    sub_02248e60(a + 0x1b160);
    p = data_02253B68 + 0x1b000;
    *(s32 *)(p + 0x140) = 0;
    p = data_02253B68 + 0x1b000;
    *(s32 *)(p + 0x144) = 0;
}
