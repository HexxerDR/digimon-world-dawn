#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_02134984[];

void sub_0202a2fc(void);

void func_arm9_0202A2D4(void) {
    u32 *p = g_arm9_02134984;
    p[0x3C / 4] = 0;
    p[0x40 / 4] = 0xFFFFFFFF;
    p[0x44 / 4] = 0xFFFFFFFF;
    sub_0202a2fc();
}
