#include "types.h"

extern void func_arm9_020342E4(u8 *, void *);
extern s32 sub_0203df14(s32);
extern u8 g_arm9_02135A00[];

void func_arm9_02034348(u8 *p)
{
    s32 r;

    if (p == 0) {
        return;
    }
    func_arm9_020342E4(p + 0x30, g_arm9_02135A00);
    r = sub_0203df14(0x57);
    if (*(s16 *)(p + 8) != -1) {
        func_arm9_020342E4(p + 0xa, (void *)r);
    }
    if (*(s16 *)(p + 0) != -1) {
        func_arm9_020342E4(p + 2, (void *)r);
    }
    if (*(s16 *)(p + 0x28) != -1) {
        func_arm9_020342E4(p + 0x2a, (void *)r);
    }
    if (*(s16 *)(p + 0x20) != -1) {
        func_arm9_020342E4(p + 0x22, (void *)r);
    }
    if (*(s16 *)(p + 0x18) != -1) {
        func_arm9_020342E4(p + 0x1a, (void *)r);
    }
    if (*(s16 *)(p + 0x10) != -1) {
        func_arm9_020342E4(p + 0x12, (void *)r);
    }
}
