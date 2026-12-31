#include "types.h"

extern u8 g_arm9_020C56F4[];
extern u8 g_arm9_020C56E4[];
extern u8 g_arm9_020C56A8[];
extern u8 g_arm9_020C5698[];
extern u8 g_arm9_020C5668[];
extern u8 g_arm9_020C5664[];
extern u8 g_arm9_020C5644[];
extern u8 g_arm9_020C5640[];

s32 sub_020c3c18(s32);

void func_arm9_020C5774(u32 *o, s32 a)
{
    if (sub_020c3c18(a) == 0) {
        o[88] = (u32)g_arm9_020C56F4;
        o[89] = (u32)g_arm9_020C56E4;
        o[90] = (u32)g_arm9_020C56A8;
        o[91] = (u32)g_arm9_020C5698;
    } else {
        o[88] = (u32)g_arm9_020C5668;
        o[89] = (u32)g_arm9_020C5664;
        o[90] = (u32)g_arm9_020C5644;
        o[91] = (u32)g_arm9_020C5640;
    }
}
