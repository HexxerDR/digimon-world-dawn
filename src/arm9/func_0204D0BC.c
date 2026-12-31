#include "types.h"

void func_arm9_0204D0BC(s32 a, u8 *p)
{
    if (a == 0xff) {
        s32 i;
        for (i = 0; i < 16; i++) {
            if (p[0] != 0) {
                p[0] |= 0x80;
            }
            p += 0x18;
        }
    } else {
        if (p[a * 0x18] != 0) {
            p[a * 0x18] |= 0x80;
        }
    }
}
