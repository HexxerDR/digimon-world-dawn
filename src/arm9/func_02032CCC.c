#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0211DA30[];
extern u8 g_arm9_0211DA34[];
extern s32 g_arm9_02134E3C[];

s32 func_arm9_02032CCC(u32 x)
{
    u8 a[0xc];
    u8 b[0x18];
    s32 i;
    s32 q;
    s32 r;

    if (x < 0x8f || x >= 0x121) {
        return 0;
    }
    i = x - 0x8f;
    q = i / 8;
    r = i % 8;
    if (q != ((u16 *)g_arm9_02134BE0)[3]) {
        sub_02004934(a, g_arm9_0211DA30, q);
        sub_0207df58(b, g_arm9_0211DA34, (s32)a);
        if (sub_0207dcd0(b, (u8 *)g_arm9_02134E3C) == 0) {
            sub_02006fdc();
        }
        ((u16 *)g_arm9_02134BE0)[3] = q;
    }
    return (s32)g_arm9_02134E3C + g_arm9_02134E3C[r];
}
