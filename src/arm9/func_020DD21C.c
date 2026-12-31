#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_0218EA0C[];

void func_arm9_020DD21C(s32 *p)
{
    void *q = (void *)p[3];

    if (q != 0) {
        if (q != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], q);
        p[3] = 0;
        p[4] = 0;
    }
}
