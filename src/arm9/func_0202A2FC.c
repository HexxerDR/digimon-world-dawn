#include "types.h"

extern u32 data_02134984[];

s32 func_arm9_0202A2FC(void)
{
    u32 i = data_02134984[0xf];
    s32 r;
    if (i < data_02134984[0xd]) {
        data_02134984[0x12] = i * data_02134984[8];
        data_02134984[0xf] = i + 1;
        r = ((s32 (*)(u32, u32, s32))data_02134984[5])(data_02134984[0x12], data_02134984[7], 0x20);
        data_02134984[1] = r;
        if (r != 0) {
            data_02134984[0] = -1;
            return -1;
        }
        data_02134984[0x13] = 1;
        data_02134984[0x14] = 3;
        return 1;
    }
    return 0;
}
