#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_0218EA0C[];

typedef struct {
    u8 pad0[0x1c];
    s32 *w1c;
} O02078918;

void func_arm9_02078918(O02078918 *o)
{
    s32 p;

    p = o->w1c[0];
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        o->w1c[0] = 0;
    }
    p = o->w1c[1];
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        o->w1c[1] = 0;
    }
    p = o->w1c[2];
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
        o->w1c[2] = 0;
    }
}
