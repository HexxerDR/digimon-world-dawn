#include "types.h"
#include "ov03_hb.h"

extern void sub_02021b24(void *, s32, void *, s32, s32, s32, s32);
extern void sub_0224b06c(void *, s32, s32, s32, s32, void *, s32);
extern u8 data_02250D60[];
extern u8 *data_02253AF4;

void func_ov03_0223D244(u8 *p, s32 a)
{
    s32 buf[9];
    sub_02021b24(buf, 0x10, data_02250D60, p[0], p[1], p[2], p[3]);
    sub_0224b06c(*(void **)(data_02253AF4 + 0x14), 0x5f, a * 0x1d + 8, 2, 7, buf, 1);
}
