#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B68;
extern u16 *data_02253B6C[];

u16 func_ov03_02246F58(s32 idx)
{
    u8 *b = data_02253B68;
    data_02253B6C[0] = (u16 *)(b + 2);
    data_02253B6C[1] = (u16 *)(b + 4);
    data_02253B6C[2] = (u16 *)(b + 6);
    data_02253B6C[3] = (u16 *)(b + 8);
    data_02253B6C[4] = (u16 *)(b + 10);
    data_02253B6C[5] = (u16 *)(b + 12);
    return *data_02253B6C[idx];
}
