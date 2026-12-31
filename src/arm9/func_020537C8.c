#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02169A00[];
void func_arm9_0202BDAC(s32 a, u8 *b);

void func_arm9_020537C8(s32 a)
{
    func_arm9_0202BDAC(a, g_arm9_02169A00);
}
