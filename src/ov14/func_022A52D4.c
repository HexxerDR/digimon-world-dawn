#include "types.h"

extern u8 g_ov14_022A7544[];
extern u8 g_ov14_022A73C4[];

s32 func_ov14_022A52D4(void)
{
    if (*(s32 *)g_ov14_022A7544 == 0) {
        return *(s32 *)g_ov14_022A73C4;
    }
    return -1;
}
