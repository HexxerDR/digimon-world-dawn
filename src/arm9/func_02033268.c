#include "types.h"

extern u8 data_02138BE0[];

void func_arm9_02033268(void)
{
    switch (data_02138BE0[0x610]) {
    case 0:
        data_02138BE0[0x610] = 1;
        break;
    case 1:
        data_02138BE0[0x610] = 2;
        break;
    case 2:
        data_02138BE0[0x610] = 3;
        break;
    case 3:
        data_02138BE0[0x610] = 4;
        break;
    case 4:
        data_02138BE0[0x610] = 5;
        break;
    case 5:
        break;
    }
}
