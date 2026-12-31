#include "types.h"
#include "ov07_u.h"

extern u8 g_022A4784[];
void func_0204D444(s32);
void func_0204D430(s32);
void func_0207F990(void *);

void func_ov07_02292A4C(u8 *p)
{
    func_0204D444(*(s32 *)(p + 0x20));
    func_0204D430(*(s32 *)(p + 0x24));
    func_0207F990(g_022A4784 + 0x14);
    func_0207F990(g_022A4784 + 0x8c);
    func_0207F990(g_022A4784 + 0x2c);
    func_0207F990(g_022A4784 + 0x44);
    func_0207F990(g_022A4784 + 0x5c);
    func_0207F990(g_022A4784 + 0x74);
}
