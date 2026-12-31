#include "types.h"
#include "ov08_x.h"

void func_ov08_02285F18(void)
{
    u8 f = g_02296D70.flags1;
    if (f & 1) {
        return;
    }
    g_02296D70.flags1 = f | 1;
    if (g_02296D70.f2 == 0) {
        func_021FC63C(-1, 0x1E0);
    } else {
        func_021FC63C(0x1E0, -1);
    }
}
