#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02169A00[];
void func_arm9_0202BD68(s32 a, u8 *b);

void func_arm9_020537B4(s32 a)
{
    func_arm9_0202BD68(a, g_arm9_02169A00);
}
