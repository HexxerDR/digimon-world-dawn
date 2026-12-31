#include "types.h"
#include "ov02_a.h"

void func_ov02_02228EBC(void);

/* 0x0222AE1C */
void func_ov02_0222AE1C(s32 a, s32 b) {
    g_Battle->blend1[2] = a;
    g_Battle->blend1[3] = b;
    func_02049B28(func_ov02_02228EBC);
}
