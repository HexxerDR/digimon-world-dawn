#include "types.h"

void func_arm9_0204D130(s32 i, u8 *base)
{
    if (i == -1) {
        s32 k = 0;
        do {
            if (*base != 0) {
                *base &= ~0x80;
            }
            k++;
            base += 0x18;
        } while (k < 0x10);
    } else {
        u8 *e = base + i * 0x18;
        if (*e != 0) {
            *e &= ~0x80;
        }
    }
}
