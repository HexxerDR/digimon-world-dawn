#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B48;

void func_ov03_02243724(s32 a)
{
    u8 *p;
    p = data_02253B48;
    p[0x1C] = (u8)a;
    data_02253B48[0x1D] = (a == 2) ? 4 : 6;
}
