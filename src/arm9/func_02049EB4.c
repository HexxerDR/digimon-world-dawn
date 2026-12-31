#include "types.h"
#include "arm9_j.h"
extern u8 data_0215a9e4[];

extern u8 g_arm9_0214C320[];
extern s32 g_arm9_021699E4;

void func_arm9_02049EB4(void) {
    *(u32 *)(g_arm9_0214C320 + 8) = (u32)data_0215a9e4;
    *(u32 *)(g_arm9_0214C320 + 0x10) = (u32)&g_arm9_021699E4;
}
