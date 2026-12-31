#include "types.h"
#include "ov07_u.h"

extern u8 g_022A4880[];
extern u8 g_022A48E4[];
extern u8 g_022A48E8[];
extern u8 g_022A48EC[];
s32 *func_0205ADF0(s32);
s32 func_02081F10(void *, s32);
s32 func_02081E68(void *, s32);
s32 func_02081FB8(void *, s32);

void func_ov07_022A0814(void)
{
    s32 *q = func_0205ADF0(0x7d);
    *(s32 *)(g_022A4880 + 0x58) = func_02081F10(g_022A48E4, q[0]);
    *(s32 *)(g_022A4880 + 0x5c) = func_02081E68(g_022A48E8, q[1]);
    *(s32 *)(g_022A4880 + 0x60) = func_02081FB8(g_022A48EC, q[2]);
}
