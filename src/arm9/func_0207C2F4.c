#include "types.h"
#include "arm9_cb.h"

extern u8 g_arm9_0218778A[];
extern u8 g_arm9_02187770[];

u8 *func_arm9_0207C2F4(s32 idx)
{
    if (idx < 0 || idx >= 0x83) {
        return 0;
    }
    return (*(u16 *)(g_arm9_0218778A + idx * 0x58) & 1) ? g_arm9_02187770 + idx * 0x58 : 0;
}
