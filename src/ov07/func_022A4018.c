#include "types.h"
#include "ov07_i.h"

extern s32 g_022A4920[];
extern u16 g_022A48B0[];
extern u16 g_022A48A0[];

void func_ov07_022A4018(s32 idx, s32 a, u16 b, u16 c)
{
    g_022A4920[idx] = a;
    g_022A48B0[idx] = b;
    g_022A48A0[idx] = c;
}
