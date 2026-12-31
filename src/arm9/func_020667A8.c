#include "types.h"
#include "arm9_j.h"

extern u8 g_0213AC00[];
extern u8 g_021710DC[];
extern u8 g_02173DC0[];

void func_arm9_0201A0E8(u8 *, u8 *, s32);

void func_arm9_020667A8(void)
{
    u8 *b = g_0213AC00 + 0x24;
    func_arm9_0201A0E8(g_021710DC, b + 0x1200, 0x32c);
    func_arm9_0201A0E8(g_02173DC0, b + 0x152c, 0x1000);
}
