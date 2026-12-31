#include "types.h"
#include "arm9_cb.h"

extern s32 sub_020c7a80(s32, u16 **);

s32 func_arm9_0207E2E4(s32 a, s32 *p)
{
    u16 *r = 0;
    s32 m;
    if (sub_020c7a80(a, &r) != 0) {
        m = 0x10;
        if (p[0] == 4) {
            m = 0x100;
        }
        return *r * m * 2;
    }
    return p[2];
}
