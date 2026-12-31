#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x30];
    s16 h30;
    s16 h32;
    s16 h34;
    u8 pad36[2];
    void *w38;
    s32 w3c;
} S_020D546C;

extern s32 g_arm9_cb_0218EA0C[];

void func_arm9_020D546C(S_020D546C *o)
{
    void *p = o->w38;
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_cb_0218EA0C[0], p);
        o->w38 = 0;
    }
    o->w3c = 0;
    o->h30 = 0;
    o->h32 = 0;
    o->h34 = 0;
}
