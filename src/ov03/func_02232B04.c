#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253A40;
extern void sub_022325d4(s32, s32);

void func_ov03_02232B04(s32 a)
{
    if (a == (s8)data_02253A40[0x62]) return;
    sub_022325d4(a, 1);
    sub_022325d4(*(s8 *)(data_02253A40 + 0x62), 0);
    data_02253A40[0x62] = a;
}
