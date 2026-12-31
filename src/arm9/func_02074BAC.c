#include "types.h"
#include "arm9_cb.h"

extern u8 g_02180F84[];
extern s32 g_arm9_0218EA0C[];
extern void sub_02074c5c(void);

void func_arm9_02074BAC(void)
{
    void *p;

    *(s32 *)(g_02180F84 + 0x18) = 0;
    p = *(void **)(g_02180F84 + 0x1c);
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], p);
    *(s32 *)(g_02180F84 + 0x1c) = 0;
    p = *(void **)(g_02180F84 + 0x20);
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], p);
        *(s32 *)(g_02180F84 + 0x20) = 0;
    }
    p = *(void **)(g_02180F84 + 0x28);
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], p);
        *(s32 *)(g_02180F84 + 0x28) = 0;
    }
    sub_02074c5c();
}
