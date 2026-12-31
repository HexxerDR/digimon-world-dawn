#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 *data_02253B64;
extern u8 data_022462D8[];

void func_ov03_02246368(s32 a)
{
    data_02253B64[0x1d] = data_02253B64[0x1d] + 1;
    if (data_02253B64[0x1d] < 8) {
        return;
    }
    sub_0224cc74(a, data_022462D8);
}
