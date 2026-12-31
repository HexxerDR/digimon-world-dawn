#include "types.h"

extern s32 data_02134984[];

void func_arm9_02029DDC(void)
{
    data_02134984[0] = -1;
    switch (data_02134984[1]) {
    case 4:
        data_02134984[1] = 0xa;
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
    default:
        data_02134984[1] = 0xb;
        break;
    }
}
