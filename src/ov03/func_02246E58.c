#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B68;

u8 *func_ov03_02246E58(s32 idx)
{
    u8 *p = data_02253B68;
    if (*(u16 *)(p + 2) & (1 << idx)) {
        return p + 0xe + (idx - 1) * 0x1e;
    }
    return 0;
}
