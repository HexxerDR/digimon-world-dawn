#include "types.h"
#include "ov07_u.h"

extern s8 g_022A4784[];

s32 func_0205ADF0(s32);
void func_022901BC(void);
void func_0204E8B8(s32, s32, s32, s32);

void func_ov07_02290138(s8 a, s32 b)
{
    s32 h = func_0205ADF0(0x84);
    if (g_022A4784[0] != -1) {
        func_022901BC();
    }
    g_022A4784[0] = a;
    func_0204E8B8(h, a, -1, b);
}
