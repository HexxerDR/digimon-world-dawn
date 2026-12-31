#include "types.h"
#include "arm9_cb.h"

extern s32 sub_020dadc8(void);
extern s32 sub_020dae80(void);

typedef struct {
    u8 pad0[0xc];
    u16 hc;
    u8 pad0e[0xa];
    void (*f18)(void *);
    u8 pad1c[8];
    s32 w24;
} S;

extern S g_arm9_021F81E0;
extern u8 g_arm9_0212F5AC[];

void func_arm9_020DAD3C(u8 *p)
{
    if (*(u16 *)(p + 2) != 0) {
        sub_020da2f8(*(u16 *)(p + 2));
        return;
    }
    sub_020da294(1);
    if (g_arm9_021F81E0.hc == 0) {
        return;
    }
    if (g_arm9_021F81E0.w24 != 0) {
        if (sub_020dadc8() == 0) {
            sub_020da294(9);
        }
        return;
    }
    if (sub_020dae80() != 0) {
        return;
    }
    if (g_arm9_021F81E0.f18 != 0) {
        g_arm9_021F81E0.f18(g_arm9_0212F5AC);
    }
    sub_020da294(9);
}
