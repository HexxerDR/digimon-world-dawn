#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02169A00[];
void func_arm9_0202BD2C(s32 a, u8 *b);

void func_arm9_020537A0(s32 a)
{
    func_arm9_0202BD2C(a, g_arm9_02169A00);
}
