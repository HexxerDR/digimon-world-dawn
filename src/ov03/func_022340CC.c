#include "types.h"
#include "ov03_h.h"

extern s32 data_02253A70;
void sub_02249ee0(s32);
void sub_0224ab14(s32, s32);

void func_ov03_022340CC(u8 *p)
{
    sub_02249ee0(*(s32 *)(p + 8));
    sub_0224ab14(*(s32 *)(data_02253A70 + 0x60), (s32)p);
}
