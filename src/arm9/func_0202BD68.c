#include "types.h"
#include "arm9_ca.h"

void func_arm9_0202BD68(s32 n, u16 *bits)
{
    bits[n / 16] &= (g_02100A58[n % 16] ^ -1);
}
