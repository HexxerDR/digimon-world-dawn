#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_0218EA0C[];

u8 *sub_0208245c(void);
void sub_020807cc(void);
void sub_020c6d28(s32, s32);
void func_arm9_020823D8(u8 *);

void func_arm9_0207EDF4(void)
{
    u8 *p;
    s32 v;
    p = sub_0208245c();
    v = *(s32 *)(p + 0x1c);
    if (v != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], v);
    func_arm9_020823D8(p);
}
