#include "types.h"

extern u8 g_ov01_02207540[];

void func_ov01_021FC26C(s32 a, s32 b)
{
    *(u16 *)(g_ov01_02207540 + 4) = a;
    *(u16 *)(g_ov01_02207540 + 2) = b;
}
