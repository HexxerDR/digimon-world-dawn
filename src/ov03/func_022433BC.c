#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B3C;
extern void sub_0200745c(void *, void *, s32);

void func_ov03_022433BC(u8 *src, s32 off, s32 n, s32 rows)
{
    u8 *dst = data_02253B3C + 4 + off * 2;
    s32 i;
    for (i = 0; i < rows; i++) {
        sub_0200745c(src, dst, n * 2);
        src += 0x40;
        dst += 0x40;
    }
}
