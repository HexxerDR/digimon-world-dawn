#include "types.h"
#include "arm9_ha.h"

void func_arm9_020DB864(u8 *p)
{
    if (*(u16 *)(p + 2) != 8) {
        return;
    }
    sub_020da294(9);
    sub_02006fdc();
}
