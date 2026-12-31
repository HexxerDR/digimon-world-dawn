#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_0214AFF8[];

void func_arm9_0203E5C8(u32 *p, u32 b) {
    p[6] = b + g_arm9_0214AFF8[7];
}
