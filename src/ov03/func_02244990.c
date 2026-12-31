#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern s32 data_02253B50;
extern u8 data_022510B4[];
extern void sub_02004934(s32, u8 *, s32, s32, s32, s32);

void func_ov03_02244990(s32 a)
{
    u8 *p = (u8 *)data_02253B50 + 0x4c0;
    sub_02004934(a, data_022510B4, p[0], p[1], p[2], p[3]);
}
