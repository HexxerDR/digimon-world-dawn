#include "types.h"

extern u8 *sub_0208245c(void);
extern s32 sub_0202d05c(void);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, s32);
extern void sub_0203e8ec(s32, s16);
extern void sub_0203ebc4(u8);
extern void sub_020537b4(s32);
extern s32 g_arm9_0218EA0C[];

void func_arm9_02044B50(void)
{
    u8 *o;
    s32 r;
    s32 q;

    o = sub_0208245c();
    r = sub_0202d05c();
    q = *(s32 *)(o + 0x6c);
    if (q != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], q);
    q = *(s32 *)(o + 0x70);
    if (q != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_arm9_0218EA0C[0], q);
    if (r == 0x270f) {
        r = -1;
    }
    sub_0203e8ec(0xffff8013, r);
    sub_0203ebc4(o[0x68]);
    sub_020537b4(0x15);
}
