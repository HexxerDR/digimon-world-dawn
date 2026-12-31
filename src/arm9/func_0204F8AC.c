#include "types.h"
#include "arm9_ca.h"

extern s32 g_arm9_02169A18[];
extern s32 g_arm9_02169A58[];
extern u8 g_arm9_021699E8[];
extern u8 g_arm9_0216A0F8[];
extern u8 g_arm9_0216B0F8[];

void func_arm9_0204F8AC(void)
{
    s32 i = 0;
    do {
        g_arm9_02169A18[i] = 0;
        g_arm9_02169A58[i] = 0;
        i++;
    } while (i < 16);
    *(u8 **)(g_arm9_021699E8 + 0x30) = g_arm9_0216A0F8;
    *(u8 **)(g_arm9_021699E8 + 0x70) = g_arm9_0216B0F8;
}
