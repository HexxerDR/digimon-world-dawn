#include "types.h"

extern u8 *func_arm9_02062370(u16);
extern u8 *func_arm9_02062338(u16);
extern u16 g_arm9_021F7C24[];
extern u16 g_arm9_021F7C40[];

void func_arm9_020CBB94(s32 idx)
{
    if ((g_arm9_021F7C24[3] & 2) != 0) {
        func_arm9_02062370(g_arm9_021F7C40[idx]);
        return;
    }
    func_arm9_02062338(g_arm9_021F7C40[idx]);
}
