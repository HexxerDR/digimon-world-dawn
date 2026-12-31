#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214CF1E[];

void func_arm9_0204BA04(s32 idx) {
    s16 *p = (s16 *)(g_arm9_0214CF1E + idx * 0x82);
    s16 v = *p;
    if (v != 0) {
        *p = v - 1;
    }
}
