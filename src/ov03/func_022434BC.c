#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B48;
void sub_0224a3cc(s32, s32, s32, s32);

void func_ov03_022434BC(s32 a)
{
    sub_0224a3cc(*(s32 *)data_02253B48, -1, *(u16 *)(data_02253B48 + 0x10), a + *(u16 *)(data_02253B48 + 0x12));
    data_02253B48[0x1a] = a;
}

