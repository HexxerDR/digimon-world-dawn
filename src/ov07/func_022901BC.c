#include "types.h"
#include "ov07_i.h"

extern s8 g_022A4784[];

void func_0204F4A4(s32);

void func_ov07_022901BC(void)
{
    if (g_022A4784[0] == -1) {
        return;
    }
    func_0204F4A4(g_022A4784[0]);
    g_022A4784[0] = -1;
}
