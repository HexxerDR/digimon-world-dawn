#include "types.h"

extern s32 sub_020AD1B4(s32);
extern s32 *sub_020B0D14(s32, s32 *);
extern void sub_020B0DB0(s32, s32 *);
extern void sub_02019AD4(void *, void *, s32, s32);
extern u8 g_arm9_0212B1EC[];

void func_arm9_020AFA28(s32 a, s32 b) {
    s32 slot[3];
    s32 *r4;
    s32 keep;

    keep = a;
    slot[0] = b;
    r4 = sub_020B0D14(sub_020AD1B4(keep), slot);
    if (r4 == NULL) {
        sub_02019AD4(g_arm9_0212B1EC + 0xcc, g_arm9_0212B1EC + 0x40, 0, 0xf4);
    }
    if (r4 == NULL) {
        return;
    }
    r4[1] = r4[1] - 1;
    if (r4[1] != 0) {
        return;
    }
    sub_020B0DB0(sub_020AD1B4(keep), slot);
}
