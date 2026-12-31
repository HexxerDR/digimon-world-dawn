#include "types.h"
#include "ov03_hb.h"

extern void sub_0224cc54(s32, s32);
extern s32 sub_0224cd08(s32, void *, s32, s32);
extern u8 *data_02253B64;
extern u8 g_ov03_02246368[];

void func_ov03_022469F4(void)
{
    sub_0224cc54(0, *(s32 *)(data_02253B64 + 0x14));
    *(s32 *)(data_02253B64 + 0x14) = sub_0224cd08(1, g_ov03_02246368, 0, 0x78);
}
