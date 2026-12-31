#include "types.h"
#include "ov03_h.h"

extern s32 data_02253BA4;

void func_ov03_0224AF54(s32 p)
{
    if (p == data_02253BA4 + 0x718) {
        *(u8 *)(data_02253BA4 + 0x794) = 1;
    } else {
        *(u8 *)(data_02253BA4 + 0x795) = 1;
    }
}
