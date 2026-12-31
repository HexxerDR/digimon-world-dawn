#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[2];
    u16 h2;
} O_020DAE28;

typedef struct {
    u8 pad0[0x18];
    void (*fn)(u8 *);
} G_020DAE28;

extern G_020DAE28 g_arm9_021F81E0;
extern u8 g_arm9_0212F5D4[];
extern s32 sub_020dae80(void);

void func_arm9_020DAE28(O_020DAE28 *o)
{
    void (*f)(u8 *);
    if (o->h2 != 0) {
        sub_020da2f8(o->h2);
        sub_020da294(9);
        return;
    }
    if (sub_020dae80() != 0) {
        return;
    }
    f = g_arm9_021F81E0.fn;
    if (f != 0) {
        f(g_arm9_0212F5D4);
    }
    sub_020da294(9);
}
