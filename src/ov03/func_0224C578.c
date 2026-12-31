#include "types.h"
#include "ov03_hb.h"

extern s32 data_02253BD0;
extern void sub_02005ce4(s32, s32);
extern void sub_020035c4(s32, s32, s32);
extern void sub_0200355c(s32, s32, s32);

void func_ov03_0224C578(void)
{
    sub_02005ce4(data_02253BD0, 0x800);
    sub_020035c4(data_02253BD0, 0, 0x400);
    sub_0200355c(data_02253BD0 + 0x400, 0, 0x400);
}
