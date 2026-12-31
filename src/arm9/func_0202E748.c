#include "types.h"
#include "arm9_ca.h"

extern u16 data_02134BE0[];
extern u32 g_arm9_021357C8[];
extern u8 g_arm9_021357E8[];
extern void sub_02033ebc(s32, s32, s32);
extern void sub_02033958(s32);
extern void sub_020dc844(u8 *);

void func_arm9_0202E748(void)
{
    data_02134BE0[2] = 0xffff;
    data_02134BE0[5] = 0xffff;
    data_02134BE0[4] = 0xffff;
    data_02134BE0[3] = 0xffff;
    data_02134BE0[0] = 0xffff;
    data_02134BE0[1] = 0xffff;
    sub_0202e8d8(g_arm9_021357C8);
    sub_02033ebc(0, 0, 0);
    sub_02033958(1);
    sub_020dc844(g_arm9_021357E8);
}
