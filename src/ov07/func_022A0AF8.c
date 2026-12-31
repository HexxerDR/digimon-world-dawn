#include "types.h"
#include "ov07_i.h"

extern u8 g_022A4880[];

void func_0207AD14(s32);

void func_ov07_022A0AF8(void)
{
    func_0207AD14(*(s32 *)(g_022A4880 + 0xc));
    *(s32 *)(g_022A4880 + 0xc) = -1;
}
