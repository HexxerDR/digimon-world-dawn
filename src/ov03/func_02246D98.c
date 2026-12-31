#include "types.h"

extern u8 *data_02253B68;

s32 func_ov03_02246D98(u8 *name)
{
    u8 *g;
    u8 *e;
    u16 flags;
    u16 i;
    s32 off;

    g = data_02253B68;
    flags = *(u16 *)(g + 2);
    for (i = 1; i < 2; i++) {
        if (flags & (1 << i)) {
            off = (i - 1) * 30;
            e = g + 0x24 + off;
            if (name[0] == e[0] && name[1] == e[1] && name[2] == e[2] &&
                name[3] == e[3] && name[4] == e[4] && name[5] == e[5]) {
                return *(u16 *)(g + off + 0x2a);
            }
        }
    }
    return 0;
}
