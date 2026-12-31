#include "types.h"
#include "ov07_u.h"

extern s8 g_022A4784[];

s32 func_0205ADF0(s32);
void func_0229018C(void);
void func_0204E89C(s32, s32, s32, s32);

void func_ov07_022900E4(s8 a, s32 b)
{
    s32 h = func_0205ADF0(0x84);
    if (g_022A4784[1] != -1) {
        func_0229018C();
    }
    g_022A4784[1] = a;
    func_0204E89C(h, a, -1, b);
}
