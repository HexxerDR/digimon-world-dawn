#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_0218EA0C[];
extern u32 func_arm9_02082478_r(void);

typedef struct {
    u8 pad0[0x24];
    void *w24;
    s16 *w28;
    void *w2c;
    u8 pad30[8];
    void (*f38)(s32);
} O020E0A40;

void func_arm9_020E0A40(void)
{
    O020E0A40 *o = (O020E0A40 *)func_arm9_02082478_r();
    s32 i;
    void *p;

    for (i = 0; i < 0x30; i++) {
        o->f38(o->w28[i]);
    }
    p = o->w24;
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], p);
    p = o->w28;
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], p);
    p = o->w2c;
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], p);
    func_arm9_020823D8((u8 *)o);
}

