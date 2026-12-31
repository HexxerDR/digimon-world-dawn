#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_021357C8[];

s32 func_arm9_02032B74(void) {
    u8 *p = g_arm9_021357C8;
    s32 i = 0;
    do {
        if (*(u32 *)(p + 0x288) == 0) {
            return i;
        }
        i++;
        p += 0x164;
    } while (i < 0x28);
    return -1;
}
