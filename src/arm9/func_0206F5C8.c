#include "types.h"
#include "arm9_j.h"
extern u8 g_arm9_0217EE10[];
void sub_0201A154(u8 *p, s32 b, s32 n);
void func_arm9_0206F5C8(s16 idx) {
    u8 *p = (u8 *)(g_arm9_0217EE10 + 0x1b0) + idx * 0x128;
    if ((p[1] & 1) != 0) {
        sub_0201A154(p, 0, 0x128);
    }
}
