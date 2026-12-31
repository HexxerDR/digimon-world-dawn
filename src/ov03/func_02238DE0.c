#include "types.h"
#include "nitro_hwreg.h"

typedef volatile u32 vu32;

extern s32 sub_02000d40(s32, s32);
extern u8 *data_02253AD4;
extern u16 data_02253AD0;

void func_ov03_02238DE0(void)
{
    s32 r;
    u32 v;

    if (data_02253AD4[0x56] == 0) {
        return;
    }
    r = sub_02000d40(data_02253AD0, 0x1c);
    v = ((u32)(r - 0x32) << 16) & 0x01ff0000;
    reg_G2_BG0OFS = v;
    reg_G2_BG2OFS = v;
    data_02253AD4[0x56] = 0;
}
