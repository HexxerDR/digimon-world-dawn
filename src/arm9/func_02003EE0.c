#include "types.h"

s32 sub_02003db0(s32, s32, s32, s32);
void func_arm9_0200043C(s32);

void func_arm9_02003EE0(s32 a, s32 b, s32 c, s32 d) {
    s32 n;
    if (sub_02003db0(a, b, c, d) > 0) {
        n = 0x400;
        do {
            func_arm9_0200043C(n);
        } while (sub_02003db0(a, b, c, d) > 0);
    }
}
