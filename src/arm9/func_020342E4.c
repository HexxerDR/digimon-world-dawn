#include "types.h"
#include "arm9_j.h"
void func_arm9_020342E4(u8 *d, u16 *s) {
    s32 i = 0;
    for (;;) {
        d[i] = (u8)s[i];
        if (s[i] == 0xffff) {
            return;
        }
        i++;
    }
}
