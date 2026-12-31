#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02182768[];

s32 func_arm9_0207B154(s32 idx) {
    if (idx == -1) {
        return 0;
    }
    return (s32)(g_arm9_02182768 + (s16)idx * 0x8C);
}
