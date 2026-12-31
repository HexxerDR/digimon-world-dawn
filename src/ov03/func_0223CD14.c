#include "types.h"
#include "ov03_h.h"
extern u8 data_ov003_02253af0[];

s32 sub_02000d98(u16, s32);

s32 func_ov03_0223CD14(s32 a)
{
    s32 r = sub_02000d98(*(u16 *)data_ov003_02253af0, 0x1D);
    return r + a;
}
