#include "types.h"
#include "arm9_ca.h"

void func_arm9_0203DA18(s32 v, u16 *buf, u32 flags) {
    u32 t;
    s32 n;
    u16 *p = buf;
    if (v < 0) {
        v = -v;
        if (flags & 1) {
            p++;
            buf[0] = 0x18;
        }
    } else if (v > 0) {
        if (flags & 2) {
            p++;
            buf[0] = 0x17;
        }
    } else {
        if (flags & 4) {
            p++;
            buf[0] = 0x1f;
        }
    }
    t = v;
    n = 1;
    while (t / 10 != 0) {
        t /= 10;
        n++;
    }
    sub_0203d86c(v, n, p, 0);
}

