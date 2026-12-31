#include "types.h"
#include "ov01_w.h"
extern u8 data_ov001_022074e4[];

extern u8 DAT_02200AD4[];
extern s32 DAT_0221C7FC[];
extern u8 DAT_02227A54[];

void sub_021feeb8(u32, u32, s32);

void func_ov01_021FD414(s32 i)
{
    u32 k = *(u16 *)(DAT_02200AD4 + i * 10);
    s32 v = DAT_0221C7FC[k];
    if (v == 0) {
        v = *(s8 *)(DAT_02227A54 + k);
        if (v == 0) {
            sub_021feeb8((u32)&DAT_0221C7FC[k], (u32)data_ov001_022074e4, 0);
        }
    }
    *(s8 *)(DAT_02227A54 + k) = *(s8 *)(DAT_02227A54 + k) + 1;
}
