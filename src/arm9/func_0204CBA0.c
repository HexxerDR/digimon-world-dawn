#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214D1C0[];
void func_arm9_0204CBC8(s32 a, s32 b, s32 c, u8 *d);

void func_arm9_0204CBA0(s32 a, s32 b, s32 c)
{
    func_arm9_0204CBC8(a, b, c, g_arm9_0214D1C0);
}
