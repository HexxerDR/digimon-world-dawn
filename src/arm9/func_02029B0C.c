#include "types.h"

extern s32 data_02134984[];

s32 func_arm9_02029B0C(void)
{
    switch (data_02134984[1]) {
    case 0:
    case 8:
    case 9:
    case 10:
    case 11:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        data_02134984[0] = 0;
        data_02134984[1] = 0;
        break;
    case 6:
    case 7:
        data_02134984[0] = 2;
        data_02134984[1] = 0;
        break;
    }
    return data_02134984[0];
}
