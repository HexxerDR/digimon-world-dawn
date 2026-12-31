#include "types.h"

extern u8 *data_02253AD4;
extern u16 data_02253AD0;
extern u8 data_02238E58[];
extern void sub_02244d90(s32);
extern s32 sub_0224cd08(s32, void *, s32, s32);

void func_ov03_02238B00(void)
{
    s32 r;
    if (data_02253AD0 == *(u16 *)(data_02253AD4 + 0x40) || data_02253AD4[0x51] <= 4) {
        if (data_02253AD4[0x59] == 0) {
            sub_02244d90(9);
            data_02253AD4[0x59] = 1;
        }
    } else {
        sub_02244d90(0x13);
        r = sub_0224cd08(0, data_02238E58, 0, 0x78);
        *(s32 *)(data_02253AD4 + 0x38) = r;
    }
}
