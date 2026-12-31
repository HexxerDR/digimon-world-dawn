#include "types.h"

extern u8 g_arm9_0214C320[];
extern s32 g_arm9_0218EA7C;
extern u8 *func_arm9_02082478(s32);
extern void sub_0204c058(void);
extern void sub_020c5200(s32, s32);
extern void sub_020c51c8(s32, s32);
extern s32 sub_020c4538(s32);

void func_arm9_0204BFE4(s32 a)
{
    u8 *o = func_arm9_02082478(*(s32 *)(g_arm9_0214C320 + 0x14));
    if (a == *(s16 *)(o + 0x26)) {
        return;
    }
    if (*(s16 *)(o + 0x26) != -1) {
        sub_0204c058();
    }
    sub_020c5200(0, g_arm9_0218EA7C);
    sub_020c51c8(a, g_arm9_0218EA7C);
    *(s32 *)(o + 0x30) = sub_020c4538(g_arm9_0218EA7C);
    *(s16 *)(o + 0x26) = a;
}
