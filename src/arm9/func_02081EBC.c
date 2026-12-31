#include "types.h"

extern s32 sub_02081dd4(s32);
extern s32 sub_020c7a10(s32, u8 *);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, void *);
extern s32 g_arm9_0218EA0C[];

s32 func_arm9_02081EBC(u8 *p, s32 x)
{
    s32 r;

    r = sub_02081dd4(x);
    if (r != 0) {
        if (sub_020c7a10(r, p) != 0) {
            return r;
        }
        if (r != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)r);
    }
    return 0;
}
