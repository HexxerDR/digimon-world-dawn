#include "types.h"
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, void *);
extern s32 g_arm9_021F8198[];
extern s32 g_arm9_0218EA0C[];
void func_arm9_020D9BE0(void)
{
    void *p = (void *)g_arm9_021F8198[1];
    if (p != 0) { if (p != 0) sub_020807cc(); sub_020c6d28(g_arm9_0218EA0C[0], p); g_arm9_021F8198[1] = 0; }
}
