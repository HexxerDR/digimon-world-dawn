#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 *data_02253B5C;
extern u8 data_022452A0[];

void func_ov03_0224544C(void)
{
    data_02253B5C[0x18] = 1;
    *(s32 *)(data_02253B5C + 0x14) = sub_0224cd08(0, data_022452A0, 0, 0x78);
}
