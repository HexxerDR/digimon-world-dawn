#include "types.h"
#include "arm9_d.h"

extern void sub_02051BC4(u8 *);
extern void sub_0201A154(u8 *, s32, s32);
extern u8 g_arm9_0217F258[];

void func_arm9_02068CE0(s16 idx)
{
    u8 *o = g_arm9_0217F258 + idx * 0x1b4;

    if ((o[1] & 1) == 0) {
        return;
    }
    if (*(s16 *)(o + 0xfa) != 0 && *(s16 *)(o + 0xfc) != 0) {
        sub_02051BC4(o + 0xe8);
        sub_0201A154(o + 0xe8, 0, 0x28);
    }
    if (*(s16 *)(o + 0x122) != 0 && *(s16 *)(o + 0x124) != 0) {
        sub_02051BC4(o + 0x110);
        sub_0201A154(o + 0x110, 0, 0x28);
    }
    if (*(s16 *)(o + 0x14a) != 0 && *(s16 *)(o + 0x14c) != 0) {
        sub_02051BC4(o + 0x138);
        sub_0201A154(o + 0x138, 0, 0x28);
    }
    if (*(s16 *)(o + 0x172) != 0 && *(s16 *)(o + 0x174) != 0) {
        sub_02051BC4(o + 0x160);
        sub_0201A154(o + 0x160, 0, 0x28);
    }
    if (*(s16 *)(o + 0x19a) != 0 && *(s16 *)(o + 0x19c) != 0) {
        sub_02051BC4(o + 0x188);
        sub_0201A154(o + 0x188, 0, 0x28);
    }
    sub_0201A154(o, 0, 0x1b4);
}
