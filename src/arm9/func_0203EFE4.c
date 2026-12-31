#include "types.h"
#include "arm9_j.h"
s32 func_arm9_02049800(s32 a);
void func_arm9_0203EFE4(u8 *p) {
    s32 i = func_arm9_02049800((s32)p);
    s32 v = func_arm9_02049800((s32)p);
    s16 *q = (s16 *)(p + 0x5c);
    q[i] += v;
}
