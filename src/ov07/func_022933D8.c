#include "types.h"
#include "ov07_u.h"

extern u8 g_022A47C8[];
extern u8 g_022A47F8[];
void func_0207F990(void *);
void func_0207F158(void *, s32, s32, s32);

void func_ov07_022933D8(void)
{
    func_0207F990(g_022A47C8);
    func_0207F990(g_022A47F8);
    func_0207F158(g_022A47C8, 0x88, 1, 2);
    func_0207F158(g_022A47F8, 0x8a, 2, 2);
}
