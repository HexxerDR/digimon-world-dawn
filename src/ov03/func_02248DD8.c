#include "types.h"
extern u8 data_ov003_022514b0[];
extern u8 data_ov003_022514b8[];

extern void (*data_02253B84)(s32, void *, s32);
extern s32 *data_02253B88;
extern s32 data_02251290[];

void func_ov03_02248DD8(s32 v)
{
    if (data_02253B84 != 0) {
        data_02253B84(0x8000000, (void *)data_ov003_022514b0, data_02251290[data_02253B88[16]]);
    }
    data_02253B88[16] = v;
    if (data_02253B84 == 0) {
        return;
    }
    data_02253B84(0x8000000, (void *)data_ov003_022514b8, data_02251290[data_02253B88[16]]);
}
