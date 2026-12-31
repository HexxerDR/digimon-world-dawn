#include "types.h"

void sub_02007478(s32, void *, s32);
extern s32 g_arm9_02134984[];

s32 func_arm9_02029C54(void) {
    if (g_arm9_02134984[0] != 2) {
        return 0;
    }
    g_arm9_02134984[0] = 4;
    g_arm9_02134984[0x13] = 0xa;
    g_arm9_02134984[0x14] = 0;
    sub_02007478(-1, (void *)g_arm9_02134984[7], g_arm9_02134984[8]);
    return 1;
}
