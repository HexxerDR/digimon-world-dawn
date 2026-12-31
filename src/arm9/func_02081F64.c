#include "types.h"

s32 sub_02081dd4(s32);
s32 sub_020c7ad0(s32, s32 **);
void sub_020807cc(void);
void sub_020c6d28(s32, void *);
extern s32 g_arm9_0218EA0C[];

s32 func_arm9_02081F64(s32 **a, s32 b)
{
    s32 r4;

    r4 = sub_02081dd4(b);
    if (r4 != 0) {
        if (sub_020c7ad0(r4, a) != 0) {
            return r4;
        }
        if (r4 != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)r4);
    }
    return 0;
}
