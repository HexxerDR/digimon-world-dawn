#include "types.h"

void func_arm9_0204D458(s32 a, u8 *b)
{
    s32 i;
    if (a == -1) {
        for (i = 0; i < 16; i++) {
            if (b[0] > 1) {
                b[0] = 0;
            }
            b += 0x18;
        }
    } else {
        b[a * 0x18] = 0;
    }
}
