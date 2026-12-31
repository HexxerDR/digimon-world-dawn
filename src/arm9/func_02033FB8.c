#include "types.h"

void func_arm9_02033FB8(u32 v, u32 *h, u32 *m, u32 *s)
{
    if (s != 0) {
        *s = (v % 0xf00) / 64;
    }
    if (m != 0) {
        *m = (v % 0x38400) / 0xf00;
    }
    if (h != 0) {
        *h = v / 0x38400;
    }
}
