#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253BAC;
extern u16 data_027FFFA8;
extern s32 sub_0200d5a4(s32);

void func_ov03_0224BC00(void)
{
    if (data_02253BAC != 0) {
        s32 bit = (data_027FFFA8 & 0x8000) >> 15;
        if (bit != 0) {
            return;
        }
        if (sub_0200d5a4(1) != 0) {
            data_02253BAC = 0;
        }
        return;
    }
    {
        s32 bit = (data_027FFFA8 & 0x8000) >> 15;
        if (bit == 0) {
            return;
        }
    }
    if (sub_0200d5a4(0) != 0) {
        data_02253BAC = 1;
    }
}
