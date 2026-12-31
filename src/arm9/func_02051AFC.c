#include "types.h"

void func_arm9_02051AFC(u16 *p, s32 n, s32 from, s32 to)
{
    s32 i;

    if (from == to) {
        return;
    }
    for (i = 0; i < (n << 4); i++) {
        if (from == (p[i] & 0xf)) {
            p[i] = (p[i] & 0xfff0) | to;
        }
        if ((from << 4) == (p[i] & 0xf0)) {
            p[i] = (p[i] & 0xff0f) | (to << 4);
        }
        if ((from << 8) == (p[i] & 0xf00)) {
            p[i] = (p[i] & 0xf0ff) | (to << 8);
        }
        if ((from << 12) == (p[i] & 0xf000)) {
            p[i] = (p[i] & 0x0fff) | (to << 12);
        }
    }
}
