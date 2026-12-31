#include "types.h"
#include "arm9_cb.h"

extern u8 g_arm9_02184A82[];
extern u8 g_arm9_02184A68[];

u8 *func_arm9_0207C338(s32 idx)
{
    if (idx < 0 || idx >= 0x83) {
        return 0;
    }
    return (*(u16 *)(g_arm9_02184A82 + idx * 0x58) & 1) ? g_arm9_02184A68 + idx * 0x58 : 0;
}
