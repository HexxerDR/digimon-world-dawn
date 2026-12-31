#include "types.h"
#include "nitro_hwreg.h"

typedef volatile u32 vu32;

extern u8 data_022539EC;
extern u8 data_0225041C[];
extern u8 data_020033CC[];
extern s32 data_02253A7C;
extern u8 data_0224F7CC[];

void sub_0222fcb8(s32, s32);
s32 sub_0224b334(s32, s32);
s32 sub_02234070(s32, s32, s32, s32);
s32 sub_0222facc(void);
void sub_0224b034(s32, s32, s32, s32, s32, s32, s32, s32);
void sub_0224af54(s32);

s32 func_ov03_0222F9DC(s32 p0, s32 p1, s32 p2)
{
    s32 r4;
    s32 r5;
    s32 r;

    if (data_022539EC != 0) {
        return 0;
    }
    sub_0222fcb8((s32)data_0225041C, (s32)data_020033CC);
    reg_G2S_DB_BG0OFS = 0x01920000;
    r4 = sub_0224b334(1, 0);
    r5 = sub_02234070(data_02253A7C, p0, p1, p2);
    r = sub_0222facc();
    sub_0224b034(r4, *(u16 *)(data_0224F7CC + 0), *(u16 *)(data_0224F7CC + 2),
                 *(u16 *)(data_0224F7CC + 4), *(u16 *)(data_0224F7CC + 6), 2, r, r5);
    sub_0224af54(r4);
    data_022539EC = 1;
    return 1;
}
