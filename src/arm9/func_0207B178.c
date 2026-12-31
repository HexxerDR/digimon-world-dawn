#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02182068[];

s32 func_arm9_0207B178(s32 idx) {
    if (idx == -1) {
        return 0;
    }
    return (s32)(g_arm9_02182068 + (s16)idx * 0x1C);
}
