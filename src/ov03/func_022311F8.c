#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253A3C;
extern void sub_02230bb8(s32, s32);

void func_ov03_022311F8(s32 a)
{
    if (a == *(s8 *)(data_02253A3C + 0x100 + 0x1f)) {
        return;
    }
    sub_02230bb8(a, 1);
    sub_02230bb8(*(s8 *)(data_02253A3C + 0x100 + 0x1f), 0);
    data_02253A3C[0x11f] = a;
}
