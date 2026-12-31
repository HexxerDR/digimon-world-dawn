#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_021357C8[];
extern u8 g_arm9_021391FC[];

u8 *func_arm9_0202E58C(s32 a)
{
    s32 i = 0;
    u8 *p = g_arm9_021357C8;
    do {
        if (a == *(s32 *)(p + 0x3a34)) break;
        i = i + 1;
        p = p + 0x78;
    } while (i < 4);
    if (i == 4) {
        return 0;
    }
    return g_arm9_021391FC + i * 0x78;
}
