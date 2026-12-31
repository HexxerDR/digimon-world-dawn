#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_0214AFF8[];

s32 func_arm9_02049880(void);

void func_arm9_0203ED98(u8 *p) {
    s32 v = func_arm9_02049880();
    *(s32 *)(p + 0x18) = v + g_arm9_0214AFF8[7];
}
