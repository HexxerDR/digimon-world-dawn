#include "types.h"
#include "arm9_ha.h"

void func_arm9_020DB3DC(u8 *p)
{
    if (*(u16 *)(p + 2) != 0) {
        sub_020da294(9);
        sub_020da2f8(*(u16 *)(p + 2));
        return;
    }
    sub_020da294(1);
}
