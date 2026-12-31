#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_02170E60[];
extern u8 data_02170E60[];
extern s32 g_arm9_0218EA0C[];
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, void *);

void func_arm9_0205A8D8(void)
{
    u8 *p = data_02170E60;
    s32 v;
    if (*(s32 *)(g_arm9_02170E60 + 0xc) == 0) return;
    v = *(s32 *)(p + 0xc);
    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], (void *)v);
    *(s32 *)(p + 0xc) = 0;
}
