#include "types.h"

extern u8 data_02256D88[];

void func_ov02_0222D58C(s32 idx, u8 val)
{
    u8 *e = data_02256D88 + idx * 0x220;
    e[1] = val;
    e[6] = 0xFF;
}
