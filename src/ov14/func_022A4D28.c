#include "types.h"

extern s32 g_ov14_022A7540;
extern s32 g_ov14_022A73C0;

s32 func_ov14_022A4D28(void)
{
    if (g_ov14_022A7540 == 0) {
        return g_ov14_022A73C0;
    }
    return -1;
}
