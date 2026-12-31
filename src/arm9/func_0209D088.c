#include "types.h"

/* DWC_GetAIDList (older dwc_main.c): guarded pointer export, then a state-dependent tail call */
extern u8 *g_arm9_021F50D8;

s32 func_020A5E30(u8 **);
s32 func_020A5ED8(u8 **);

s32 func_arm9_0209D088(u8 **out)
{
    if (g_arm9_021F50D8 == NULL) {
        return 0;
    }
    *out = g_arm9_021F50D8 + 0x624;
    if (*(volatile u8 *)(g_arm9_021F50D8 + 0x369) == 2 || *(volatile u8 *)(g_arm9_021F50D8 + 0x369) == 3) {
        return func_020A5E30(out);
    } else {
        return func_020A5ED8(out);
    }
}
