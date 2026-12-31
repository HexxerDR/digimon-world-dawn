#include "types.h"

extern s32 g_ov14_022A754C;
extern s32 g_ov14_022A74C8;

s32 func_ov14_022A6844(void)
{
    if (g_ov14_022A754C == 0) {
        return g_ov14_022A74C8;
    }
    return -1;
}
