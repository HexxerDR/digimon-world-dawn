#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_0218EA0C[];

void func_arm9_0207F990(s32 *o)
{
    s32 p;
    p = o[0];
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        o[0] = 0;
    }
    p = o[1];
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        o[1] = 0;
    }
    p = o[2];
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        o[2] = 0;
    }
}
