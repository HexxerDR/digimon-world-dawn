#include "types.h"

/* template: DWC_IsValidAID-style guard chain (dwc_main.c), relative shape 0.95 */
extern u8 *g_arm9_021F50D8;

s32 func_0209CD44(s32 n);

s32 func_arm9_0209CFFC(s32 n)
{
    if (g_arm9_021F50D8 == NULL) {
        return 0;
    }
    if (!(*(s32 *)(g_arm9_021F50D8 + 0x644) & (1 << n))) {
        return 0;
    }
    return func_0209CD44(n);
}
