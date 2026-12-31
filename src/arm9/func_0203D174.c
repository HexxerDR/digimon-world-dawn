#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_02082478(void);
extern void sub_0204bb18(s32, u16);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, s32);
extern void sub_020823e8(s32);
extern s32 g_arm9_0218EA0C[];

void func_arm9_0203D174(s32 a)
{
    u8 *p = func_arm9_02082478();
    s32 q;
    sub_0204bb18(4, *(u16 *)(p + 0x26));
    q = *(s32 *)(p + 0x38);
    if (q != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], q);
    sub_020823e8(a);
}
