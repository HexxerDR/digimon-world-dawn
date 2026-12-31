#include "types.h"

extern u8 *sub_0208245c(void);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, void *);
extern s32 g_arm9_0218EA0C[];
extern s32 g_arm9_0218A480[];

void func_arm9_0207FCD8(void)
{
    void *p = *(void **)(sub_0208245c() + 0x1c);
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], p);
    g_arm9_0218A480[2] = -1;
    g_arm9_0218A480[1] = 0;
}
