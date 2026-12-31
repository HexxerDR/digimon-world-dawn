#include "types.h"
#include "nitro_hwreg.h"

typedef volatile u32 vu32;

extern s32 sub_02000d98(u16, s32);
extern s32 sub_02000d40(s32, s32);
extern u8 *data_02253AF4;
extern u16 data_02253AF0;
extern u8 data_0224FE0C[];

void func_ov03_0223CAEC(void)
{
    s32 r4;
    u32 ip;
    u32 r3;
    u8 *tbl;

    if (data_02253AF4[0x44] == 0) {
        return;
    }
    r4 = sub_02000d98(data_02253AF0, 0x1d);
    ip = (u32)sub_02000d40(data_02253AF0, 0x1d) - 0x33;
    reg_G2_BG0OFS = 0x01ff0000 & (ip << 16);
    tbl = data_0224FE0C + 0x34;
    r3 = ip + tbl[r4];
    reg_G2_BG2OFS = 0x01ff0000 & (r3 << 16);
    data_02253AF4[0x44] = 0;
}
