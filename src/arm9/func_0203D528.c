#include "types.h"

extern s32 func_arm9_0203D714(void *, s32);
extern u8 g_02102A58[];
extern u8 g_arm9_020EFC9C[];
extern u8 g_arm9_020F230C[];
extern u8 g_arm9_020F161C[];

s32 func_arm9_0203D528(s32 id) {
    if (id >= 0 && id < 0x56) {
        return func_arm9_0203D714(g_02102A58, id);
    }
    if (id >= 0x56 && id < 0x8f) {
        return func_arm9_0203D714(g_arm9_020EFC9C, id - 0x56);
    }
    if (id >= 0x8f && id < 0x121) {
        return func_arm9_0203D714(g_arm9_020F230C, id - 0x8f);
    }
    if (id >= 0x121 && id < 0x1a4) {
        return func_arm9_0203D714(g_arm9_020F161C, id - 0x121);
    }
    return 0;
}
