#include "types.h"
#include "ov03_h.h"

extern s32 data_02253BA4;
void sub_0224c664(s32);
void sub_0224ab14(s32, s32);

void func_ov03_0224B4BC(u8 *p)
{
    sub_0224c664(*(s32 *)(p + 0x30));
    sub_0224ab14(*(s32 *)(data_02253BA4 + 0x788), (s32)p);
}
