#include "types.h"
#include "arm9_d.h"

extern s32 sub_020cde3c(u32);
extern s32 sub_0205f300(u32, s16);
extern s32 sub_0205f0ac(u32);
extern s32 sub_0205f528(u32);
extern void sub_0205f56c(u32);

s32 func_arm9_0205ECC8(u32 id, s16 n)
{
    s16 c;
    s32 r;

    c = n;
    if (n == 0) {
        return 0;
    }
    if (n < 0) {
        c *= -1;
    }
    if (id < 0x56) {
        return (s16)(sub_020cde3c(id) == 0);
    }
    if (id >= 0x56 && id < 0x8f) {
        for (; c > 0; c = c - 1) {
            if (n > 0) {
                r = sub_0205f300(id, 1);
            } else if (n < 0) {
                r = sub_0205f300(id, -1);
            }
            if (r == 0) {
                return c;
            }
        }
    } else if (id >= 0x8f && id < 0x121) {
        for (; c > 0; c = c - 1) {
            if (n > 0 && sub_0205f0ac(id) == 0) {
                return c;
            }
        }
    } else if (id >= 0x121 && id < 0x1a4) {
        if (n > 0 && sub_0205f528(id) == 0) {
            return 0;
        }
        if (n < 0) {
            sub_0205f56c(id);
            return 0;
        }
    }
    return 0;
}
