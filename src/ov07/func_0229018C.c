#include "types.h"
#include "ov07_i.h"

extern s8 g_022A4784[];

void func_0204F4A4(s32);

void func_ov07_0229018C(void)
{
    if (g_022A4784[1] == -1) {
        return;
    }
    func_0204F4A4(g_022A4784[1]);
    g_022A4784[1] = -1;
}
