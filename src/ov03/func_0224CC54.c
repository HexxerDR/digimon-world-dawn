#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253C0C;
void sub_0224ab14(s32, s32);

void func_ov03_0224CC54(s32 idx, s32 b)
{
    sub_0224ab14(*(s32 *)(data_02253C0C + idx * 0x40 + 4), b);
}
