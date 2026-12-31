#include "types.h"
#include "arm9_ca.h"

void func_arm9_02033DEC(void)
{
    u8 *o;
    if (g_arm9_02134BE0[3] != 0) {
        return;
    }
    o = sub_02082320(g_arm9_02033E30, 0x128);
    *(u16 *)(o + 0x1c) = 0;
    *(u16 *)(o + 0x1e) = 0;
    g_arm9_02134BE0[3] = sub_020824b8(o);
}
