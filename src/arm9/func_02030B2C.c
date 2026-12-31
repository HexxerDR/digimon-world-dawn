#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_021357C8[];

s32 func_arm9_02030B2C(s32 a)
{
    s32 i;
    i = 0;
    do {
        if (a == g_arm9_021357C8[i + 0x98]) {
            break;
        }
        i++;
    } while (i < 10);
    if (i == 10) {
        i = -1;
    }
    return i;
}
